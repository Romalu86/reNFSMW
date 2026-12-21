#pragma once
#include "FeHudElement.hpp"
#include "../../interfaces/IFengHud.h"
// Original named members; PC layout and operations govern platform differences.
class GenericMessage : public HudElement, public IGenericMessage {
    FEObject* mpMessageFirstLine;
    FEObject* mpMessageSecondLine;
    FEObject* mpIcon;
    GenericMessage_Priority mPriority;
    unsigned int mNumFramesPlayed;
    char mStringBuffer[64];
    unsigned int mFengHash;
    bool mPlayOneFrame;
public:
    GenericMessage(UTL::COM::Object*, const char*, int);
    virtual ~GenericMessage();
    void Update(IPlayer*) ;
    bool RequestGenericMessage(const char*,bool,unsigned int,unsigned int,unsigned int,GenericMessage_Priority) ;
    void RequestGenericMessageZoomOut(unsigned int) ;
    bool IsGenericMessageShowing() ;
    GenericMessage_Priority GetCurrentGenericMessagePriority() ;
};

// PC 0059E060 | PS2 _$_14GenericMessage
inline GenericMessage::~GenericMessage()
{}

// PC 0059E020 | PS2 GetCurrentGenericMessagePriority__14GenericMessage
inline GenericMessage_Priority GenericMessage::GetCurrentGenericMessagePriority()
{ return mPriority; }
