#include "../../../bware/inc/bware.hpp"
#include "../fenginterfaces/FEngInterfaceFEImages.hpp"
#include "../fenginterfaces/FEngInterfaceFEObjects.hpp"
#include "../fenginterfaces/FEngInterface.hpp"
#include "FeGenericMessage.hpp"

// PC 0059DEE0 | PS2 __14GenericMessagePQ33UTL3COM6ObjectPCci
GenericMessage::GenericMessage(UTL::COM::Object* owner, const char* package, int localPlayerIndex )
: HudElement(package,0x01000000ULL), IGenericMessage(owner), mPriority(GenericMessage_Priority_None), mNumFramesPlayed(0), mFengHash(0), mPlayOneFrame(false) {
    bStrCpy(mStringBuffer,"");
    mpMessageFirstLine=RegisterGroup(0x32A7A521u);
    mpIcon=RegisterObject(0x6DD754ECu);
    RegisterObject(0xCAEC9D04u);
}

// PC 00567F80 | PS2 Update__14GenericMessageP7IPlayer
void GenericMessage::Update(IPlayer* player )
{
    if (mPriority>GenericMessage_Priority_None) {
        if (!FEngIsScriptRunning(mpMessageFirstLine,mFengHash) || (mPlayOneFrame && mNumFramesPlayed>0)) {
            if (!FEngIsScriptSet(mpMessageFirstLine,0x0016A259u)) FEngSetScript(mpMessageFirstLine,0x0016A259u,true);
            mPriority=GenericMessage_Priority_None;
            bStrCpy(mStringBuffer,"");
            if (!FEngIsScriptSet(mpIcon,0x0016A259u)) FEngSetScript(mpIcon,0x0016A259u,true);
        }
        ++mNumFramesPlayed;
    }
}

// PC 00568030 | PS2 RequestGenericMessage__14GenericMessagePCcbUiUiUi23GenericMessage_Priority
bool GenericMessage::RequestGenericMessage(const char* text, bool oneFrame, unsigned int messageScript, unsigned int iconTexture, unsigned int iconScript, GenericMessage_Priority priority)
{
    if (priority<mPriority) return false;
    if (!FEngIsScriptSet(GetPackageName(),0xE0BA07ECu,0x001744B3u)) FEngSetScript(GetPackageName(),0xE0BA07ECu,0x001744B3u,true);
    mPriority=priority;
    mFengHash=messageScript;
    mNumFramesPlayed=0;
    mPlayOneFrame=oneFrame;
    if (text) {
        bSafeStrCpy(mStringBuffer,text,64);
        if (messageScript && (!mPlayOneFrame || !FEngIsScriptSet(mpMessageFirstLine,messageScript))) FEngSetScript(mpMessageFirstLine,messageScript,true);
        FEPrintf(GetPackageName(),0x32A7A521u,"%s",mStringBuffer);
    }
    if (iconScript && iconTexture) {
        if (!mPlayOneFrame || !FEngIsScriptSet(mpIcon,iconScript)) FEngSetScript(mpIcon,iconScript,true);
        FEngSetTextureHash(static_cast<FEImage*>(mpIcon),iconTexture);
    } else if (!FEngIsScriptSet(mpIcon,0x0016A259u)) FEngSetScript(mpIcon,0x0016A259u,true);
    return true;
}

// PC 00568180 | PS2 RequestGenericMessageZoomOut__14GenericMessageUi
void GenericMessage::RequestGenericMessageZoomOut(unsigned int hash )
{
    if (!FEngIsScriptSet(GetPackageName(),0xE0BA07ECu,0xE1C034FCu)) FEngSetScript(GetPackageName(),0xE0BA07ECu,0xE1C034FCu,true);
}

// PC 005681C0 | PS2 IsGenericMessageShowing__14GenericMessage
bool GenericMessage::IsGenericMessageShowing()
{ return mPriority>GenericMessage_Priority_None; }
