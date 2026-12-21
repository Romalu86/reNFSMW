#pragma once
#include "../../common/FEMenuScreen.hpp"
class FEString;
// Identical original CPP-local UnicodeFile declaration: full native12-byte member storage.
class UnicodeFile
{
public:
    UnicodeFile(); UnicodeFile(const char*); ~UnicodeFile();
    bool Load(const char*); void Unload(); void LineWrap(int);
    short* First(); short* Next();
private:
    void FixEndian(); void FixEOLs(); short *data_,*next_,*end_;
};

class uiCredits : public MenuScreen
{
public:
    uiCredits(ScreenConstructorData*);~uiCredits() ;
    void NotificationMessage(unsigned int,FEObject*,unsigned int,unsigned int) ;
private:
    bool initComplete_;FEString* prototypeStr_;short* creditLine_;FEObject* pendingDelete_;UnicodeFile uf_;
};


inline uiCredits::~uiCredits() {}
