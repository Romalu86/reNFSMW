#pragma once
#include "../common/FEMenuScreen.hpp"
#include "../../../feng/FETypes.h"
class FEString;
class FEImage;

class FEKeyboard : public MenuScreen
{
public:
    enum MODE { MODE_ALL_KEYS, MODE_ALPHANUMERIC, MODE_ALPHANUMERIC_PASSWORD,
        MODE_FILENAME, MODE_EMAIL, MODE_PROFILE_ENTRY };
    FEKeyboard(ScreenConstructorData* sd);
    ~FEKeyboard() ;
    void NotificationMessage(unsigned int msg,FEObject* obj,unsigned int param1,unsigned int param2) ;
    static void ShowModal(const char* pstrParent,MODE nMode,unsigned int nAcceptHash,int nDeclineHash,int nMaxLength,unsigned int nDefaultTextHash);
    void AppendChar(char ch);
    void AppendSpace();
    void AppendBackspace();
    void MoveCursor(int nDelta);
    void Dispose(bool bBack);
private:
    void SetDefaultText();
    void SetString(char* pStr);
    void SetMaxLength(int nLength);
    void Initialize();
    void UpdateVisuals();
    void UpdateStringVisual();
    void UpdateCursorPosition();
    int IsKeyButton(FEObject* pObject);
    int IsControlButton(FEObject* feObject);
    bool IsSymbol(char character);
    bool IsNumericSymbol(char character);
    bool IsEmailSymbol(char character);
    bool IsNotOkForEmail(char character);
    void AppendLetter(int nButton);
    char GetLetterMap(int nButton);
    void HighlightButton(int nButton,bool bHighlight);
    void HighlightControl(int controlIndex,bool highlighted);
    void ToggleSpecialCharacters();
    void ToggleCapsLock();
    void ToggleShift();
    int GetCase();
    static const char* KeyboardPackage;
    static const FEColor ButtonHighlight, LetterHighlight, ButtonIdle, LetterIdle;
    int mnLetterMapIndex, mnCursorIndex, mnMaxLength;
    bool mbIsFirstKey, mbShift, mbCaps, mbOnSpecialCharacters;
    static char mLetterMap[8][2][45];
    static char mEmailSymbols[45];
    FEString* mpInputString;
    FEObject* mpCursor;
    FEImage* mpTextBox;
    FEString* mpKeyName[45];
    FEString* mpKeyNameShadow[45];
    FEObject* mpKeyButton[45];
    FEObject* mpKeyDisable[45];
    char* mString;
    FEPackage* mThis;
    unsigned int mnAcceptHash, mnDeclineHash;
    MODE mnMode;
    int pcVisibleStart;FEString* pcMeasureString;
};
extern int KeyboardActive;
extern FEKeyboard* gFEKeyboard;
MenuScreen* CreateFEKeyboard(ScreenConstructorData* data);

inline FEKeyboard::~FEKeyboard() {}
