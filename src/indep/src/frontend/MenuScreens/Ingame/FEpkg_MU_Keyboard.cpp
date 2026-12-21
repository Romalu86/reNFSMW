#include "FEPkg_MU_Keyboard.hpp"
#include "../../fenginterfaces/FEngInterface.hpp"
#include "../../fenginterfaces/FEngInterfaceFEObjects.hpp"
#include "../../fenginterfaces/FEngInterfaceFEImages.hpp"
#include "../../../feng/FEString.h"
#include "../../../feng/FEPackage.h"
#include "../../../eaxsound/EAXSound.hpp"
#include "../../../../bware/inc/bware.hpp"
#include <cstring>
#include <new>

// Original FEngFrontend.cpp function; declaration-only consumer dependency.
void FEngSNMakeHidden(char*, int, const char*);

// Original declaration also used by Localize.cpp; no replacement ABI type.
enum eLanguages
{
    eLANGUAGE_NONE = -1, eLANGUAGE_FIRST = 0, eLANGUAGE_ENGLISH = 0,
    eLANGUAGE_FRENCH, eLANGUAGE_GERMAN, eLANGUAGE_ITALIAN, eLANGUAGE_SPANISH,
    eLANGUAGE_DUTCH, eLANGUAGE_SWEDISH, eLANGUAGE_DANISH, eLANGUAGE_KOREAN,
    eLANGUAGE_CHINESE, eLANGUAGE_JAPANESE, eLANGUAGE_THAI, eLANGUAGE_POLISH,
    eLANGUAGE_FINNISH, eLANGUAGE_LARGEST, eLANGUAGE_LABELS, eLANGUAGE_MAX
};
extern eLanguages CurrentLanguage;
FEString* FEngFindString(const char*, int);
void FEngSetLanguageHash(const char*, unsigned int, unsigned int);

int KeyboardActive;
FEKeyboard* gFEKeyboard;
const FEColor FEKeyboard::ButtonHighlight(0xC8CFE9F2u);
const FEColor FEKeyboard::LetterHighlight(0xFFFFFFFFu);
const FEColor FEKeyboard::ButtonIdle(0x50549AC0u);
const FEColor FEKeyboard::LetterIdle(0xFF323232u);

// Original PC keyboard data, 8 languages/modes x 2 cases x 45 keys.
char FEKeyboard::mLetterMap[8][2][45] = {
    {
        {49, 50, 51, 52, 53, 54, 55, 56, 57, 48, 39, 95, 45, 46, 64, 97, 98, 99, 100, 101, 102, 103, 104, 105, 106, 107, 108, 109, 63, 33, 110, 111, 112, 113, 114, 115, 116, 117, 118, 119, 120, 121, 122, 44, 38},
        {47, 92, 124, 96, 126, 35, 37, 43, 42, 61, 34, 58, 59, 40, 41, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 60, 62, 78, 79, 80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 90, 91, 93},
    },
    {
        {49, 50, 51, 52, 53, 54, 55, 56, 57, 48, 39, 95, 45, 46, 64, 97, 98, 99, 100, 101, 102, 103, 104, 105, 106, 107, 108, 109, 63, 33, 110, 111, 112, 113, 114, 115, 116, 117, 118, 119, 120, 121, 122, 44, 38},
        {47, 92, 124, 96, 126, 35, 37, 43, 42, 61, 34, 58, 59, 40, 41, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 60, 62, 78, 79, 80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 90, 91, 93},
    },
    {
        {49, 50, 51, 52, 53, 54, 55, 56, 57, 48, 39, 95, 45, 46, 64, 97, 98, 99, 100, 101, 102, 103, 104, 105, 106, 107, 108, 109, 63, 33, 110, 111, 112, 113, 114, 115, 116, 117, 118, 119, 120, 121, 122, 44, 38},
        {47, 92, 124, 96, 126, 35, 37, 43, 42, 61, 34, 58, 59, 40, 41, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 60, 62, 78, 79, 80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 90, 91, 93},
    },
    {
        {49, 50, 51, 52, 53, 54, 55, 56, 57, 48, 39, 95, 45, 46, 64, 97, 98, 99, 100, 101, 102, 103, 104, 105, 106, 107, 108, 109, 63, 33, 110, 111, 112, 113, 114, 115, 116, 117, 118, 119, 120, 121, 122, 44, 38},
        {47, 92, 124, 96, 126, 35, 37, 43, 42, 61, 34, 58, 59, 40, 41, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 60, 62, 78, 79, 80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 90, 91, 93},
    },
    {
        {49, 50, 51, 52, 53, 54, 55, 56, 57, 48, 39, 95, 45, 46, 64, 97, 98, 99, 100, 101, 102, 103, 104, 105, 106, 107, 108, 109, 63, 33, 110, 111, 112, 113, 114, 115, 116, 117, 118, 119, 120, 121, 122, 44, 38},
        {47, 92, 124, 96, 126, 35, 37, 43, 42, 61, 34, 58, 59, 40, 41, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 60, 62, 78, 79, 80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 90, 91, 93},
    },
    {
        {49, 50, 51, 52, 53, 54, 55, 56, 57, 48, 39, 95, 45, 46, 64, 97, 98, 99, 100, 101, 102, 103, 104, 105, 106, 107, 108, 109, 63, 33, 110, 111, 112, 113, 114, 115, 116, 117, 118, 119, 120, 121, 122, 44, 38},
        {47, 92, 124, 96, 126, 35, 37, 43, 42, 61, 34, 58, 59, 40, 41, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 60, 62, 78, 79, 80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 90, 91, 93},
    },
    {
        {49, 50, 51, 52, 53, 54, 55, 56, 57, 48, 39, 95, 45, 46, 64, 97, 98, 99, 100, 101, 102, 103, 104, 105, 106, 107, 108, 109, 63, 33, 110, 111, 112, 113, 114, 115, 116, 117, 118, 119, 120, 121, 122, 44, 38},
        {47, 92, 124, 96, 126, 35, 37, 43, 42, 61, 34, 58, 59, 40, 41, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 60, 62, 78, 79, 80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 90, 91, 93},
    },
    {
        {-6, -7, -5, -4, -33, -95, -65, 0, 0, 0, 0, 0, 0, 0, 0, -31, -32, -30, -27, -28, -26, -25, -23, -24, -22, -21, 0, 0, 0, 0, -19, -20, -18, -17, -15, -8, -13, -14, -12, -10, -100, 0, 0, 0, 0},
        {-38, -39, -37, -36, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -63, -64, -62, -59, -60, -58, -57, -55, -56, -54, -53, 0, 0, 0, 0, -51, -52, -50, -49, -47, -40, -45, -46, -44, -42, 0, 0, 0, 0, 0},
    },
};

// PC 00569F90; original own definition GetCase__10FEKeyboard.
int FEKeyboard::GetCase()
{
    return mbShift ? !mbCaps : !!mbCaps;
}

// PC 0056A010; original own definition SetString__10FEKeyboardPc.
void FEKeyboard::SetString(char* text)
{
    FEPrintf(mpInputString,text);
}

// PC 0056A030; original own definition SetMaxLength__10FEKeyboardi.
void FEKeyboard::SetMaxLength(int length)
{
    mnMaxLength=length>156 ? 156 : length;
}

// PC 0056A050; original own definition IsKeyButton__10FEKeyboardP8FEObject.
int FEKeyboard::IsKeyButton(FEObject* object)
{
    for (int i=0;i<45;++i) if (mpKeyButton[i]==object) return i;
    return -1;
}

// PC 0056A080; original own definition IsSymbol__10FEKeyboardc.
bool FEKeyboard::IsSymbol(char value)
{
    const char symbols[] = {45, 61, 47, 63, 92, 59, 39, 44, 46, 33, 64, 35, 126, 37, 96, 38, 42, 40, 41, 95, 43, 91, 93, 124, 58, 34, 60, 62};
    for (unsigned int i=0;i<sizeof(symbols);++i) if (value==symbols[i]) return true;
    return false;
}

// PC 0056A130; original own definition IsNotOkForEmail__10FEKeyboardc.
bool FEKeyboard::IsNotOkForEmail(char value)
{
    const char symbols[] = {61, 47, 63, 92, 59, 39, 44, 33, 35, 126, 37, 96, 38, 42, 40, 41, 43, 91, 93, 124, 58, 34, 60, 62};
    for (unsigned int i=0;i<sizeof(symbols);++i) if (value==symbols[i]) return true;
    return false;
}

// PC 0056A1D0; original own definition IsNumericSymbol__10FEKeyboardc.
bool FEKeyboard::IsNumericSymbol(char value)
{
    const char symbols[] = {47, 92, 124, 96, 126, 35, 37, 43, 42, 61};
    for (unsigned int i=0;i<sizeof(symbols);++i) if (value==symbols[i]) return true;
    return false;
}

// PC 0056A230; original own definition IsEmailSymbol__10FEKeyboardc.
bool FEKeyboard::IsEmailSymbol(char value)
{
    const char symbols[] = {58, 59, 40, 41};
    for (unsigned int i=0;i<sizeof(symbols);++i) if (value==symbols[i]) return true;
    return false;
}

// PC 0056A270; original own definition GetLetterMap__10FEKeyboardi.
char FEKeyboard::GetLetterMap(int key)
{
    char value=mLetterMap[mnLetterMapIndex][mbShift ? !mbCaps : !!mbCaps][key];
    if (mnMode==MODE_ALL_KEYS && mbOnSpecialCharacters)
        return mLetterMap[7][mbShift ? !mbCaps : !!mbCaps][key];
    if (mnMode==MODE_ALPHANUMERIC || mnMode==MODE_ALPHANUMERIC_PASSWORD || mnMode==MODE_FILENAME)
        return IsSymbol(value) ? 0 : value;
    if (mnMode==MODE_EMAIL)
    {
        if (IsEmailSymbol(value) || IsNumericSymbol(value)) value=mLetterMap[mnLetterMapIndex][0][key];
        if (IsNotOkForEmail(value)) return 0;
    }
    else if (mnMode==MODE_PROFILE_ENTRY)
    {
        if (IsNumericSymbol(value)) return mLetterMap[mnLetterMapIndex][0][key];
        if (IsSymbol(value)) return 0;
    }
    return value;
}

// PC 00595F80; original own definition UpdateVisuals__10FEKeyboard.
#pragma optimize("y", off)
void FEKeyboard::UpdateVisuals()
{
    for (int i=0;i<45;++i)
    {
        char value=GetLetterMap(i);
        if (CurrentLanguage==eLANGUAGE_KOREAN)
        {
            short text[16]={};
            text[0]=value;
            mpKeyName[i]->string=text;
            mpKeyName[i]->Flags|=0x400000;
            mpKeyNameShadow[i]->string=text;
            mpKeyNameShadow[i]->Flags|=0x400000;
        }
        else
        {
            FEPrintf(mpKeyName[i],"%c",static_cast<int>(value));
            FEPrintf(mpKeyNameShadow[i],"%c",static_cast<int>(value));
        }
        bool disabled=value==0;
        if (!disabled)
        {
            if (mnMode==MODE_ALPHANUMERIC || mnMode==MODE_ALPHANUMERIC_PASSWORD || mnMode==MODE_FILENAME)
                disabled=IsSymbol(value);
            else if (mnMode==MODE_EMAIL) disabled=IsNotOkForEmail(value);
        }
        FEngSetScript(mpKeyDisable[i],disabled ? 0x001CA7C0u : 0x0016A259u,true);
    }
    if (mbShift ? !mbCaps : !!mbCaps)
        FEngSetLanguageHash(GetPackageName(),0xDE045B20u,0x36F274D0u);
    else FEngSetLanguageHash(GetPackageName(),0xDE045B20u,0x20BC9973u);
    UpdateStringVisual();
}
#pragma optimize("", on)

// PC 00596100; original own definition MoveCursor__10FEKeyboardi.
void FEKeyboard::MoveCursor(int direction)
{
    mbIsFirstKey=false;
    mnCursorIndex+=direction;
    if (mnCursorIndex<0) mnCursorIndex=0;
    int length=static_cast<int>(std::strlen(mString));
    if (mnCursorIndex>=length) mnCursorIndex=length;
    UpdateVisuals();
}

// PC 00596140; original own definition ToggleCapsLock__10FEKeyboard.
void FEKeyboard::ToggleCapsLock()
{
    if (mnMode==MODE_PROFILE_ENTRY) return;
    mbCaps ^= true;
    mbShift=false;
    if (mnMode==MODE_FILENAME) { mbCaps=true; mbShift=false; }
    UpdateVisuals();
}

// PC 00596170; original own definition ToggleShift__10FEKeyboard.
void FEKeyboard::ToggleShift()
{
    mbShift ^= true;
    if (mnMode==MODE_FILENAME) mbShift=false;
    UpdateVisuals();
}

// PC 00596190; original own definition ToggleSpecialCharacters__10FEKeyboard.
void FEKeyboard::ToggleSpecialCharacters()
{
    mbOnSpecialCharacters ^= true;
    if (mnMode==MODE_ALL_KEYS)
        g_pEAXSound->PlayUISoundFX(static_cast<eMenuSoundTriggers>(46));
    else mbOnSpecialCharacters=false;
    UpdateVisuals();
}

// PC 005A6E80; original own definition AppendLetter__10FEKeyboardi.
void FEKeyboard::AppendLetter(int index)
{
    AppendChar(GetLetterMap(index));
}

// PC 005A6EA0; original own definition AppendSpace__10FEKeyboard.
void FEKeyboard::AppendSpace()
{
    if (mnMode==MODE_ALL_KEYS) AppendChar(' ');
}

// PC 0058DFD0; original own definition AppendBackspace__10FEKeyboard.
void FEKeyboard::AppendBackspace()
{
    if (mbIsFirstKey)
    {
        mbIsFirstKey=false;
        mString[0]=0;
        mnCursorIndex=0;
    }
    int length=bStrLen(mString);
    if (length>0 && mnCursorIndex>0)
    {
        for (int i=mnCursorIndex-1;i<length;++i) mString[i]=mString[i+1];
        mString[length-1]=0;
        --mnCursorIndex;
    }
    UpdateStringVisual();
}

// PC 005A18F0; original own definition AppendChar__10FEKeyboardc.
void FEKeyboard::AppendChar(char value)
{
    if (!value) return;
    if (mbIsFirstKey)
    {
        mbIsFirstKey=false;
        mString[0]=0;
        mnCursorIndex=0;
    }
    if (bStrLen(mString)<mnMaxLength)
    {
        for (int i=154;i>mnCursorIndex;--i) mString[i]=mString[i-1];
        mString[mnCursorIndex]=value;
        mString[155]=0;
        ++mnCursorIndex;
        if (mnCursorIndex>mnMaxLength) mnCursorIndex=mnMaxLength;
        UpdateStringVisual();
    }
    if (mbShift && value!=' ')
    {
        mbShift^=true;
        if (mnMode==MODE_FILENAME) mbShift=false;
        UpdateVisuals();
    }
}

// PC 00569FB0; original own definition HighlightButton__10FEKeyboardib.
void FEKeyboard::HighlightButton(int index, bool highlight)
{
    if (highlight)
    {
        mpKeyName[index]->SetColor(LetterHighlight,false);
        mpKeyButton[index]->SetColor(ButtonHighlight,false);
    }
    else
    {
        mpKeyName[index]->SetColor(LetterIdle,false);
        mpKeyButton[index]->SetColor(ButtonIdle,false);
    }
}

// PC 00569F20; original own definition Dispose__10FEKeyboardb.
void FEKeyboard::Dispose(bool bBack)
{
    if (bBack) std::memset(mString,0,156);
    if (bBack == true)
        cFEng::Get()->QueueGameMessage(mnDeclineHash, mThis->GetParentPackage()->GetName(),255);
    else
        cFEng::Get()->QueueGameMessage(mnAcceptHash, mThis->GetParentPackage()->GetName(),255);
    cFEng::Get()->QueuePackagePop(1);
    gFEKeyboard=0;
    KeyboardActive=0;
}


#include "../../../misc/Timer.hpp"
#pragma bss_seg(push, ".bss$W91")
Timer KBCreationTimer;
#pragma bss_seg(pop)
void WideToCharString(char*,unsigned int,const short*);


FEKeyboard::FEKeyboard(ScreenConstructorData* sd):MenuScreen(sd),pcVisibleStart(0)
{ mThis=sd->pPackage;KBCreationTimer=RealTimer;Initialize();UpdateVisuals(); }


void FEKeyboard::UpdateCursorPosition()
{
    pcMeasureString->Flags|=2;
    char pBuf[150]={};
    WideToCharString(pBuf,mnCursorIndex-pcVisibleStart+1,mpInputString->GetString());
    FEPrintf(GetPackageName(),pcMeasureString,"%s",pBuf);
    float width,y,cursor_x;
    FEngGetSize(pcMeasureString,width,y);
    float string_x=width+mpInputString->GetObjData()->Pos.x;
    FEngGetTopLeft(mpCursor,cursor_x,y);
    FEngSetTopLeft(mpCursor,string_x,y);
}

#include "../../database/FEDatabase.hpp"
#include "../../FEngFont.hpp"
class WideCharHistogram
{
public:
    WideCharHistogram();void PlatEndianSwap();
    bool PackString(char*,int,const unsigned short*);bool UnpackString(unsigned short*,int,const char*);
    void AddEntry(unsigned short);
protected: int NumEntries;unsigned short EntryTable[3072];
};

extern WideCharHistogram* pWideCharHistogram;

MenuScreen* CreateFEKeyboard(ScreenConstructorData* data)
{
    void* storage = ::operator new[](0x354);
    if (storage == 0) return 0;
    try
    {
        return ::new (storage) FEKeyboard(data);
    }
    catch (...)
    {
        ::operator delete[](storage);
        throw;
    }
}

void FEKeyboard::Initialize()
{
    FEKeyboardSettings* settings = FEDatabase->GetFEKeyboardSettings();
    mString = settings->Buffer;
    SetMaxLength(settings->MaxTextLength);
    mnAcceptHash = FEDatabase->GetFEKeyboardSettings()->AcceptCallbackHash;
    mnDeclineHash = FEDatabase->GetFEKeyboardSettings()->DeclineCallbackHash;
    mnMode = static_cast<MODE>(FEDatabase->GetFEKeyboardSettings()->Mode);
    mnCursorIndex = 0;
    switch (static_cast<int>(CurrentLanguage))
    {
    case 1: mnLetterMapIndex = 1; break;
    case 2: mnLetterMapIndex = 2; break;
    case 3: mnLetterMapIndex = 3; break;
    case 4: mnLetterMapIndex = 4; break;
    case 5: mnLetterMapIndex = 5; break;
    case 6: mnLetterMapIndex = 6; break;
    default: mnLetterMapIndex = 0; break;
    }
    FEngSetButtonTexture(FEngFindImage(GetPackageName(), 0x5BC), 0x5BC);
    FEngSetButtonTexture(FEngFindImage(GetPackageName(), 0x682), 0x682);
    mbIsFirstKey = true;
    mbShift = false;
    mbCaps = false;
    mbOnSpecialCharacters = false;
    if (mnMode == MODE_FILENAME || mnMode == MODE_PROFILE_ENTRY) mbCaps = true;
    mpInputString = FEngFindString(GetPackageName(), static_cast<int>(0xADDA7E89u));
    mpCursor = FEngFindObject(GetPackageName(), 0xA2DEEF46u);
    mpTextBox = FEngFindImage(GetPackageName(), 0x128FDCB8);
    pcMeasureString = static_cast<FEString*>(FEngFindObject(GetPackageName(), 0x95D7D3D2u));
    for (int index = 0; index < 45; ++index)
    {
        char name[32];
        FEngSNPrintf(name, 32, "KEYNUM %.2d", index + 1);
        mpKeyName[index] = static_cast<FEString*>(FEngFindObject(GetPackageName(), FEHashUpper(name)));
        FEngSNPrintf(name, 32, "KEYNUM SHADOW %.2d", index + 1);
        mpKeyNameShadow[index] = static_cast<FEString*>(FEngFindObject(GetPackageName(), FEHashUpper(name)));
        FEngSNPrintf(name, 32, "KEY %.2d", index + 1);
        mpKeyButton[index] = FEngFindObject(GetPackageName(), FEHashUpper(name));
        FEngSNPrintf(name, 32, "KEY %.2d DISABLE", index + 1);
        mpKeyDisable[index] = FEngFindObject(GetPackageName(), FEHashUpper(name));
    }
    if (mnMode != MODE_ALL_KEYS || CurrentLanguage == eLANGUAGE_KOREAN)
    {
        FEngSetInvisible(FEngFindObject(GetPackageName(), 0x2C99C4E2u));
        FEngSetScript(GetPackageName(), 0xDCBC8286u, 0x001CA7C0u, true);
    }
    if (mnMode == MODE_PROFILE_ENTRY)
        FEngSetScript(GetPackageName(), FEHashUpper("KEY 61 DISABLE"), FEHashUpper("SHOW"), true);
    FEngSetLanguageHash(GetPackageName(), 0x42ADB44Cu, 0x7F042BCDu);
    unsigned short initial[1024];
    const char* initialText = reinterpret_cast<const char*>(this) + 0x334;
    if (pWideCharHistogram != 0) pWideCharHistogram->UnpackString(initial, 2048, initialText);
    else bStrCpy(initial, initialText);
    FESetString(mpInputString, reinterpret_cast<const short*>(initial));
    mnCursorIndex = bStrLen(mString);
    gFEKeyboard = this;
    KeyboardActive = 1;
}


void FEKeyboard::UpdateStringVisual()
{
    mpInputString->Flags|=2;
    if(mnMode==MODE_ALPHANUMERIC_PASSWORD)
    {
        char hidden[64];FEngSNMakeHidden(hidden,64,mString);FEPrintf(mpInputString,hidden);
        UpdateCursorPosition();return;
    }
    pcVisibleStart=0;
    unsigned short wide[156];
    if(pWideCharHistogram)pWideCharHistogram->UnpackString(wide,156,mString);
    else bStrCpy(wide,mString);
    FEngFont* font=FindFont(mpInputString->Handle);
    unsigned int flags=mpInputString->Flags;
    float maxLineWidth=static_cast<float>(static_cast<int>(mpInputString->MaxWidth));
    short* start=reinterpret_cast<short*>(wide);
    while(*start && font->GetLineWidth(start,flags,0,false)>maxLineWidth)
    { start+=4;pcVisibleStart+=4; }
    while(mnCursorIndex<pcVisibleStart)
    {
        int next=pcVisibleStart-4;
        if(next<0){start=reinterpret_cast<short*>(wide);pcVisibleStart=0;}
        else{start-=4;pcVisibleStart=next;}
    }
    while(*start && font->GetLineWidth(start,flags,0,false)>maxLineWidth)
        wide[bStrLen(wide)-1]=0;
    FESetString(mpInputString,start);UpdateCursorPosition();
}


void FEKeyboard::NotificationMessage(unsigned int msg,FEObject* obj,unsigned int param1 ,unsigned int param2 )
{
    switch(msg)
    {
    case 0x72619778u:g_pEAXSound->PlayUISoundFX(static_cast<eMenuSoundTriggers>(0));break;
    case 0x911C0A4Bu:g_pEAXSound->PlayUISoundFX(static_cast<eMenuSoundTriggers>(1));break;
    case 0x9120409Eu:g_pEAXSound->PlayUISoundFX(static_cast<eMenuSoundTriggers>(2));break;
    case 0xB5971BF1u:g_pEAXSound->PlayUISoundFX(static_cast<eMenuSoundTriggers>(3));break;
    case 0x5073EF13u:MoveCursor(-1);break;
    case 0xD9FEEC59u:MoveCursor(1);break;
    case 0x0C407210u:
        if(obj)
        {
            int key=IsKeyButton(obj);
            if(key>=0 && GetLetterMap(key))
            {g_pEAXSound->PlayUISoundFX(static_cast<eMenuSoundTriggers>(46));AppendLetter(key);}
            else g_pEAXSound->PlayUISoundFX(static_cast<eMenuSoundTriggers>(7));
        }
        break;
    case 0x911AB364u:if(mnDeclineHash!=0xFFFFFFFFu)Dispose(true);break;
    case 0xB5AF2461u:
        if(bStrCmp(mString,"")==0)cFEng::Get()->QueuePackageMessage(0x8CB81F09u,GetPackageName(),0);
        else {g_pEAXSound->PlayUISoundFX(static_cast<eMenuSoundTriggers>(47));Dispose(false);}
        break;
    case 0xE1FDE1D1u:
        if(bStrCmp(mString,"")==0 && mnMode==MODE_FILENAME)break;
        g_pEAXSound->PlayUISoundFX(static_cast<eMenuSoundTriggers>(47));Dispose(false);break;
    case 0xD7AD0DD9u:
        if(mnMode==MODE_PROFILE_ENTRY && !(FEDatabase->GetGameMode()&0x48u))
            g_pEAXSound->PlayUISoundFX(static_cast<eMenuSoundTriggers>(7));
        else {ToggleCapsLock();g_pEAXSound->PlayUISoundFX(static_cast<eMenuSoundTriggers>(48));}
        break;
    case 0xC519BFC4u:if(CurrentLanguage!=eLANGUAGE_KOREAN)ToggleSpecialCharacters();break;
    case 0xC1A6F000u:
        if(mnMode==MODE_PROFILE_ENTRY)g_pEAXSound->PlayUISoundFX(static_cast<eMenuSoundTriggers>(7));
        else {AppendSpace();g_pEAXSound->PlayUISoundFX(static_cast<eMenuSoundTriggers>(46));}
        break;
    case 0xDB3D597Cu:g_pEAXSound->PlayUISoundFX(static_cast<eMenuSoundTriggers>(48));AppendBackspace();break;
    }
}
