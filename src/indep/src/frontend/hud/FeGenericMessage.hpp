#pragma once
#include "FeHudElement.hpp"
#include "../../interfaces/IFengHud.h"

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
    GenericMessage(UTL::COM::Object* pOutter, const char* pkg_name, int player_number);
    virtual ~GenericMessage();
    void Update(IPlayer* player) ;
    bool RequestGenericMessage(const char* text,bool singleFrame,unsigned int fengHash,unsigned int iconTextureHash,unsigned int iconFengHash,GenericMessage_Priority priority) ;
    void RequestGenericMessageZoomOut(unsigned int fengHash) ;
    bool IsGenericMessageShowing() ;
    GenericMessage_Priority GetCurrentGenericMessagePriority() ;
};

inline GenericMessage::~GenericMessage()
{}

inline GenericMessage_Priority GenericMessage::GetCurrentGenericMessagePriority()
{ return mPriority; }
