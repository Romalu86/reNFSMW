#pragma once
#include "../common/feArrayScrollerMenu.hpp"
#include "../../../feng/FEImage.h"
#include "../../../feng/FEGroup.h"
#include "../../../feng/FEString.h"
class SMSMessage;
class SMSDatum : public ArrayDatum
{
public:
    SMSDatum(SMSMessage* msg); ~SMSDatum() ;
    void NotificationMessage(unsigned int msg,FEObject* obj,unsigned int param1,unsigned int param2) ;
    SMSMessage* my_msg;
};
class SMSSlot : public ArraySlot
{
public:
    SMSSlot(FEGroup* grp,FEImage* icon,FEString* text); ~SMSSlot() ;
    void Update(ArrayDatum* datum,bool isSelected) ;
private:
    FEImage* icon; FEString* text;
};

inline SMSDatum::SMSDatum(SMSMessage* msg) : ArrayDatum(0,0),my_msg(msg)
{

}

inline SMSDatum::~SMSDatum()
{

}

inline SMSSlot::SMSSlot(FEGroup* grp,FEImage* image,FEString* label) : ArraySlot(grp),icon(image),text(label)
{

}

inline SMSSlot::~SMSSlot()
{

}

class uiSMS : public ArrayScrollerMenu
{
public:
    uiSMS(ScreenConstructorData* sd);~uiSMS() ;
    void NotificationMessage(unsigned int msg,FEObject* obj,unsigned int param1,unsigned int param2) ;
private:
    void Setup();void AddSMSDatum(SMSMessage* msg);void AddSMSSlot(unsigned int index);void RefreshHeader() ;void ScrollBoxes(eScrollDir dir);
    unsigned char last_msg[2];int button_pressed;bool bVoiceMsg;
    bool autoOpenMessage_,modalScreenPresent_,deferredOpenPending_;
};

inline uiSMS::~uiSMS()
{

}
