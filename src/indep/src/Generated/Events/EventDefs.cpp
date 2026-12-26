#include "../../Identifiers/Events.hpp"
#include "../../Identifiers/Gameplay.hpp"
#include "../../Main/Event.h"

extern const unsigned int gEventKeyOrderTable[];
extern void (*gMakeEventCallbacks[])(const void*);
extern void (*gResolveEventCallbacks[])(void*, const UGroup*);
extern int (*gEventLuaBindings[])(lua_State*);

void (*RegisterEvent::LookupEvent(unsigned int eventID))(const void*)
{
    unsigned int index = 0;
    do
    {
        const unsigned int key = gEventKeyOrderTable[index];
        if (key == eventID)
            return index < 161U ? gMakeEventCallbacks[index] : 0;
        index = 2U * index + 1U + static_cast<unsigned int>(key < eventID);
    } while (index < 161U);
    return 0;
}

void (*RegisterEvent::ResolveEvent(unsigned int eventID))(void*, const UGroup*)
{
    unsigned int index = 0;
    do
    {
        const unsigned int key = gEventKeyOrderTable[index];
        if (key == eventID)
            return index < 161U ? gResolveEventCallbacks[index] : 0;
        index = 2U * index + 1U + static_cast<unsigned int>(key < eventID);
    } while (index < 161U);
    return 0;
}

int (*RegisterEvent::GetLuaBinding(unsigned int eventID))(lua_State*)
{
    unsigned int index = 0;
    do
    {
        const unsigned int key = gEventKeyOrderTable[index];
        if (key == eventID)
            return index < 161U ? gEventLuaBindings[index] : 0;
        index = 2U * index + 1U + static_cast<unsigned int>(key < eventID);
    } while (index < 161U);
    return 0;
}

int E911Call_MakeEvent_LuaBinding(lua_State* luaState);
int EAIEngineRev_MakeEvent_LuaBinding(lua_State* luaState);
int EAccelerate_MakeEvent_LuaBinding(lua_State* luaState);
int EAddSMS_MakeEvent_LuaBinding(lua_State* luaState);
int EAutoSave_MakeEvent_LuaBinding(lua_State* luaState);
int EBailPursuit_MakeEvent_LuaBinding(lua_State* luaState);
int EBecomeAiCar_MakeEvent_LuaBinding(lua_State* luaState);
int EBecomePlayerCar_MakeEvent_LuaBinding(lua_State* luaState);
int EBecomePursuitCar_MakeEvent_LuaBinding(lua_State* luaState);
int EBreakerStopCops_MakeEvent_LuaBinding(lua_State* luaState);
int ECameraPhotoFinish_MakeEvent_LuaBinding(lua_State* luaState);
int ECameraShake_MakeEvent_LuaBinding(lua_State* luaState);
int ECellCall_MakeEvent_LuaBinding(lua_State* luaState);
int ECinematicMoment_MakeEvent_LuaBinding(lua_State* luaState);
int EDDaySpeech_MakeEvent_LuaBinding(lua_State* luaState);
int EDamageLights_MakeEvent_LuaBinding(lua_State* luaState);
int EDebugPrint_MakeEvent_LuaBinding(lua_State* luaState);
int EDebugScreenMessage_MakeEvent_LuaBinding(lua_State* luaState);
int EDestroyVehicle_MakeEvent_LuaBinding(lua_State* luaState);
int EDisablePursuitVehicle_MakeEvent_LuaBinding(lua_State* luaState);
int EDisableTrigger_MakeEvent_LuaBinding(lua_State* luaState);
int EDispIntroRace_MakeEvent_LuaBinding(lua_State* luaState);
int EDynamicRegion_MakeEvent_LuaBinding(lua_State* luaState);
int EEnableCollisionElement_MakeEvent_LuaBinding(lua_State* luaState);
int EEnableModeling_MakeEvent_LuaBinding(lua_State* luaState);
int EEnableTrigger_MakeEvent_LuaBinding(lua_State* luaState);
int EEndCarStop_MakeEvent_LuaBinding(lua_State* luaState);
int EEnterBin_MakeEvent_LuaBinding(lua_State* luaState);
int EEnterEngagableTrigger_MakeEvent_LuaBinding(lua_State* luaState);
int EExitEngagableTrigger_MakeEvent_LuaBinding(lua_State* luaState);
int EFadeScreenNoLoadingBarOff_MakeEvent_LuaBinding(lua_State* luaState);
int EFadeScreenNoLoadingBarOn_MakeEvent_LuaBinding(lua_State* luaState);
int EFireEventList_MakeEvent_LuaBinding(lua_State* luaState);
int EFireRandomTrigger_MakeEvent_LuaBinding(lua_State* luaState);
int EFireTriggerSpeedCondition_MakeEvent_LuaBinding(lua_State* luaState);
int EForceCarStop_MakeEvent_LuaBinding(lua_State* luaState);
int EHideObject_MakeEvent_LuaBinding(lua_State* luaState);
int EHidePart_MakeEvent_LuaBinding(lua_State* luaState);
int EHideRaceOverMessage_MakeEvent_LuaBinding(lua_State* luaState);
int EJumpToStrategyFlow_MakeEvent_LuaBinding(lua_State* luaState);
int EKillJoint_MakeEvent_LuaBinding(lua_State* luaState);
int EKillObject_MakeEvent_LuaBinding(lua_State* luaState);
int ELoadLost_MakeEvent_LuaBinding(lua_State* luaState);
int EMomentStrm_MakeEvent_LuaBinding(lua_State* luaState);
int ENISAeroDynamics_MakeEvent_LuaBinding(lua_State* luaState);
int ENISBrakelock_MakeEvent_LuaBinding(lua_State* luaState);
int ENISBurnout_MakeEvent_LuaBinding(lua_State* luaState);
int ENISCarDamageReset_MakeEvent_LuaBinding(lua_State* luaState);
int ENISCarPitch_MakeEvent_LuaBinding(lua_State* luaState);
int ENISCarRoll_MakeEvent_LuaBinding(lua_State* luaState);
int ENISCarShake_MakeEvent_LuaBinding(lua_State* luaState);
int ENISConstraint_MakeEvent_LuaBinding(lua_State* luaState);
int ENISCopCarDoors_MakeEvent_LuaBinding(lua_State* luaState);
int ENISCopLights_MakeEvent_LuaBinding(lua_State* luaState);
int ENISDetach_MakeEvent_LuaBinding(lua_State* luaState);
int ENISDetail_MakeEvent_LuaBinding(lua_State* luaState);
int ENISFakeFar_MakeEvent_LuaBinding(lua_State* luaState);
int ENISFreeze_MakeEvent_LuaBinding(lua_State* luaState);
int ENISHideCharacter_MakeEvent_LuaBinding(lua_State* luaState);
int ENISLights_MakeEvent_LuaBinding(lua_State* luaState);
int ENISMotionBlur_MakeEvent_LuaBinding(lua_State* luaState);
int ENISNeutralRev_MakeEvent_LuaBinding(lua_State* luaState);
int ENISNitro_MakeEvent_LuaBinding(lua_State* luaState);
int ENISNukeSmack_MakeEvent_LuaBinding(lua_State* luaState);
int ENISOverlayMessage_MakeEvent_LuaBinding(lua_State* luaState);
int ENISPixelate_MakeEvent_LuaBinding(lua_State* luaState);
int ENISPlayEffect_MakeEvent_LuaBinding(lua_State* luaState);
int ENISRain_MakeEvent_LuaBinding(lua_State* luaState);
int ENISReattach_MakeEvent_LuaBinding(lua_State* luaState);
int ENISRoadNoise_MakeEvent_LuaBinding(lua_State* luaState);
int ENISScreenFlash_MakeEvent_LuaBinding(lua_State* luaState);
int ENISSteering_MakeEvent_LuaBinding(lua_State* luaState);
int ENISStopEffects_MakeEvent_LuaBinding(lua_State* luaState);
int ENISTimeOfDay_MakeEvent_LuaBinding(lua_State* luaState);
int ENISVisualLook_MakeEvent_LuaBinding(lua_State* luaState);
int ENISWolrdGeometry_MakeEvent_LuaBinding(lua_State* luaState);
int ENISWorldAnimTrigger_MakeEvent_LuaBinding(lua_State* luaState);
int EPlayEndNIS_MakeEvent_LuaBinding(lua_State* L);
int EPlayObjectEffect_MakeEvent_LuaBinding(lua_State* luaState);
int EPlayRaceMovie_MakeEvent_LuaBinding(lua_State* luaState);
int EPlayRaceNIS_MakeEvent_LuaBinding(lua_State* luaState);
int EProcessAreaStimulus_MakeEvent_LuaBinding(lua_State* luaState);
int EProcessStimulus_MakeEvent_LuaBinding(lua_State* luaState);
int ERandomEventList_MakeEvent_LuaBinding(lua_State* luaState);
int ERandomExplosion_MakeEvent_LuaBinding(lua_State* luaState);
int EReloadGame_MakeEvent_LuaBinding(lua_State* L);
int EReloadHud_MakeEvent_LuaBinding(lua_State* luaState);
int EReportMilestoneAtStake_MakeEvent_LuaBinding(lua_State* luaState);
int ERequestEventInfoDialog_MakeEvent_LuaBinding(lua_State* luaState);
int EResetPlayerCar_MakeEvent_LuaBinding(lua_State* luaState);
int EResetProps_MakeEvent_LuaBinding(lua_State* luaState);
int EResetSequencer_MakeEvent_LuaBinding(lua_State* luaState);
int EResetSystem_MakeEvent_LuaBinding(lua_State* luaState);
int EScheduleEvent_MakeEvent_LuaBinding(lua_State* luaState);
int ESetCopAutoSpawnMode_MakeEvent_LuaBinding(lua_State* luaState);
int ESetPlayerCarReset_MakeEvent_LuaBinding(lua_State* luaState);
int ESetPlayerCollisionCache_MakeEvent_LuaBinding(lua_State* luaState);
int ESetSimRate_MakeEvent_LuaBinding(lua_State* luaState);
int EShockObject_MakeEvent_LuaBinding(lua_State* luaState);
int EShowMarketingScreen_MakeEvent_LuaBinding(lua_State* luaState);
int EShowMessageScreen_MakeEvent_LuaBinding(lua_State* luaState);
int EShowRaceCountdown_MakeEvent_LuaBinding(lua_State* luaState);
int EShowRaceOverMessage_MakeEvent_LuaBinding(lua_State* luaState);
int EShowSMS_MakeEvent_LuaBinding(lua_State* luaState);
int EShowTimeExtension_MakeEvent_LuaBinding(lua_State* luaState);
int ESndGameState_MakeEvent_LuaBinding(lua_State* luaState);
int ESpawnExplosion_MakeEvent_LuaBinding(lua_State* luaState);
int ESpawnFragment_MakeEvent_LuaBinding(lua_State* luaState);
int EStopObjectEffect_MakeEvent_LuaBinding(lua_State* luaState);
int EStopObjectEffects_MakeEvent_LuaBinding(lua_State* luaState);
int ETerminateMusic_MakeEvent_LuaBinding(lua_State* luaState);
int ETips_MakeEvent_LuaBinding(lua_State* luaState);
int ETriggerMomentNIS_MakeEvent_LuaBinding(lua_State* luaState);
int EWakeObject_MakeEvent_LuaBinding(lua_State* luaState);
int EWorldMapOn_MakeEvent_LuaBinding(lua_State* luaState);
void E911Call_MakeEvent_Callback(const void* staticData);
void E911Call_ResolveEvent_Callback(void* staticData,const UGroup* context);
void EAIEngineRev_MakeEvent_Callback(const void* staticData);
void EAIEngineRev_ResolveEvent_Callback(void* staticData,const UGroup* context);
void EAccelerate_MakeEvent_Callback(const void* staticData);
void EAccelerate_ResolveEvent_Callback(void* staticData,const UGroup* context);
void EAddSMS_MakeEvent_Callback(const void* staticData);
void EAddSMS_ResolveEvent_Callback(void* staticData,const UGroup* context);
void EAudioRigidBodyTest_MakeEvent_Callback(const void* staticData);
void EAudioSmackableTest_MakeEvent_Callback(const void* staticData);
void EAudioWorldTest_MakeEvent_Callback(const void* staticData);
void EAutoSave_MakeEvent_Callback(const void* staticData);
void EAutoSave_ResolveEvent_Callback(void* staticData,const UGroup* context);
void EAwardUpgrade_MakeEvent_Callback(const void* staticData);
void EBailPursuit_MakeEvent_Callback(const void* staticData);
void EBailPursuit_ResolveEvent_Callback(void* staticData,const UGroup* context);
void EBecomeAiCar_MakeEvent_Callback(const void* staticData);
void EBecomeAiCar_ResolveEvent_Callback(void* staticData,const UGroup* context);
void EBecomePlayerCar_MakeEvent_Callback(const void* staticData);
void EBecomePlayerCar_ResolveEvent_Callback(void* staticData,const UGroup* context);
void EBecomePursuitCar_MakeEvent_Callback(const void* staticData);
void EBecomePursuitCar_ResolveEvent_Callback(void* staticData,const UGroup* context);
void EBreakerStopCops_MakeEvent_Callback(const void* staticData);
void EBreakerStopCops_ResolveEvent_Callback(void* staticData,const UGroup* context);
void ECameraPhotoFinish_MakeEvent_Callback(const void* staticData);
void ECameraPhotoFinish_ResolveEvent_Callback(void* staticData,const UGroup* context);
void ECameraShake_MakeEvent_Callback(const void* staticData);
void ECameraShake_ResolveEvent_Callback(void* staticData,const UGroup* context);
void ECellCall_MakeEvent_Callback(const void* staticData);
void ECellCall_ResolveEvent_Callback(void* staticData,const UGroup* context);
void EChangeState_MakeEvent_Callback(const void* staticData);
void ECinematicMoment_MakeEvent_Callback(const void* staticData);
void ECinematicMoment_ResolveEvent_Callback(void* staticData,const UGroup* context);
void ECommitAudioAssets_MakeEvent_Callback(const void* staticData);
void ECommitRenderAssets_MakeEvent_Callback(const void* staticData);
void EDDaySpeech_MakeEvent_Callback(const void* staticData);
void EDDaySpeech_ResolveEvent_Callback(void* staticData,const UGroup* context);
void EDamageLights_MakeEvent_Callback(const void* staticData);
void EDamageLights_ResolveEvent_Callback(void* staticData,const UGroup* context);
void EDebugPrint_MakeEvent_Callback(const void* staticData);
void EDebugPrint_ResolveEvent_Callback(void* staticData,const UGroup* context);
void EDebugScreenMessage_MakeEvent_Callback(const void* staticData);
void EDebugScreenMessage_ResolveEvent_Callback(void* staticData,const UGroup* context);
void EDeliverMessage_MakeEvent_Callback(const void* staticData);
void EDestroyVehicle_MakeEvent_Callback(const void* staticData);
void EDestroyVehicle_ResolveEvent_Callback(void* staticData,const UGroup* context);
void EDisablePursuitVehicle_MakeEvent_Callback(const void* staticData);
void EDisablePursuitVehicle_ResolveEvent_Callback(void* staticData,const UGroup* context);
void EDisableTrigger_MakeEvent_Callback(const void* staticData);
void EDisableTrigger_ResolveEvent_Callback(void* staticData,const UGroup* context);
void EDispIntroRace_MakeEvent_Callback(const void* staticData);
void EDispIntroRace_ResolveEvent_Callback(void* staticData,const UGroup* context);
void EDynamicRegion_MakeEvent_Callback(const void* staticData);
void EDynamicRegion_ResolveEvent_Callback(void* staticData,const UGroup* context);
void EEnableAIPhysics_MakeEvent_Callback(const void* staticData);
void EEnableCollisionElement_MakeEvent_Callback(const void* staticData);
void EEnableCollisionElement_ResolveEvent_Callback(void* staticData,const UGroup* context);
void EEnableModeling_MakeEvent_Callback(const void* staticData);
void EEnableModeling_ResolveEvent_Callback(void* staticData,const UGroup* context);
void EEnableTrigger_MakeEvent_Callback(const void* staticData);
void EEnableTrigger_ResolveEvent_Callback(void* staticData,const UGroup* context);
void EEndCarStop_MakeEvent_Callback(const void* staticData);
void EEndCarStop_ResolveEvent_Callback(void* staticData,const UGroup* context);
void EEngineBlown_MakeEvent_Callback(const void* staticData);
void EEnterBin_MakeEvent_Callback(const void* staticData);
void EEnterBin_ResolveEvent_Callback(void* staticData,const UGroup* context);
void EEnterEngagableTrigger_MakeEvent_Callback(const void* staticData);
void EEnterEngagableTrigger_ResolveEvent_Callback(void* staticData,const UGroup* context);
void EExitEngagableTrigger_MakeEvent_Callback(const void* staticData);
void EExitEngagableTrigger_ResolveEvent_Callback(void* staticData,const UGroup* context);
void EFadeScreenNoLoadingBarOff_MakeEvent_Callback(const void* staticData);
void EFadeScreenNoLoadingBarOff_ResolveEvent_Callback(void* staticData,const UGroup* context);
void EFadeScreenNoLoadingBarOn_MakeEvent_Callback(const void* staticData);
void EFadeScreenNoLoadingBarOn_ResolveEvent_Callback(void* staticData,const UGroup* context);
void EFadeScreenOff_MakeEvent_Callback(const void* staticData);
void EFadeScreenOn_MakeEvent_Callback(const void* staticData);
void EFireEventList_MakeEvent_Callback(const void* staticData);
void EFireEventList_ResolveEvent_Callback(void* staticData,const UGroup* context);
void EFireRandomTrigger_MakeEvent_Callback(const void* staticData);
void EFireRandomTrigger_ResolveEvent_Callback(void* staticData,const UGroup* context);
void EFireTriggerSpeedCondition_MakeEvent_Callback(const void* staticData);
void EFireTriggerSpeedCondition_ResolveEvent_Callback(void* staticData,const UGroup* context);
void EForceCarStop_MakeEvent_Callback(const void* staticData);
void EForceCarStop_ResolveEvent_Callback(void* staticData,const UGroup* context);
void EGPSFinished_MakeEvent_Callback(const void* staticData);
void EGPSLost_MakeEvent_Callback(const void* staticData);
void EGTriggerInternal_MakeEvent_Callback(const void* staticData);
void EHideObject_MakeEvent_Callback(const void* staticData);
void EHideObject_ResolveEvent_Callback(void* staticData,const UGroup* context);
void EHidePart_MakeEvent_Callback(const void* staticData);
void EHidePart_ResolveEvent_Callback(void* staticData,const UGroup* context);
void EHideRaceOverMessage_MakeEvent_Callback(const void* staticData);
void EHideRaceOverMessage_ResolveEvent_Callback(void* staticData,const UGroup* context);
void EJointDetached_MakeEvent_Callback(const void* staticData);
void EJumpToStrategyFlow_MakeEvent_Callback(const void* staticData);
void EJumpToStrategyFlow_ResolveEvent_Callback(void* staticData,const UGroup* context);
void EKillJoint_MakeEvent_Callback(const void* staticData);
void EKillJoint_ResolveEvent_Callback(void* staticData,const UGroup* context);
void EKillObject_MakeEvent_Callback(const void* staticData);
void EKillObject_ResolveEvent_Callback(void* staticData,const UGroup* context);
void EKnockoutRacer_MakeEvent_Callback(const void* staticData);
void ELoadLost_MakeEvent_Callback(const void* staticData);
void ELoadLost_ResolveEvent_Callback(void* staticData,const UGroup* context);
void ELoadingScreenOff_MakeEvent_Callback(const void* staticData);
void ELoadingScreenOn_MakeEvent_Callback(const void* staticData);
void EMissShift_MakeEvent_Callback(const void* staticData);
void EMomentStrm_MakeEvent_Callback(const void* staticData);
void EMomentStrm_ResolveEvent_Callback(void* staticData,const UGroup* context);
void ENISAeroDynamics_MakeEvent_Callback(const void* staticData);
void ENISAeroDynamics_ResolveEvent_Callback(void* staticData,const UGroup* context);
void ENISBrakelock_MakeEvent_Callback(const void* staticData);
void ENISBrakelock_ResolveEvent_Callback(void* staticData,const UGroup* context);
void ENISBurnout_MakeEvent_Callback(const void* staticData);
void ENISBurnout_ResolveEvent_Callback(void* staticData,const UGroup* context);
void ENISCarDamageReset_MakeEvent_Callback(const void* staticData);
void ENISCarDamageReset_ResolveEvent_Callback(void* staticData,const UGroup* context);
void ENISCarPitch_MakeEvent_Callback(const void* staticData);
void ENISCarPitch_ResolveEvent_Callback(void* staticData,const UGroup* context);
void ENISCarRoll_MakeEvent_Callback(const void* staticData);
void ENISCarRoll_ResolveEvent_Callback(void* staticData,const UGroup* context);
void ENISCarShake_MakeEvent_Callback(const void* staticData);
void ENISCarShake_ResolveEvent_Callback(void* staticData,const UGroup* context);
void ENISConstraint_MakeEvent_Callback(const void* staticData);
void ENISConstraint_ResolveEvent_Callback(void* staticData,const UGroup* context);
void ENISCopCarDoors_MakeEvent_Callback(const void* staticData);
void ENISCopCarDoors_ResolveEvent_Callback(void* staticData,const UGroup* context);
void ENISCopLights_MakeEvent_Callback(const void* staticData);
void ENISCopLights_ResolveEvent_Callback(void* staticData,const UGroup* context);
void ENISDetach_MakeEvent_Callback(const void* staticData);
void ENISDetach_ResolveEvent_Callback(void* staticData,const UGroup* context);
void ENISDetail_MakeEvent_Callback(const void* staticData);
void ENISDetail_ResolveEvent_Callback(void* staticData,const UGroup* context);
void ENISFakeFar_MakeEvent_Callback(const void* staticData);
void ENISFakeFar_ResolveEvent_Callback(void* staticData,const UGroup* context);
void ENISFreeze_MakeEvent_Callback(const void* staticData);
void ENISFreeze_ResolveEvent_Callback(void* staticData,const UGroup* context);
void ENISHideCharacter_MakeEvent_Callback(const void* staticData);
void ENISHideCharacter_ResolveEvent_Callback(void* staticData,const UGroup* context);
void ENISLights_MakeEvent_Callback(const void* staticData);
void ENISLights_ResolveEvent_Callback(void* staticData,const UGroup* context);
void ENISMotionBlur_MakeEvent_Callback(const void* staticData);
void ENISMotionBlur_ResolveEvent_Callback(void* staticData,const UGroup* context);
void ENISNeutralRev_MakeEvent_Callback(const void* staticData);
void ENISNeutralRev_ResolveEvent_Callback(void* staticData,const UGroup* context);
void ENISNitro_MakeEvent_Callback(const void* staticData);
void ENISNitro_ResolveEvent_Callback(void* staticData,const UGroup* context);
void ENISNukeSmack_MakeEvent_Callback(const void* staticData);
void ENISNukeSmack_ResolveEvent_Callback(void* staticData,const UGroup* context);
void ENISOverlayMessage_MakeEvent_Callback(const void* staticData);
void ENISOverlayMessage_ResolveEvent_Callback(void* staticData,const UGroup* context);
void ENISPixelate_MakeEvent_Callback(const void* staticData);
void ENISPixelate_ResolveEvent_Callback(void* staticData,const UGroup* context);
void ENISPlayEffect_MakeEvent_Callback(const void* staticData);
void ENISPlayEffect_ResolveEvent_Callback(void* staticData,const UGroup* context);
void ENISRain_MakeEvent_Callback(const void* staticData);
void ENISRain_ResolveEvent_Callback(void* staticData,const UGroup* context);
void ENISReattach_MakeEvent_Callback(const void* staticData);
void ENISReattach_ResolveEvent_Callback(void* staticData,const UGroup* context);
void ENISRoadNoise_MakeEvent_Callback(const void* staticData);
void ENISRoadNoise_ResolveEvent_Callback(void* staticData,const UGroup* context);
void ENISScreenFlash_MakeEvent_Callback(const void* staticData);
void ENISScreenFlash_ResolveEvent_Callback(void* staticData,const UGroup* context);
void ENISSteering_MakeEvent_Callback(const void* staticData);
void ENISSteering_ResolveEvent_Callback(void* staticData,const UGroup* context);
void ENISStopEffects_MakeEvent_Callback(const void* staticData);
void ENISStopEffects_ResolveEvent_Callback(void* staticData,const UGroup* context);
void ENISTimeOfDay_MakeEvent_Callback(const void* staticData);
void ENISTimeOfDay_ResolveEvent_Callback(void* staticData,const UGroup* context);
void ENISVisualLook_MakeEvent_Callback(const void* staticData);
void ENISVisualLook_ResolveEvent_Callback(void* staticData,const UGroup* context);
void ENISWolrdGeometry_MakeEvent_Callback(const void* staticData);
void ENISWolrdGeometry_ResolveEvent_Callback(void* staticData,const UGroup* context);
void ENISWorldAnimTrigger_MakeEvent_Callback(const void* staticData);
void ENISWorldAnimTrigger_ResolveEvent_Callback(void* staticData,const UGroup* context);
void EPause_MakeEvent_Callback(const void* staticData);
void EPerfectLaunch_MakeEvent_Callback(const void* staticData);
void EPerfectShift_MakeEvent_Callback(const void* staticData);
void EPlayEndNIS_MakeEvent_Callback(const void* staticData);
void EPlayEndNIS_ResolveEvent_Callback(void* staticData,const UGroup* context);
void EPlayObjectEffect_MakeEvent_Callback(const void* staticData);
void EPlayObjectEffect_ResolveEvent_Callback(void* staticData,const UGroup* context);
void EPlayRaceMovie_MakeEvent_Callback(const void* staticData);
void EPlayRaceMovie_ResolveEvent_Callback(void* staticData,const UGroup* context);
void EPlayRaceNIS_MakeEvent_Callback(const void* staticData);
void EPlayRaceNIS_ResolveEvent_Callback(void* staticData,const UGroup* context);
void EPlayerAirborne_MakeEvent_Callback(const void* staticData);
void EPlayerShift_MakeEvent_Callback(const void* staticData);
void EPlayerTriggeredNOS_MakeEvent_Callback(const void* staticData);
void EProcessAreaStimulus_MakeEvent_Callback(const void* staticData);
void EProcessAreaStimulus_ResolveEvent_Callback(void* staticData,const UGroup* context);
void EProcessStimulus_MakeEvent_Callback(const void* staticData);
void EProcessStimulus_ResolveEvent_Callback(void* staticData,const UGroup* context);
void EPursuitBreaker_MakeEvent_Callback(const void* staticData);
void EQuitDemo_MakeEvent_Callback(const void* staticData);
void EQuitToFE_MakeEvent_Callback(const void* staticData);
void ERaceSheetOff_MakeEvent_Callback(const void* staticData);
void ERaceSheetOn_MakeEvent_Callback(const void* staticData);
void ERandomEventList_MakeEvent_Callback(const void* staticData);
void ERandomEventList_ResolveEvent_Callback(void* staticData,const UGroup* context);
void ERandomExplosion_MakeEvent_Callback(const void* staticData);
void ERandomExplosion_ResolveEvent_Callback(void* staticData,const UGroup* context);
void EReloadGame_MakeEvent_Callback(const void* staticData);
void EReloadGame_ResolveEvent_Callback(void* staticData,const UGroup* context);
void EReloadHud_MakeEvent_Callback(const void* staticData);
void EReloadHud_ResolveEvent_Callback(void* staticData,const UGroup* context);
void EReportInfraction_MakeEvent_Callback(const void* staticData);
void EReportMilestoneAtStake_MakeEvent_Callback(const void* staticData);
void EReportMilestoneAtStake_ResolveEvent_Callback(void* staticData,const UGroup* context);
void ERequestEventInfoDialog_MakeEvent_Callback(const void* staticData);
void ERequestEventInfoDialog_ResolveEvent_Callback(void* staticData,const UGroup* context);
void EResetPlayerCar_MakeEvent_Callback(const void* staticData);
void EResetPlayerCar_ResolveEvent_Callback(void* staticData,const UGroup* context);
void EResetProps_MakeEvent_Callback(const void* staticData);
void EResetProps_ResolveEvent_Callback(void* staticData,const UGroup* context);
void EResetSequencer_MakeEvent_Callback(const void* staticData);
void EResetSequencer_ResolveEvent_Callback(void* staticData,const UGroup* context);
void EResetSystem_MakeEvent_Callback(const void* staticData);
void EResetSystem_ResolveEvent_Callback(void* staticData,const UGroup* context);
void ERestartRace_MakeEvent_Callback(const void* staticData);
void EScheduleEventUpdate_MakeEvent_Callback(const void* staticData);
void EScheduleEvent_MakeEvent_Callback(const void* staticData);
void EScheduleEvent_ResolveEvent_Callback(void* staticData,const UGroup* context);
void ESetCopAutoSpawnMode_MakeEvent_Callback(const void* staticData);
void ESetCopAutoSpawnMode_ResolveEvent_Callback(void* staticData,const UGroup* context);
void ESetPlayerCarReset_MakeEvent_Callback(const void* staticData);
void ESetPlayerCarReset_ResolveEvent_Callback(void* staticData,const UGroup* context);
void ESetPlayerCollisionCache_MakeEvent_Callback(const void* staticData);
void ESetPlayerCollisionCache_ResolveEvent_Callback(void* staticData,const UGroup* context);
void ESetSimRate_MakeEvent_Callback(const void* staticData);
void ESetSimRate_ResolveEvent_Callback(void* staticData,const UGroup* context);
void EShockObject_MakeEvent_Callback(const void* staticData);
void EShockObject_ResolveEvent_Callback(void* staticData,const UGroup* context);
void EShowMarketingScreen_MakeEvent_Callback(const void* staticData);
void EShowMarketingScreen_ResolveEvent_Callback(void* staticData,const UGroup* context);
void EShowMessageScreen_MakeEvent_Callback(const void* staticData);
void EShowMessageScreen_ResolveEvent_Callback(void* staticData,const UGroup* context);
void EShowMilestones_MakeEvent_Callback(const void* staticData);
void EShowRaceCountdown_MakeEvent_Callback(const void* staticData);
void EShowRaceCountdown_ResolveEvent_Callback(void* staticData,const UGroup* context);
void EShowRaceOverMessage_MakeEvent_Callback(const void* staticData);
void EShowRaceOverMessage_ResolveEvent_Callback(void* staticData,const UGroup* context);
void EShowResults_MakeEvent_Callback(const void* staticData);
void EShowSMS_MakeEvent_Callback(const void* staticData);
void EShowSMS_ResolveEvent_Callback(void* staticData,const UGroup* context);
void EShowTimeExtension_MakeEvent_Callback(const void* staticData);
void EShowTimeExtension_ResolveEvent_Callback(void* staticData,const UGroup* context);
void ESimulate_MakeEvent_Callback(const void* staticData);
void ESndGameState_MakeEvent_Callback(const void* staticData);
void ESndGameState_ResolveEvent_Callback(void* staticData,const UGroup* context);
void ESpawnExplosion_MakeEvent_Callback(const void* staticData);
void ESpawnExplosion_ResolveEvent_Callback(void* staticData,const UGroup* context);
void ESpawnFragment_MakeEvent_Callback(const void* staticData);
void ESpawnFragment_ResolveEvent_Callback(void* staticData,const UGroup* context);
void ESpawnSmackable_MakeEvent_Callback(const void* staticData);
void EStopObjectEffect_MakeEvent_Callback(const void* staticData);
void EStopObjectEffect_ResolveEvent_Callback(void* staticData,const UGroup* context);
void EStopObjectEffects_MakeEvent_Callback(const void* staticData);
void EStopObjectEffects_ResolveEvent_Callback(void* staticData,const UGroup* context);
void ETerminateMusic_MakeEvent_Callback(const void* staticData);
void ETerminateMusic_ResolveEvent_Callback(void* staticData,const UGroup* context);
void ETips_MakeEvent_Callback(const void* staticData);
void ETips_ResolveEvent_Callback(void* staticData,const UGroup* context);
void ETireBlown_MakeEvent_Callback(const void* staticData);
void ETirePunctured_MakeEvent_Callback(const void* staticData);
void ETriggerMomentNIS_MakeEvent_Callback(const void* staticData);
void ETriggerMomentNIS_ResolveEvent_Callback(void* staticData,const UGroup* context);
void ETuneVehicle_MakeEvent_Callback(const void* staticData);
void EUnPause_MakeEvent_Callback(const void* staticData);
void EVehicleDestroyed_MakeEvent_Callback(const void* staticData);
void EVehicleReset_MakeEvent_Callback(const void* staticData);
void EWakeObject_MakeEvent_Callback(const void* staticData);
void EWakeObject_ResolveEvent_Callback(void* staticData,const UGroup* context);
void EWorldMapOff_MakeEvent_Callback(const void* staticData);
void EWorldMapOn_MakeEvent_Callback(const void* staticData);
void EWorldMapOn_ResolveEvent_Callback(void* staticData,const UGroup* context);

__declspec(selectany) const unsigned int gEventKeyOrderTable[161]={
    EVENT_KEY_E_SCHEDULE_EVENT,
    EVENT_KEY_E_FADE_SCREEN_ON,
    EVENT_KEY_ENIS_STOP_EFFECTS,
    EVENT_KEY_E_AUTO_SAVE,
    EVENT_KEY_E_PROCESS_AREA_STIMULUS,
    EVENT_KEY_E_RESET_SEQUENCER,
    EVENT_KEY_E_TIRE_BLOWN,
    EVENT_KEY_E_RESET_PLAYER_CAR,
    EVENT_KEY_EGPS_LOST,
    EVENT_KEY_ENIS_BURNOUT,
    EVENT_KEY_ENIS_FREEZE,
    EVENT_KEY_E_WORLD_MAP_ON,
    EVENT_KEY_E_RACE_SHEET_ON,
    EVENT_KEY_E_SHOW_TIME_EXTENSION,
    EVENT_KEY_E_PLAY_RACE_MOVIE,
    EVENT_KEY_E_DISABLE_PURSUIT_VEHICLE,
    EVENT_KEY_ENIS_DETACH,
    EVENT_KEY_E_KILL_JOINT,
    EVENT_KEY_E_PLAY_END_NIS,
    EVENT_KEY_E_ENABLE_TRIGGER,
    EVENT_KEY_ENIS_STEERING,
    EVENT_KEY_E_END_CAR_STOP,
    EVENT_KEY_E_JOINT_DETACHED,
    EVENT_KEY_E_JUMP_TO_STRATEGY_FLOW,
    EVENT_KEY_ENIS_CAR_DAMAGE_RESET,
    EVENT_KEY_ED_DAY_SPEECH,
    EVENT_KEY_ENIS_ROAD_NOISE,
    EVENT_KEY_E_STOP_OBJECT_EFFECTS,
    EVENT_KEY_E_CAMERA_SHAKE,
    EVENT_KEY_E_MOMENT_STRM,
    EVENT_KEY_E_EXIT_ENGAGABLE_TRIGGER,
    EVENT_KEY_E_SET_PLAYER_CAR_RESET,
    EVENT_KEY_E_UN_PAUSE,
    EVENT_KEY_E_CAMERA_PHOTO_FINISH,
    EVENT_KEY_E_LOADING_SCREEN_ON,
    EVENT_KEY_E_SPAWN_EXPLOSION,
    EVENT_KEY_ENIS_COP_CAR_DOORS,
    EVENT_KEY_ENIS_FAKE_FAR,
    EVENT_KEY_ENIS_HIDE_CHARACTER,
    EVENT_KEY_E_BAIL_PURSUIT,
    EVENT_KEY_E_SHOW_MILESTONES,
    EVENT_KEY_EGPS_FINISHED,
    EVENT_KEY_ENIS_DETAIL,
    EVENT_KEY_E_FADE_SCREEN_OFF,
    EVENT_KEY_E_ENABLE_COLLISION_ELEMENT,
    EVENT_KEY_ENIS_COP_LIGHTS,
    EVENT_KEY_ENIS_PIXELATE,
    EVENT_KEY_E911_CALL,
    EVENT_KEY_E_AUDIO_SMACKABLE_TEST,
    EVENT_KEY_E_QUIT_TO_FE,
    EVENT_KEY_ENIS_BRAKELOCK,
    EVENT_KEY_E_HIDE_RACE_OVER_MESSAGE,
    EVENT_KEY_E_DYNAMIC_REGION,
    EVENT_KEY_E_TIRE_PUNCTURED,
    EVENT_KEY_E_RANDOM_EVENT_LIST,
    WORLD_EVENT_KEY_EG_TRIGGER_INTERNAL,
    EVENT_KEY_ENIS_REATTACH,
    EVENT_KEY_E_BREAKER_STOP_COPS,
    EVENT_KEY_E_REQUEST_EVENT_INFO_DIALOG,
    WORLD_EVENT_KEY_E_SPAWN_SMACKABLE,
    EVENT_KEY_E_FIRE_RANDOM_TRIGGER,
    EVENT_KEY_ENIS_TIME_OF_DAY,
    EVENT_KEY_ENIS_CAR_SHAKE,
    EVENT_KEY_E_FORCE_CAR_STOP,
    EVENT_KEY_E_BECOME_AI_CAR,
    EVENT_KEY_E_TUNE_VEHICLE,
    EVENT_KEY_E_ACCELERATE,
    EVENT_KEY_E_SHOW_RACE_OVER_MESSAGE,
    EVENT_KEY_ENIS_CONSTRAINT,
    EVENT_KEY_E_QUIT_DEMO,
    EVENT_KEY_E_ENABLE_MODELING,
    EVENT_KEY_E_RESTART_RACE,
    EVENT_KEY_E_STOP_OBJECT_EFFECT,
    EVENT_KEY_E_LOADING_SCREEN_OFF,
    EVENT_KEY_E_RELOAD_HUD,
    EVENT_KEY_E_PURSUIT_BREAKER,
    EVENT_KEY_E_RESET_SYSTEM,
    EVENT_KEY_ENIS_WOLRD_GEOMETRY,
    EVENT_KEY_ENIS_PLAY_EFFECT,
    EVENT_KEY_E_SET_SIM_RATE,
    EVENT_KEY_E_COLLISION,
    EVENT_KEY_E_PLAY_RACE_NIS,
    EVENT_KEY_ENIS_RAIN,
    EVENT_KEY_EAI_ENGINE_REV,
    EVENT_KEY_E_RELOAD_GAME,
    EVENT_KEY_E_PERFECT_LAUNCH,
    EVENT_KEY_E_SND_GAME_STATE,
    EVENT_KEY_E_PERFECT_SHIFT,
    EVENT_KEY_E_FADE_SCREEN_NO_LOADING_BAR_OFF,
    EVENT_KEY_E_CINEMATIC_MOMENT,
    EVENT_KEY_E_TRIGGER_MOMENT_NIS,
    EVENT_KEY_E_SET_COP_AUTO_SPAWN_MODE,
    EVENT_KEY_E_AWARD_UPGRADE,
    EVENT_KEY_E_SHOW_SMS,
    EVENT_KEY_E_CHANGE_STATE,
    EVENT_KEY_E_CELL_CALL,
    EVENT_KEY_E_RESET_PROPS,
    EVENT_KEY_ENIS_AERO_DYNAMICS,
    EVENT_KEY_E_WAKE_OBJECT,
    EVENT_KEY_E_ENABLE_AI_PHYSICS,
    EVENT_KEY_E_ADD_SMS,
    EVENT_KEY_ENIS_SCREEN_FLASH,
    EVENT_KEY_ENIS_CAR_PITCH,
    EVENT_KEY_E_FIRE_EVENT_LIST,
    EVENT_KEY_E_LOAD_LOST,
    EVENT_KEY_ENIS_NUKE_SMACK,
    EVENT_KEY_E_TERMINATE_MUSIC,
    EVENT_KEY_E_ENGINE_BLOWN,
    EVENT_KEY_E_PAUSE,
    EVENT_KEY_E_BECOME_PLAYER_CAR,
    EVENT_KEY_E_KILL_OBJECT,
    EVENT_KEY_E_PLAY_OBJECT_EFFECT,
    EVENT_KEY_E_DISP_INTRO_RACE,
    EVENT_KEY_E_SCHEDULE_EVENT_UPDATE,
    EVENT_KEY_E_FADE_SCREEN_NO_LOADING_BAR_ON,
    EVENT_KEY_E_SHOCK_OBJECT,
    EVENT_KEY_E_SHOW_MESSAGE_SCREEN,
    EVENT_KEY_E_REPORT_INFRACTION,
    EVENT_KEY_E_PROCESS_STIMULUS,
    EVENT_KEY_ENIS_NITRO,
    EVENT_KEY_E_HIDE_PART,
    EVENT_KEY_E_DEBUG_PRINT,
    EVENT_KEY_E_AUDIO_WORLD_TEST,
    EVENT_KEY_E_DESTROY_VEHICLE,
    EVENT_KEY_E_MISS_SHIFT,
    EVENT_KEY_E_DISABLE_TRIGGER,
    EVENT_KEY_ENIS_MOTION_BLUR,
    EVENT_KEY_ENIS_NEUTRAL_REV,
    EVENT_KEY_E_PLAYER_TRIGGERED_NOS,
    EVENT_KEY_E_HIDE_OBJECT,
    EVENT_KEY_E_VEHICLE_DESTROYED,
    EVENT_KEY_E_RANDOM_EXPLOSION,
    EVENT_KEY_E_AUDIO_RIGID_BODY_TEST,
    EVENT_KEY_E_DEBUG_SCREEN_MESSAGE,
    EVENT_KEY_E_ENTER_ENGAGABLE_TRIGGER,
    EVENT_KEY_E_SET_PLAYER_COLLISION_CACHE,
    EVENT_KEY_E_RACE_SHEET_OFF,
    EVENT_KEY_E_COMMIT_RENDER_ASSETS,
    EVENT_KEY_E_SPAWN_FRAGMENT,
    EVENT_KEY_E_VEHICLE_RESET,
    EVENT_KEY_E_DELIVER_MESSAGE,
    EVENT_KEY_E_ENTER_BIN,
    EVENT_KEY_E_COMMIT_AUDIO_ASSETS,
    EVENT_KEY_ENIS_CAR_ROLL,
    EVENT_KEY_E_SHOW_MARKETING_SCREEN,
    EVENT_KEY_E_REPORT_MILESTONE_AT_STAKE,
    EVENT_KEY_E_FIRE_TRIGGER_SPEED_CONDITION,
    EVENT_KEY_ENIS_OVERLAY_MESSAGE,
    EVENT_KEY_E_BECOME_PURSUIT_CAR,
    EVENT_KEY_ENIS_VISUAL_LOOK,
    EVENT_KEY_E_PLAYER_SHIFT,
    EVENT_KEY_E_TIPS,
    EVENT_KEY_E_WORLD_MAP_OFF,
    EVENT_KEY_E_SHOW_RACE_COUNTDOWN,
    EVENT_KEY_E_KNOCKOUT_RACER,
    EVENT_KEY_E_DAMAGE_LIGHTS,
    WORLD_EVENT_KEY_E_SIMULATE,
    EVENT_KEY_E_PLAYER_AIRBORNE,
    EVENT_KEY_ENIS_LIGHTS,
    EVENT_KEY_E_SHOW_RESULTS,
    EVENT_KEY_ENIS_WORLD_ANIM_TRIGGER
};

void (*gMakeEventCallbacks[161])(const void*)={
    EScheduleEvent_MakeEvent_Callback,
    EFadeScreenOn_MakeEvent_Callback,
    ENISStopEffects_MakeEvent_Callback,
    EAutoSave_MakeEvent_Callback,
    EProcessAreaStimulus_MakeEvent_Callback,
    EResetSequencer_MakeEvent_Callback,
    ETireBlown_MakeEvent_Callback,
    EResetPlayerCar_MakeEvent_Callback,
    EGPSLost_MakeEvent_Callback,
    ENISBurnout_MakeEvent_Callback,
    ENISFreeze_MakeEvent_Callback,
    EWorldMapOn_MakeEvent_Callback,
    ERaceSheetOn_MakeEvent_Callback,
    EShowTimeExtension_MakeEvent_Callback,
    EPlayRaceMovie_MakeEvent_Callback,
    EDisablePursuitVehicle_MakeEvent_Callback,
    ENISDetach_MakeEvent_Callback,
    EKillJoint_MakeEvent_Callback,
    EPlayEndNIS_MakeEvent_Callback,
    EEnableTrigger_MakeEvent_Callback,
    ENISSteering_MakeEvent_Callback,
    EEndCarStop_MakeEvent_Callback,
    EJointDetached_MakeEvent_Callback,
    EJumpToStrategyFlow_MakeEvent_Callback,
    ENISCarDamageReset_MakeEvent_Callback,
    EDDaySpeech_MakeEvent_Callback,
    ENISRoadNoise_MakeEvent_Callback,
    EStopObjectEffects_MakeEvent_Callback,
    ECameraShake_MakeEvent_Callback,
    EMomentStrm_MakeEvent_Callback,
    EExitEngagableTrigger_MakeEvent_Callback,
    ESetPlayerCarReset_MakeEvent_Callback,
    EUnPause_MakeEvent_Callback,
    ECameraPhotoFinish_MakeEvent_Callback,
    ELoadingScreenOn_MakeEvent_Callback,
    ESpawnExplosion_MakeEvent_Callback,
    ENISCopCarDoors_MakeEvent_Callback,
    ENISFakeFar_MakeEvent_Callback,
    ENISHideCharacter_MakeEvent_Callback,
    EBailPursuit_MakeEvent_Callback,
    EShowMilestones_MakeEvent_Callback,
    EGPSFinished_MakeEvent_Callback,
    ENISDetail_MakeEvent_Callback,
    EFadeScreenOff_MakeEvent_Callback,
    EEnableCollisionElement_MakeEvent_Callback,
    ENISCopLights_MakeEvent_Callback,
    ENISPixelate_MakeEvent_Callback,
    E911Call_MakeEvent_Callback,
    EAudioSmackableTest_MakeEvent_Callback,
    EQuitToFE_MakeEvent_Callback,
    ENISBrakelock_MakeEvent_Callback,
    EHideRaceOverMessage_MakeEvent_Callback,
    EDynamicRegion_MakeEvent_Callback,
    ETirePunctured_MakeEvent_Callback,
    ERandomEventList_MakeEvent_Callback,
    EGTriggerInternal_MakeEvent_Callback,
    ENISReattach_MakeEvent_Callback,
    EBreakerStopCops_MakeEvent_Callback,
    ERequestEventInfoDialog_MakeEvent_Callback,
    ESpawnSmackable_MakeEvent_Callback,
    EFireRandomTrigger_MakeEvent_Callback,
    ENISTimeOfDay_MakeEvent_Callback,
    ENISCarShake_MakeEvent_Callback,
    EForceCarStop_MakeEvent_Callback,
    EBecomeAiCar_MakeEvent_Callback,
    ETuneVehicle_MakeEvent_Callback,
    EAccelerate_MakeEvent_Callback,
    EShowRaceOverMessage_MakeEvent_Callback,
    ENISConstraint_MakeEvent_Callback,
    EQuitDemo_MakeEvent_Callback,
    EEnableModeling_MakeEvent_Callback,
    ERestartRace_MakeEvent_Callback,
    EStopObjectEffect_MakeEvent_Callback,
    ELoadingScreenOff_MakeEvent_Callback,
    EReloadHud_MakeEvent_Callback,
    EPursuitBreaker_MakeEvent_Callback,
    EResetSystem_MakeEvent_Callback,
    ENISWolrdGeometry_MakeEvent_Callback,
    ENISPlayEffect_MakeEvent_Callback,
    ESetSimRate_MakeEvent_Callback,
    0,
    EPlayRaceNIS_MakeEvent_Callback,
    ENISRain_MakeEvent_Callback,
    EAIEngineRev_MakeEvent_Callback,
    EReloadGame_MakeEvent_Callback,
    EPerfectLaunch_MakeEvent_Callback,
    ESndGameState_MakeEvent_Callback,
    EPerfectShift_MakeEvent_Callback,
    EFadeScreenNoLoadingBarOff_MakeEvent_Callback,
    ECinematicMoment_MakeEvent_Callback,
    ETriggerMomentNIS_MakeEvent_Callback,
    ESetCopAutoSpawnMode_MakeEvent_Callback,
    EAwardUpgrade_MakeEvent_Callback,
    EShowSMS_MakeEvent_Callback,
    EChangeState_MakeEvent_Callback,
    ECellCall_MakeEvent_Callback,
    EResetProps_MakeEvent_Callback,
    ENISAeroDynamics_MakeEvent_Callback,
    EWakeObject_MakeEvent_Callback,
    EEnableAIPhysics_MakeEvent_Callback,
    EAddSMS_MakeEvent_Callback,
    ENISScreenFlash_MakeEvent_Callback,
    ENISCarPitch_MakeEvent_Callback,
    EFireEventList_MakeEvent_Callback,
    ELoadLost_MakeEvent_Callback,
    ENISNukeSmack_MakeEvent_Callback,
    ETerminateMusic_MakeEvent_Callback,
    EEngineBlown_MakeEvent_Callback,
    EPause_MakeEvent_Callback,
    EBecomePlayerCar_MakeEvent_Callback,
    EKillObject_MakeEvent_Callback,
    EPlayObjectEffect_MakeEvent_Callback,
    EDispIntroRace_MakeEvent_Callback,
    EScheduleEventUpdate_MakeEvent_Callback,
    EFadeScreenNoLoadingBarOn_MakeEvent_Callback,
    EShockObject_MakeEvent_Callback,
    EShowMessageScreen_MakeEvent_Callback,
    EReportInfraction_MakeEvent_Callback,
    EProcessStimulus_MakeEvent_Callback,
    ENISNitro_MakeEvent_Callback,
    EHidePart_MakeEvent_Callback,
    EDebugPrint_MakeEvent_Callback,
    EAudioWorldTest_MakeEvent_Callback,
    EDestroyVehicle_MakeEvent_Callback,
    EMissShift_MakeEvent_Callback,
    EDisableTrigger_MakeEvent_Callback,
    ENISMotionBlur_MakeEvent_Callback,
    ENISNeutralRev_MakeEvent_Callback,
    EPlayerTriggeredNOS_MakeEvent_Callback,
    EHideObject_MakeEvent_Callback,
    EVehicleDestroyed_MakeEvent_Callback,
    ERandomExplosion_MakeEvent_Callback,
    EAudioRigidBodyTest_MakeEvent_Callback,
    EDebugScreenMessage_MakeEvent_Callback,
    EEnterEngagableTrigger_MakeEvent_Callback,
    ESetPlayerCollisionCache_MakeEvent_Callback,
    ERaceSheetOff_MakeEvent_Callback,
    ECommitRenderAssets_MakeEvent_Callback,
    ESpawnFragment_MakeEvent_Callback,
    EVehicleReset_MakeEvent_Callback,
    EDeliverMessage_MakeEvent_Callback,
    EEnterBin_MakeEvent_Callback,
    ECommitAudioAssets_MakeEvent_Callback,
    ENISCarRoll_MakeEvent_Callback,
    EShowMarketingScreen_MakeEvent_Callback,
    EReportMilestoneAtStake_MakeEvent_Callback,
    EFireTriggerSpeedCondition_MakeEvent_Callback,
    ENISOverlayMessage_MakeEvent_Callback,
    EBecomePursuitCar_MakeEvent_Callback,
    ENISVisualLook_MakeEvent_Callback,
    EPlayerShift_MakeEvent_Callback,
    ETips_MakeEvent_Callback,
    EWorldMapOff_MakeEvent_Callback,
    EShowRaceCountdown_MakeEvent_Callback,
    EKnockoutRacer_MakeEvent_Callback,
    EDamageLights_MakeEvent_Callback,
    ESimulate_MakeEvent_Callback,
    EPlayerAirborne_MakeEvent_Callback,
    ENISLights_MakeEvent_Callback,
    EShowResults_MakeEvent_Callback,
    ENISWorldAnimTrigger_MakeEvent_Callback
};

void (*gResolveEventCallbacks[161])(void*,const UGroup*)={
    EScheduleEvent_ResolveEvent_Callback,
    0,
    ENISStopEffects_ResolveEvent_Callback,
    EAutoSave_ResolveEvent_Callback,
    EProcessAreaStimulus_ResolveEvent_Callback,
    EResetSequencer_ResolveEvent_Callback,
    0,
    EResetPlayerCar_ResolveEvent_Callback,
    0,
    ENISBurnout_ResolveEvent_Callback,
    ENISFreeze_ResolveEvent_Callback,
    EWorldMapOn_ResolveEvent_Callback,
    0,
    EShowTimeExtension_ResolveEvent_Callback,
    EPlayRaceMovie_ResolveEvent_Callback,
    EDisablePursuitVehicle_ResolveEvent_Callback,
    ENISDetach_ResolveEvent_Callback,
    EKillJoint_ResolveEvent_Callback,
    EPlayEndNIS_ResolveEvent_Callback,
    EEnableTrigger_ResolveEvent_Callback,
    ENISSteering_ResolveEvent_Callback,
    EEndCarStop_ResolveEvent_Callback,
    0,
    EJumpToStrategyFlow_ResolveEvent_Callback,
    ENISCarDamageReset_ResolveEvent_Callback,
    EDDaySpeech_ResolveEvent_Callback,
    ENISRoadNoise_ResolveEvent_Callback,
    EStopObjectEffects_ResolveEvent_Callback,
    ECameraShake_ResolveEvent_Callback,
    EMomentStrm_ResolveEvent_Callback,
    EExitEngagableTrigger_ResolveEvent_Callback,
    ESetPlayerCarReset_ResolveEvent_Callback,
    0,
    ECameraPhotoFinish_ResolveEvent_Callback,
    0,
    ESpawnExplosion_ResolveEvent_Callback,
    ENISCopCarDoors_ResolveEvent_Callback,
    ENISFakeFar_ResolveEvent_Callback,
    ENISHideCharacter_ResolveEvent_Callback,
    EBailPursuit_ResolveEvent_Callback,
    0,
    0,
    ENISDetail_ResolveEvent_Callback,
    0,
    EEnableCollisionElement_ResolveEvent_Callback,
    ENISCopLights_ResolveEvent_Callback,
    ENISPixelate_ResolveEvent_Callback,
    E911Call_ResolveEvent_Callback,
    0,
    0,
    ENISBrakelock_ResolveEvent_Callback,
    EHideRaceOverMessage_ResolveEvent_Callback,
    EDynamicRegion_ResolveEvent_Callback,
    0,
    ERandomEventList_ResolveEvent_Callback,
    0,
    ENISReattach_ResolveEvent_Callback,
    EBreakerStopCops_ResolveEvent_Callback,
    ERequestEventInfoDialog_ResolveEvent_Callback,
    0,
    EFireRandomTrigger_ResolveEvent_Callback,
    ENISTimeOfDay_ResolveEvent_Callback,
    ENISCarShake_ResolveEvent_Callback,
    EForceCarStop_ResolveEvent_Callback,
    EBecomeAiCar_ResolveEvent_Callback,
    0,
    EAccelerate_ResolveEvent_Callback,
    EShowRaceOverMessage_ResolveEvent_Callback,
    ENISConstraint_ResolveEvent_Callback,
    0,
    EEnableModeling_ResolveEvent_Callback,
    0,
    EStopObjectEffect_ResolveEvent_Callback,
    0,
    EReloadHud_ResolveEvent_Callback,
    0,
    EResetSystem_ResolveEvent_Callback,
    ENISWolrdGeometry_ResolveEvent_Callback,
    ENISPlayEffect_ResolveEvent_Callback,
    ESetSimRate_ResolveEvent_Callback,
    0,
    EPlayRaceNIS_ResolveEvent_Callback,
    ENISRain_ResolveEvent_Callback,
    EAIEngineRev_ResolveEvent_Callback,
    EReloadGame_ResolveEvent_Callback,
    0,
    ESndGameState_ResolveEvent_Callback,
    0,
    EFadeScreenNoLoadingBarOff_ResolveEvent_Callback,
    ECinematicMoment_ResolveEvent_Callback,
    ETriggerMomentNIS_ResolveEvent_Callback,
    ESetCopAutoSpawnMode_ResolveEvent_Callback,
    0,
    EShowSMS_ResolveEvent_Callback,
    0,
    ECellCall_ResolveEvent_Callback,
    EResetProps_ResolveEvent_Callback,
    ENISAeroDynamics_ResolveEvent_Callback,
    EWakeObject_ResolveEvent_Callback,
    0,
    EAddSMS_ResolveEvent_Callback,
    ENISScreenFlash_ResolveEvent_Callback,
    ENISCarPitch_ResolveEvent_Callback,
    EFireEventList_ResolveEvent_Callback,
    ELoadLost_ResolveEvent_Callback,
    ENISNukeSmack_ResolveEvent_Callback,
    ETerminateMusic_ResolveEvent_Callback,
    0,
    0,
    EBecomePlayerCar_ResolveEvent_Callback,
    EKillObject_ResolveEvent_Callback,
    EPlayObjectEffect_ResolveEvent_Callback,
    EDispIntroRace_ResolveEvent_Callback,
    0,
    EFadeScreenNoLoadingBarOn_ResolveEvent_Callback,
    EShockObject_ResolveEvent_Callback,
    EShowMessageScreen_ResolveEvent_Callback,
    0,
    EProcessStimulus_ResolveEvent_Callback,
    ENISNitro_ResolveEvent_Callback,
    EHidePart_ResolveEvent_Callback,
    EDebugPrint_ResolveEvent_Callback,
    0,
    EDestroyVehicle_ResolveEvent_Callback,
    0,
    EDisableTrigger_ResolveEvent_Callback,
    ENISMotionBlur_ResolveEvent_Callback,
    ENISNeutralRev_ResolveEvent_Callback,
    0,
    EHideObject_ResolveEvent_Callback,
    0,
    ERandomExplosion_ResolveEvent_Callback,
    0,
    EDebugScreenMessage_ResolveEvent_Callback,
    EEnterEngagableTrigger_ResolveEvent_Callback,
    ESetPlayerCollisionCache_ResolveEvent_Callback,
    0,
    0,
    ESpawnFragment_ResolveEvent_Callback,
    0,
    0,
    EEnterBin_ResolveEvent_Callback,
    0,
    ENISCarRoll_ResolveEvent_Callback,
    EShowMarketingScreen_ResolveEvent_Callback,
    EReportMilestoneAtStake_ResolveEvent_Callback,
    EFireTriggerSpeedCondition_ResolveEvent_Callback,
    ENISOverlayMessage_ResolveEvent_Callback,
    EBecomePursuitCar_ResolveEvent_Callback,
    ENISVisualLook_ResolveEvent_Callback,
    0,
    ETips_ResolveEvent_Callback,
    0,
    EShowRaceCountdown_ResolveEvent_Callback,
    0,
    EDamageLights_ResolveEvent_Callback,
    0,
    0,
    ENISLights_ResolveEvent_Callback,
    0,
    ENISWorldAnimTrigger_ResolveEvent_Callback
};

int (*gEventLuaBindings[161])(lua_State*)={
    EScheduleEvent_MakeEvent_LuaBinding,
    0,
    ENISStopEffects_MakeEvent_LuaBinding,
    EAutoSave_MakeEvent_LuaBinding,
    EProcessAreaStimulus_MakeEvent_LuaBinding,
    EResetSequencer_MakeEvent_LuaBinding,
    0,
    EResetPlayerCar_MakeEvent_LuaBinding,
    0,
    ENISBurnout_MakeEvent_LuaBinding,
    ENISFreeze_MakeEvent_LuaBinding,
    EWorldMapOn_MakeEvent_LuaBinding,
    0,
    EShowTimeExtension_MakeEvent_LuaBinding,
    EPlayRaceMovie_MakeEvent_LuaBinding,
    EDisablePursuitVehicle_MakeEvent_LuaBinding,
    ENISDetach_MakeEvent_LuaBinding,
    EKillJoint_MakeEvent_LuaBinding,
    EPlayEndNIS_MakeEvent_LuaBinding,
    EEnableTrigger_MakeEvent_LuaBinding,
    ENISSteering_MakeEvent_LuaBinding,
    EEndCarStop_MakeEvent_LuaBinding,
    0,
    EJumpToStrategyFlow_MakeEvent_LuaBinding,
    ENISCarDamageReset_MakeEvent_LuaBinding,
    EDDaySpeech_MakeEvent_LuaBinding,
    ENISRoadNoise_MakeEvent_LuaBinding,
    EStopObjectEffects_MakeEvent_LuaBinding,
    ECameraShake_MakeEvent_LuaBinding,
    EMomentStrm_MakeEvent_LuaBinding,
    EExitEngagableTrigger_MakeEvent_LuaBinding,
    ESetPlayerCarReset_MakeEvent_LuaBinding,
    0,
    ECameraPhotoFinish_MakeEvent_LuaBinding,
    0,
    ESpawnExplosion_MakeEvent_LuaBinding,
    ENISCopCarDoors_MakeEvent_LuaBinding,
    ENISFakeFar_MakeEvent_LuaBinding,
    ENISHideCharacter_MakeEvent_LuaBinding,
    EBailPursuit_MakeEvent_LuaBinding,
    0,
    0,
    ENISDetail_MakeEvent_LuaBinding,
    0,
    EEnableCollisionElement_MakeEvent_LuaBinding,
    ENISCopLights_MakeEvent_LuaBinding,
    ENISPixelate_MakeEvent_LuaBinding,
    E911Call_MakeEvent_LuaBinding,
    0,
    0,
    ENISBrakelock_MakeEvent_LuaBinding,
    EHideRaceOverMessage_MakeEvent_LuaBinding,
    EDynamicRegion_MakeEvent_LuaBinding,
    0,
    ERandomEventList_MakeEvent_LuaBinding,
    0,
    ENISReattach_MakeEvent_LuaBinding,
    EBreakerStopCops_MakeEvent_LuaBinding,
    ERequestEventInfoDialog_MakeEvent_LuaBinding,
    0,
    EFireRandomTrigger_MakeEvent_LuaBinding,
    ENISTimeOfDay_MakeEvent_LuaBinding,
    ENISCarShake_MakeEvent_LuaBinding,
    EForceCarStop_MakeEvent_LuaBinding,
    EBecomeAiCar_MakeEvent_LuaBinding,
    0,
    EAccelerate_MakeEvent_LuaBinding,
    EShowRaceOverMessage_MakeEvent_LuaBinding,
    ENISConstraint_MakeEvent_LuaBinding,
    0,
    EEnableModeling_MakeEvent_LuaBinding,
    0,
    EStopObjectEffect_MakeEvent_LuaBinding,
    0,
    EReloadHud_MakeEvent_LuaBinding,
    0,
    EResetSystem_MakeEvent_LuaBinding,
    ENISWolrdGeometry_MakeEvent_LuaBinding,
    ENISPlayEffect_MakeEvent_LuaBinding,
    ESetSimRate_MakeEvent_LuaBinding,
    0,
    EPlayRaceNIS_MakeEvent_LuaBinding,
    ENISRain_MakeEvent_LuaBinding,
    EAIEngineRev_MakeEvent_LuaBinding,
    EReloadGame_MakeEvent_LuaBinding,
    0,
    ESndGameState_MakeEvent_LuaBinding,
    0,
    EFadeScreenNoLoadingBarOff_MakeEvent_LuaBinding,
    ECinematicMoment_MakeEvent_LuaBinding,
    ETriggerMomentNIS_MakeEvent_LuaBinding,
    ESetCopAutoSpawnMode_MakeEvent_LuaBinding,
    0,
    EShowSMS_MakeEvent_LuaBinding,
    0,
    ECellCall_MakeEvent_LuaBinding,
    EResetProps_MakeEvent_LuaBinding,
    ENISAeroDynamics_MakeEvent_LuaBinding,
    EWakeObject_MakeEvent_LuaBinding,
    0,
    EAddSMS_MakeEvent_LuaBinding,
    ENISScreenFlash_MakeEvent_LuaBinding,
    ENISCarPitch_MakeEvent_LuaBinding,
    EFireEventList_MakeEvent_LuaBinding,
    ELoadLost_MakeEvent_LuaBinding,
    ENISNukeSmack_MakeEvent_LuaBinding,
    ETerminateMusic_MakeEvent_LuaBinding,
    0,
    0,
    EBecomePlayerCar_MakeEvent_LuaBinding,
    EKillObject_MakeEvent_LuaBinding,
    EPlayObjectEffect_MakeEvent_LuaBinding,
    EDispIntroRace_MakeEvent_LuaBinding,
    0,
    EFadeScreenNoLoadingBarOn_MakeEvent_LuaBinding,
    EShockObject_MakeEvent_LuaBinding,
    EShowMessageScreen_MakeEvent_LuaBinding,
    0,
    EProcessStimulus_MakeEvent_LuaBinding,
    ENISNitro_MakeEvent_LuaBinding,
    EHidePart_MakeEvent_LuaBinding,
    EDebugPrint_MakeEvent_LuaBinding,
    0,
    EDestroyVehicle_MakeEvent_LuaBinding,
    0,
    EDisableTrigger_MakeEvent_LuaBinding,
    ENISMotionBlur_MakeEvent_LuaBinding,
    ENISNeutralRev_MakeEvent_LuaBinding,
    0,
    EHideObject_MakeEvent_LuaBinding,
    0,
    ERandomExplosion_MakeEvent_LuaBinding,
    0,
    EDebugScreenMessage_MakeEvent_LuaBinding,
    EEnterEngagableTrigger_MakeEvent_LuaBinding,
    ESetPlayerCollisionCache_MakeEvent_LuaBinding,
    0,
    0,
    ESpawnFragment_MakeEvent_LuaBinding,
    0,
    0,
    EEnterBin_MakeEvent_LuaBinding,
    0,
    ENISCarRoll_MakeEvent_LuaBinding,
    EShowMarketingScreen_MakeEvent_LuaBinding,
    EReportMilestoneAtStake_MakeEvent_LuaBinding,
    EFireTriggerSpeedCondition_MakeEvent_LuaBinding,
    ENISOverlayMessage_MakeEvent_LuaBinding,
    EBecomePursuitCar_MakeEvent_LuaBinding,
    ENISVisualLook_MakeEvent_LuaBinding,
    0,
    ETips_MakeEvent_LuaBinding,
    0,
    EShowRaceCountdown_MakeEvent_LuaBinding,
    0,
    EDamageLights_MakeEvent_LuaBinding,
    0,
    0,
    ENISLights_MakeEvent_LuaBinding,
    0,
    ENISWorldAnimTrigger_MakeEvent_LuaBinding
};

#include "../Messages/MEnterFreeRoam.h"
#include "../Messages/MNotifyRaceTimeSecTick.h"
#include "../Messages/MNotifyMilestoneProgress.h"
#include "../Messages/MNotifyPlayerRep.h"
#include "../Messages/MNotifyMilestoneReached.h"
#include "../Messages/MTriggerExit.h"
#include "../Messages/MICECameraFinished.h"
#include "../Messages/MNotifyCellCallComplete.h"
#include "../Messages/MEnteringGameplay.h"
#include "../Messages/MNotifyEngineBlown.h"
#include "../Messages/MJackKnife.h"
#include "../Messages/MNotifyMusicFlow.h"
#include "../Messages/MTriggerInside.h"
#include "../Messages/MPerpBusted.h"
#include "../Messages/MUnspawnCop.h"
#include "../Messages/MNotifyFinished.h"
#include "../Messages/MNotifyChallengePassed.h"
#include "../Messages/MAudioReflection.h"
#include "../Messages/MJumpCut.h"
#include "../Messages/MFlowReadyForOutro.h"
#include "../Messages/MNotifyCellCallStarted.h"
#include "../Messages/MNISComplete.h"
#include "../Messages/MQuitToFrontEnd.h"
#include "../Messages/MNotifyMovieFinished.h"
#include "../Messages/MNotifyRaceTime.h"
#include "../Messages/MAcceptEnterCareerEvent.h"
#include "../Messages/MNotifyRaceAbandoned.h"
#include "../Messages/MSetCopsEnabled.h"
#include "../Messages/MEnterSafeHouse.h"
#include "../Messages/MEnterRaceOverFlow.h"
#include "../Messages/MAIEngineRev.h"
#include "../Messages/MNotifyVehicleDestroyed.h"
#include "../Messages/MNotifyRacePlacement.h"
#include "../Messages/MNotifySpeechStatus.h"
#include "../Messages/MReqRoadBlock.h"
#include "../Messages/MNotifySimTick.h"
#include "../Messages/MLoadingComplete.h"
#include "../Messages/MBreakerStopCops.h"
#include "../Messages/MSpawnTraffic.h"
#include "../Messages/MTriggerEnter.h"
#include "../Messages/MNotifyMessageDone.h"
#include "../Messages/MStateEnter.h"
#include "../Messages/MNotifySpeedTrap.h"
#include "../Messages/MEnterPostRaceFlow.h"
#include "../Messages/MRestartRace.h"
#include "../Messages/MSetTrafficSpeed.h"
#include "../Messages/MControlPathfinder.h"
#include "../Messages/MDeclineEnterCareerEvent.h"
#include "../Messages/MPerpEscaped.h"
#include "../Messages/MPursuitOver.h"
#include "../Messages/MStateExit.h"
#include "../Messages/MNotifyRaceTimeExpired.h"
#include "../Messages/MNotifyOnlineRaceOver.h"
#include "../Messages/MGamePlayMoment.h"
#include "../Messages/MPlayerEnterPursuit.h"
#include "../Messages/MPursuitBreaker.h"
#include "../Messages/MSetCopAutoSpawnMode.h"
#include "../Messages/MMiscSound.h"
#include "../Messages/MCountdownDone.h"
#include "../Messages/MNotifyPursuitLength.h"
#include "../Messages/MForcePursuitStart.h"
#include "../Messages/MSpawnCop.h"
#include "../Messages/MReqBackup.h"
#include "../Messages/MNotifyTimer.h"
#include "../Messages/MNotifyKnockedOut.h"

void EventManager::BindMessagesToLua(Hermes::HandlerVector& handlers)
{
    Hermes::HHANDLER bindings[65]={
        Hermes::Handler::PcCreateFunction<MEnterFreeRoam>(&MEnterFreeRoam::HandleMessage_LuaBinding,UCrc32(GAME_MSG_GAME_MESSAGE_CHANNEL),0),
        Hermes::Handler::PcCreateFunction<MNotifyRaceTimeSecTick>(&MNotifyRaceTimeSecTick::HandleMessage_LuaBinding,UCrc32(GAME_MSG_GAME_MESSAGE_CHANNEL),0),
        Hermes::Handler::PcCreateFunction<MNotifyMilestoneProgress>(&MNotifyMilestoneProgress::HandleMessage_LuaBinding,UCrc32(GAME_MSG_GAME_MESSAGE_CHANNEL),0),
        Hermes::Handler::PcCreateFunction<MNotifyPlayerRep>(&MNotifyPlayerRep::HandleMessage_LuaBinding,UCrc32(GAME_MSG_GAME_MESSAGE_CHANNEL),0),
        Hermes::Handler::PcCreateFunction<MNotifyMilestoneReached>(&MNotifyMilestoneReached::HandleMessage_LuaBinding,UCrc32(GAME_MSG_GAME_MESSAGE_CHANNEL),0),
        Hermes::Handler::PcCreateFunction<MTriggerExit>(&MTriggerExit::HandleMessage_LuaBinding,UCrc32(GAME_MSG_GAME_MESSAGE_CHANNEL),0),
        Hermes::Handler::PcCreateFunction<MICECameraFinished>(&MICECameraFinished::HandleMessage_LuaBinding,UCrc32(GAME_MSG_GAME_MESSAGE_CHANNEL),0),
        Hermes::Handler::PcCreateFunction<MNotifyCellCallComplete>(&MNotifyCellCallComplete::HandleMessage_LuaBinding,UCrc32(GAME_MSG_GAME_MESSAGE_CHANNEL),0),
        Hermes::Handler::PcCreateFunction<MEnteringGameplay>(&MEnteringGameplay::HandleMessage_LuaBinding,UCrc32(GAME_MSG_GAME_MESSAGE_CHANNEL),0),
        Hermes::Handler::PcCreateFunction<MNotifyEngineBlown>(&MNotifyEngineBlown::HandleMessage_LuaBinding,UCrc32(GAME_MSG_GAME_MESSAGE_CHANNEL),0),
        Hermes::Handler::PcCreateFunction<MJackKnife>(&MJackKnife::HandleMessage_LuaBinding,UCrc32(GAME_MSG_GAME_MESSAGE_CHANNEL),0),
        Hermes::Handler::PcCreateFunction<MNotifyMusicFlow>(&MNotifyMusicFlow::HandleMessage_LuaBinding,UCrc32(GAME_MSG_GAME_MESSAGE_CHANNEL),0),
        Hermes::Handler::PcCreateFunction<MTriggerInside>(&MTriggerInside::HandleMessage_LuaBinding,UCrc32(GAME_MSG_GAME_MESSAGE_CHANNEL),0),
        Hermes::Handler::PcCreateFunction<MPerpBusted>(&MPerpBusted::HandleMessage_LuaBinding,UCrc32(GAME_MSG_GAME_MESSAGE_CHANNEL),0),
        Hermes::Handler::PcCreateFunction<MUnspawnCop>(&MUnspawnCop::HandleMessage_LuaBinding,UCrc32(GAME_MSG_GAME_MESSAGE_CHANNEL),0),
        Hermes::Handler::PcCreateFunction<MNotifyFinished>(&MNotifyFinished::HandleMessage_LuaBinding,UCrc32(GAME_MSG_GAME_MESSAGE_CHANNEL),0),
        Hermes::Handler::PcCreateFunction<MNotifyChallengePassed>(&MNotifyChallengePassed::HandleMessage_LuaBinding,UCrc32(GAME_MSG_GAME_MESSAGE_CHANNEL),0),
        Hermes::Handler::PcCreateFunction<MAudioReflection>(&MAudioReflection::HandleMessage_LuaBinding,UCrc32(GAME_MSG_GAME_MESSAGE_CHANNEL),0),
        Hermes::Handler::PcCreateFunction<MJumpCut>(&MJumpCut::HandleMessage_LuaBinding,UCrc32(GAME_MSG_GAME_MESSAGE_CHANNEL),0),
        Hermes::Handler::PcCreateFunction<MFlowReadyForOutro>(&MFlowReadyForOutro::HandleMessage_LuaBinding,UCrc32(GAME_MSG_GAME_MESSAGE_CHANNEL),0),
        Hermes::Handler::PcCreateFunction<MNotifyCellCallStarted>(&MNotifyCellCallStarted::HandleMessage_LuaBinding,UCrc32(GAME_MSG_GAME_MESSAGE_CHANNEL),0),
        Hermes::Handler::PcCreateFunction<MNISComplete>(&MNISComplete::HandleMessage_LuaBinding,UCrc32(GAME_MSG_GAME_MESSAGE_CHANNEL),0),
        Hermes::Handler::PcCreateFunction<MQuitToFrontEnd>(&MQuitToFrontEnd::HandleMessage_LuaBinding,UCrc32(GAME_MSG_GAME_MESSAGE_CHANNEL),0),
        Hermes::Handler::PcCreateFunction<MNotifyMovieFinished>(&MNotifyMovieFinished::HandleMessage_LuaBinding,UCrc32(GAME_MSG_GAME_MESSAGE_CHANNEL),0),
        Hermes::Handler::PcCreateFunction<MNotifyRaceTime>(&MNotifyRaceTime::HandleMessage_LuaBinding,UCrc32(GAME_MSG_GAME_MESSAGE_CHANNEL),0),
        Hermes::Handler::PcCreateFunction<MAcceptEnterCareerEvent>(&MAcceptEnterCareerEvent::HandleMessage_LuaBinding,UCrc32(GAME_MSG_GAME_MESSAGE_CHANNEL),0),
        Hermes::Handler::PcCreateFunction<MNotifyRaceAbandoned>(&MNotifyRaceAbandoned::HandleMessage_LuaBinding,UCrc32(GAME_MSG_GAME_MESSAGE_CHANNEL),0),
        Hermes::Handler::PcCreateFunction<MSetCopsEnabled>(&MSetCopsEnabled::HandleMessage_LuaBinding,UCrc32(GAME_MSG_GAME_MESSAGE_CHANNEL),0),
        Hermes::Handler::PcCreateFunction<MEnterSafeHouse>(&MEnterSafeHouse::HandleMessage_LuaBinding,UCrc32(GAME_MSG_GAME_MESSAGE_CHANNEL),0),
        Hermes::Handler::PcCreateFunction<MEnterRaceOverFlow>(&MEnterRaceOverFlow::HandleMessage_LuaBinding,UCrc32(GAME_MSG_GAME_MESSAGE_CHANNEL),0),
        Hermes::Handler::PcCreateFunction<MAIEngineRev>(&MAIEngineRev::HandleMessage_LuaBinding,UCrc32(GAME_MSG_GAME_MESSAGE_CHANNEL),0),
        Hermes::Handler::PcCreateFunction<MNotifyVehicleDestroyed>(&MNotifyVehicleDestroyed::HandleMessage_LuaBinding,UCrc32(GAME_MSG_GAME_MESSAGE_CHANNEL),0),
        Hermes::Handler::PcCreateFunction<MNotifyRacePlacement>(&MNotifyRacePlacement::HandleMessage_LuaBinding,UCrc32(GAME_MSG_GAME_MESSAGE_CHANNEL),0),
        Hermes::Handler::PcCreateFunction<MNotifySpeechStatus>(&MNotifySpeechStatus::HandleMessage_LuaBinding,UCrc32(GAME_MSG_GAME_MESSAGE_CHANNEL),0),
        Hermes::Handler::PcCreateFunction<MReqRoadBlock>(&MReqRoadBlock::HandleMessage_LuaBinding,UCrc32(GAME_MSG_GAME_MESSAGE_CHANNEL),0),
        Hermes::Handler::PcCreateFunction<MNotifySimTick>(&MNotifySimTick::HandleMessage_LuaBinding,UCrc32(GAME_MSG_GAME_MESSAGE_CHANNEL),0),
        Hermes::Handler::PcCreateFunction<MLoadingComplete>(&MLoadingComplete::HandleMessage_LuaBinding,UCrc32(GAME_MSG_GAME_MESSAGE_CHANNEL),0),
        Hermes::Handler::PcCreateFunction<MBreakerStopCops>(&MBreakerStopCops::HandleMessage_LuaBinding,UCrc32(GAME_MSG_GAME_MESSAGE_CHANNEL),0),
        Hermes::Handler::PcCreateFunction<MSpawnTraffic>(&MSpawnTraffic::HandleMessage_LuaBinding,UCrc32(GAME_MSG_GAME_MESSAGE_CHANNEL),0),
        Hermes::Handler::PcCreateFunction<MTriggerEnter>(&MTriggerEnter::HandleMessage_LuaBinding,UCrc32(GAME_MSG_GAME_MESSAGE_CHANNEL),0),
        Hermes::Handler::PcCreateFunction<MNotifyMessageDone>(&MNotifyMessageDone::HandleMessage_LuaBinding,UCrc32(GAME_MSG_GAME_MESSAGE_CHANNEL),0),
        Hermes::Handler::PcCreateFunction<MStateEnter>(&MStateEnter::HandleMessage_LuaBinding,UCrc32(GAME_MSG_GAME_MESSAGE_CHANNEL),0),
        Hermes::Handler::PcCreateFunction<MNotifySpeedTrap>(&MNotifySpeedTrap::HandleMessage_LuaBinding,UCrc32(GAME_MSG_GAME_MESSAGE_CHANNEL),0),
        Hermes::Handler::PcCreateFunction<MEnterPostRaceFlow>(&MEnterPostRaceFlow::HandleMessage_LuaBinding,UCrc32(GAME_MSG_GAME_MESSAGE_CHANNEL),0),
        Hermes::Handler::PcCreateFunction<MRestartRace>(&MRestartRace::HandleMessage_LuaBinding,UCrc32(GAME_MSG_GAME_MESSAGE_CHANNEL),0),
        Hermes::Handler::PcCreateFunction<MSetTrafficSpeed>(&MSetTrafficSpeed::HandleMessage_LuaBinding,UCrc32(GAME_MSG_GAME_MESSAGE_CHANNEL),0),
        Hermes::Handler::PcCreateFunction<MControlPathfinder>(&MControlPathfinder::HandleMessage_LuaBinding,UCrc32(GAME_MSG_GAME_MESSAGE_CHANNEL),0),
        Hermes::Handler::PcCreateFunction<MDeclineEnterCareerEvent>(&MDeclineEnterCareerEvent::HandleMessage_LuaBinding,UCrc32(GAME_MSG_GAME_MESSAGE_CHANNEL),0),
        Hermes::Handler::PcCreateFunction<MPerpEscaped>(&MPerpEscaped::HandleMessage_LuaBinding,UCrc32(GAME_MSG_GAME_MESSAGE_CHANNEL),0),
        Hermes::Handler::PcCreateFunction<MPursuitOver>(&MPursuitOver::HandleMessage_LuaBinding,UCrc32(GAME_MSG_GAME_MESSAGE_CHANNEL),0),
        Hermes::Handler::PcCreateFunction<MStateExit>(&MStateExit::HandleMessage_LuaBinding,UCrc32(GAME_MSG_GAME_MESSAGE_CHANNEL),0),
        Hermes::Handler::PcCreateFunction<MNotifyRaceTimeExpired>(&MNotifyRaceTimeExpired::HandleMessage_LuaBinding,UCrc32(GAME_MSG_GAME_MESSAGE_CHANNEL),0),
        Hermes::Handler::PcCreateFunction<MNotifyOnlineRaceOver>(&MNotifyOnlineRaceOver::HandleMessage_LuaBinding,UCrc32(GAME_MSG_GAME_MESSAGE_CHANNEL),0),
        Hermes::Handler::PcCreateFunction<MGamePlayMoment>(&MGamePlayMoment::HandleMessage_LuaBinding,UCrc32(GAME_MSG_GAME_MESSAGE_CHANNEL),0),
        Hermes::Handler::PcCreateFunction<MPlayerEnterPursuit>(&MPlayerEnterPursuit::HandleMessage_LuaBinding,UCrc32(GAME_MSG_GAME_MESSAGE_CHANNEL),0),
        Hermes::Handler::PcCreateFunction<MPursuitBreaker>(&MPursuitBreaker::HandleMessage_LuaBinding,UCrc32(GAME_MSG_GAME_MESSAGE_CHANNEL),0),
        Hermes::Handler::PcCreateFunction<MSetCopAutoSpawnMode>(&MSetCopAutoSpawnMode::HandleMessage_LuaBinding,UCrc32(GAME_MSG_GAME_MESSAGE_CHANNEL),0),
        Hermes::Handler::PcCreateFunction<MMiscSound>(&MMiscSound::HandleMessage_LuaBinding,UCrc32(GAME_MSG_GAME_MESSAGE_CHANNEL),0),
        Hermes::Handler::PcCreateFunction<MCountdownDone>(&MCountdownDone::HandleMessage_LuaBinding,UCrc32(GAME_MSG_GAME_MESSAGE_CHANNEL),0),
        Hermes::Handler::PcCreateFunction<MNotifyPursuitLength>(&MNotifyPursuitLength::HandleMessage_LuaBinding,UCrc32(GAME_MSG_GAME_MESSAGE_CHANNEL),0),
        Hermes::Handler::PcCreateFunction<MForcePursuitStart>(&MForcePursuitStart::HandleMessage_LuaBinding,UCrc32(GAME_MSG_GAME_MESSAGE_CHANNEL),0),
        Hermes::Handler::PcCreateFunction<MSpawnCop>(&MSpawnCop::HandleMessage_LuaBinding,UCrc32(GAME_MSG_GAME_MESSAGE_CHANNEL),0),
        Hermes::Handler::PcCreateFunction<MReqBackup>(&MReqBackup::HandleMessage_LuaBinding,UCrc32(GAME_MSG_GAME_MESSAGE_CHANNEL),0),
        Hermes::Handler::PcCreateFunction<MNotifyTimer>(&MNotifyTimer::HandleMessage_LuaBinding,UCrc32(GAME_MSG_GAME_MESSAGE_CHANNEL),0),
        Hermes::Handler::PcCreateFunction<MNotifyKnockedOut>(&MNotifyKnockedOut::HandleMessage_LuaBinding,UCrc32(GAME_MSG_GAME_MESSAGE_CHANNEL),0)
    };
    handlers.reserve(65);
    for(unsigned int i=0;i<65;++i) handlers.push_back(bindings[i]);
}
