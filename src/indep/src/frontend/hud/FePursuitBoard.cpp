#include "../../Identifiers/Menus.hpp"
#include "../fenginterfaces/FEngInterfaceFEImages.hpp"
#include "../fenginterfaces/FEngInterfaceFEObjects.hpp"
#include "../fenginterfaces/FEngInterface.hpp"
#include "FePursuitBoard.hpp"

void PursuitBoard::SetInPursuit(bool inPursuit)
{ if (mInPursuit!=inPursuit) mInPursuit=inPursuit; }

void PursuitBoard::SetIsHiding(bool isHiding)
{ if (mIsHiding!=isHiding) mIsHiding=isHiding; }

void PursuitBoard::SetTimeUntilHidden(float time)
{ if (mTimeUntilHidden!=time) mTimeUntilHidden=time; }

void PursuitBoard::SetTimeUntilBackup(float time)
{ if (mTimeUntilBackup!=time) mTimeUntilBackup=time; }

void PursuitBoard::SetIsInView(bool isInView)
{ if (mIsInView!=isInView) mIsInView=isInView; }

void PursuitBoard::SetCooldownTimeRemaining(float time)
{ if (mCooldownTimeRemaining!=time) mCooldownTimeRemaining=time; }

void PursuitBoard::SetTotalNumCopsInvolved(int numCops)
{ if (mTotalNumCopsInvolved!=numCops) mTotalNumCopsInvolved=numCops; }

void PursuitBoard::SetHeliInvolvedInPursuit(bool heliInvolved)
{ if (mHeliInvolved!=heliInvolved) mHeliInvolved=heliInvolved; }

void PursuitBoard::SetPursuitRep(int rep)
{ if (mPursuitRep!=rep) mPursuitRep=rep; }

void PursuitBoard::SetPursuitDuration(float duration)
{
    if (mPursuitDuration != duration) {
        if (duration>=0.0f) mPursuitDuration=duration;
        else mPursuitDuration=0.0f;
    }
}

void PursuitBoard::SetCooldownTimeRequired(float time)
{ mCooldownTimeRequired=time; }

void PursuitBoard::SetNumCopsInPursuit(int numCops)
{
    if (numCops==mNumCopsFullyEngaged) return;
    if (numCops>mNumCopsFullyEngaged) {
        if (!FEngIsScriptRunning(GetPackageName(),FE_KEY_PURSUIT_ENGAGED,FE_KEY_ACTIVE)) FEngSetScript(GetPackageName(),FE_KEY_PURSUIT_ENGAGED,FE_KEY_ACTIVE,true);
    } else {
        if (!FEngIsScriptSet(GetPackageName(),FE_KEY_PURSUIT_ENGAGED,FE_KEY_INACTIVE)) FEngSetScript(GetPackageName(),FE_KEY_PURSUIT_ENGAGED,FE_KEY_INACTIVE,true);
        if (numCops<mNumCopsFullyEngaged && !FEngIsScriptSet(GetPackageName(),FE_KEY_PURSUIT_DISENGAGED,FE_KEY_PURSUIT_DISENGAGED_SCRIPT)) FEngSetScript(GetPackageName(),FE_KEY_PURSUIT_DISENGAGED,FE_KEY_PURSUIT_DISENGAGED_SCRIPT,true);
    }
    mNumCopsFullyEngaged=numCops;
}

void PursuitBoard::SetNumCopsDamaged(int numCops)
{
    if (numCops==mNumCopsDamaged) return;
    if (numCops>mNumCopsDamaged && !FEngIsScriptSet(mpDataCopsDamaged,FE_KEY_ACTIVE)) FEngSetScript(mpDataCopsDamaged,FE_KEY_ACTIVE,true);
    mNumCopsDamaged=numCops;
}

#include "../../interfaces/simentities/IPlayer.h"
char* GetTranslatedString(int label_hash);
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
            if (message) message->RequestGenericMessage(GetTranslatedString(FE_KEY_BUSTED), false,
                FE_KEY_PURSUIT_SUMMARY_MESSAGE, 0, 0, GenericMessage_Priority_1);
        }
    }
}

#include "../../../bware/inc/bware.hpp"
char* GetLocalizedString(unsigned int string_label);
unsigned int stringhash32(const char* k);

PursuitBoard::PursuitBoard(UTL::COM::Object* owner, const char* pkg_name, int player_number )
    : HudElement(pkg_name, HUD_FEATURE_PURSUIT_BOARD), IPursuitBoard(owner), mInPursuit(false), mIsHiding(false),
      mTimeUntilHidden(0.0f), mTimeUntilBusted(0.0f), mTimeUntilBackup(0.0f),
      mPursuitDuration(0.0f), mCooldownTimeRemaining(0.0f), mCooldownTimeRequired(60.0f),
      mNumCopsFullyEngaged(0), mNumCopsDestroyed(0), mNumCopsDamaged(0), mTotalNumCopsInvolved(0),
      mHeliInvolved(false), mPursuitRep(0)
{
    mpDataPursuitBoardGroup = RegisterGroup(FE_KEY_PURSUIT_BOARD_GROUP);
    mpDataPursuitMeterGroup = RegisterGroup(FE_KEY_PURSUIT_METER_GROUP);
    mpDataPursuitIconsGroup = RegisterGroup(FE_KEY_PURSUIT_ICONS_GROUP);
    mpDataPursuitSummaryGroup = RegisterGroup(FE_KEY_PURSUIT_SUMMARY_GROUP);
    mpDataPursuitCooldownMeterGroup = RegisterGroup(FE_KEY_COOLDOWN_METER_GROUP);
    mpDataBackupTimerTextGroup = RegisterGroup(FE_KEY_BACKUP_TIMER_GROUP);
    RegisterString(FE_KEY_PURSUIT_TEXT);
    RegisterString(FE_KEY_BACKUP_TIMER);
    mpDataPursuitTimer = static_cast<FEString*>(FEngFindObject(GetPackageName(), FE_KEY_PURSUIT_TIMER));
    mpDataBackupTimer = static_cast<FEString*>(FEngFindObject(GetPackageName(), FE_KEY_BACKUP_TIMER));
    mpDataPursuitCopsNumbers = static_cast<FEString*>(FEngFindObject(GetPackageName(), FE_KEY_PURSUIT_COP_COUNT));
    mpDataCopsTakenOut = static_cast<FEString*>(FEngFindObject(GetPackageName(), FE_KEY_COPS_TAKEN_OUT));
    mpDataCopsDamaged = static_cast<FEString*>(FEngFindObject(GetPackageName(), FE_KEY_COPS_DAMAGED));
    mpDataPursuitSummaryTotal = static_cast<FEString*>(FEngFindObject(GetPackageName(), FE_KEY_PURSUIT_SUMMARY_TOTAL));
    mpDataBustedBar0 = FEngFindObject(GetPackageName(), FE_KEY_BUSTED_BAR0);
    mpDataBustedBar1 = FEngFindObject(GetPackageName(), FE_KEY_BUSTED_BAR1);
    mpDataBustedBar2 = FEngFindObject(GetPackageName(), FE_KEY_BUSTED_BAR2);
    mpDataBustedBar3 = FEngFindObject(GetPackageName(), FE_KEY_BUSTED_BAR3);
    mpDataBustedBar4 = FEngFindObject(GetPackageName(), FE_KEY_BUSTED_BAR4);
    mpDataCooldownBar = FEngFindObject(GetPackageName(), FE_KEY_COOLDOWN_BAR);
    mpDataBackupBacking = FEngFindObject(GetPackageName(), FE_KEY_BACKUP_BACKING);
    mpDataHidingBacking = FEngFindObject(GetPackageName(), FE_KEY_HIDING_BACKING);
    mBustedBarOriginalWidth0 = mpDataBustedBar0->GetObjData()->Size.x;
    mBustedBarOriginalWidth1 = mpDataBustedBar1->GetObjData()->Size.x;
    mBustedBarOriginalWidth2 = mpDataBustedBar2->GetObjData()->Size.x;
    mBustedBarOriginalWidth3 = mpDataBustedBar3->GetObjData()->Size.x;
    mBustedBarOriginalWidth4 = mpDataBustedBar4->GetObjData()->Size.x;
    mCooldownBarOriginalWidth = mpDataCooldownBar->GetObjData()->Size.x;
}

void PursuitBoard::SetNumCopsDestroyed(int numCops, UCrc32 vehicle, int bounty, int multiplier)
{
    if (numCops == mNumCopsDestroyed) return;
    if (numCops > mNumCopsDestroyed)
    {
        const char* format = 0;
        if (vehicle.GetValue() == stringhash32("copcross") || vehicle.GetValue() == stringhash32("copsport"))
            format = GetTranslatedString(static_cast<int>(FE_TEXT_CROSS_COMBO_BOUNTY));
        else if (vehicle.GetValue() == stringhash32("copmidsize")) format = GetLocalizedString(FE_TEXT_CIVIC_CRUISER_COMBO_BOUNTY);
        else if (vehicle.GetValue() == stringhash32("copghost")) format = GetLocalizedString(FE_TEXT_CIVIC_UNDERCOVER_COMBO_BOUNTY);
        else if (vehicle.GetValue() == stringhash32("copgto")) format = GetLocalizedString(FE_TEXT_STATE_PURSUIT_COMBO_BOUNTY);
        else if (vehicle.GetValue() == stringhash32("copgtoghost")) format = GetLocalizedString(FE_TEXT_STATE_UNDERCOVER_COMBO_BOUNTY);
        else if (vehicle.GetValue() == stringhash32("copsporthench")) format = GetLocalizedString(FE_TEXT_FEDERAL_PURSUIT_COMBO_BOUNTY);
        else if (vehicle.GetValue() == stringhash32("copsportghost")) format = GetLocalizedString(FE_TEXT_FEDERAL_UNDERCOVER_COMBO_BOUNTY);
        else if (vehicle.GetValue() == stringhash32("copsuv")) format = GetLocalizedString(FE_TEXT_SUV_HEAVY_COMBO_BOUNTY);
        else if (vehicle.GetValue() == stringhash32("copsuvpatrol")) format = GetLocalizedString(FE_TEXT_SUV_HEAVY_COMBO_BOUNTY);
        else if (vehicle.GetValue() == stringhash32("copsuvl")) format = GetLocalizedString(FE_TEXT_SUV_LIGHT_COMBO_BOUNTY);
        if (format)
        {
            char text[64];
            bSNPrintf(text, 64, format, static_cast<int>(static_cast<unsigned int>(bounty) * static_cast<unsigned int>(multiplier)));
            IGenericMessage* message;
            IPlayer::First(PLAYER_LOCAL)->GetHud()->PcQueryInterface(&message);
            if (message) message->RequestGenericMessage(text, false, FE_KEY_ZOOM_IN,
                bStringHash("COPS_TAKENOUT_ICON"), FE_KEY_COPS, GenericMessage_Priority_4);
        }
    }
    mNumCopsDestroyed = numCops;
}

#include "../../EAXSound/EAXSound.hpp"
#include "../../Misc/Timer.hpp"

void PursuitBoard::Update(IPlayer* player)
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
        if (FEngIsScriptSet(mpDataPursuitBoardGroup, FE_KEY_APPEAR))
            FEngSetScript(mpDataPursuitBoardGroup, FE_KEY_LEAVE, true);
        if (!FEngIsScriptSet(mpDataPursuitMeterGroup, FE_KEY_LEAVE) &&
            !FEngIsScriptSet(mpDataPursuitMeterGroup, FE_KEY_HIDE))
            FEngSetScript(mpDataPursuitMeterGroup, FE_KEY_LEAVE, true);
        if (FEngIsScriptSet(mpDataPursuitCooldownMeterGroup, FE_KEY_APPEAR) ||
            FEngIsScriptSet(mpDataPursuitCooldownMeterGroup, FE_KEY_COOLDOWN_ACTIVE))
            FEngSetScript(mpDataPursuitCooldownMeterGroup, FE_KEY_LEAVE, true);
        if (FEngIsScriptSet(mpDataPursuitIconsGroup, FE_KEY_APPEAR))
            FEngSetScript(mpDataPursuitIconsGroup, FE_KEY_LEAVE, true);
        return;
    }
    ScriptUpdate::Apply(mpDataPursuitBoardGroup, FE_KEY_APPEAR);
    char timerText[16];
    Timer(mPursuitDuration).PrintToString(timerText, 4);
    FEPrintf(mpDataPursuitTimer, "%s", timerText);
    FEPrintf(mpDataPursuitSummaryTotal, "%$d", mPursuitRep);
    ScriptUpdate::Apply(mpDataPursuitSummaryGroup, FE_KEY_APPEAR);
    if (mTimeUntilBusted <= -1.0f)
    {
        if (!FEngIsScriptSet(mpDataPursuitCooldownMeterGroup, FE_KEY_COOLDOWN_ACTIVE))
        {
            FEngSetScript(mpDataPursuitMeterGroup, FE_KEY_ENTER_COOLDOWN, true);
            g_pEAXSound->PlayUISoundFX(static_cast<eMenuSoundTriggers>(12));
        }
        ResizeBar::Apply(mpDataCooldownBar, (1.0f - mCooldownTimeRemaining / mCooldownTimeRequired) *
            mCooldownBarOriginalWidth, true);
        if (mTimeUntilHidden > 0.0f) ScriptUpdate::Apply(mpDataHidingBacking, FE_KEY_APPEAR);
        else if (FEngIsScriptSet(mpDataHidingBacking, FE_KEY_APPEAR))
            FEngSetScript(mpDataHidingBacking, FE_KEY_LEAVE, true);
        return;
    }
    if (FEngIsScriptSet(mpDataPursuitCooldownMeterGroup, FE_KEY_COOLDOWN_ACTIVE))
    {
        FEngSetScript(mpDataPursuitCooldownMeterGroup, FE_KEY_ENTER_COOLDOWN, true);
        g_pEAXSound->PlayUISoundFX(static_cast<eMenuSoundTriggers>(12));
    }
    else if (FEngIsScriptSet(mpDataPursuitMeterGroup, FE_KEY_HIDE) ||
             FEngIsScriptSet(mpDataPursuitMeterGroup, FE_KEY_LEAVE))
        FEngSetScript(mpDataPursuitMeterGroup, FE_KEY_APPEAR, true);
    if (FEngIsScriptSet(mpDataHidingBacking, FE_KEY_APPEAR))
        FEngSetScript(mpDataHidingBacking, FE_KEY_LEAVE, true);
    FEPrintf(mpDataPursuitCopsNumbers, "%$d", mHeliInvolved ? mNumCopsFullyEngaged - 1 : mNumCopsFullyEngaged);
    FEPrintf(mpDataCopsTakenOut, "%$d", mNumCopsDestroyed);
    FEPrintf(mpDataCopsDamaged, "%$d", mNumCopsDamaged);
    if (mTimeUntilBackup > 0.0f)
    {
        ScriptUpdate::Apply(mpDataBackupBacking, mTimeUntilBackup > 10.0f ? FE_KEY_APPEAR : FE_KEY_ALERT);
        Timer(mTimeUntilBackup).PrintToString(timerText, 4);
        FEPrintf(mpDataBackupTimer, "%s", timerText);
    }
    else ScriptUpdate::Apply(mpDataBackupBacking, FE_KEY_LEAVE);
    float value = mTimeUntilBusted > 0.5f ? (mTimeUntilBusted - 0.5f) * 2.0f : 0.0f;
    ResizeBar::Apply(mpDataBustedBar0, value * mBustedBarOriginalWidth0, false);
    ScriptUpdate::Apply(mpDataBustedBar0, mTimeUntilBusted > 0.5f ? FE_KEY_ALERT : FE_KEY_INIT);
    if (mTimeUntilBusted > 0.5f) value = 0.9f;
    else if (mTimeUntilBusted > 0.1f) value = mTimeUntilBusted * 2.0f - 0.1f;
    else value = 0.0f;
    ResizeBar::Apply(mpDataBustedBar1, value * mBustedBarOriginalWidth1, false);
    ScriptUpdate::Apply(mpDataBustedBar2, mTimeUntilBusted < 0.1f && mTimeUntilBusted > -0.1f ? FE_KEY_PULSE : FE_KEY_SHOW);
    if (mTimeUntilBusted < -0.5f) value = 1.0f;
    else if (mTimeUntilBusted < -0.1f) value = mTimeUntilBusted * -2.0f - 0.1f;
    else value = 0.0f;
    ResizeBar::Apply(mpDataBustedBar3, value * mBustedBarOriginalWidth3, true);
    value = mTimeUntilBusted < -0.5f ? (mTimeUntilBusted + 0.5f) * -2.0f : 0.0f;
    ResizeBar::Apply(mpDataBustedBar4, value * mBustedBarOriginalWidth4, true);
    ScriptUpdate::Apply(mpDataBustedBar4, mTimeUntilBusted < -0.5f ? FE_KEY_ALERT : FE_KEY_INIT);
}
