#pragma once
#include "../../common/FEMenuScreen.hpp"
class FEString;

class UnicodeFile
{
public:
    UnicodeFile(); UnicodeFile(const char* filename); ~UnicodeFile();
    bool Load(const char* filename); void Unload(); void LineWrap(int maxCharacters);
    short* First(); short* Next();
private:
    void FixEndian(); void FixEOLs(); short *data_,*next_,*end_;
};

class uiCredits : public MenuScreen
{
public:
    uiCredits(ScreenConstructorData* sd);~uiCredits() ;
    void NotificationMessage(unsigned int message,FEObject* pobj,unsigned int param1,unsigned int param2) ;
private:
    bool initComplete_;FEString* prototypeStr_;short* creditLine_;FEObject* pendingDelete_;UnicodeFile uf_;
};

inline uiCredits::~uiCredits() {}
