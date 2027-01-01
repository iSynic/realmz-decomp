/*
 * Minimal Classic Mac Toolbox stub headers for host C89 syntax/type/symbol
 * pre-checking of Realmz (1.2.2, 2.0.4, 3.3).
 */
#ifndef MAC_STUBS_MACHEADERS_H
#define MAC_STUBS_MACHEADERS_H

#ifndef _CRT_SECURE_NO_WARNINGS
#define _CRT_SECURE_NO_WARNINGS 1
#endif

#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include <time.h>

/* Classic Mac pascal calling convention keyword */
#ifndef pascal
#define pascal
#endif

/* Basic Mac scalar types */
typedef unsigned char Boolean;
typedef unsigned char Byte;
typedef signed char SignedByte;
typedef char *Ptr;
typedef Ptr *Handle;
typedef long Size;
typedef short OSErr;
typedef long OSStatus;
typedef long Fixed;
typedef long Fract;
typedef unsigned long OSType;
typedef unsigned long ResType;
typedef short ScriptCode;
typedef unsigned char Style;
typedef short StyleParameter;
typedef short SInt16;
typedef unsigned short UInt16;
typedef long SInt32;
typedef unsigned long UInt32;
typedef signed char SInt8;
typedef unsigned char UInt8;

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

/* Boolean & null constants */
#ifndef TRUE
#define TRUE 1
#endif
#ifndef FALSE
#define FALSE 0
#endif
#ifndef true
#define true 1
#endif
#ifndef false
#define false 0
#endif
#ifndef nil
#define nil ((void *)0)
#endif
#ifndef NIL
#define NIL ((void *)0)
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
    userCanceledErr = -128,
    resNotFound = -192,
    resFNotFound = -193,
    addResFailed = -194,
    rmvResFailed = -196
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
    long ctSeed;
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
    long packSize;
    Fixed hRes;
    Fixed vRes;
    short pixelType;
    short pixelSize;
    short cmpCount;
    short cmpSize;
    long planeBytes;
    CTabHandle pmTable;
    long pmReserved;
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
    long crsrXTable;
    long crsrID;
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
    long fgColor;
    long bkColor;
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
    long fgColor;
    long bkColor;
    short colrBit;
    short patStretch;
    Handle picSave;
    Handle rgnSave;
    Handle polySave;
    Ptr grafProcs;
} CGrafPort, *CGrafPtr;

typedef CGrafPtr GWorldPtr;
typedef long GWorldFlags;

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
    long gdRefCon;
    struct GDevice **gdNextGD;
    Rect gdRect;
    long gdMode;
    short gdCCBytes;
    short gdCCDepth;
    Handle gdCCXData;
    Handle gdCCXMask;
    long gdReserved;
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
    long refCon;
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
    long refCon;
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
    long contrlRfCon;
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
    long clickTime;
    short clickLoc;
    long caretTime;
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
    short lineStarts[16001];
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
    long enableFlags;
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

/* QuickDraw Globals */
typedef struct QDGlobals {
    char privates[76];
    long randSeed;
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
extern long randSeed;
extern RgnHandle GrayRgn;
extern short MBarHeight;

/* Events */
typedef struct EventRecord {
    short what;
    long message;
    long when;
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

/* Window / Control / Dialog / QuickDraw / Text / Color constants */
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
    venice = 5,
    london = 6,
    athens = 7,
    sanFran = 8,
    toronto = 9,
    cairo = 11,
    losAngeles = 12,
    times = 20,
    helvetica = 21,
    courier = 22,
    symbol = 23,
    mobile = 24,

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
    pixelsLocked = 128,
    mapPix = 65536L,
    newDepth = 131072L,
    alignPix = 262144L,
    newRowBytes = 524288L,
    reallocPix = 1048576L,
    clipPix = 268435456L,
    stretchPix = 536870912L,
    ditherPix = 1073741824L,
    gwFlagErr = -2147483647L - 1L
};

/* Files / Standard File / Folders / ParamBlocks */
typedef struct FInfo {
    OSType fdType;
    OSType fdCreator;
    unsigned short fdFlags;
    Point fdLocation;
    short fdFldr;
} FInfo;

typedef struct FXInfo {
    short fdIconID;
    short fdUnused[3];
    signed char fdScript;
    signed char fdXFlags;
    short fdComment;
    long fdPutAway;
} FXInfo;

typedef struct DInfo {
    Rect frRect;
    unsigned short frFlags;
    Point frLocation;
    short frView;
} DInfo;

typedef struct DXInfo {
    Point frScroll;
    long frOpenChain;
    signed char frScript;
    signed char frXFlags;
    short frComment;
    long frPutAway;
} DXInfo;

typedef struct FSSpec {
    short vRefNum;
    long parID;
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

typedef struct StandardFileReply {
    Boolean sfGood;
    Boolean sfReplacing;
    OSType sfType;
    FSSpec sfFile;
    ScriptCode sfScript;
    short sfFlags;
    Boolean sfIsFolder;
    Boolean sfIsVolume;
    long sfReserved1;
    short sfReserved2;
} StandardFileReply;

typedef OSType SFTypeList[4];

typedef struct AppFile {
    short vRefNum;
    OSType fType;
    short versNum;
    Str255 fName;
} AppFile;

typedef struct QElem {
    struct QElem *qLink;
    short qType;
    short qData[1];
} QElem, *QElemPtr;

typedef struct QHdr {
    short qFlags;
    QElemPtr qHead;
    QElemPtr qTail;
} QHdr, *QHdrPtr;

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
    long ioReqCount;
    long ioActCount;
    short ioPosMode;
    long ioPosOffset;
} IOParam;

typedef struct FileParam {
    QElemPtr qLink;
    short qType;
    short ioTrap;
    Ptr ioCmdAddr;
    ProcPtr ioCompletion;
    OSErr ioResult;
    StringPtr ioNamePtr;
    short ioVRefNum;
    short ioFRefNum;
    signed char ioFVersNum;
    signed char filler1;
    short ioFDirIndex;
    signed char ioFlAttrib;
    signed char ioFlVersNum;
    FInfo ioFlFndrInfo;
    long ioFlNum;
    unsigned short ioFlStBlk;
    long ioFlLgLen;
    long ioFlPyLen;
    unsigned short ioFlRStBlk;
    long ioFlRLgLen;
    long ioFlRPyLen;
    unsigned long ioFlCrDat;
    unsigned long ioFlMdDat;
} FileParam;

typedef struct VolumeParam {
    QElemPtr qLink;
    short qType;
    short ioTrap;
    Ptr ioCmdAddr;
    ProcPtr ioCompletion;
    OSErr ioResult;
    StringPtr ioNamePtr;
    short ioVRefNum;
    long filler2;
    short ioVolIndex;
    unsigned long ioVCrDate;
    unsigned long ioVLsBkUp;
    unsigned short ioVAtrb;
    unsigned short ioVNmFls;
    unsigned short ioVDirSt;
    short ioVBlLn;
    unsigned short ioVNmAlBlks;
    long ioVAlBlkSiz;
    long ioVClpSiz;
    short ioAlBlSt;
    long ioVNxtFNum;
    unsigned short ioVFrBlk;
    long ioVFndrInfo[8];
} VolumeParam;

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
    FileParam fileParam;
    VolumeParam volumeParam;
    CntrlParam cntrlParam;
} ParamBlockRec, *ParmBlkPtr;

typedef struct HFileInfo {
    QElemPtr qLink;
    short qType;
    short ioTrap;
    Ptr ioCmdAddr;
    ProcPtr ioCompletion;
    OSErr ioResult;
    StringPtr ioNamePtr;
    short ioVRefNum;
    short ioFRefNum;
    signed char ioFVersNum;
    signed char filler1;
    short ioFDirIndex;
    signed char ioFlAttrib;
    signed char ioACUser;
    FInfo ioFlFndrInfo;
    long ioDirID;
    unsigned short ioFlStBlk;
    long ioFlLgLen;
    long ioFlPyLen;
    unsigned short ioFlRStBlk;
    long ioFlRLgLen;
    long ioFlRPyLen;
    unsigned long ioFlCrDat;
    unsigned long ioFlMdDat;
    unsigned long ioFlBkDat;
    FXInfo ioFlXFndrInfo;
    long ioFlParID;
    long ioFlClpSiz;
} HFileInfo;

typedef struct DirInfo {
    QElemPtr qLink;
    short qType;
    short ioTrap;
    Ptr ioCmdAddr;
    ProcPtr ioCompletion;
    OSErr ioResult;
    StringPtr ioNamePtr;
    short ioVRefNum;
    short ioFRefNum;
    signed char ioFVersNum;
    signed char filler1;
    short ioFDirIndex;
    signed char ioFlAttrib;
    signed char ioACUser;
    DInfo ioDrUsrWds;
    long ioDrDirID;
    unsigned short ioDrNmFls;
    short filler3[9];
    unsigned long ioDrCrDat;
    unsigned long ioDrMdDat;
    unsigned long ioDrBkDat;
    DXInfo ioDrFndrInfo;
    long ioDrParID;
} DirInfo;

typedef union CInfoPBRec {
    HFileInfo hFileInfo;
    DirInfo dirInfo;
} CInfoPBRec, *CInfoPBPtr;

typedef struct WDPBRec {
    QElemPtr qLink;
    short qType;
    short ioTrap;
    Ptr ioCmdAddr;
    ProcPtr ioCompletion;
    OSErr ioResult;
    StringPtr ioNamePtr;
    short ioVRefNum;
    short filler1;
    short ioWDIndex;
    long ioWDProcID;
    short ioWDVRefNum;
    short filler2[7];
    long ioWDDirID;
} WDPBRec, *WDPBPtr;

typedef struct HParamBlockRec {
    IOParam ioParam;
    HFileInfo fileParam;
    VolumeParam volumeParam;
    CntrlParam cntrlParam;
} HParamBlockRec, *HParmBlkPtr;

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
    long param2;
} SndCommand;

typedef struct SndChannel {
    struct SndChannel *nextChan;
    Ptr firstMod;
    ProcPtr callBack;
    long userInfo;
    long wait;
    SndCommand cmdInProgress;
    short flags;
    short qLength;
    short qHead;
    short qTail;
    SndCommand queue[128];
} SndChannel, *SndChannelPtr;

typedef struct SoundHeader {
    Ptr samplePtr;
    unsigned long length;
    Fixed sampleRate;
    unsigned long loopStart;
    unsigned long loopEnd;
    unsigned char encode;
    unsigned char baseFrequency;
    unsigned char sampleArea[1];
} SoundHeader, *SoundHeaderPtr;

typedef struct ExtSoundHeader {
    Ptr samplePtr;
    unsigned long numChannels;
    Fixed sampleRate;
    unsigned long loopStart;
    unsigned long loopEnd;
    unsigned char encode;
    unsigned char baseFrequency;
    unsigned long numFrames;
    unsigned char AIFFSampleRate[10];
    Ptr markerChunk;
    Ptr instrumentChunks;
    Ptr AESRecording;
    unsigned short sampleSize;
    unsigned short futureUse1;
    unsigned long futureUse2;
    unsigned long futureUse3;
    unsigned long futureUse4;
    unsigned char sampleArea[1];
} ExtSoundHeader, *ExtSoundHeaderPtr;

typedef struct CmpSoundHeader {
    Ptr samplePtr;
    unsigned long numChannels;
    Fixed sampleRate;
    unsigned long loopStart;
    unsigned long loopEnd;
    unsigned char encode;
    unsigned char baseFrequency;
    unsigned long numFrames;
    unsigned char AIFFSampleRate[10];
    Ptr markerChunk;
    OSType format;
    unsigned long futureUse2;
    Ptr stateVars;
    Ptr leftOverSamples;
    short compressionID;
    unsigned short packetSize;
    unsigned short snthID;
    unsigned short sampleSize;
    unsigned char sampleArea[1];
} CmpSoundHeader, *CmpSoundHeaderPtr;

typedef struct SndDoubleBuffer {
    long dbNumFrames;
    long dbFlags;
    long dbUserInfo[2];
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

typedef struct SndDoubleBufferHeader2 {
    short dbhNumChannels;
    short dbhSampleSize;
    short dbhCompressionID;
    short dbhPacketSize;
    Fixed dbhSampleRate;
    SndDoubleBufferPtr dbhBufferPtr[2];
    ProcPtr dbhDoubleBack;
    OSType dbhFormat;
} SndDoubleBufferHeader2, *SndDoubleBufferHeader2Ptr;

typedef struct SCStatus {
    Fixed scStartTime;
    Fixed scEndTime;
    Fixed scCurrentTime;
    Boolean scChannelBusy;
    Boolean scChannelDisposed;
    Boolean scChannelPaused;
    Boolean scUnused;
    unsigned long scChannelAttributes;
    long scCPULoad;
} SCStatus, *SCStatusPtr;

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
    reInitCmd = 5,
    waitCmd = 10,
    pauseCmd = 11,
    resumeCmd = 12,
    callBackCmd = 13,
    syncCmd = 14,
    availableCmd = 24,
    versionCmd = 25,
    totalLoadCmd = 26,
    loadCmd = 27,
    freqDurationCmd = 40,
    restCmd = 41,
    freqCmd = 42,
    ampCmd = 43,
    timbreCmd = 44,
    getAmpCmd = 45,
    volumeCmd = 46,
    getVolumeCmd = 47,
    waveTableCmd = 60,
    soundCmd = 80,
    bufferCmd = 81,
    rateCmd = 82,
    getRateCmd = 85,
    stdSH = 0x00,
    extSH = 0xFF,
    cmpSH = 0xFE,
    dbBufferReady = 0x00000001L,
    dbLastBuffer = 0x00000004L
};

/* Retrace / VBL / OSUtils / Gestalt / Printing */
typedef struct VBLTask {
    QElemPtr qLink;
    short qType;
    ProcPtr vblAddr;
    short vblCount;
    short vblPhase;
} VBLTask, *VBLTaskPtr;

enum {
    vType = 1
};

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

typedef struct SysEnvRec {
    short environsVersion;
    short machineType;
    short systemVersion;
    short processor;
    Boolean hasFPU;
    Boolean hasColorQD;
    short keyBoardType;
    short atDrvrVersNum;
    short sysVRefNum;
} SysEnvRec;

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

/* Pointer-returning & key Classic Mac Toolbox stubs (unprototyped C89) */
Handle NewHandle();
Handle NewHandleClear();
Handle NewHandleSys();
Handle TempNewHandle();
Handle GetResource();
Handle Get1Resource();
Handle GetNamedResource();
Handle Get1NamedResource();
Handle GetIndResource();
Handle Get1IndResource();
Handle GetIcon();
Handle GetMenuBar();
Handle GetNewMBar();
Handle RecoverHandle();
Handle GetAppParms();

Ptr NewPtr();
Ptr NewPtrClear();
Ptr NewPtrSys();
Ptr NewPtrSysClear();
Ptr GetPixBaseAddr();
Ptr StripAddress();
ProcPtr NGetTrapAddress();
ProcPtr GetTrapAddress();

PicHandle GetPicture();
PicHandle OpenPicture();
RgnHandle NewRgn();
PolyHandle OpenPoly();
CursHandle GetCursor();
CCrsrHandle GetCCursor();
CIconHandle GetCIcon();
CTabHandle GetCTable();
PixMapHandle GetGWorldPixMap();
PixPatHandle GetPixPat();
PixPatHandle NewPixPat();
GDHandle GetMainDevice();
GDHandle GetDeviceList();
GDHandle GetNextDevice();
GDHandle GetMaxDevice();
GDHandle GetGDevice();
PaletteHandle GetNewPalette();
PaletteHandle NewPalette();
PaletteHandle GetPalette();

WindowPtr NewWindow();
WindowPtr NewCWindow();
WindowPtr GetNewWindow();
WindowPtr GetNewCWindow();
WindowPtr FrontWindow();
DialogPtr GetNewDialog();
DialogPtr NewDialog();
DialogPtr NewCDialog();
ControlHandle GetNewControl();
ControlHandle NewControl();
MenuHandle GetMenu();
MenuHandle GetMHandle();
MenuHandle NewMenu();
StringHandle GetString();
TEHandle TENew();
TPPrPort PrOpenDoc();

/* String / Memory / Conversion helpers */
unsigned char *CtoPstr();
char *PtoCstr();
void *c2pstr();
char *p2cstr();

/* Long/Fixed/Size returning Toolbox routines */
long TickCount();
long FreeMem();
long MaxBlock();
long MaxMem();
long CompactMem();
long TempFreeMem();
long GetHandleSize();
long GetPtrSize();
long MenuSelect();
long MenuKey();
long GrowWindow();
long TrackGoAway();
long PinRect();
long DeltaPoint();
long FixRatio();
long FixMul();
long FixDiv();
long HiWord();
long LoWord();
long BitTst();
long GetWRefCon();
long GetCRefCon();

/* Void-returning commonly used routines */
void BlockMove();
void BlockMoveData();
void HLock();
void HUnlock();
void HPurge();
void HNoPurge();
void HLockHi();
void DisposeHandle();
void DisposHandle();
void DisposePtr();
void DisposPtr();
void ReleaseResource();
void DetachResource();
void SetPort();
void GetPort();
void SetRect();
void OffsetRect();
void InsetRect();
void UnionRect();
void CopyBits();
void DrawPicture();
void KillPicture();
void ClosePicture();
void EraseRect();
void PaintRect();
void FrameRect();
void InvertRect();
void FillRect();
void MoveTo();
void LineTo();
void Move();
void Line();
void DrawString();
void DrawText();
void DrawChar();
void TextFont();
void TextSize();
void TextFace();
void TextMode();
void RGBForeColor();
void RGBBackColor();
void ForeColor();
void BackColor();
void PenNormal();
void PenMode();
void PenSize();
void PenPat();
void ShowWindow();
void HideWindow();
void SelectWindow();
void DisposeWindow();
void DisposWindow();
void CloseWindow();
void BeginUpdate();
void EndUpdate();
void InvalRect();
void ValidRect();
void SetWTitle();
void GetWTitle();
void MoveWindow();
void SizeWindow();
void DragWindow();
void SetGWorld();
void GetGWorld();
void DisposeGWorld();
void UpdateGWorld();
void LockPixels();
void UnlockPixels();
void SetCursor();
void InitCursor();
void HideCursor();
void ShowCursor();
void SetCCursor();
void DisposeCCursor();
void DisposCCursor();
void PlotCIcon();
void DisposeCIcon();
void DisposCIcon();
void SysBeep();
void FlushEvents();
void GetMouse();
void GlobalToLocal();
void LocalToGlobal();
void Delay();
void GetDateTime();
void Secs2Date();
void GetKeys();
void InitGraf();
void InitFonts();
void InitWindows();
void InitMenus();
void TEInit();
void InitDialogs();
void MaxApplZone();
void MoreMasters();
void ExitToShell();
void HiliteMenu();
void DrawMenuBar();
void InsertMenu();
void SetMenuBar();
void AppendResMenu();
void EnableItem();
void DisableItem();
void CheckItem();
void SetItem();
void GetItem();
void SetCtlValue();
void SetCtlMin();
void SetCtlMax();
void HiliteControl();
void ShowControl();
void HideControl();
void MoveControl();
void SizeControl();
void DrawControls();
void UpdateControls();
void DisposeControl();
void DisposControl();
void GetDItem();
void SetDItem();
void GetIText();
void SetIText();
void SelIText();
void ParamText();
void ModalDialog();
void DisposeDialog();
void DisposDialog();
void CloseDialog();
void DrawDialog();
void UpdtDialog();
void NumToString();
void StringToNum();
void GetIndString();
void SetSoundVol();
void GetSoundVol();
void SFGetFile();
void SFPutFile();
void StandardGetFile();
void StandardPutFile();
void CountAppFiles();
void GetAppFiles();
void ClrAppFiles();
void PrOpen();
void PrClose();
void PrCloseDoc();
void PrOpenPage();
void PrClosePage();
void PrPicFile();
void SetPalette();
void ActivatePalette();
void DisposePalette();

/* Additional Classic Mac Toolbox routines (Events, Menus, Controls, QD, Files, Sound, TE, Color, Memory, OS) */
MCTableHandle GetMCInfo();
MCEntryPtr GetMCEntry();
void SetMCInfo();
void SetMCEntries();
void DelMCEntries();
void DisposeMCInfo();
void DisposMCInfo();
RgnHandle GetGrayRgn();
RgnHandle LMGetGrayRgn();
short GetMBarHeight();
short LMGetMBarHeight();

void AddResMenu();
void AppendMenu();
void DeleteMenu();
void DelMenuItem();
short CountMItems();
long PopUpMenuSelect();
void GetItemMark();
void SetItemMark();
void SetItemIcon();
void ClearMenuBar();
void DisposeMenu();
void DisposMenu();

long BitAnd();
long BitOr();
long BitXor();
long BitNot();
long BitShift();
void BitClr();
void BitSet();
short Random();
void GetBackColor();
void GetForeColor();
long GetCTSeed();
void MakeITable();
void SetEntries();
void SetGDevice();
PixMapHandle NewPixMap();
void DisposePixMap();
void DisposPixMap();
void CopyMask();
void FrameOval();
void PaintOval();
void EraseOval();
void InvertOval();
void FillOval();
void FrameRoundRect();
void PaintRoundRect();
void EraseRoundRect();
void FrameRgn();
void PaintRgn();
void EraseRgn();
void InvertRgn();
void FillRgn();
void RectRgn();
void SetRectRgn();
void CopyRgn();
void UnionRgn();
void SectRgn();
void DiffRgn();
void DisposeRgn();
void DisposRgn();
void GetClip();
void SetClip();
void ClipRect();
void ScrollRect();
Boolean SectRect();
Boolean PtInRect();
Boolean EqualRect();
Boolean EmptyRect();
void SetPt();
void AddPt();
void SubPt();
Boolean EqualPt();
short StringWidth();
short TextWidth();
short CharWidth();
void GetFontInfo();
void ObscureCursor();
void ShieldCursor();

void BringToFront();
void SendBehind();
short FindWindow();
short FindControl();
short TrackControl();
short TestControl();
short GetCtlValue();
short GetCtlMin();
short GetCtlMax();
void SetCtlAction();
void SetCtlTitle();
void GetCtlTitle();
void SetCRefCon();
void SetWRefCon();

Boolean Button();
Boolean StillDown();
Boolean WaitMouseUp();
Boolean GetNextEvent();
Boolean EventAvail();
Boolean WaitNextEvent();
long GetDblTime();
long GetCaretTime();
void SystemTask();
void SystemClick();
Boolean SystemEdit();
short OpenDeskAcc();
Boolean IsDialogEvent();
Boolean DialogSelect();
short Alert();
short StopAlert();
short NoteAlert();
short CautionAlert();
short DIBadMount();
void DIUnload();
OSErr DIZero();

short OpenResFile();
void CloseResFile();
void UseResFile();
short CurResFile();
short ResError();
void ChangedResource();
void AddResource();
void RmveResource();
void WriteResource();
void UpdateResFile();
long SizeResource();
long MaxSizeRsrc();
short CountResources();
short Count1Resources();
void GetResInfo();
void SetResInfo();
void SetResLoad();
void LoadResource();

OSErr MemError();
void SetHandleSize();
void SetPtrSize();
void MoveHHi();
void EmptyHandle();
void ReallocHandle();
OSErr HandToHand();
OSErr PtrToHand();
OSErr HandAndHand();
OSErr PtrAndHand();
long StackSpace();
void PurgeMem();
void ReserveMem();

OSErr FSOpen();
OSErr FSClose();
OSErr FSRead();
OSErr FSWrite();
OSErr FSDelete();
OSErr Create();
OSErr OpenRF();
OSErr GetEOF();
OSErr SetEOF();
OSErr GetFPos();
OSErr SetFPos();
OSErr GetVol();
OSErr SetVol();
OSErr GetVInfo();
OSErr FlushVol();
OSErr GetFInfo();
OSErr SetFInfo();
OSErr Rename();
OSErr HOpen();
OSErr HCreate();
OSErr HDelete();
OSErr HGetFInfo();
OSErr HSetFInfo();
OSErr FSpOpenDF();
OSErr FSpCreate();
OSErr FSpDelete();
OSErr FSpGetFInfo();
OSErr FSpSetFInfo();
OSErr FSMakeFSSpec();
OSErr PBGetFInfoSync();
OSErr PBSetFInfoSync();
OSErr PBOpenSync();
OSErr PBCloseSync();
OSErr PBReadSync();
OSErr PBWriteSync();
OSErr PBControlSync();
OSErr PBStatusSync();
OSErr PBControl();
OSErr PBStatus();
OSErr PBGetCatInfoSync();
OSErr PBHGetVInfoSync();
OSErr PBOpenWDSync();
OSErr PBCloseWDSync();
OSErr FindFolder();
OSErr Gestalt();
OSErr SysEnvirons();
OSErr NewGWorld();
OSErr VInstall();
OSErr VRemove();
OSErr SlotVInstall();
OSErr SlotVRemove();
void Enqueue();
OSErr Dequeue();

OSErr SndNewChannel();
OSErr SndDisposeChannel();
OSErr SndDoCommand();
OSErr SndDoImmediate();
OSErr SndPlay();
OSErr SndPlayDoubleBuffer();
OSErr SndChannelStatus();
OSErr SndControl();
NumVersion SndSoundManagerVersion();
OSErr GetDefaultOutputVolume();
OSErr SetDefaultOutputVolume();
void MACEVersion();
void Comp3to1();
void Exp1to3();
void Comp6to1();
void Exp1to6();

void TEDelete();
void TEDispose();
void TEActivate();
void TEDeactivate();
void TEIdle();
void TEClick();
void TEKey();
void TECut();
void TECopy();
void TEPaste();
void TESetSelect();
void TESetText();
void TEUpdate();
void TEScroll();
void TECalText();
void TEInsert();
void TESetJust();
TEHandle TEStylNew();
Handle TEGetText();

OSErr PrError();
Boolean PrStlDialog();
Boolean PrJobDialog();
void PrintDefault();
Boolean PrValidate();

#endif /* MAC_STUBS_MACHEADERS_H */

/* PlayerPRO 5 stubs */
short HOpenResFile();
OSErr HSetVol();
OSErr PBHSetVolSync();

/* Avoid POSIX <sys/select.h> collision with Realmz global `char select[10]` */
#define select realmz_global_select
