#include "../../../Identifiers/FrontEndFlags.hpp"
#include "../../../Identifiers/InterfaceLimits.hpp"
#include "../../../Identifiers/MenuFlags.hpp"
#include "../../../Identifiers/Menus.hpp"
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

void FEngSNMakeHidden(char* outBuffer, int out_buf_size, const char* strInput);

enum eLanguages
{
    eLANGUAGE_NONE = -1, eLANGUAGE_FIRST = 0, eLANGUAGE_ENGLISH = 0,
    eLANGUAGE_FRENCH, eLANGUAGE_GERMAN, eLANGUAGE_ITALIAN, eLANGUAGE_SPANISH,
    eLANGUAGE_DUTCH, eLANGUAGE_SWEDISH, eLANGUAGE_DANISH, eLANGUAGE_KOREAN,
    eLANGUAGE_CHINESE, eLANGUAGE_JAPANESE, eLANGUAGE_THAI, eLANGUAGE_POLISH,
    eLANGUAGE_FINNISH, eLANGUAGE_LARGEST, eLANGUAGE_LABELS, eLANGUAGE_MAX
};
extern eLanguages CurrentLanguage;
FEString* FEngFindString(const char* pkg_name, int name_hash);
void FEngSetLanguageHash(const char* pkg_name, unsigned int obj_hash, unsigned int language);

int KeyboardActive;
FEKeyboard* gFEKeyboard;
const FEColor FEKeyboard::ButtonHighlight(0xC8CFE9F2u);
const FEColor FEKeyboard::LetterHighlight(0xFFFFFFFFu);
const FEColor FEKeyboard::ButtonIdle(0x50549AC0u);
const FEColor FEKeyboard::LetterIdle(0xFF323232u);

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

int FEKeyboard::GetCase()
{
    return mbShift ? !mbCaps : !!mbCaps;
}

void FEKeyboard::SetString(char* pStr)
{
    FEPrintf(mpInputString,pStr);
}

void FEKeyboard::SetMaxLength(int nLength)
{
    mnMaxLength=nLength>156 ? 156 : nLength;
}

int FEKeyboard::IsKeyButton(FEObject* object)
{
    for (int i=0;i<45;++i) if (mpKeyButton[i]==object) return i;
    return -1;
}

bool FEKeyboard::IsSymbol(char character)
{
    const char symbols[] = {45, 61, 47, 63, 92, 59, 39, 44, 46, 33, 64, 35, 126, 37, 96, 38, 42, 40, 41, 95, 43, 91, 93, 124, 58, 34, 60, 62};
    for (unsigned int i=0;i<sizeof(symbols);++i) if (character==symbols[i]) return true;
    return false;
}

bool FEKeyboard::IsNotOkForEmail(char character)
{
    const char symbols[] = {61, 47, 63, 92, 59, 39, 44, 33, 35, 126, 37, 96, 38, 42, 40, 41, 43, 91, 93, 124, 58, 34, 60, 62};
    for (unsigned int i=0;i<sizeof(symbols);++i) if (character==symbols[i]) return true;
    return false;
}

bool FEKeyboard::IsNumericSymbol(char character)
{
    const char symbols[] = {47, 92, 124, 96, 126, 35, 37, 43, 42, 61};
    for (unsigned int i=0;i<sizeof(symbols);++i) if (character==symbols[i]) return true;
    return false;
}

bool FEKeyboard::IsEmailSymbol(char character)
{
    const char symbols[] = {58, 59, 40, 41};
    for (unsigned int i=0;i<sizeof(symbols);++i) if (character==symbols[i]) return true;
    return false;
}

char FEKeyboard::GetLetterMap(int nButton)
{
    char value=mLetterMap[mnLetterMapIndex][mbShift ? !mbCaps : !!mbCaps][nButton];
    if (mnMode==MODE_ALL_KEYS && mbOnSpecialCharacters)
        return mLetterMap[7][mbShift ? !mbCaps : !!mbCaps][nButton];
    if (mnMode==MODE_ALPHANUMERIC || mnMode==MODE_ALPHANUMERIC_PASSWORD || mnMode==MODE_FILENAME)
        return IsSymbol(value) ? 0 : value;
    if (mnMode==MODE_EMAIL)
    {
        if (IsEmailSymbol(value) || IsNumericSymbol(value)) value=mLetterMap[mnLetterMapIndex][0][nButton];
        if (IsNotOkForEmail(value)) return 0;
    }
    else if (mnMode==MODE_PROFILE_ENTRY)
    {
        if (IsNumericSymbol(value)) return mLetterMap[mnLetterMapIndex][0][nButton];
        if (IsSymbol(value)) return 0;
    }
    return value;
}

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
            mpKeyName[i]->Flags|=FF_DIRTY_CODE_INT;
            mpKeyNameShadow[i]->string=text;
            mpKeyNameShadow[i]->Flags|=FF_DIRTY_CODE_INT;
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
        FEngSetScript(mpKeyDisable[i],disabled ? FE_KEY_SHOW : FE_KEY_HIDE,true);
    }
    if (mbShift ? !mbCaps : !!mbCaps)
        FEngSetLanguageHash(GetPackageName(),FE_KEY_KEYBOARD_CASE_LABEL,FE_TEXT_LOWERCASE);
    else FEngSetLanguageHash(GetPackageName(),FE_KEY_KEYBOARD_CASE_LABEL,FE_TEXT_UPPERCASE);
    UpdateStringVisual();
}
#pragma optimize("", on)

void FEKeyboard::MoveCursor(int direction)
{
    mbIsFirstKey=false;
    mnCursorIndex+=direction;
    if (mnCursorIndex<0) mnCursorIndex=0;
    int length=static_cast<int>(std::strlen(mString));
    if (mnCursorIndex>=length) mnCursorIndex=length;
    UpdateVisuals();
}

void FEKeyboard::ToggleCapsLock()
{
    if (mnMode==MODE_PROFILE_ENTRY) return;
    mbCaps ^= true;
    mbShift=false;
    if (mnMode==MODE_FILENAME) { mbCaps=true; mbShift=false; }
    UpdateVisuals();
}

void FEKeyboard::ToggleShift()
{
    mbShift ^= true;
    if (mnMode==MODE_FILENAME) mbShift=false;
    UpdateVisuals();
}

void FEKeyboard::ToggleSpecialCharacters()
{
    mbOnSpecialCharacters ^= true;
    if (mnMode==MODE_ALL_KEYS)
        g_pEAXSound->PlayUISoundFX(static_cast<eMenuSoundTriggers>(46));
    else mbOnSpecialCharacters=false;
    UpdateVisuals();
}

void FEKeyboard::AppendLetter(int nButton)
{
    AppendChar(GetLetterMap(nButton));
}

void FEKeyboard::AppendSpace()
{
    if (mnMode==MODE_ALL_KEYS) AppendChar(' ');
}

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

void FEKeyboard::HighlightButton(int nButton, bool bHighlight)
{
    if (bHighlight)
    {
        mpKeyName[nButton]->SetColor(LetterHighlight,false);
        mpKeyButton[nButton]->SetColor(ButtonHighlight,false);
    }
    else
    {
        mpKeyName[nButton]->SetColor(LetterIdle,false);
        mpKeyButton[nButton]->SetColor(ButtonIdle,false);
    }
}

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
void WideToCharString(char* destination,unsigned int destlen,const short* source);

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
    bool PackString(char* text,int string_size,const unsigned short* wide_string);bool UnpackString(unsigned short* wide_string,int wide_string_size,const char* text);
    void AddEntry(unsigned short wide_char);
protected: int NumEntries;unsigned short EntryTable[3072];
};

extern WideCharHistogram* pWideCharHistogram;

MenuScreen* CreateFEKeyboard(ScreenConstructorData* data)
{
    void* storage = ::operator new[](FE_KEYBOARD_ALLOCATION_BYTES);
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
    FEngSetButtonTexture(FEngFindImage(GetPackageName(), FE_KEY_LEFT_SHOULDER_BUTTON_INT), FE_KEY_LEFT_SHOULDER_BUTTON_INT);
    FEngSetButtonTexture(FEngFindImage(GetPackageName(), FE_KEY_RIGHT_SHOULDER_BUTTON_INT), FE_KEY_RIGHT_SHOULDER_BUTTON_INT);
    mbIsFirstKey = true;
    mbShift = false;
    mbCaps = false;
    mbOnSpecialCharacters = false;
    if (mnMode == MODE_FILENAME || mnMode == MODE_PROFILE_ENTRY) mbCaps = true;
    mpInputString = FEngFindString(GetPackageName(), static_cast<int>(FE_KEY_KEYBOARD_INPUT_TEXT));
    mpCursor = FEngFindObject(GetPackageName(), FE_KEY_KEYBOARD_CURSOR);
    mpTextBox = FEngFindImage(GetPackageName(), FE_TEXTURE_MW_GRIT01);
    pcMeasureString = static_cast<FEString*>(FEngFindObject(GetPackageName(), FE_KEY_KEYBOARD_MEASUREMENT));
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
        FEngSetInvisible(FEngFindObject(GetPackageName(), FE_KEY_KEYBOARD_HIDDEN_GROUP));
        FEngSetScript(GetPackageName(), FE_KEY_KEYBOARD_INPUT_GROUP, FE_KEY_SHOW, true);
    }
    if (mnMode == MODE_PROFILE_ENTRY)
        FEngSetScript(GetPackageName(), FEHashUpper("KEY 61 DISABLE"), FEHashUpper("SHOW"), true);
    FEngSetLanguageHash(GetPackageName(), FE_KEY_HEADER_TEXT, FE_TEXT_KEYBOARD);
    unsigned short initial[1024];
    const char* initialText = reinterpret_cast<const char*>(this) + FE_KEYBOARD_INITIAL_TEXT_OFFSET;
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
    case FE_KEY_PAD_UP:g_pEAXSound->PlayUISoundFX(static_cast<eMenuSoundTriggers>(0));break;
    case FE_KEY_PAD_DOWN:g_pEAXSound->PlayUISoundFX(static_cast<eMenuSoundTriggers>(1));break;
    case FE_MSG_PAD_LEFT:g_pEAXSound->PlayUISoundFX(static_cast<eMenuSoundTriggers>(2));break;
    case FE_MSG_PAD_RIGHT:g_pEAXSound->PlayUISoundFX(static_cast<eMenuSoundTriggers>(3));break;
    case FE_KEY_PAD_LTRIGGER:MoveCursor(-1);break;
    case FE_KEY_PAD_RTRIGGER:MoveCursor(1);break;
    case FE_KEY_BUTTON_PRESSED:
        if(obj)
        {
            int key=IsKeyButton(obj);
            if(key>=0 && GetLetterMap(key))
            {g_pEAXSound->PlayUISoundFX(static_cast<eMenuSoundTriggers>(46));AppendLetter(key);}
            else g_pEAXSound->PlayUISoundFX(static_cast<eMenuSoundTriggers>(7));
        }
        break;
    case FE_KEY_PAD_BACK:if(mnDeclineHash!=DIALOG_MESSAGE_NOTHING)Dispose(true);break;
    case FE_MSG_PAD_START:
        if(bStrCmp(mString,"")==0)cFEng::Get()->QueuePackageMessage(FE_MSG_EMPTY_KEYBOARD_TEXT,GetPackageName(),0);
        else {g_pEAXSound->PlayUISoundFX(static_cast<eMenuSoundTriggers>(47));Dispose(false);}
        break;
    case FE_KEY_EXIT_COMPLETE:
        if(bStrCmp(mString,"")==0 && mnMode==MODE_FILENAME)break;
        g_pEAXSound->PlayUISoundFX(static_cast<eMenuSoundTriggers>(47));Dispose(false);break;
    case FE_MSG_KEYBOARD_ACTION:
        if(mnMode==MODE_PROFILE_ENTRY && !(FEDatabase->GetGameMode()&FE_GAME_MODE_ONLINE_OR_LAN))
            g_pEAXSound->PlayUISoundFX(static_cast<eMenuSoundTriggers>(7));
        else {ToggleCapsLock();g_pEAXSound->PlayUISoundFX(static_cast<eMenuSoundTriggers>(48));}
        break;
    case FE_MSG_PAD_BUTTON5:if(CurrentLanguage!=eLANGUAGE_KOREAN)ToggleSpecialCharacters();break;
    case FE_MSG_KEYBOARD_MODIFIER:
        if(mnMode==MODE_PROFILE_ENTRY)g_pEAXSound->PlayUISoundFX(static_cast<eMenuSoundTriggers>(7));
        else {AppendSpace();g_pEAXSound->PlayUISoundFX(static_cast<eMenuSoundTriggers>(46));}
        break;
    case FE_KEY_BACKSPACE:g_pEAXSound->PlayUISoundFX(static_cast<eMenuSoundTriggers>(48));AppendBackspace();break;
    }
}
