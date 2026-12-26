#include "../../Identifiers/FrontEnd.hpp"
#include "../../Identifiers/MenuObjects.hpp"
#include "../../../bware/inc/bware.hpp"
#include "../fenginterfaces/FEngInterfaceFEImages.hpp"
#include "../fenginterfaces/FEngInterfaceFEObjects.hpp"
#include "../fenginterfaces/FEngInterface.hpp"
#include "FeGenericMessage.hpp"

GenericMessage::GenericMessage(UTL::COM::Object* owner, const char* pkg_name, int player_number )
: HudElement(pkg_name,HUD_FEATURE_GENERIC_MESSAGE), IGenericMessage(owner), mPriority(GenericMessage_Priority_None), mNumFramesPlayed(0), mFengHash(0), mPlayOneFrame(false) {
    bStrCpy(mStringBuffer,"");
    mpMessageFirstLine=RegisterGroup(FE_KEY_GENERICMESSAGE);
    mpIcon=RegisterObject(FE_KEY_GENERIC_MESSAGE_ICON);
    RegisterObject(FE_KEY_GENERIC_MESSAGE_CONTENT);
}

void GenericMessage::Update(IPlayer* player )
{
    if (mPriority>GenericMessage_Priority_None) {
        if (!FEngIsScriptRunning(mpMessageFirstLine,mFengHash) || (mPlayOneFrame && mNumFramesPlayed>0)) {
            if (!FEngIsScriptSet(mpMessageFirstLine,FE_KEY_HIDE)) FEngSetScript(mpMessageFirstLine,FE_KEY_HIDE,true);
            mPriority=GenericMessage_Priority_None;
            bStrCpy(mStringBuffer,"");
            if (!FEngIsScriptSet(mpIcon,FE_KEY_HIDE)) FEngSetScript(mpIcon,FE_KEY_HIDE,true);
        }
        ++mNumFramesPlayed;
    }
}

bool GenericMessage::RequestGenericMessage(const char* text, bool singleFrame, unsigned int fengHash, unsigned int iconTextureHash, unsigned int iconFengHash, GenericMessage_Priority priority)
{
    if (priority<mPriority) return false;
    if (!FEngIsScriptSet(GetPackageName(),FE_KEY_GENERIC_MESSAGE_SCRIPT,FE_KEY_INIT)) FEngSetScript(GetPackageName(),FE_KEY_GENERIC_MESSAGE_SCRIPT,FE_KEY_INIT,true);
    mPriority=priority;
    mFengHash=fengHash;
    mNumFramesPlayed=0;
    mPlayOneFrame=singleFrame;
    if (text) {
        bSafeStrCpy(mStringBuffer,text,64);
        if (fengHash && (!mPlayOneFrame || !FEngIsScriptSet(mpMessageFirstLine,fengHash))) FEngSetScript(mpMessageFirstLine,fengHash,true);
        FEPrintf(GetPackageName(),FE_KEY_GENERICMESSAGE,"%s",mStringBuffer);
    }
    if (iconFengHash && iconTextureHash) {
        if (!mPlayOneFrame || !FEngIsScriptSet(mpIcon,iconFengHash)) FEngSetScript(mpIcon,iconFengHash,true);
        FEngSetTextureHash(static_cast<FEImage*>(mpIcon),iconTextureHash);
    } else if (!FEngIsScriptSet(mpIcon,FE_KEY_HIDE)) FEngSetScript(mpIcon,FE_KEY_HIDE,true);
    return true;
}

void GenericMessage::RequestGenericMessageZoomOut(unsigned int fengHash )
{
    if (!FEngIsScriptSet(GetPackageName(),FE_KEY_GENERIC_MESSAGE_SCRIPT,FE_KEY_ZOOMOUT)) FEngSetScript(GetPackageName(),FE_KEY_GENERIC_MESSAGE_SCRIPT,FE_KEY_ZOOMOUT,true);
}

bool GenericMessage::IsGenericMessageShowing()
{ return mPriority>GenericMessage_Priority_None; }
