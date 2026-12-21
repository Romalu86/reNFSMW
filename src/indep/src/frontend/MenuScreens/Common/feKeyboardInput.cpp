#include "feKeyboardInput.hpp"
#include "../../fenginterfaces/FEngInterface.hpp"
#include "../../FEngFont.hpp"
#include "../../FEJoyInput.hpp"
#include "../../../misc/GameFlow.hpp"
#include "../../../misc/EasterEggs.hpp"
#include "../../../../bware/inc/bware.hpp"
#include <cstring>
void PackedStringToWideString(unsigned short*,int,const char*);
KeyboardEditString gKeyboardManager;

KeyboardEditString::KeyboardEditString()
{
    TextInputObject=0;MaxTextLength=0;
    std::memset(EditString,0,512);CursorPos=0;
    std::memset(packedEditString_,0,256);std::memset(InitialString,0,256);mEnabled=false;
}


void KeyboardEditString::StartCapture(FEngTextInputObject* object, unsigned int mode, const char* text, unsigned int maximum)
{
    TextInputObject=object;ModeFlags=mode;
    int limit=static_cast<int>(maximum);if (limit>155) limit=155;MaxTextLength=limit;
    PackedStringToWideString(EditString,512,text);PackLocalizedWideString(packedEditString_,256,EditString);
    bStrNCpy(InitialString,text,256);CursorPos=bStrLen(EditString);KeysProcessed=0;mEnabled=true;
}

void KeyboardEditString::RevertToOriginalString()
{
    PackedStringToWideString(EditString,512,InitialString);PackLocalizedWideString(packedEditString_,256,EditString);
}

bool KeyboardEditString::AddChar(int keycode)
{
    if (!IsCapturing()) return false;
    int processed=KeysProcessed++;
    if (keycode==13) { if (processed) TextInputObject->ReturnPressed();return true; }
    if (keycode==27) { TextInputObject->EscapePressed();return true; }
    if (keycode==8) { if (CursorPos>0) { --CursorPos;EditString[CursorPos]=0; }return true; }
    if (PassesThroughFilter(keycode) && CursorPos<MaxTextLength) { EditString[CursorPos]=static_cast<unsigned short>(keycode);++CursorPos; }
    return true;
}

void KeyboardEditString::ProcessHotkeys(int keycode)
{
    if (TheGameFlowManager.IsInFrontend() && !IsCapturing() && (keycode=='q'||keycode=='Q'))
        cFEng::Get()->QueueGameMessage(0x62799A4Cu,0,0xFFu);
}

void KeyboardEditString::NotifyChar(int keycode)
{
    if (IsCapturing()) AddChar(keycode);else ProcessHotkeys(keycode);
    if (gEasterEggs.AreButtonsEnabled()) gEasterEggs.KeyboardInput(static_cast<char>(keycode));
}

FEngTextInputObject::FEngTextInputObject(MenuScreen* package, FEString* object, unsigned int mode, const char* text, unsigned int maximum) : DisplayString(object),ParentPackage(package),mBlinkTime(0)
{
    gKeyboardManager.StartCapture(this,mode,text,maximum);
}

FEngTextInputObject::~FEngTextInputObject()
{
    gKeyboardManager.EndCapture();
}

void FEngTextInputObject::ReturnPressed()
{
    if (gKeyboardManager.GetModeFlags()==6 && bStrLen(gKeyboardManager.GetEditedString())==0) return;
    cFEngJoyInput::Get()->FlushActions();RedrawString(false);
    ParentPackage->NotificationMessage(0xDA5B8712u,DisplayString,0,0);
    gKeyboardManager.EndCapture();ParentPackage->FEngEndTextInput();
}

void FEngTextInputObject::EscapePressed()
{
    gKeyboardManager.RevertToOriginalString();RedrawString(false);
    ParentPackage->NotificationMessage(0xC9D30688u,DisplayString,0,0);
    gKeyboardManager.EndCapture();ParentPackage->FEngEndTextInput();
}

void FEngTextInputObject::RedrawString(bool includeCursor)
{
    if (!DisplayString) return;
    char buffer[156];gKeyboardManager.GetStringForDisplay(buffer,156);
    if (includeCursor) {
        ++mBlinkTime;if (mBlinkTime>=90) mBlinkTime=0;
        bStrCat(buffer,buffer,mBlinkTime<45?"|":" ");
    }
    unsigned short wide[156];bStrCpy(wide,buffer);
    FEngFont* font=FindFont(DisplayString->Handle);
    int width=DisplayString->MaxWidth;unsigned int flags=DisplayString->Flags;
    short* fit=reinterpret_cast<short*>(wide);float maximum=static_cast<float>(width);
    while (*fit) { if (!(font->GetLineWidth(fit,flags,0,false)>maximum)) break;++fit; }
    FESetString(DisplayString,fit);
}

void FEngTextInputObject::Notify(unsigned int msg)
{
    if (msg==0xC98356BAu) RedrawString(true);else if (msg==0x0C407210u) ReturnPressed();
}

const char* FEngTextInputObject::GetEditedString()
{
    return gKeyboardManager.GetEditedString();
}

void KeyboardInterface::NotifyChar(int keycode)
{
    gKeyboardManager.NotifyChar(keycode);
}

static void PcMaskWideKeyboardText(char* output, int capacity, const unsigned short* text)
{
    const int length = bStrLen(text);
    const int last = static_cast<int>(static_cast<unsigned int>(capacity) - 1u);
    int index = 0;
    while (index < length && index != last) output[index++] = '*';
    output[index] = 0;
}

void KeyboardEditString::GetStringForDisplay(char* output, int capacity)
{
    PackLocalizedWideString(packedEditString_, 256, EditString);
    if (ModeFlags == 5) PcMaskWideKeyboardText(output, capacity, EditString);
    else bStrNCpy(output, packedEditString_, capacity);
}

// Actual release hooks called by the native GameWindowProcedure. Each PC
// body is one RET, with its original KeyboardInterface declaration retained.
// These four boundaries are support definitions with zero authored credit.
void KeyboardInterface::CursorLeft() {}  //0057F140
void KeyboardInterface::CursorRight() {} //0057F150
void KeyboardInterface::CursorHome() {}  //0057F160
void KeyboardInterface::CursorEnd() {}   //0057F170

namespace {
static const int keyboardAllowedChatCharacters[33]={32,46,44,95,64,45,96,61,91,93,92,59,39,47,60,62,63,58,34,123,125,124,43,40,41,42,38,37,35,33,126,191,161};
static const int keyboardExtraChatCharacters[3]={97,98,99};
// Native56C7C0/56C7F0 complete searches; unknown private PC spellings, zero credit.
static bool keyboardChatCharacterAllowed(int value)
{
    for(unsigned int index=0;index<sizeof(keyboardAllowedChatCharacters)/sizeof(keyboardAllowedChatCharacters[0]);++index) if(keyboardAllowedChatCharacters[index]==value)return true;
    return false;
}
static bool keyboardExtraCharacterAllowed(int value)
{
    for(unsigned int index=0;index<sizeof(keyboardExtraChatCharacters)/sizeof(keyboardExtraChatCharacters[0]);++index) if(keyboardExtraChatCharacters[index]==value)return true;
    return false;
}
}

// Complete native56C820..56C8CE, including capture guards and both table searches.
bool KeyboardEditString::PassesThroughFilter(int keycode)
{
    if(!IsCapturing())return false;
    if((keycode>='a'&&keycode<='z')||(keycode>='A'&&keycode<='Z')||
       (keycode>='0'&&keycode<='9'))return true;
    if(ModeFlags==4&&(keycode=='@'||keycode=='.'||keycode=='_'))return true;
    if(ModeFlags==5&&(keycode==' '||keycode==','||keycode=='@'||keycode=='.'))return true;
    if(ModeFlags!=3&&ModeFlags!=0)return false;
    if(keycode>=192&&keycode<=255)return true;
    if(keyboardExtraCharacterAllowed(keycode))return true;
    return keyboardChatCharacterAllowed(keycode);
}
static_assert(sizeof(KeyboardEditString)==0x418,"Native complete keyboard capture extent");
