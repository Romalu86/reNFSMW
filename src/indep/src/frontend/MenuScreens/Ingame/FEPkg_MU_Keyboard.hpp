#pragma once
#include "../common/FEMenuScreen.hpp"
#include "../../../feng/FETypes.h"
class FEString;
class FEImage;

// Typed native prefix through0x334. CreateFEKeyboard supplies the original0x354
// allocation; Initialize also reads a packed string view at+334. The remaining
// native backing bytes have no fabricated C++ fields or inferred array length.
class FEKeyboard : public MenuScreen
{
public:
    enum MODE { MODE_ALL_KEYS, MODE_ALPHANUMERIC, MODE_ALPHANUMERIC_PASSWORD,
        MODE_FILENAME, MODE_EMAIL, MODE_PROFILE_ENTRY };
    FEKeyboard(ScreenConstructorData*);
    ~FEKeyboard() ;
    void NotificationMessage(unsigned int,FEObject*,unsigned int,unsigned int) ;
    static void ShowModal(const char*,MODE,unsigned int,int,int,unsigned int);
    void AppendChar(char);
    void AppendSpace();
    void AppendBackspace();
    void MoveCursor(int);
    void Dispose(bool);
private:
    void SetDefaultText();
    void SetString(char*);
    void SetMaxLength(int);
    void Initialize();
    void UpdateVisuals();
    void UpdateStringVisual();
    void UpdateCursorPosition();
    int IsKeyButton(FEObject*);
    int IsControlButton(FEObject*);
    bool IsSymbol(char);
    bool IsNumericSymbol(char);
    bool IsEmailSymbol(char);
    bool IsNotOkForEmail(char);
    void AppendLetter(int);
    char GetLetterMap(int);
    void HighlightButton(int,bool);
    void HighlightControl(int,bool);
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
MenuScreen* CreateFEKeyboard(ScreenConstructorData*);


inline FEKeyboard::~FEKeyboard() {}
