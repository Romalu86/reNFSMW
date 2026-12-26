#pragma once
#include <cstring>
#include <Localization.hpp>
#include "FEMenuScreen.hpp"
#include "../../../feng/FEString.h"
void WideStringToPackedString(char* packed_string,int packed_string_buffer_size,const unsigned short* wide_string);
class FEngTextInputObject;
class KeyboardInterface
{
public:
    static void NotifyChar(int keycode);static void CursorLeft();static void CursorRight();static void CursorHome();static void CursorEnd();
};

class KeyboardEditString
{
    friend class FEngTextInputObject;
private:
    bool AddChar(int keycode);bool PassesThroughFilter(int k);unsigned int GetModeFlags();
public:
    KeyboardEditString();void StartCapture(FEngTextInputObject* txt,unsigned int mode,const char* start_string,unsigned int max_text_length);
    bool IsCapturing();void EndCapture();void Enable();void Disable();void NotifyChar(int keycode);void ProcessHotkeys(int keycode);
    void CursorLeft();void CursorRight();void CursorHome();void CursorEnd();
    void GetStringForDisplay(char* buffer,int capacity);void RevertToOriginalString();char* GetEditedString();
private:
    char InitialString[256];unsigned short EditString[256];int CursorPos;
    char packedEditString_[256];
    unsigned int ModeFlags;int KeysProcessed,MaxTextLength;bool mEnabled;FEngTextInputObject* TextInputObject;
};
class FEngTextInputObject
{
public:
    FEngTextInputObject(MenuScreen* package,FEString* object,unsigned int mode,const char* start_string,unsigned int max_text_length);
    FEngTextInputObject(MenuScreen* package,unsigned int objectHash,unsigned int mode,const char* text,unsigned int maximum);
    ~FEngTextInputObject();
    void Notify(unsigned int msg);void ReturnPressed();void EscapePressed();const char* GetEditedString();
private:
    void DrawCursor();void RedrawString(bool pIncludeCursor);
    FEString* DisplayString;MenuScreen* ParentPackage;int mBlinkTime;static int sCursorBlinkCycleTime;
};
extern KeyboardEditString gKeyboardManager;
FEString* FEngFindString(const char* pkg_name, int name_hash);

inline FEngTextInputObject::FEngTextInputObject(MenuScreen* package, unsigned int objectHash,
    unsigned int mode, const char* text, unsigned int maximum)
    : DisplayString(FEngFindString(package->GetPackageName(),objectHash)),
      ParentPackage(package), mBlinkTime(0)
{
    gKeyboardManager.StartCapture(this,mode,text,maximum);
}

inline char* KeyboardEditString::GetEditedString()
{
    PackLocalizedWideString(packedEditString_,256,EditString);return packedEditString_;
}

inline unsigned int KeyboardEditString::GetModeFlags()
{
    return ModeFlags;
}

inline bool KeyboardEditString::IsCapturing()
{
    return mEnabled && TextInputObject!=0;
}

inline void KeyboardEditString::Enable() { mEnabled=true; }

inline void KeyboardEditString::Disable() { mEnabled=false; }

inline void KeyboardEditString::EndCapture()
{
    mEnabled=false;TextInputObject=0;
    std::memset(EditString,0,512);std::memset(packedEditString_,0,256);std::memset(InitialString,0,256);
}
