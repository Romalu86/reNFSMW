#pragma once
#include <cstring>
#include <Localization.hpp>
#include "FEMenuScreen.hpp"
#include "../../../feng/FEString.h"
void WideStringToPackedString(char*,int,const unsigned short*);
class FEngTextInputObject;
class KeyboardInterface
{
public:
    static void NotifyChar(int);static void CursorLeft();static void CursorRight();static void CursorHome();static void CursorEnd();
};
// PC uses a512-byte wide EditString and a separate packed256-byte buffer.
class KeyboardEditString
{
    friend class FEngTextInputObject;
private:
    bool AddChar(int);bool PassesThroughFilter(int);unsigned int GetModeFlags();
public:
    KeyboardEditString();void StartCapture(FEngTextInputObject*,unsigned int,const char*,unsigned int);
    bool IsCapturing();void EndCapture();void Enable();void Disable();void NotifyChar(int);void ProcessHotkeys(int);
    void CursorLeft();void CursorRight();void CursorHome();void CursorEnd();
    void GetStringForDisplay(char*,int);void RevertToOriginalString();char* GetEditedString();
private:
    char InitialString[256];unsigned short EditString[256];int CursorPos;
    char packedEditString_[256]; // Temporary name for PC-only packed buffer+304.
    unsigned int ModeFlags;int KeysProcessed,MaxTextLength;bool mEnabled;FEngTextInputObject* TextInputObject;
};
class FEngTextInputObject
{
public:
    FEngTextInputObject(MenuScreen*,FEString*,unsigned int,const char*,unsigned int);~FEngTextInputObject();
    void Notify(unsigned int);void ReturnPressed();void EscapePressed();const char* GetEditedString();
private:
    void DrawCursor();void RedrawString(bool);
    FEString* DisplayString;MenuScreen* ParentPackage;int mBlinkTime;static int sCursorBlinkCycleTime;
};
extern KeyboardEditString gKeyboardManager;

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

// Whole native inline operation586658..58665F in MenuScreen text-input start.
inline void KeyboardEditString::Disable() { mEnabled=false; }

inline void KeyboardEditString::EndCapture()
{
    mEnabled=false;TextInputObject=0;
    std::memset(EditString,0,512);std::memset(packedEditString_,0,256);std::memset(InitialString,0,256);
}
