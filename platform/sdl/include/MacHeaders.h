/*
 * Classic Mac Toolbox C API header for Realmz 8.0.7 Native SDL3 Port.
 *
 * Included automatically into all staged C89 game translation units via
 * compiler force-include (-include / /FI), and directly by platform/sdl C++
 * implementation files.
 *
 * IMPORTANT (Win64 LLP64 / Linux64 LP64): Every Toolbox function is fully
 * prototyped here so integer-0 / 0L null arguments are properly widened to
 * 64-bit pointers at every call site!
 */
#ifndef REALMZ_SDL_MACHEADERS_H
#define REALMZ_SDL_MACHEADERS_H

#ifndef _CRT_SECURE_NO_WARNINGS
#define _CRT_SECURE_NO_WARNINGS 1
#endif

#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include <time.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Classic Mac pascal calling convention keyword */
#ifndef pascal
#define pascal
#endif

/* Basic Mac scalar types (fixed widths where binary compatibility matters) */
typedef int8_t SInt8;
typedef uint8_t UInt8;
typedef int16_t SInt16;
typedef uint16_t UInt16;
typedef int32_t SInt32;
typedef uint32_t UInt32;
typedef unsigned char Boolean;
typedef unsigned char Byte;
typedef signed char SignedByte;
typedef char *Ptr;
typedef Ptr *Handle;
typedef SInt32 Size;
typedef short OSErr;
typedef SInt32 OSStatus;
typedef int32_t Fixed;
typedef int32_t Fract;
typedef uint32_t OSType;
typedef uint32_t ResType;
typedef short ScriptCode;
typedef unsigned char Style;
typedef short StyleParameter;

typedef unsigned char Str255[256];
typedef unsigned char Str63[64];
typedef unsigned char Str32[33];
typedef unsigned char Str31[32];
typedef unsigned char Str27[28];
typedef unsigned char Str15[16];
typedef unsigned char *StringPtr;
typedef StringPtr *StringHandle;
typedef const unsigned char *ConstStr255Param;
typedef const unsigned char *ConstStr63Param;
typedef const unsigned char *ConstStr31Param;
typedef const unsigned char *ConstStr15Param;

typedef void (*ProcPtr)(void);
typedef ProcPtr UniversalProcPtr;
typedef ProcPtr ModalFilterUPP;
typedef ProcPtr UserItemUPP;
typedef ProcPtr ControlActionUPP;
typedef ProcPtr SndCallBackUPP;
typedef ProcPtr SndDoubleBackUPP;
typedef ProcPtr VBLUPP;
typedef ProcPtr FileFilterUPP;
typedef ProcPtr DlgHookUPP;

#ifndef TRUE
#define TRUE 1
#endif
#ifndef FALSE
#define FALSE 0
#endif
#ifndef __cplusplus
#ifndef true
#define true 1
#endif
#ifndef false
#define false 0
#endif
#endif
#ifndef nil
#ifdef __cplusplus
#define nil nullptr
#else
#define nil ((void *)0)
#endif
#endif
#ifndef NIL
#define NIL nil
#endif

/* Common OS / File / Memory / Resource error codes */
enum {
    noErr = 0,
    dirFulErr = -33,
    dskFulErr = -34,
    nsvErr = -35,
    ioErr = -36,
    bdNamErr = -37,
    fnOpnErr = -38,
    eofErr = -39,
    posErr = -40,
    mFulErr = -41,
    tmfoErr = -42,
    fnfErr = -43,
    wPrErr = -44,
    fLckdErr = -45,
    vLckdErr = -46,
    fBsyErr = -47,
    dupFNErr = -48,
    opWrErr = -49,
    paramErr = -50,
    rfNumErr = -51,
    gfpErr = -52,
    volOffLinErr = -53,
    permErr = -54,
    volOnLinErr = -55,
    nsDrvErr = -56,
    noMacDskErr = -57,
    extFSErr = -58,
    fsRnErr = -59,
    badMDBErr = -60,
    wrPermErr = -61,
    dirNFErr = -120,
    memFullErr = -108,
    nilHandleErr = -109,
    memWZErr = -111,
    userCanceledErr = -128,
    resNotFound = -192,
    resFNotFound = -193,
    addResFailed = -194,
    rmvResFailed = -196,
    resProblem = -204,
    badChannel = -205
};

/* QuickDraw geometry */
typedef struct Point {
    short v;
    short h;
} Point;

typedef struct Rect {
    short top;
    short left;
    short bottom;
    short right;
} Rect;

typedef struct RGBColor {
    unsigned short red;
    unsigned short green;
    unsigned short blue;
} RGBColor;

typedef struct ColorSpec {
    short value;
    RGBColor rgb;
} ColorSpec;

typedef struct ColorTable {
    int32_t ctSeed;
    short ctFlags;
    short ctSize;
    ColorSpec ctTable[1];
} ColorTable, *CTabPtr, **CTabHandle;

typedef unsigned char Pattern[8];

typedef struct BitMap {
    Ptr baseAddr;
    short rowBytes;
    Rect bounds;
} BitMap;

typedef struct Cursor {
    short data[16];
    short mask[16];
    Point hotSpot;
} Cursor, *CursPtr, **CursHandle;

typedef struct PixMap {
    Ptr baseAddr;
    short rowBytes;
    Rect bounds;
    short pmVersion;
    short packType;
    int32_t packSize;
    Fixed hRes;
    Fixed vRes;
    short pixelType;
    short pixelSize;
    short cmpCount;
    short cmpSize;
    int32_t planeBytes;
    CTabHandle pmTable;
    int32_t pmReserved;
} PixMap, *PixMapPtr, **PixMapHandle;

typedef struct PixPat {
    short patType;
    PixMapHandle patMap;
    Handle patData;
    Handle patXData;
    short patXValid;
    Handle patXMap;
    Pattern pat1Data;
} PixPat, *PixPatPtr, **PixPatHandle;

typedef struct CCrsr {
    short crsrType;
    PixMapHandle crsrMap;
    Handle crsrData;
    Handle crsrXData;
    short crsrXValid;
    Handle crsrXHandle;
    short crsr1Data[16];
    short crsrMask[16];
    Point crsrHotSpot;
    int32_t crsrXTable;
    int32_t crsrID;
} CCrsr, *CCrsrPtr, **CCrsrHandle;

typedef struct CIcon {
    PixMap iconPMap;
    BitMap iconMask;
    BitMap iconBMap;
    Handle iconData;
    short iconMaskData[1];
} CIcon, *CIconPtr, **CIconHandle;

typedef struct Region {
    short rgnSize;
    Rect rgnBBox;
} Region, *RgnPtr, **RgnHandle;

typedef struct Picture {
    short picSize;
    Rect picFrame;
} Picture, *PicPtr, **PicHandle;

typedef struct Poly {
    short polySize;
    Rect polyBBox;
    Point polyPoints[1];
} Polygon, *PolyPtr, **PolyHandle;

typedef struct PenState {
    Point pnLoc;
    Point pnSize;
    short pnMode;
    Pattern pnPat;
} PenState;

typedef struct FontInfo {
    short ascent;
    short descent;
    short widMax;
    short leading;
} FontInfo;

typedef struct GrafPort {
    short device;
    BitMap portBits;
    Rect portRect;
    RgnHandle visRgn;
    RgnHandle clipRgn;
    Pattern bkPat;
    Pattern fillPat;
    Point pnLoc;
    Point pnSize;
    short pnMode;
    Pattern pnPat;
    short pnVis;
    short txFont;
    Style txFace;
    char filler;
    short txMode;
    short txSize;
    Fixed spExtra;
    int32_t fgColor;
    int32_t bkColor;
    short colrBit;
    short patStretch;
    Handle picSave;
    Handle rgnSave;
    Handle polySave;
    Ptr grafProcs;
} GrafPort, *GrafPtr;

typedef struct CGrafPort {
    short device;
    PixMapHandle portPixMap;
    short portVersion;
    Handle grafVars;
    short chExtra;
    short pnLocHFrac;
    Rect portRect;
    RgnHandle visRgn;
    RgnHandle clipRgn;
    PixPatHandle bkPixPat;
    RGBColor rgbFgColor;
    RGBColor rgbBkColor;
    Point pnLoc;
    Point pnSize;
    short pnMode;
    PixPatHandle pnPixPat;
    PixPatHandle fillPixPat;
    short pnVis;
    short txFont;
    Style txFace;
    char filler;
    short txMode;
    short txSize;
    Fixed spExtra;
    int32_t fgColor;
    int32_t bkColor;
    short colrBit;
    short patStretch;
    Handle picSave;
    Handle rgnSave;
    Handle polySave;
    Ptr grafProcs;
} CGrafPort, *CGrafPtr;

typedef CGrafPtr GWorldPtr;
typedef SInt32 GWorldFlags;

typedef struct GDevice {
    short gdRefNum;
    short gdID;
    short gdType;
    Handle gdITable;
    short gdResPref;
    Ptr gdSearchProc;
    Ptr gdCompProc;
    short gdFlags;
    PixMapHandle gdPMap;
    int32_t gdRefCon;
    struct GDevice **gdNextGD;
    Rect gdRect;
    int32_t gdMode;
    short gdCCBytes;
    short gdCCDepth;
    Handle gdCCXData;
    Handle gdCCXMask;
    int32_t gdReserved;
} GDevice, *GDPtr, **GDHandle;

/* Windows, Controls, Dialogs, Menus, TextEdit, Palettes */
typedef GrafPtr WindowPtr;
typedef CGrafPtr CWindowPtr;
typedef WindowPtr DialogPtr;

typedef struct WindowRecord {
    GrafPort port;
    short windowKind;
    Boolean visible;
    Boolean hilited;
    Boolean goAwayFlag;
    Boolean spareFlag;
    RgnHandle strucRgn;
    RgnHandle contRgn;
    RgnHandle updateRgn;
    Handle windowDefProc;
    Handle dataHandle;
    StringHandle titleHandle;
    short titleWidth;
    Handle controlList;
    struct WindowRecord *nextWindow;
    PicHandle windowPic;
    int32_t refCon;
} WindowRecord, *WindowPeek;

typedef struct CWindowRecord {
    CGrafPort port;
    short windowKind;
    Boolean visible;
    Boolean hilited;
    Boolean goAwayFlag;
    Boolean spareFlag;
    RgnHandle strucRgn;
    RgnHandle contRgn;
    RgnHandle updateRgn;
    Handle windowDefProc;
    Handle dataHandle;
    StringHandle titleHandle;
    short titleWidth;
    Handle controlList;
    struct CWindowRecord *nextWindow;
    PicHandle windowPic;
    int32_t refCon;
} CWindowRecord, *CWindowPeek;

typedef struct ControlRecord {
    struct ControlRecord **nextControl;
    WindowPtr contrlOwner;
    Rect contrlRect;
    unsigned char contrlVis;
    unsigned char contrlHilite;
    short contrlValue;
    short contrlMin;
    short contrlMax;
    Handle contrlDefProc;
    Handle contrlData;
    ProcPtr contrlAction;
    int32_t contrlRfCon;
    Str255 contrlTitle;
} ControlRecord, *ControlPtr, **ControlHandle;

typedef struct TERec {
    Rect destRect;
    Rect viewRect;
    Rect selRect;
    short lineHeight;
    short fontAscent;
    Point selPoint;
    short selStart;
    short selEnd;
    short active;
    ProcPtr wordBreak;
    ProcPtr clikLoop;
    int32_t clickTime;
    short clickLoc;
    int32_t caretTime;
    short caretState;
    short just;
    short teLength;
    Handle hText;
    short recalBack;
    short recalLines;
    short clikStuff;
    short crOnly;
    short txFont;
    Style txFace;
    char filler;
    short txMode;
    short txSize;
    GrafPtr inPort;
    ProcPtr highHook;
    ProcPtr caretHook;
    short nLines;
    short lineStarts[16];
} TERec, *TEPtr, **TEHandle;

typedef struct StScrpRec {
    short scrpNStyles;
    char scrpStyleTab[20];
} StScrpRec, *StScrpPtr, **StScrpHandle;

typedef struct DialogRecord {
    WindowRecord window;
    Handle items;
    TEHandle textH;
    short editField;
    short editOpen;
    short aDefItem;
} DialogRecord, *DialogPeek;

typedef struct MenuInfo {
    short menuID;
    short menuWidth;
    short menuHeight;
    Handle menuProc;
    int32_t enableFlags;
    Str255 menuData;
} MenuInfo, *MenuPtr, **MenuHandle;

typedef struct MCEntry {
    short mctID;
    short mctItem;
    RGBColor mctRGB1;
    RGBColor mctRGB2;
    RGBColor mctRGB3;
    RGBColor mctRGB4;
    short mctReserved;
} MCEntry, *MCEntryPtr, MCTable[1], *MCTablePtr, **MCTableHandle;

typedef struct Palette {
    short pmEntries;
    short pmDataFields[7];
    ColorSpec pmInfo[1];
} Palette, *PalettePtr, **PaletteHandle;

typedef struct QDGlobals {
    char privates[76];
    int32_t randSeed;
    BitMap screenBits;
    Cursor arrow;
    Pattern dkGray;
    Pattern ltGray;
    Pattern gray;
    Pattern black;
    Pattern white;
    GrafPtr thePort;
} QDGlobals;

extern QDGlobals qd;
extern GrafPtr thePort;
extern BitMap screenBits;
extern Cursor arrow;
extern Pattern dkGray, ltGray, gray, black, white;
extern int32_t randSeed;
extern RgnHandle GrayRgn;
extern short MBarHeight;

/* Events */
typedef struct EventRecord {
    short what;
    SInt32 message;
    SInt32 when;
    Point where;
    short modifiers;
} EventRecord;

typedef unsigned char KeyMap[16];

enum {
    nullEvent = 0,
    mouseDown = 1,
    mouseUp = 2,
    keyDown = 3,
    keyUp = 4,
    autoKey = 5,
    updateEvt = 6,
    diskEvt = 7,
    activateEvt = 8,
    osEvt = 15,
    kHighLevelEvent = 23,

    mDownMask = 0x0002,
    mUpMask = 0x0004,
    keyDownMask = 0x0008,
    keyUpMask = 0x0010,
    autoKeyMask = 0x0020,
    updateMask = 0x0040,
    diskMask = 0x0080,
    activMask = 0x0100,
    highLevelEventMask = 0x0400,
    osMask = 0x8000,
    everyEvent = -1,

    charCodeMask = 0x000000FFL,
    keyCodeMask = 0x0000FF00L,
    adbAddrMask = 0x00FF0000L,

    activeFlag = 0x0001,
    btnState = 0x0080,
    cmdKey = 0x0100,
    shiftKey = 0x0200,
    alphaLock = 0x0400,
    optionKey = 0x0800,
    controlKey = 0x1000
};

enum {
    inDesk = 0,
    inMenuBar = 1,
    inSysWindow = 2,
    inContent = 3,
    inDrag = 4,
    inGrow = 5,
    inGoAway = 6,
    inZoomIn = 7,
    inZoomOut = 8,

    inButton = 10,
    inCheckBox = 11,
    inUpButton = 20,
    inDownButton = 21,
    inPageUp = 22,
    inPageDown = 23,
    inThumb = 129,

    ok = 1,
    cancel = 2,
    ctrlItem = 4,
    btnCtrl = 0,
    chkCtrl = 1,
    radCtrl = 2,
    resCtrl = 3,
    statText = 8,
    editText = 16,
    iconItem = 32,
    picItem = 64,
    userItem = 0,
    itemDisable = 128,

    srcCopy = 0,
    srcOr = 1,
    srcXor = 2,
    srcBic = 3,
    notSrcCopy = 4,
    notSrcOr = 5,
    notSrcXor = 6,
    notSrcBic = 7,
    patCopy = 8,
    patOr = 9,
    patXor = 10,
    patBic = 11,
    notPatCopy = 12,
    notPatOr = 13,
    notPatXor = 14,
    notPatBic = 15,
    blend = 32,
    addPin = 33,
    addOver = 34,
    subPin = 35,
    transparent = 36,
    adMax = 37,
    subOver = 38,
    adMin = 39,
    ditherCopy = 64,

    normal = 0,
    bold = 1,
    italic = 2,
    underline = 4,
    outline = 8,
    shadow = 16,
    condense = 32,
    extend = 64,

    blackColor = 33,
    whiteColor = 30,
    redColor = 205,
    greenColor = 341,
    blueColor = 409,
    cyanColor = 273,
    magentaColor = 137,
    yellowColor = 69,

    systemFont = 0,
    applFont = 1,
    newYork = 2,
    geneva = 3,
    monaco = 4,
    times = 20,
    helvetica = 21,
    courier = 22,

    teJustLeft = 0,
    teJustCenter = 1,
    teJustRight = -1,

    documentProc = 0,
    dBoxProc = 1,
    plainDBox = 2,
    altDBoxProc = 3,
    noGrowDocProc = 4,
    movableDBoxProc = 5,
    zoomDocProc = 8,
    zoomNoGrow = 12,
    rDocProc = 16,

    iBeamCursor = 1,
    crossCursor = 2,
    plusCursor = 3,
    watchCursor = 4,

    pixPurge = 1,
    noNewDevice = 2,
    useTempMem = 4,
    keepLocal = 8,
    pixelsPurgeable = 64,
    pixelsLocked = 128
};

/* Files / Standard File / Folders / ParamBlocks */
typedef struct FInfo {
    OSType fdType;
    OSType fdCreator;
    unsigned short fdFlags;
    Point fdLocation;
    short fdFldr;
} FInfo;

typedef struct FSSpec {
    short vRefNum;
    SInt32 parID;
    Str63 name;
} FSSpec, *FSSpecPtr;

typedef struct SFReply {
    Boolean good;
    Boolean copy;
    OSType fType;
    short vRefNum;
    short version;
    Str63 fName;
} SFReply;

typedef OSType SFTypeList[4];

typedef struct QElem {
    struct QElem *qLink;
    short qType;
    short qData[1];
} QElem, *QElemPtr;

typedef struct IOParam {
    QElemPtr qLink;
    short qType;
    short ioTrap;
    Ptr ioCmdAddr;
    ProcPtr ioCompletion;
    OSErr ioResult;
    StringPtr ioNamePtr;
    short ioVRefNum;
    short ioRefNum;
    signed char ioVersNum;
    signed char ioPermssn;
    Ptr ioMisc;
    Ptr ioBuffer;
    SInt32 ioReqCount;
    SInt32 ioActCount;
    short ioPosMode;
    SInt32 ioPosOffset;
} IOParam;

typedef struct CntrlParam {
    QElemPtr qLink;
    short qType;
    short ioTrap;
    Ptr ioCmdAddr;
    ProcPtr ioCompletion;
    OSErr ioResult;
    StringPtr ioNamePtr;
    short ioVRefNum;
    short ioCRefNum;
    short csCode;
    short csParam[11];
} CntrlParam;

typedef union ParamBlockRec {
    IOParam ioParam;
    CntrlParam cntrlParam;
} ParamBlockRec, *ParmBlkPtr;

enum {
    fsCurPerm = 0,
    fsRdPerm = 1,
    fsWrPerm = 2,
    fsRdWrPerm = 3,
    fsRdWrShPerm = 4,
    fsAtMark = 0,
    fsFromStart = 1,
    fsFromLEOF = 2,
    fsFromMark = 3,

    kOnSystemDisk = -32768,
    kCreateFolder = 1,
    kDontCreateFolder = 0,
    kSystemFolderType = 0x6D616373L,
    kPreferencesFolderType = 0x70726566L,
    kTemporaryFolderType = 0x74656D70L,
    kDesktopFolderType = 0x6465736BL,

    smSystemScript = -1,
    smCurrentScript = -2
};

/* Sound Manager */
typedef struct SndCommand {
    unsigned short cmd;
    short param1;
    SInt32 param2;
} SndCommand;

typedef struct SndChannel {
    struct SndChannel *nextChan;
    Ptr firstMod;
    ProcPtr callBack;
    SInt32 userInfo;
    SInt32 wait;
    SndCommand cmdInProgress;
    short flags;
    short qLength;
    short qHead;
    short qTail;
    SndCommand queue[8];
} SndChannel, *SndChannelPtr;

typedef struct SndDoubleBuffer {
    SInt32 dbNumFrames;
    SInt32 dbFlags;
    SInt32 dbUserInfo[2];
    SignedByte dbSoundData[1];
} SndDoubleBuffer, *SndDoubleBufferPtr;

typedef struct SndDoubleBufferHeader {
    short dbhNumChannels;
    short dbhSampleSize;
    short dbhCompressionID;
    short dbhPacketSize;
    Fixed dbhSampleRate;
    SndDoubleBufferPtr dbhBufferPtr[2];
    ProcPtr dbhDoubleBack;
} SndDoubleBufferHeader, *SndDoubleBufferHeaderPtr;

enum {
    squareWaveSynth = 1,
    waveTableSynth = 3,
    sampledSynth = 5,
    initChanLeft = 0x0002,
    initChanRight = 0x0003,
    initNoInterp = 0x0004,
    initNoDrop = 0x0008,
    initMono = 0x0080,
    initStereo = 0x00C0,
    nullCmd = 0,
    quietCmd = 3,
    flushCmd = 4,
    waitCmd = 10,
    pauseCmd = 11,
    resumeCmd = 12,
    volumeCmd = 46,
    soundCmd = 80,
    bufferCmd = 81,
    stdSH = 0x00,
    extSH = 0xFF,
    cmpSH = 0xFE
};

typedef struct VBLTask {
    QElemPtr qLink;
    short qType;
    ProcPtr vblAddr;
    short vblCount;
    short vblPhase;
} VBLTask, *VBLTaskPtr;

typedef struct DateTimeRec {
    short year;
    short month;
    short day;
    short hour;
    short minute;
    short second;
    short dayOfWeek;
} DateTimeRec;

typedef struct NumVersion {
    unsigned char majorRev;
    unsigned char minorAndBugRev;
    unsigned char stage;
    unsigned char nonRelRev;
} NumVersion;

typedef struct VersRec {
    NumVersion numericVersion;
    short countryCode;
    Str255 shortVersion;
    Str255 reserved;
} VersRec, *VersRecPtr, **VersRecHndl;

typedef struct TPrint {
    short iPrVersion;
    char prInfo[14];
    Rect rPaper;
    char prStl[8];
    char prInfoPT[14];
    char prXInfo[16];
    char prJob[20];
    short printX[19];
} TPrint, *TPPrint, **THPrint;

typedef struct TPrStatus {
    short iTotPages;
    short iCurPage;
    short iTotCopies;
    short iCurCopy;
    short iTotBands;
    short iCurBand;
    Boolean fPgDirty;
    Boolean fImaging;
    THPrint hPrint;
    GrafPtr pPrPort;
    Handle hPic;
} TPrStatus;

typedef GrafPtr TPPrPort;

/* --------------------------------------------------------------------------
 * Fully-prototyped Classic Mac Toolbox API (64-bit safe!)
 * -------------------------------------------------------------------------- */

/* Avoid Win32 user32/gdi32 symbol name collisions cleanly */
#define GetMenu       mac_GetMenu
#define DeleteMenu    mac_DeleteMenu
#define AppendMenu    mac_AppendMenu
#define DrawMenuBar   mac_DrawMenuBar
#define ShowWindow    mac_ShowWindow
#define MoveWindow    mac_MoveWindow
#define FindWindow    mac_FindWindow
#define PtInRect      mac_PtInRect
#define SetRect       mac_SetRect
#define OffsetRect    mac_OffsetRect
#define InsetRect     mac_InsetRect
#define FrameRect     mac_FrameRect
#define LineTo        mac_LineTo
#define ShowCursor    mac_ShowCursor
#define HideCursor    mac_HideCursor

/* File redirection (mac_fopen / mac_remove) */
FILE *mac_fopen(const char *filename, const char *mode);
int mac_remove(const char *filename);

/* Memory Manager */
Handle NewHandle(Size byteCount);
Handle NewHandleClear(Size byteCount);
Ptr NewPtr(Size byteCount);
Ptr NewPtrClear(Size byteCount);
void DisposeHandle(Handle h);
void DisposHandle(Handle h);
void DisposePtr(Ptr p);
void DisposPtr(Ptr p);
Size GetHandleSize(Handle h);
Size realmz_GetHandleSize(Handle h);
void SetHandleSize(Handle h, Size newSize);
void HLock(Handle h);
void HLockHi(Handle h);
void HUnlock(Handle h);
void HPurge(Handle h);
void HNoPurge(Handle h);
OSErr MemError(void);
void BlockMove(const void *srcPtr, void *destPtr, Size byteCount);
void BlockMoveData(const void *srcPtr, void *destPtr, Size byteCount);
Size MaxMem(Size *grow);
Size CompactMem(Size cbNeeded);
void MaxApplZone(void);
void MoreMasters(void);
OSErr realmz_HandToHand(Handle *theHndl);
SInt32 BitAnd(SInt32 value1, SInt32 value2);
void BitClr(void *bytePtr, SInt32 bitOffset);
void BitSet(void *bytePtr, SInt32 bitOffset);
Boolean BitTst(const void *bytePtr, SInt32 bitOffset);
void mac_BitClrW(void *ptr, SInt32 bitOffset, size_t elemSize);
void mac_BitSetW(void *ptr, SInt32 bitOffset, size_t elemSize);
Boolean mac_BitTstW(const void *ptr, SInt32 bitOffset, size_t elemSize);
#ifdef REALMZ_SDL_GAME_TU
#define BitTst(p, b) mac_BitTstW((const void *)(p), (SInt32)(b), sizeof(*(p)))
#define BitSet(p, b) mac_BitSetW((void *)(p), (SInt32)(b), sizeof(*(p)))
#define BitClr(p, b) mac_BitClrW((void *)(p), (SInt32)(b), sizeof(*(p)))
#endif
short HiWord(SInt32 x);
short LoWord(SInt32 x);
short Random(void);
void setfree(SInt32 ser);

/* String / Number utilities */
unsigned char *CtoPstr(void *vp);
char *PtoCstr(void *vp);
unsigned char *CtoPstr_glue(void *vp);
char *PtoCstr_glue(void *vp);
void realmz_NumToString(SInt32 theNum, Str255 theString);
void realmz_StringToNum(ConstStr255Param theString, SInt32 *theNum);
void NumToString(SInt32 theNum, Str255 theString);
void StringToNum(ConstStr255Param theString, SInt32 *theNum);

/* File Manager & Folders */
OSErr FSMakeFSSpec(short vRefNum, SInt32 dirID, ConstStr255Param fileName, FSSpecPtr spec);
OSErr FSpDelete(const FSSpec *spec);
OSErr FindFolder_glue(short vRefNum, OSType folderType, Boolean createFolder, short *foundVRefNum, SInt32 *foundDirID);
OSErr FindFolder(short vRefNum, OSType folderType, Boolean createFolder, short *foundVRefNum, SInt32 *foundDirID);
OSErr GetVInfo_glue(short drvNum, StringPtr volName, short *vRefNum, SInt32 *freeBytes);
OSErr realmz_GetVInfo(short drvNum, StringPtr volName, short *vRefNum, SInt32 *freeBytes);
OSErr realmz_GetFInfo(ConstStr255Param fileName, short vRefNum, FInfo *fndrInfo);
OSErr realmz_SetFInfo(ConstStr255Param fileName, short vRefNum, const FInfo *fndrInfo);
void GetAppParms(Str255 apName, short *apRefNum, Handle *apParam);
void SFGetFile(Point where, ConstStr255Param prompt, void *fileFilter, short numTypes, SFTypeList typeList, void *dlgHook, SFReply *reply);
OSErr PBControl_glue(ParmBlkPtr paramBlock, Boolean async);
OSErr PBStatus_glue(ParmBlkPtr paramBlock, Boolean async);

/* Resource Manager */
void FSpCreateResFile(const FSSpec *spec, OSType creator, OSType fileType, ScriptCode scriptTag);
short FSpOpenResFile(const FSSpec *spec, signed char permission);
short OpenResFile(ConstStr255Param fileName);
void CloseResFile(short refNum);
short CurResFile(void);
void UseResFile(short refNum);
OSErr ResError(void);
short CountResources(ResType theType);
void GetResInfo(Handle theResource, short *theID, ResType *theType, Str255 name);
short GetResAttrs(Handle theResource);
void SetResAttrs(Handle theResource, short attrs);
Handle GetResource(ResType theType, short theID);
Handle Get1Resource(ResType theType, short theID);
SInt32 SizeResource(Handle theResource);
void AddResource(Handle theData, ResType theType, short theID, ConstStr255Param name);
void ChangedResource(Handle theResource);
void WriteResource(Handle theResource);
void RmveResource(Handle theResource);
void UpdateResFile(short refNum);
void ReleaseResource(Handle theResource);
void DetachResource(Handle theResource);
void realmz_GetIndString(Str255 theString, short strListID, short index);
void GetIndString(Str255 theString, short strListID, short index);

/* QuickDraw & GWorld & Cursors & Devices */
void InitGraf(void *globalPtr);
void InitFonts(void);
void SetPort(void *port);
void GetPort(GrafPtr *port);
void SetRect(Rect *r, short left, short top, short right, short bottom);
void OffsetRect(Rect *r, short dh, short dv);
void InsetRect(Rect *r, short dh, short dv);
Boolean SectRect(const Rect *src1, const Rect *src2, Rect *dstRect);
Boolean PtInRect(Point pt, const Rect *r);
void SetPt(Point *pt, short h, short v);
SInt32 DeltaPoint(Point ptA, Point ptB);
void GlobalToLocal(Point *pt);
void LocalToGlobal(Point *pt);
void ForeColor(SInt32 color);
void BackColor(SInt32 color);
void RGBForeColor(const RGBColor *color);
void RGBBackColor(const RGBColor *color);
void GetForeColor(RGBColor *color);
void GetBackColor(RGBColor *color);
void TextFont(short font);
void TextSize(short size);
void TextFace(StyleParameter face);
void TextMode(short mode);
void MoveTo(short h, short v);
void LineTo(short h, short v);
void DrawString(ConstStr255Param s);
short StringWidth(ConstStr255Param s);
void PenSize(short width, short height);
void PenMode(short mode);
void PenPixPat(PixPatHandle pp);
void BackPixPat(PixPatHandle pp);
PixPatHandle GetPixPat(short patID);
void DisposPixPat(PixPatHandle pp);
PicHandle GetPicture(short picID);
void DrawPicture(PicHandle myPicture, const Rect *dstRect);
CIconHandle GetCIcon(short iconID);
void PlotCIcon(const Rect *theRect, CIconHandle theIcon);
void DisposeCIcon(CIconHandle theIcon);
void DisposCIcon(CIconHandle theIcon);
void EraseRect(const Rect *r);
void PaintRect(const Rect *r);
void FrameRect(const Rect *r);
void FrameOval(const Rect *r);
void ScrollRect(const Rect *r, short dh, short dv, RgnHandle updateRgn);
void CopyBits(const void *srcBits, const void *dstBits, const Rect *srcRect, const Rect *dstRect, short mode, RgnHandle maskRgn);
void CopyMask(const void *srcBits, const void *maskBits, const void *dstBits, const Rect *srcRect, const Rect *maskRect, const Rect *dstRect);
OSErr NewGWorld(GWorldPtr *offscreenGWorld, short pixelDepth, const Rect *boundsRect, CTabHandle cTable, GDHandle aGDevice, GWorldFlags flags);
void GetGWorld(CGrafPtr *port, GDHandle *gdh);
void SetGWorld(CGrafPtr port, GDHandle gdh);
void DisposeGWorld(GWorldPtr offscreenGWorld);
Boolean LockPixels(PixMapHandle pm);
void UnlockPixels(PixMapHandle pm);
PixMapHandle NewPixMap(void);
RgnHandle NewRgn(void);
void DisposeRgn(RgnHandle rgn);
void RectRgn(RgnHandle rgn, const Rect *r);
void CopyRgn(RgnHandle srcRgn, RgnHandle dstRgn);
void UnionRgn(RgnHandle srcRgnA, RgnHandle srcRgnB, RgnHandle dstRgn);
void SectRgn(RgnHandle srcRgnA, RgnHandle srcRgnB, RgnHandle dstRgn);
SInt32 DragGrayRgn(RgnHandle theRgn, Point startPt, const Rect *limitRect, const Rect *slopRect, short axis, void *actionProc);
void InitCursor(void);
void HideCursor(void);
void ShowCursor(void);
void ObscureCursor(void);
CCrsrHandle GetCCursor(short crsrID);
void SetCCursor(CCrsrHandle cCrsr);
void DisposeCCursor(CCrsrHandle cCrsr);
void DisposCCursor(CCrsrHandle cCrsr);
GDHandle GetMainDevice(void);
GDHandle GetDeviceList(void);
GDHandle GetNextDevice(GDHandle curDevice);
GDHandle GetGDevice(void);
void SetGDevice(GDHandle gd);
Boolean TestDeviceAttribute(GDHandle gdh, short attribute);
OSErr SetDepth(GDHandle gd, short depth, short whichFlags, short flags);
void SetEntries(short start, short count, ColorSpec *aTable);
short gama_setup(void);
void gama_set(GDHandle dev, short pct);
short ansi_gama_setup(void);

/* Window, Dialog, Control, TextEdit Managers */
void InitWindows(void);
void InitDialogs(void *resumeProc);
void TEInit(void);
WindowPtr GetNewWindow(short windowID, void *wStorage, void *behind);
WindowPtr GetNewCWindow(short windowID, void *wStorage, void *behind);
void DisposeWindow(WindowPtr theWindow);
void ShowWindow(WindowPtr theWindow);
void SelectWindow(WindowPtr theWindow);
void BringToFront(WindowPtr theWindow);
WindowPtr FrontWindow(void);
void MoveWindow(WindowPtr theWindow, short hGlobal, short vGlobal, Boolean front);
void SizeWindow(WindowPtr theWindow, short w, short h, Boolean fUpdate);
void BeginUpdate(WindowPtr theWindow);
void EndUpdate(WindowPtr theWindow);
void PaintOne(void *window, RgnHandle clobberedRgn);
short FindWindow(Point thePoint, WindowPtr *theWindow);
DialogPtr GetNewDialog(short dialogID, void *dStorage, void *behind);
void DisposeDialog(DialogPtr theDialog);
void DisposDialog(DialogPtr theDialog);
void DrawDialog(DialogPtr theDialog);
void ModalDialog(void *modalFilter, short *itemHit);
Boolean IsDialogEvent(const EventRecord *theEvent);
Boolean DialogSelect(const EventRecord *theEvent, DialogPtr *theDialog, short *itemHit);
void GetDItem(DialogPtr theDialog, short itemNo, short *itemType, Handle *item, Rect *box);
void GetIText(Handle item, Str255 text);
void SetIText(Handle item, ConstStr255Param text);
void SelIText(DialogPtr theDialog, short itemNo, short strtSel, short endSel);
void ParamText(ConstStr255Param param0, ConstStr255Param param1, ConstStr255Param param2, ConstStr255Param param3);
ControlHandle GetNewControl(short controlID, WindowPtr owner);
ControlHandle NewControl(WindowPtr theWindow, const Rect *boundsRect, ConstStr255Param title, Boolean visible, short value, short min, short max, short procID, SInt32 refCon);
short FindControl(Point thePoint, WindowPtr theWindow, ControlHandle *theControl);
short TrackControl(ControlHandle theControl, Point thePoint, void *actionProc);
void DrawControls(WindowPtr theWindow);
void ShowControl(ControlHandle theControl);
void HideControl(ControlHandle theControl);
void MoveControl(ControlHandle theControl, short h, short v);
void SizeControl(ControlHandle theControl, short w, short h);
short GetCtlValue(ControlHandle theControl);
void SetCtlValue(ControlHandle theControl, short theValue);
short GetCtlMin(ControlHandle theControl);
short GetCtlMax(ControlHandle theControl);
void SetCtlMax(ControlHandle theControl, short maxValue);
void GetCTitle(ControlHandle theControl, Str255 title);
TEHandle TENew(const Rect *destRect, const Rect *viewRect);
TEHandle TEStylNew(const Rect *destRect, const Rect *viewRect);
void TEDispose(TEHandle hTE);
void TEDelete(TEHandle hTE);
void TESetText(const void *text, SInt32 length, TEHandle hTE);
void TEStylInsert(const void *text, SInt32 length, StScrpHandle hST, TEHandle hTE);
void TESetSelect(SInt32 selStart, SInt32 selEnd, TEHandle hTE);
void TESetJust(short just, TEHandle hTE);
void TEScroll(short dh, short dv, TEHandle hTE);
void TEUpdate(const Rect *rUpdate, TEHandle hTE);

/* Menu Manager */
void InitMenus(void);
Handle GetNewMBar(short menuBarID);
void SetMenuBar(Handle menuList);
void DrawMenuBar(void);
MenuHandle GetMenu(short resourceID);
MenuHandle GetMHandle(short menuID);
void InsertMenu(MenuHandle theMenu, short beforeID);
void DeleteMenu(short menuID);
void DelMenuItem(MenuHandle theMenu, short item);
void AppendMenu(MenuHandle menu, ConstStr255Param data);
void EnableItem(MenuHandle theMenu, short item);
void DisableItem(MenuHandle theMenu, short item);
void CheckItem(MenuHandle theMenu, short item, Boolean checked);
void SetItem(MenuHandle theMenu, short item, ConstStr255Param itemString);
void GetItem(MenuHandle theMenu, short item, Str255 itemString);
void SetItemMark(MenuHandle theMenu, short item, short markChar);
void GetItemMark(MenuHandle theMenu, short item, short *markChar);
void SetItemIcon(MenuHandle theMenu, short item, short iconIndex);
short CountMItems(MenuHandle theMenu);
void HiliteMenu(short menuID);
SInt32 MenuSelect(Point startPt);
SInt32 MenuKey(short ch);
SInt32 PopUpMenuSelect(MenuHandle menu, short top, short left, short popUpItem);
MCTableHandle GetMCInfo(void);

/* Event Manager & System */
Boolean GetNextEvent(short eventMask, EventRecord *theEvent);
Boolean WaitNextEvent(short eventMask, EventRecord *theEvent, UInt32 sleep, RgnHandle mouseRgn);
void FlushEvents(short whichMask, short stopMask);
void SystemTask(void);
void SystemClick(const EventRecord *theEvent, WindowPtr theWindow);
short OpenDeskAcc(ConstStr255Param deskAccName);
Boolean Button(void);
Boolean StillDown(void);
void GetMouse(Point *mouseLoc);
void Platform_WarpMouse(short hGlobal, short vGlobal);
void Platform_ApplyViewportMode(short is_large);
UInt32 TickCount(void);
UInt32 GetDblTime(void);
void SysBeep(short duration);
void ExitToShell(void);
OSErr realmz_Gestalt(OSType selector, SInt32 *response);
OSErr Gestalt(OSType selector, SInt32 *response);
ProcPtr GetTrapAddress(short trapNum);
SInt32 realmz_NGetTrapAddress(short trapNum, short tTyp);
OSErr realmz_DIBadMount(Point where, SInt32 evtMessage);

/* Sound Manager */
OSErr SndNewChannel(SndChannelPtr *chan, short synth, SInt32 init, void *userRoutine);
OSErr SndDoImmediate(SndChannelPtr chan, const SndCommand *cmd);
OSErr SndPlay(SndChannelPtr chan, Handle sndHdl, Boolean async);
void realmz_GetSoundVol(short *level);
void realmz_SetSoundVol(short level);
void SetSoundVol_glue(short level);

/* Printing stubs */
void PrOpen(void);
void PrClose(void);
void PrintDefault(THPrint hPrint);
Boolean PrStlDialog(THPrint hPrint);
Boolean PrJobDialog(THPrint hPrint);
TPPrPort PrOpenDoc(THPrint hPrint, TPPrPort pPrPort, Ptr pIOBuf);
void PrCloseDoc(TPPrPort pPrPort);
void PrOpenPage(TPPrPort pPrPort, const Rect *pPageFrame);
void PrClosePage(TPPrPort pPrPort);

/* Entry point of Realmz C code */
void realmz_game_main(void);

#include "RecordIO.h"

#ifdef __cplusplus
}
#endif

/* Redirect game C main(), fopen(), remove() cleanly without modifying src/ */
#ifdef REALMZ_SDL_GAME_TU
#define main realmz_game_main
#define fopen mac_fopen
#define remove mac_remove
#define select realmz_global_select
#endif

#endif /* REALMZ_SDL_MACHEADERS_H */
