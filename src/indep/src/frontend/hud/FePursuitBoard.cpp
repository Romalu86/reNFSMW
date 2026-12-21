#include "../fenginterfaces/FEngInterfaceFEImages.hpp"
#include "../fenginterfaces/FEngInterfaceFEObjects.hpp"
#include "../fenginterfaces/FEngInterface.hpp"
#include "FePursuitBoard.hpp"

// PC 00568C80 | PS2 SetInPursuit__12PursuitBoardb
void PursuitBoard::SetInPursuit(bool value)
{ if (mInPursuit!=value) mInPursuit=value; }

// PC 00568C90 | PS2 SetIsHiding__12PursuitBoardb
void PursuitBoard::SetIsHiding(bool value)
{ if (mIsHiding!=value) mIsHiding=value; }

// PC 00568CA0 | PS2 SetTimeUntilHidden__12PursuitBoardf
void PursuitBoard::SetTimeUntilHidden(float value)
{ if (mTimeUntilHidden!=value) mTimeUntilHidden=value; }

// PC 00568CC0 | PS2 SetTimeUntilBackup__12PursuitBoardf
void PursuitBoard::SetTimeUntilBackup(float value)
{ if (mTimeUntilBackup!=value) mTimeUntilBackup=value; }

// PC 00568CE0 | PS2 SetIsInView__12PursuitBoardb
void PursuitBoard::SetIsInView(bool value)
{ if (mIsInView!=value) mIsInView=value; }

// PC 00568D30 | PS2 SetCooldownTimeRemaining__12PursuitBoardf
void PursuitBoard::SetCooldownTimeRemaining(float value)
{ if (mCooldownTimeRemaining!=value) mCooldownTimeRemaining=value; }

// PC 00568E80 | PS2 SetTotalNumCopsInvolved__12PursuitBoardi
void PursuitBoard::SetTotalNumCopsInvolved(int value)
{ if (mTotalNumCopsInvolved!=value) mTotalNumCopsInvolved=value; }

// PC 00568E90 | PS2 SetHeliInvolvedInPursuit__12PursuitBoardb
void PursuitBoard::SetHeliInvolvedInPursuit(bool value)
{ if (mHeliInvolved!=value) mHeliInvolved=value; }

// PC 00568EA0 | PS2 SetPursuitRep__12PursuitBoardi
void PursuitBoard::SetPursuitRep(int value)
{ if (mPursuitRep!=value) mPursuitRep=value; }

// PC 00568CF0 | PS2 SetPursuitDuration__12PursuitBoardf
void PursuitBoard::SetPursuitDuration(float duration)
{
    if (mPursuitDuration != duration) {
        if (duration>=0.0f) mPursuitDuration=duration;
        else mPursuitDuration=0.0f;
    }
}

// PC 00568D50 | PS2 SetCooldownTimeRequired__12PursuitBoardf
void PursuitBoard::SetCooldownTimeRequired(float time)
{ mCooldownTimeRequired=time; }

// PC 00568D60 | PS2 SetNumCopsInPursuit__12PursuitBoardi
void PursuitBoard::SetNumCopsInPursuit(int count)
{
    if (count==mNumCopsFullyEngaged) return;
    if (count>mNumCopsFullyEngaged) {
        if (!FEngIsScriptRunning(GetPackageName(),0x3787231Cu,0x4F90CF9Bu)) FEngSetScript(GetPackageName(),0x3787231Cu,0x4F90CF9Bu,true);
    } else {
        if (!FEngIsScriptSet(GetPackageName(),0x3787231Cu,0xFB12D252u)) FEngSetScript(GetPackageName(),0x3787231Cu,0xFB12D252u,true);
        if (count<mNumCopsFullyEngaged && !FEngIsScriptSet(GetPackageName(),0x3B9919A8u,0x579DBC92u)) FEngSetScript(GetPackageName(),0x3B9919A8u,0x579DBC92u,true);
    }
    mNumCopsFullyEngaged=count;
}

// PC 00568E30 | PS2 SetNumCopsDamaged__12PursuitBoardi
void PursuitBoard::SetNumCopsDamaged(int count)
{
    if (count==mNumCopsDamaged) return;
    if (count>mNumCopsDamaged && !FEngIsScriptSet(mpDataCopsDamaged,0x4F90CF9Bu)) FEngSetScript(mpDataCopsDamaged,0x4F90CF9Bu,true);
    mNumCopsDamaged=count;
}

#include "../../interfaces/simentities/IPlayer.h"
char* GetTranslatedString(int);
void PursuitBoard::SetTimeUntilBusted(float time, bool busted)
{
    if (busted) time = 1.0f;
    else if (time > 0.9900000095367431640625f) time = 0.9900000095367431640625f;
    if (mTimeUntilBusted != time)
    {
        mTimeUntilBusted = time;
        if (time >= 1.0f)
        {
            IGenericMessage* message;
            IPlayer::First(PLAYER_LOCAL)->GetHud()->PcQueryInterface(&message);
            if (message) message->RequestGenericMessage(GetTranslatedString(0x532B5186), false,
                0x9D73BC15u, 0, 0, GenericMessage_Priority_1);
        }
    }
}

#include "../../../bware/inc/bware.hpp"
char* GetLocalizedString(unsigned int);
unsigned int stringhash32(const char*);

PursuitBoard::PursuitBoard(UTL::COM::Object* owner, const char* package, int player_number )
    : HudElement(package, 0x100000ULL), IPursuitBoard(owner), mInPursuit(false), mIsHiding(false),
      mTimeUntilHidden(0.0f), mTimeUntilBusted(0.0f), mTimeUntilBackup(0.0f),
      mPursuitDuration(0.0f), mCooldownTimeRemaining(0.0f), mCooldownTimeRequired(60.0f),
      mNumCopsFullyEngaged(0), mNumCopsDestroyed(0), mNumCopsDamaged(0), mTotalNumCopsInvolved(0),
      mHeliInvolved(false), mPursuitRep(0)
{
    mpDataPursuitBoardGroup = RegisterGroup(0xDE89E070u);
    mpDataPursuitMeterGroup = RegisterGroup(0x7B422BA3u);
    mpDataPursuitIconsGroup = RegisterGroup(0xE0B1430Bu);
    mpDataPursuitSummaryGroup = RegisterGroup(0x8674E6D4u);
    mpDataPursuitCooldownMeterGroup = RegisterGroup(0x84A226ECu);
    mpDataBackupTimerTextGroup = RegisterGroup(0x6A144066u);
    RegisterString(0x3C165F39u);
    RegisterString(0xBEE44775u);
    mpDataPursuitTimer = static_cast<FEString*>(FEngFindObject(GetPackageName(), 0xFC39CB0Au));
    mpDataBackupTimer = static_cast<FEString*>(FEngFindObject(GetPackageName(), 0xBEE44775u));
    mpDataPursuitCopsNumbers = static_cast<FEString*>(FEngFindObject(GetPackageName(), 0x814918CAu));
    mpDataCopsTakenOut = static_cast<FEString*>(FEngFindObject(GetPackageName(), 0xA16F9F1Eu));
    mpDataCopsDamaged = static_cast<FEString*>(FEngFindObject(GetPackageName(), 0x5FA70D4Cu));
    mpDataPursuitSummaryTotal = static_cast<FEString*>(FEngFindObject(GetPackageName(), 0x875E92EBu));
    mpDataBustedBar0 = FEngFindObject(GetPackageName(), 0xE0E0169Bu);
    mpDataBustedBar1 = FEngFindObject(GetPackageName(), 0x8EEEBD33u);
    mpDataBustedBar2 = FEngFindObject(GetPackageName(), 0x47A4E2A9u);
    mpDataBustedBar3 = FEngFindObject(GetPackageName(), 0x8E3653A6u);
    mpDataBustedBar4 = FEngFindObject(GetPackageName(), 0x30F39A6Fu);
    mpDataCooldownBar = FEngFindObject(GetPackageName(), 0xCF817638u);
    mpDataBackupBacking = FEngFindObject(GetPackageName(), 0x8C20A763u);
    mpDataHidingBacking = FEngFindObject(GetPackageName(), 0x5C2A4F20u);
    mBustedBarOriginalWidth0 = mpDataBustedBar0->GetObjData()->Size.x;
    mBustedBarOriginalWidth1 = mpDataBustedBar1->GetObjData()->Size.x;
    mBustedBarOriginalWidth2 = mpDataBustedBar2->GetObjData()->Size.x;
    mBustedBarOriginalWidth3 = mpDataBustedBar3->GetObjData()->Size.x;
    mBustedBarOriginalWidth4 = mpDataBustedBar4->GetObjData()->Size.x;
    mCooldownBarOriginalWidth = mpDataCooldownBar->GetObjData()->Size.x;
}

void PursuitBoard::SetNumCopsDestroyed(int count, UCrc32 vehicle, int bounty, int multiplier)
{
    if (count == mNumCopsDestroyed) return;
    if (count > mNumCopsDestroyed)
    {
        const char* format = 0;
        if (vehicle.GetValue() == stringhash32("copcross") || vehicle.GetValue() == stringhash32("copsport"))
            format = GetTranslatedString(static_cast<int>(0x8FE02B9Fu));
        else if (vehicle.GetValue() == stringhash32("copmidsize")) format = GetLocalizedString(0xF49A550Au);
        else if (vehicle.GetValue() == stringhash32("copghost")) format = GetLocalizedString(0x902311DAu);
        else if (vehicle.GetValue() == stringhash32("copgto")) format = GetLocalizedString(0x9BFD379Fu);
        else if (vehicle.GetValue() == stringhash32("copgtoghost")) format = GetLocalizedString(0x65E97524u);
        else if (vehicle.GetValue() == stringhash32("copsporthench")) format = GetLocalizedString(0x4EE07213u);
        else if (vehicle.GetValue() == stringhash32("copsportghost")) format = GetLocalizedString(0x4ED00512u);
        else if (vehicle.GetValue() == stringhash32("copsuv")) format = GetLocalizedString(0x9BFD6AD3u);
        else if (vehicle.GetValue() == stringhash32("copsuvpatrol")) format = GetLocalizedString(0x9BFD6AD3u);
        else if (vehicle.GetValue() == stringhash32("copsuvl")) format = GetLocalizedString(0x1BAAC57Fu);
        if (format)
        {
            char text[64];
            bSNPrintf(text, 64, format, static_cast<int>(static_cast<unsigned int>(bounty) * static_cast<unsigned int>(multiplier)));
            IGenericMessage* message;
            IPlayer::First(PLAYER_LOCAL)->GetHud()->PcQueryInterface(&message);
            if (message) message->RequestGenericMessage(text, false, 0x8AB83EDBu,
                bStringHash("COPS_TAKENOUT_ICON"), 0x0013FF94u, GenericMessage_Priority_4);
        }
    }
    mNumCopsDestroyed = count;
}

#include "../../EAXSound/EAXSound.hpp"
#include "../../Misc/Timer.hpp"

void PursuitBoard::Update(IPlayer*)
{
    struct ScriptUpdate { static void Apply(FEObject* object, unsigned int script) {
        if (!FEngIsScriptSet(object, script)) FEngSetScript(object, script, true);
    } };
    struct ResizeBar { static void Apply(FEObject* object, float width, bool anchorLeft) {
        float x, y, oldWidth, height, changedX, changedY;
        if (anchorLeft) FEngGetTopLeft(object, x, y);
        else FEngGetBottomRight(object, x, y);
        FEngGetSize(object, oldWidth, height);
        FEngSetSize(object, width, height);
        if (anchorLeft)
        {
            FEngGetTopLeft(object, changedX, changedY);
            FEngSetTopLeft(object, x, y);
        }
        else
        {
            FEngGetBottomRight(object, changedX, changedY);
            FEngSetBottomRight(object, x, y);
        }
    } };
    if (!mInPursuit)
    {
        if (FEngIsScriptSet(mpDataPursuitBoardGroup, 0x5079C8F8u))
            FEngSetScript(mpDataPursuitBoardGroup, 0x033113ACu, true);
        if (!FEngIsScriptSet(mpDataPursuitMeterGroup, 0x033113ACu) &&
            !FEngIsScriptSet(mpDataPursuitMeterGroup, 0x0016A259u))
            FEngSetScript(mpDataPursuitMeterGroup, 0x033113ACu, true);
        if (FEngIsScriptSet(mpDataPursuitCooldownMeterGroup, 0x5079C8F8u) ||
            FEngIsScriptSet(mpDataPursuitCooldownMeterGroup, 0x13F51124u))
            FEngSetScript(mpDataPursuitCooldownMeterGroup, 0x033113ACu, true);
        if (FEngIsScriptSet(mpDataPursuitIconsGroup, 0x5079C8F8u))
            FEngSetScript(mpDataPursuitIconsGroup, 0x033113ACu, true);
        return;
    }
    ScriptUpdate::Apply(mpDataPursuitBoardGroup, 0x5079C8F8u);
    char timerText[16];
    Timer(mPursuitDuration).PrintToString(timerText, 4);
    FEPrintf(mpDataPursuitTimer, "%s", timerText);
    FEPrintf(mpDataPursuitSummaryTotal, "%$d", mPursuitRep);
    ScriptUpdate::Apply(mpDataPursuitSummaryGroup, 0x5079C8F8u);
    if (mTimeUntilBusted <= -1.0f)
    {
        if (!FEngIsScriptSet(mpDataPursuitCooldownMeterGroup, 0x13F51124u))
        {
            FEngSetScript(mpDataPursuitMeterGroup, 0x92975065u, true);
            g_pEAXSound->PlayUISoundFX(static_cast<eMenuSoundTriggers>(12));
        }
        ResizeBar::Apply(mpDataCooldownBar, (1.0f - mCooldownTimeRemaining / mCooldownTimeRequired) *
            mCooldownBarOriginalWidth, true);
        if (mTimeUntilHidden > 0.0f) ScriptUpdate::Apply(mpDataHidingBacking, 0x5079C8F8u);
        else if (FEngIsScriptSet(mpDataHidingBacking, 0x5079C8F8u))
            FEngSetScript(mpDataHidingBacking, 0x033113ACu, true);
        return;
    }
    if (FEngIsScriptSet(mpDataPursuitCooldownMeterGroup, 0x13F51124u))
    {
        FEngSetScript(mpDataPursuitCooldownMeterGroup, 0x92975065u, true);
        g_pEAXSound->PlayUISoundFX(static_cast<eMenuSoundTriggers>(12));
    }
    else if (FEngIsScriptSet(mpDataPursuitMeterGroup, 0x0016A259u) ||
             FEngIsScriptSet(mpDataPursuitMeterGroup, 0x033113ACu))
        FEngSetScript(mpDataPursuitMeterGroup, 0x5079C8F8u, true);
    if (FEngIsScriptSet(mpDataHidingBacking, 0x5079C8F8u))
        FEngSetScript(mpDataHidingBacking, 0x033113ACu, true);
    FEPrintf(mpDataPursuitCopsNumbers, "%$d", mHeliInvolved ? mNumCopsFullyEngaged - 1 : mNumCopsFullyEngaged);
    FEPrintf(mpDataCopsTakenOut, "%$d", mNumCopsDestroyed);
    FEPrintf(mpDataCopsDamaged, "%$d", mNumCopsDamaged);
    if (mTimeUntilBackup > 0.0f)
    {
        ScriptUpdate::Apply(mpDataBackupBacking, mTimeUntilBackup > 10.0f ? 0x5079C8F8u : 0x026DED57u);
        Timer(mTimeUntilBackup).PrintToString(timerText, 4);
        FEPrintf(mpDataBackupTimer, "%s", timerText);
    }
    else ScriptUpdate::Apply(mpDataBackupBacking, 0x033113ACu);
    float value = mTimeUntilBusted > 0.5f ? (mTimeUntilBusted - 0.5f) * 2.0f : 0.0f;
    ResizeBar::Apply(mpDataBustedBar0, value * mBustedBarOriginalWidth0, false);
    ScriptUpdate::Apply(mpDataBustedBar0, mTimeUntilBusted > 0.5f ? 0x026DED57u : 0x001744B3u);
    if (mTimeUntilBusted > 0.5f) value = 0.9f;
    else if (mTimeUntilBusted > 0.1f) value = mTimeUntilBusted * 2.0f - 0.1f;
    else value = 0.0f;
    ResizeBar::Apply(mpDataBustedBar1, value * mBustedBarOriginalWidth1, false);
    ScriptUpdate::Apply(mpDataBustedBar2, mTimeUntilBusted < 0.1f && mTimeUntilBusted > -0.1f ? 0x03826A28u : 0x001CA7C0u);
    if (mTimeUntilBusted < -0.5f) value = 1.0f;
    else if (mTimeUntilBusted < -0.1f) value = mTimeUntilBusted * -2.0f - 0.1f;
    else value = 0.0f;
    ResizeBar::Apply(mpDataBustedBar3, value * mBustedBarOriginalWidth3, true);
    value = mTimeUntilBusted < -0.5f ? (mTimeUntilBusted + 0.5f) * -2.0f : 0.0f;
    ResizeBar::Apply(mpDataBustedBar4, value * mBustedBarOriginalWidth4, true);
    ScriptUpdate::Apply(mpDataBustedBar4, mTimeUntilBusted < -0.5f ? 0x026DED57u : 0x001744B3u);
}
