cmake_minimum_required(VERSION 3.24)
if(POLICY CMP0091)
    cmake_policy(SET CMP0091 NEW)
endif()

project(RealmzSDL
    VERSION 8.0.7
    DESCRIPTION "Realmz 8.0.7 Native Cross-Platform SDL3 Port"
    LANGUAGES C CXX
)

if(MSVC)
    set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>" CACHE STRING "" FORCE)
    set(SDL_FORCE_STATIC_VCRT ON CACHE BOOL "" FORCE)
endif()

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")

get_filename_component(REALMZ_REPO_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/../.." ABSOLUTE)
find_package(Python3 REQUIRED COMPONENTS Interpreter)

# ---------------------------------------------------------------------------
# Fetch lightweight, zero-POSIX-hassle cross-platform dependencies
# ---------------------------------------------------------------------------
include(FetchContent)

set(SDL_SHARED OFF CACHE BOOL "" FORCE)
set(SDL_STATIC ON CACHE BOOL "" FORCE)
set(SDL_TEST_LIBRARY OFF CACHE BOOL "" FORCE)
set(SDL_TESTS OFF CACHE BOOL "" FORCE)
FetchContent_Declare(
    SDL3
    GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
    GIT_TAG release-3.2.30
    GIT_SHALLOW TRUE
)

set(BUILD_SHARED OFF CACHE BOOL "" FORCE)
set(BUILD_STATIC ON CACHE BOOL "" FORCE)
set(LIBXMP_DOCS OFF CACHE BOOL "" FORCE)
FetchContent_Declare(
    libxmp
    GIT_REPOSITORY https://github.com/libxmp/libxmp.git
    GIT_TAG libxmp-4.6.3
    GIT_SHALLOW TRUE
)

FetchContent_Declare(
    stb
    GIT_REPOSITORY https://github.com/nothings/stb.git
    GIT_TAG master
    GIT_SHALLOW TRUE
)

if(POLICY CMP0169)
    cmake_policy(SET CMP0169 OLD)
endif()
FetchContent_MakeAvailable(SDL3 libxmp)
FetchContent_GetProperties(stb)
if(NOT stb_POPULATED)
    FetchContent_Populate(stb)
endif()

# ---------------------------------------------------------------------------
# Stage Realmz C89 sources (Pascal strings "\p..." -> "\xNN" "...")
# ---------------------------------------------------------------------------
set(REALMZ_STAGED_DIR "${CMAKE_BINARY_DIR}/staged")
set(REALMZ_STAGED_LIST "${CMAKE_BINARY_DIR}/staged_sources.cmake")

execute_process(
    COMMAND "${Python3_EXECUTABLE}"
            "${CMAKE_CURRENT_SOURCE_DIR}/tools/stage_c_sources.py"
            --repo-root "${REALMZ_REPO_ROOT}"
            --out-dir "${REALMZ_STAGED_DIR}"
            --emit-cmake-list "${REALMZ_STAGED_LIST}"
    RESULT_VARIABLE STAGE_RC
)
if(NOT STAGE_RC EQUAL 0)
    message(FATAL_ERROR "Failed to stage Realmz C sources (rc=${STAGE_RC})")
endif()
include("${REALMZ_STAGED_LIST}")

# Re-stage automatically before every build when src/ changes
add_custom_target(realmz_stage_sources
    COMMAND "${Python3_EXECUTABLE}"
            "${CMAKE_CURRENT_SOURCE_DIR}/tools/stage_c_sources.py"
            --repo-root "${REALMZ_REPO_ROOT}"
            --out-dir "${REALMZ_STAGED_DIR}"
            --emit-cmake-list "${REALMZ_STAGED_LIST}"
    COMMENT "Staging Realmz C89 sources"
)

# ---------------------------------------------------------------------------
# Pure C89 game core library (built directly from shared src/ & project/)
# ---------------------------------------------------------------------------
add_library(realmz_core STATIC ${REALMZ_STAGED_C_SOURCES})
add_dependencies(realmz_core realmz_stage_sources)

target_compile_definitions(realmz_core PRIVATE
    REALMZ_SDL_BUILD=1
    REALMZ_SDL_GAME_TU=1
    _CRT_SECURE_NO_WARNINGS=1
)

target_include_directories(realmz_core PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
    "${REALMZ_STAGED_DIR}/src"
    "${REALMZ_STAGED_DIR}/libs/playerpro5/include"
)

if(MSVC)
    target_compile_options(realmz_core PRIVATE
        /TC
        /W0
        $<$<NOT:$<CONFIG:Release>>:/Zi>
        "/FI${CMAKE_CURRENT_SOURCE_DIR}/include/MacHeaders.h"
    )
else()
    target_compile_options(realmz_core PRIVATE
        -std=gnu89
        -fsigned-char
        -w
        -Wno-error=incompatible-pointer-types
        -Wno-error=int-conversion
        -Wno-error=implicit-function-declaration
        -Wno-error=implicit-int
        -include "${CMAKE_CURRENT_SOURCE_DIR}/include/MacHeaders.h"
    )
    if(CMAKE_C_COMPILER_ID MATCHES "Clang")
        target_compile_options(realmz_core PRIVATE
            -Wno-error=return-mismatch
            -Wno-error=return-type
            -Wno-error=incompatible-function-pointer-types
        )
    endif()
endif()

# ---------------------------------------------------------------------------
# Native SDL3 Classic Mac Toolbox platform layer + executable
# ---------------------------------------------------------------------------
set(PLATFORM_SOURCES
    src/PlatformMain.cpp
    src/MemoryManager.cpp
    src/FileManager.cpp
    src/MacResource.cpp
    src/RecordIO.cpp
    src/QuickDrawDecode.cpp
    src/FontManager.cpp
    src/QuickDraw.cpp
    src/WindowManager.cpp
    src/DialogManager.cpp
    src/ControlManager.cpp
    src/TextEdit.cpp
    src/MenuManager.cpp
    src/EventManager.cpp
    src/SoundManager.cpp
    src/MusicBackend.cpp
    src/Stubs.cpp
)

add_executable(Realmz ${PLATFORM_SOURCES})

target_compile_definitions(Realmz PRIVATE
    REALMZ_SDL_BUILD=1
    REALMZ_UNIFIED_BUILD=1
    _CRT_SECURE_NO_WARNINGS=1
    NOMINMAX
)

target_include_directories(Realmz PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
    "${CMAKE_CURRENT_SOURCE_DIR}/src"
    "${REALMZ_STAGED_DIR}/libs/playerpro5/include"
    "${stb_SOURCE_DIR}"
)

if(TARGET xmp_static)
    set(XMP_TARGET xmp_static)
elseif(TARGET libxmp::xmp_static)
    set(XMP_TARGET libxmp::xmp_static)
else()
    set(XMP_TARGET xmp)
endif()

target_link_libraries(Realmz PRIVATE
    realmz_core
    SDL3::SDL3-static
    ${XMP_TARGET}
)

if(WIN32)
    target_sources(Realmz PRIVATE assets/Realmz.rc)
    target_link_libraries(Realmz PRIVATE dbghelp)
    if(MSVC)
        target_compile_options(Realmz PRIVATE $<$<NOT:$<CONFIG:Release>>:/Zi>)
        target_link_options(Realmz PRIVATE
            $<$<NOT:$<CONFIG:Release>>:/DEBUG>
            $<$<OR:$<CONFIG:Release>,$<CONFIG:MinSizeRel>>:/SUBSYSTEM:WINDOWS>
            $<$<OR:$<CONFIG:Release>,$<CONFIG:MinSizeRel>>:/ENTRY:mainCRTStartup>
        )
    endif()
endif()

if(UNIX AND NOT APPLE)
    target_link_libraries(Realmz PRIVATE m)
endif()

# ---------------------------------------------------------------------------
# Bundle open-source Realmz 8.0.7 game assets (CC BY-NC-SA 4.0) alongside binary
# so the output directory is a complete, standalone, double-click-ready install.
# ---------------------------------------------------------------------------
set(REALMZ_ASSETS_DIR "${REALMZ_REPO_ROOT}/base/Realmz")
add_custom_command(TARGET Realmz POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${REALMZ_REPO_ROOT}/resources/Realmz_807_68k_resources.rsrc"
        "$<TARGET_FILE_DIR:Realmz>/Realmz_807_68k_resources.rsrc"
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${REALMZ_REPO_ROOT}/resources/Realmz_Update_Gem_8.rsrc"
        "$<TARGET_FILE_DIR:Realmz>/Realmz_Update_Gem_8.rsrc"
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${REALMZ_REPO_ROOT}/LICENSE"
        "$<TARGET_FILE_DIR:Realmz>/LICENSE"
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${REALMZ_ASSETS_DIR}/Realmz Manual"
        "$<TARGET_FILE_DIR:Realmz>/Realmz Manual"
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${REALMZ_ASSETS_DIR}/Realmz Manual.rsrc"
        "$<TARGET_FILE_DIR:Realmz>/Realmz Manual.rsrc"
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${REALMZ_ASSETS_DIR}/Data Files"
        "$<TARGET_FILE_DIR:Realmz>/Data Files"
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${REALMZ_ASSETS_DIR}/Realmz Music"
        "$<TARGET_FILE_DIR:Realmz>/Realmz Music"
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${REALMZ_ASSETS_DIR}/Scenarios"
        "$<TARGET_FILE_DIR:Realmz>/Scenarios"
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${REALMZ_ASSETS_DIR}/Character Files"
        "$<TARGET_FILE_DIR:Realmz>/Character Files"
    COMMENT "Bundling Realmz 8.0.7 assets alongside executable"
)
