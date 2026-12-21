#pragma once
#include "../common/feArrayScrollerMenu.hpp"
#include "../../../feng/FEImage.h"
#include "../../../feng/FEGroup.h"
#include "../../../feng/FEString.h"
class SMSMessage;
class SMSDatum : public ArrayDatum
{
public:
    SMSDatum(SMSMessage*); ~SMSDatum() ;
    void NotificationMessage(unsigned int,FEObject*,unsigned int,unsigned int) ;
    SMSMessage* my_msg;
};
class SMSSlot : public ArraySlot
{
public:
    SMSSlot(FEGroup*,FEImage*,FEString*); ~SMSSlot() ;
    void Update(ArrayDatum*,bool) ;
private:
    FEImage* icon; FEString* text;
};

inline SMSDatum::SMSDatum(SMSMessage* msg) : ArrayDatum(0,0),my_msg(msg)
{

}

inline SMSDatum::~SMSDatum()
{

}

inline SMSSlot::SMSSlot(FEGroup* group,FEImage* image,FEString* label) : ArraySlot(group),icon(image),text(label)
{

}

inline SMSSlot::~SMSSlot()
{

}

class uiSMS : public ArrayScrollerMenu
{
public:
    uiSMS(ScreenConstructorData*);~uiSMS() ;
    void NotificationMessage(unsigned int,FEObject*,unsigned int,unsigned int) ;
private:
    void Setup();void AddSMSDatum(SMSMessage*);void AddSMSSlot(unsigned int);void RefreshHeader() ;void ScrollBoxes(eScrollDir);
    unsigned char last_msg[2];int button_pressed;bool bVoiceMsg;
    bool autoOpenMessage_,modalScreenPresent_,deferredOpenPending_;
};

inline uiSMS::~uiSMS()
{

}
