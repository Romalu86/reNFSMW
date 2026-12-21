#include "../../Main/Event.h"

// Original PS2 static names are retained; complete PC table bindings are pending.
extern const unsigned int gEventKeyOrderTable[];
extern void (*gMakeEventCallbacks[])(const void*);
extern void (*gResolveEventCallbacks[])(void*, const UGroup*);
extern int (*gEventLuaBindings[])(lua_State*);

// PC 0x00633720; PS2 procedure 0x0123A424.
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

// PC 0x00633760; PS2 procedure 0x0123A4B4.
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

// PC 0x006337A0; PS2 procedure 0x0123A544.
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


// Entire native PC registry:161 keys and all483 callback slots, including93 real nulls.
int E911Call_MakeEvent_LuaBinding(lua_State*);
int EAIEngineRev_MakeEvent_LuaBinding(lua_State*);
int EAccelerate_MakeEvent_LuaBinding(lua_State*);
int EAddSMS_MakeEvent_LuaBinding(lua_State*);
int EAutoSave_MakeEvent_LuaBinding(lua_State*);
int EBailPursuit_MakeEvent_LuaBinding(lua_State*);
int EBecomeAiCar_MakeEvent_LuaBinding(lua_State*);
int EBecomePlayerCar_MakeEvent_LuaBinding(lua_State*);
int EBecomePursuitCar_MakeEvent_LuaBinding(lua_State*);
int EBreakerStopCops_MakeEvent_LuaBinding(lua_State*);
int ECameraPhotoFinish_MakeEvent_LuaBinding(lua_State*);
int ECameraShake_MakeEvent_LuaBinding(lua_State*);
int ECellCall_MakeEvent_LuaBinding(lua_State*);
int ECinematicMoment_MakeEvent_LuaBinding(lua_State*);
int EDDaySpeech_MakeEvent_LuaBinding(lua_State*);
int EDamageLights_MakeEvent_LuaBinding(lua_State*);
int EDebugPrint_MakeEvent_LuaBinding(lua_State*);
int EDebugScreenMessage_MakeEvent_LuaBinding(lua_State*);
int EDestroyVehicle_MakeEvent_LuaBinding(lua_State*);
int EDisablePursuitVehicle_MakeEvent_LuaBinding(lua_State*);
int EDisableTrigger_MakeEvent_LuaBinding(lua_State*);
int EDispIntroRace_MakeEvent_LuaBinding(lua_State*);
int EDynamicRegion_MakeEvent_LuaBinding(lua_State*);
int EEnableCollisionElement_MakeEvent_LuaBinding(lua_State*);
int EEnableModeling_MakeEvent_LuaBinding(lua_State*);
int EEnableTrigger_MakeEvent_LuaBinding(lua_State*);
int EEndCarStop_MakeEvent_LuaBinding(lua_State*);
int EEnterBin_MakeEvent_LuaBinding(lua_State*);
int EEnterEngagableTrigger_MakeEvent_LuaBinding(lua_State*);
int EExitEngagableTrigger_MakeEvent_LuaBinding(lua_State*);
int EFadeScreenNoLoadingBarOff_MakeEvent_LuaBinding(lua_State*);
int EFadeScreenNoLoadingBarOn_MakeEvent_LuaBinding(lua_State*);
int EFireEventList_MakeEvent_LuaBinding(lua_State*);
int EFireRandomTrigger_MakeEvent_LuaBinding(lua_State*);
int EFireTriggerSpeedCondition_MakeEvent_LuaBinding(lua_State*);
int EForceCarStop_MakeEvent_LuaBinding(lua_State*);
int EHideObject_MakeEvent_LuaBinding(lua_State*);
int EHidePart_MakeEvent_LuaBinding(lua_State*);
int EHideRaceOverMessage_MakeEvent_LuaBinding(lua_State*);
int EJumpToStrategyFlow_MakeEvent_LuaBinding(lua_State*);
int EKillJoint_MakeEvent_LuaBinding(lua_State*);
int EKillObject_MakeEvent_LuaBinding(lua_State*);
int ELoadLost_MakeEvent_LuaBinding(lua_State*);
int EMomentStrm_MakeEvent_LuaBinding(lua_State*);
int ENISAeroDynamics_MakeEvent_LuaBinding(lua_State*);
int ENISBrakelock_MakeEvent_LuaBinding(lua_State*);
int ENISBurnout_MakeEvent_LuaBinding(lua_State*);
int ENISCarDamageReset_MakeEvent_LuaBinding(lua_State*);
int ENISCarPitch_MakeEvent_LuaBinding(lua_State*);
int ENISCarRoll_MakeEvent_LuaBinding(lua_State*);
int ENISCarShake_MakeEvent_LuaBinding(lua_State*);
int ENISConstraint_MakeEvent_LuaBinding(lua_State*);
int ENISCopCarDoors_MakeEvent_LuaBinding(lua_State*);
int ENISCopLights_MakeEvent_LuaBinding(lua_State*);
int ENISDetach_MakeEvent_LuaBinding(lua_State*);
int ENISDetail_MakeEvent_LuaBinding(lua_State*);
int ENISFakeFar_MakeEvent_LuaBinding(lua_State*);
int ENISFreeze_MakeEvent_LuaBinding(lua_State*);
int ENISHideCharacter_MakeEvent_LuaBinding(lua_State*);
int ENISLights_MakeEvent_LuaBinding(lua_State*);
int ENISMotionBlur_MakeEvent_LuaBinding(lua_State*);
int ENISNeutralRev_MakeEvent_LuaBinding(lua_State*);
int ENISNitro_MakeEvent_LuaBinding(lua_State*);
int ENISNukeSmack_MakeEvent_LuaBinding(lua_State*);
int ENISOverlayMessage_MakeEvent_LuaBinding(lua_State*);
int ENISPixelate_MakeEvent_LuaBinding(lua_State*);
int ENISPlayEffect_MakeEvent_LuaBinding(lua_State*);
int ENISRain_MakeEvent_LuaBinding(lua_State*);
int ENISReattach_MakeEvent_LuaBinding(lua_State*);
int ENISRoadNoise_MakeEvent_LuaBinding(lua_State*);
int ENISScreenFlash_MakeEvent_LuaBinding(lua_State*);
int ENISSteering_MakeEvent_LuaBinding(lua_State*);
int ENISStopEffects_MakeEvent_LuaBinding(lua_State*);
int ENISTimeOfDay_MakeEvent_LuaBinding(lua_State*);
int ENISVisualLook_MakeEvent_LuaBinding(lua_State*);
int ENISWolrdGeometry_MakeEvent_LuaBinding(lua_State*);
int ENISWorldAnimTrigger_MakeEvent_LuaBinding(lua_State*);
int EPlayEndNIS_MakeEvent_LuaBinding(lua_State*);
int EPlayObjectEffect_MakeEvent_LuaBinding(lua_State*);
int EPlayRaceMovie_MakeEvent_LuaBinding(lua_State*);
int EPlayRaceNIS_MakeEvent_LuaBinding(lua_State*);
int EProcessAreaStimulus_MakeEvent_LuaBinding(lua_State*);
int EProcessStimulus_MakeEvent_LuaBinding(lua_State*);
int ERandomEventList_MakeEvent_LuaBinding(lua_State*);
int ERandomExplosion_MakeEvent_LuaBinding(lua_State*);
int EReloadGame_MakeEvent_LuaBinding(lua_State*);
int EReloadHud_MakeEvent_LuaBinding(lua_State*);
int EReportMilestoneAtStake_MakeEvent_LuaBinding(lua_State*);
int ERequestEventInfoDialog_MakeEvent_LuaBinding(lua_State*);
int EResetPlayerCar_MakeEvent_LuaBinding(lua_State*);
int EResetProps_MakeEvent_LuaBinding(lua_State*);
int EResetSequencer_MakeEvent_LuaBinding(lua_State*);
int EResetSystem_MakeEvent_LuaBinding(lua_State*);
int EScheduleEvent_MakeEvent_LuaBinding(lua_State*);
int ESetCopAutoSpawnMode_MakeEvent_LuaBinding(lua_State*);
int ESetPlayerCarReset_MakeEvent_LuaBinding(lua_State*);
int ESetPlayerCollisionCache_MakeEvent_LuaBinding(lua_State*);
int ESetSimRate_MakeEvent_LuaBinding(lua_State*);
int EShockObject_MakeEvent_LuaBinding(lua_State*);
int EShowMarketingScreen_MakeEvent_LuaBinding(lua_State*);
int EShowMessageScreen_MakeEvent_LuaBinding(lua_State*);
int EShowRaceCountdown_MakeEvent_LuaBinding(lua_State*);
int EShowRaceOverMessage_MakeEvent_LuaBinding(lua_State*);
int EShowSMS_MakeEvent_LuaBinding(lua_State*);
int EShowTimeExtension_MakeEvent_LuaBinding(lua_State*);
int ESndGameState_MakeEvent_LuaBinding(lua_State*);
int ESpawnExplosion_MakeEvent_LuaBinding(lua_State*);
int ESpawnFragment_MakeEvent_LuaBinding(lua_State*);
int EStopObjectEffect_MakeEvent_LuaBinding(lua_State*);
int EStopObjectEffects_MakeEvent_LuaBinding(lua_State*);
int ETerminateMusic_MakeEvent_LuaBinding(lua_State*);
int ETips_MakeEvent_LuaBinding(lua_State*);
int ETriggerMomentNIS_MakeEvent_LuaBinding(lua_State*);
int EWakeObject_MakeEvent_LuaBinding(lua_State*);
int EWorldMapOn_MakeEvent_LuaBinding(lua_State*);
void E911Call_MakeEvent_Callback(const void*);
void E911Call_ResolveEvent_Callback(void*,const UGroup*);
void EAIEngineRev_MakeEvent_Callback(const void*);
void EAIEngineRev_ResolveEvent_Callback(void*,const UGroup*);
void EAccelerate_MakeEvent_Callback(const void*);
void EAccelerate_ResolveEvent_Callback(void*,const UGroup*);
void EAddSMS_MakeEvent_Callback(const void*);
void EAddSMS_ResolveEvent_Callback(void*,const UGroup*);
void EAudioRigidBodyTest_MakeEvent_Callback(const void*);
void EAudioSmackableTest_MakeEvent_Callback(const void*);
void EAudioWorldTest_MakeEvent_Callback(const void*);
void EAutoSave_MakeEvent_Callback(const void*);
void EAutoSave_ResolveEvent_Callback(void*,const UGroup*);
void EAwardUpgrade_MakeEvent_Callback(const void*);
void EBailPursuit_MakeEvent_Callback(const void*);
void EBailPursuit_ResolveEvent_Callback(void*,const UGroup*);
void EBecomeAiCar_MakeEvent_Callback(const void*);
void EBecomeAiCar_ResolveEvent_Callback(void*,const UGroup*);
void EBecomePlayerCar_MakeEvent_Callback(const void*);
void EBecomePlayerCar_ResolveEvent_Callback(void*,const UGroup*);
void EBecomePursuitCar_MakeEvent_Callback(const void*);
void EBecomePursuitCar_ResolveEvent_Callback(void*,const UGroup*);
void EBreakerStopCops_MakeEvent_Callback(const void*);
void EBreakerStopCops_ResolveEvent_Callback(void*,const UGroup*);
void ECameraPhotoFinish_MakeEvent_Callback(const void*);
void ECameraPhotoFinish_ResolveEvent_Callback(void*,const UGroup*);
void ECameraShake_MakeEvent_Callback(const void*);
void ECameraShake_ResolveEvent_Callback(void*,const UGroup*);
void ECellCall_MakeEvent_Callback(const void*);
void ECellCall_ResolveEvent_Callback(void*,const UGroup*);
void EChangeState_MakeEvent_Callback(const void*);
void ECinematicMoment_MakeEvent_Callback(const void*);
void ECinematicMoment_ResolveEvent_Callback(void*,const UGroup*);
void ECommitAudioAssets_MakeEvent_Callback(const void*);
void ECommitRenderAssets_MakeEvent_Callback(const void*);
void EDDaySpeech_MakeEvent_Callback(const void*);
void EDDaySpeech_ResolveEvent_Callback(void*,const UGroup*);
void EDamageLights_MakeEvent_Callback(const void*);
void EDamageLights_ResolveEvent_Callback(void*,const UGroup*);
void EDebugPrint_MakeEvent_Callback(const void*);
void EDebugPrint_ResolveEvent_Callback(void*,const UGroup*);
void EDebugScreenMessage_MakeEvent_Callback(const void*);
void EDebugScreenMessage_ResolveEvent_Callback(void*,const UGroup*);
void EDeliverMessage_MakeEvent_Callback(const void*);
void EDestroyVehicle_MakeEvent_Callback(const void*);
void EDestroyVehicle_ResolveEvent_Callback(void*,const UGroup*);
void EDisablePursuitVehicle_MakeEvent_Callback(const void*);
void EDisablePursuitVehicle_ResolveEvent_Callback(void*,const UGroup*);
void EDisableTrigger_MakeEvent_Callback(const void*);
void EDisableTrigger_ResolveEvent_Callback(void*,const UGroup*);
void EDispIntroRace_MakeEvent_Callback(const void*);
void EDispIntroRace_ResolveEvent_Callback(void*,const UGroup*);
void EDynamicRegion_MakeEvent_Callback(const void*);
void EDynamicRegion_ResolveEvent_Callback(void*,const UGroup*);
void EEnableAIPhysics_MakeEvent_Callback(const void*);
void EEnableCollisionElement_MakeEvent_Callback(const void*);
void EEnableCollisionElement_ResolveEvent_Callback(void*,const UGroup*);
void EEnableModeling_MakeEvent_Callback(const void*);
void EEnableModeling_ResolveEvent_Callback(void*,const UGroup*);
void EEnableTrigger_MakeEvent_Callback(const void*);
void EEnableTrigger_ResolveEvent_Callback(void*,const UGroup*);
void EEndCarStop_MakeEvent_Callback(const void*);
void EEndCarStop_ResolveEvent_Callback(void*,const UGroup*);
void EEngineBlown_MakeEvent_Callback(const void*);
void EEnterBin_MakeEvent_Callback(const void*);
void EEnterBin_ResolveEvent_Callback(void*,const UGroup*);
void EEnterEngagableTrigger_MakeEvent_Callback(const void*);
void EEnterEngagableTrigger_ResolveEvent_Callback(void*,const UGroup*);
void EExitEngagableTrigger_MakeEvent_Callback(const void*);
void EExitEngagableTrigger_ResolveEvent_Callback(void*,const UGroup*);
void EFadeScreenNoLoadingBarOff_MakeEvent_Callback(const void*);
void EFadeScreenNoLoadingBarOff_ResolveEvent_Callback(void*,const UGroup*);
void EFadeScreenNoLoadingBarOn_MakeEvent_Callback(const void*);
void EFadeScreenNoLoadingBarOn_ResolveEvent_Callback(void*,const UGroup*);
void EFadeScreenOff_MakeEvent_Callback(const void*);
void EFadeScreenOn_MakeEvent_Callback(const void*);
void EFireEventList_MakeEvent_Callback(const void*);
void EFireEventList_ResolveEvent_Callback(void*,const UGroup*);
void EFireRandomTrigger_MakeEvent_Callback(const void*);
void EFireRandomTrigger_ResolveEvent_Callback(void*,const UGroup*);
void EFireTriggerSpeedCondition_MakeEvent_Callback(const void*);
void EFireTriggerSpeedCondition_ResolveEvent_Callback(void*,const UGroup*);
void EForceCarStop_MakeEvent_Callback(const void*);
void EForceCarStop_ResolveEvent_Callback(void*,const UGroup*);
void EGPSFinished_MakeEvent_Callback(const void*);
void EGPSLost_MakeEvent_Callback(const void*);
void EGTriggerInternal_MakeEvent_Callback(const void*);
void EHideObject_MakeEvent_Callback(const void*);
void EHideObject_ResolveEvent_Callback(void*,const UGroup*);
void EHidePart_MakeEvent_Callback(const void*);
void EHidePart_ResolveEvent_Callback(void*,const UGroup*);
void EHideRaceOverMessage_MakeEvent_Callback(const void*);
void EHideRaceOverMessage_ResolveEvent_Callback(void*,const UGroup*);
void EJointDetached_MakeEvent_Callback(const void*);
void EJumpToStrategyFlow_MakeEvent_Callback(const void*);
void EJumpToStrategyFlow_ResolveEvent_Callback(void*,const UGroup*);
void EKillJoint_MakeEvent_Callback(const void*);
void EKillJoint_ResolveEvent_Callback(void*,const UGroup*);
void EKillObject_MakeEvent_Callback(const void*);
void EKillObject_ResolveEvent_Callback(void*,const UGroup*);
void EKnockoutRacer_MakeEvent_Callback(const void*);
void ELoadLost_MakeEvent_Callback(const void*);
void ELoadLost_ResolveEvent_Callback(void*,const UGroup*);
void ELoadingScreenOff_MakeEvent_Callback(const void*);
void ELoadingScreenOn_MakeEvent_Callback(const void*);
void EMissShift_MakeEvent_Callback(const void*);
void EMomentStrm_MakeEvent_Callback(const void*);
void EMomentStrm_ResolveEvent_Callback(void*,const UGroup*);
void ENISAeroDynamics_MakeEvent_Callback(const void*);
void ENISAeroDynamics_ResolveEvent_Callback(void*,const UGroup*);
void ENISBrakelock_MakeEvent_Callback(const void*);
void ENISBrakelock_ResolveEvent_Callback(void*,const UGroup*);
void ENISBurnout_MakeEvent_Callback(const void*);
void ENISBurnout_ResolveEvent_Callback(void*,const UGroup*);
void ENISCarDamageReset_MakeEvent_Callback(const void*);
void ENISCarDamageReset_ResolveEvent_Callback(void*,const UGroup*);
void ENISCarPitch_MakeEvent_Callback(const void*);
void ENISCarPitch_ResolveEvent_Callback(void*,const UGroup*);
void ENISCarRoll_MakeEvent_Callback(const void*);
void ENISCarRoll_ResolveEvent_Callback(void*,const UGroup*);
void ENISCarShake_MakeEvent_Callback(const void*);
void ENISCarShake_ResolveEvent_Callback(void*,const UGroup*);
void ENISConstraint_MakeEvent_Callback(const void*);
void ENISConstraint_ResolveEvent_Callback(void*,const UGroup*);
void ENISCopCarDoors_MakeEvent_Callback(const void*);
void ENISCopCarDoors_ResolveEvent_Callback(void*,const UGroup*);
void ENISCopLights_MakeEvent_Callback(const void*);
void ENISCopLights_ResolveEvent_Callback(void*,const UGroup*);
void ENISDetach_MakeEvent_Callback(const void*);
void ENISDetach_ResolveEvent_Callback(void*,const UGroup*);
void ENISDetail_MakeEvent_Callback(const void*);
void ENISDetail_ResolveEvent_Callback(void*,const UGroup*);
void ENISFakeFar_MakeEvent_Callback(const void*);
void ENISFakeFar_ResolveEvent_Callback(void*,const UGroup*);
void ENISFreeze_MakeEvent_Callback(const void*);
void ENISFreeze_ResolveEvent_Callback(void*,const UGroup*);
void ENISHideCharacter_MakeEvent_Callback(const void*);
void ENISHideCharacter_ResolveEvent_Callback(void*,const UGroup*);
void ENISLights_MakeEvent_Callback(const void*);
void ENISLights_ResolveEvent_Callback(void*,const UGroup*);
void ENISMotionBlur_MakeEvent_Callback(const void*);
void ENISMotionBlur_ResolveEvent_Callback(void*,const UGroup*);
void ENISNeutralRev_MakeEvent_Callback(const void*);
void ENISNeutralRev_ResolveEvent_Callback(void*,const UGroup*);
void ENISNitro_MakeEvent_Callback(const void*);
void ENISNitro_ResolveEvent_Callback(void*,const UGroup*);
void ENISNukeSmack_MakeEvent_Callback(const void*);
void ENISNukeSmack_ResolveEvent_Callback(void*,const UGroup*);
void ENISOverlayMessage_MakeEvent_Callback(const void*);
void ENISOverlayMessage_ResolveEvent_Callback(void*,const UGroup*);
void ENISPixelate_MakeEvent_Callback(const void*);
void ENISPixelate_ResolveEvent_Callback(void*,const UGroup*);
void ENISPlayEffect_MakeEvent_Callback(const void*);
void ENISPlayEffect_ResolveEvent_Callback(void*,const UGroup*);
void ENISRain_MakeEvent_Callback(const void*);
void ENISRain_ResolveEvent_Callback(void*,const UGroup*);
void ENISReattach_MakeEvent_Callback(const void*);
void ENISReattach_ResolveEvent_Callback(void*,const UGroup*);
void ENISRoadNoise_MakeEvent_Callback(const void*);
void ENISRoadNoise_ResolveEvent_Callback(void*,const UGroup*);
void ENISScreenFlash_MakeEvent_Callback(const void*);
void ENISScreenFlash_ResolveEvent_Callback(void*,const UGroup*);
void ENISSteering_MakeEvent_Callback(const void*);
void ENISSteering_ResolveEvent_Callback(void*,const UGroup*);
void ENISStopEffects_MakeEvent_Callback(const void*);
void ENISStopEffects_ResolveEvent_Callback(void*,const UGroup*);
void ENISTimeOfDay_MakeEvent_Callback(const void*);
void ENISTimeOfDay_ResolveEvent_Callback(void*,const UGroup*);
void ENISVisualLook_MakeEvent_Callback(const void*);
void ENISVisualLook_ResolveEvent_Callback(void*,const UGroup*);
void ENISWolrdGeometry_MakeEvent_Callback(const void*);
void ENISWolrdGeometry_ResolveEvent_Callback(void*,const UGroup*);
void ENISWorldAnimTrigger_MakeEvent_Callback(const void*);
void ENISWorldAnimTrigger_ResolveEvent_Callback(void*,const UGroup*);
void EPause_MakeEvent_Callback(const void*);
void EPerfectLaunch_MakeEvent_Callback(const void*);
void EPerfectShift_MakeEvent_Callback(const void*);
void EPlayEndNIS_MakeEvent_Callback(const void*);
void EPlayEndNIS_ResolveEvent_Callback(void*,const UGroup*);
void EPlayObjectEffect_MakeEvent_Callback(const void*);
void EPlayObjectEffect_ResolveEvent_Callback(void*,const UGroup*);
void EPlayRaceMovie_MakeEvent_Callback(const void*);
void EPlayRaceMovie_ResolveEvent_Callback(void*,const UGroup*);
void EPlayRaceNIS_MakeEvent_Callback(const void*);
void EPlayRaceNIS_ResolveEvent_Callback(void*,const UGroup*);
void EPlayerAirborne_MakeEvent_Callback(const void*);
void EPlayerShift_MakeEvent_Callback(const void*);
void EPlayerTriggeredNOS_MakeEvent_Callback(const void*);
void EProcessAreaStimulus_MakeEvent_Callback(const void*);
void EProcessAreaStimulus_ResolveEvent_Callback(void*,const UGroup*);
void EProcessStimulus_MakeEvent_Callback(const void*);
void EProcessStimulus_ResolveEvent_Callback(void*,const UGroup*);
void EPursuitBreaker_MakeEvent_Callback(const void*);
void EQuitDemo_MakeEvent_Callback(const void*);
void EQuitToFE_MakeEvent_Callback(const void*);
void ERaceSheetOff_MakeEvent_Callback(const void*);
void ERaceSheetOn_MakeEvent_Callback(const void*);
void ERandomEventList_MakeEvent_Callback(const void*);
void ERandomEventList_ResolveEvent_Callback(void*,const UGroup*);
void ERandomExplosion_MakeEvent_Callback(const void*);
void ERandomExplosion_ResolveEvent_Callback(void*,const UGroup*);
void EReloadGame_MakeEvent_Callback(const void*);
void EReloadGame_ResolveEvent_Callback(void*,const UGroup*);
void EReloadHud_MakeEvent_Callback(const void*);
void EReloadHud_ResolveEvent_Callback(void*,const UGroup*);
void EReportInfraction_MakeEvent_Callback(const void*);
void EReportMilestoneAtStake_MakeEvent_Callback(const void*);
void EReportMilestoneAtStake_ResolveEvent_Callback(void*,const UGroup*);
void ERequestEventInfoDialog_MakeEvent_Callback(const void*);
void ERequestEventInfoDialog_ResolveEvent_Callback(void*,const UGroup*);
void EResetPlayerCar_MakeEvent_Callback(const void*);
void EResetPlayerCar_ResolveEvent_Callback(void*,const UGroup*);
void EResetProps_MakeEvent_Callback(const void*);
void EResetProps_ResolveEvent_Callback(void*,const UGroup*);
void EResetSequencer_MakeEvent_Callback(const void*);
void EResetSequencer_ResolveEvent_Callback(void*,const UGroup*);
void EResetSystem_MakeEvent_Callback(const void*);
void EResetSystem_ResolveEvent_Callback(void*,const UGroup*);
void ERestartRace_MakeEvent_Callback(const void*);
void EScheduleEventUpdate_MakeEvent_Callback(const void*);
void EScheduleEvent_MakeEvent_Callback(const void*);
void EScheduleEvent_ResolveEvent_Callback(void*,const UGroup*);
void ESetCopAutoSpawnMode_MakeEvent_Callback(const void*);
void ESetCopAutoSpawnMode_ResolveEvent_Callback(void*,const UGroup*);
void ESetPlayerCarReset_MakeEvent_Callback(const void*);
void ESetPlayerCarReset_ResolveEvent_Callback(void*,const UGroup*);
void ESetPlayerCollisionCache_MakeEvent_Callback(const void*);
void ESetPlayerCollisionCache_ResolveEvent_Callback(void*,const UGroup*);
void ESetSimRate_MakeEvent_Callback(const void*);
void ESetSimRate_ResolveEvent_Callback(void*,const UGroup*);
void EShockObject_MakeEvent_Callback(const void*);
void EShockObject_ResolveEvent_Callback(void*,const UGroup*);
void EShowMarketingScreen_MakeEvent_Callback(const void*);
void EShowMarketingScreen_ResolveEvent_Callback(void*,const UGroup*);
void EShowMessageScreen_MakeEvent_Callback(const void*);
void EShowMessageScreen_ResolveEvent_Callback(void*,const UGroup*);
void EShowMilestones_MakeEvent_Callback(const void*);
void EShowRaceCountdown_MakeEvent_Callback(const void*);
void EShowRaceCountdown_ResolveEvent_Callback(void*,const UGroup*);
void EShowRaceOverMessage_MakeEvent_Callback(const void*);
void EShowRaceOverMessage_ResolveEvent_Callback(void*,const UGroup*);
void EShowResults_MakeEvent_Callback(const void*);
void EShowSMS_MakeEvent_Callback(const void*);
void EShowSMS_ResolveEvent_Callback(void*,const UGroup*);
void EShowTimeExtension_MakeEvent_Callback(const void*);
void EShowTimeExtension_ResolveEvent_Callback(void*,const UGroup*);
void ESimulate_MakeEvent_Callback(const void*);
void ESndGameState_MakeEvent_Callback(const void*);
void ESndGameState_ResolveEvent_Callback(void*,const UGroup*);
void ESpawnExplosion_MakeEvent_Callback(const void*);
void ESpawnExplosion_ResolveEvent_Callback(void*,const UGroup*);
void ESpawnFragment_MakeEvent_Callback(const void*);
void ESpawnFragment_ResolveEvent_Callback(void*,const UGroup*);
void ESpawnSmackable_MakeEvent_Callback(const void*);
void EStopObjectEffect_MakeEvent_Callback(const void*);
void EStopObjectEffect_ResolveEvent_Callback(void*,const UGroup*);
void EStopObjectEffects_MakeEvent_Callback(const void*);
void EStopObjectEffects_ResolveEvent_Callback(void*,const UGroup*);
void ETerminateMusic_MakeEvent_Callback(const void*);
void ETerminateMusic_ResolveEvent_Callback(void*,const UGroup*);
void ETips_MakeEvent_Callback(const void*);
void ETips_ResolveEvent_Callback(void*,const UGroup*);
void ETireBlown_MakeEvent_Callback(const void*);
void ETirePunctured_MakeEvent_Callback(const void*);
void ETriggerMomentNIS_MakeEvent_Callback(const void*);
void ETriggerMomentNIS_ResolveEvent_Callback(void*,const UGroup*);
void ETuneVehicle_MakeEvent_Callback(const void*);
void EUnPause_MakeEvent_Callback(const void*);
void EVehicleDestroyed_MakeEvent_Callback(const void*);
void EVehicleReset_MakeEvent_Callback(const void*);
void EWakeObject_MakeEvent_Callback(const void*);
void EWakeObject_ResolveEvent_Callback(void*,const UGroup*);
void EWorldMapOff_MakeEvent_Callback(const void*);
void EWorldMapOn_MakeEvent_Callback(const void*);
void EWorldMapOn_ResolveEvent_Callback(void*,const UGroup*);

__declspec(selectany) const unsigned int gEventKeyOrderTable[161]={
    0x88281A34u,
    0x5F8C3748u,
    0xC0582354u,
    0x2EC2700Du,
    0x762442F3u,
    0xA20E0BF5u,
    0xE998FAA4u,
    0x16A9A8DFu,
    0x473C46C4u,
    0x6A5265B2u,
    0x7E045D1Fu,
    0x8E73AD1Au,
    0xB0F01146u,
    0xD44ED7B5u,
    0xF4A034F9u,
    0x09A11738u,
    0x257A10A8u,
    0x35F52C01u,
    0x4FB8AE5Cu,
    0x663056FDu,
    0x7282975Du,
    0x7C48A840u,
    0x8610085Fu,
    0x8CE4705Au,
    0x991DD250u,
    0xA67E8286u,
    0xB9A02FA8u,
    0xC7389F39u,
    0xDEDC722Au,
    0xF07A31ACu,
    0xF82046BBu,
    0x05F022EEu,
    0x0F9F8F67u,
    0x2096C371u,
    0x28F13822u,
    0x31BBBAE2u,
    0x3F56A04Eu,
    0x49D34FF1u,
    0x534BEE88u,
    0x643BCCA0u,
    0x6A15C6C7u,
    0x6C3EC469u,
    0x74E96511u,
    0x77803D76u,
    0x7D8AD548u,
    0x83E731C7u,
    0x86D368CBu,
    0x8BA7F63Du,
    0x8E396A7Du,
    0x919AA63Fu,
    0xA01A259Bu,
    0xA537E70Fu,
    0xAA6E2CDBu,
    0xB34E3015u,
    0xBCF19D46u,
    0xC34649C0u,
    0xCF01B27Eu,
    0xDDA7829Bu,
    0xE33BBBCAu,
    0xEB626F77u,
    0xF122FCB9u,
    0xF699BF04u,
    0xFB3DAD79u,
    0x0181B5C6u,
    0x079E93AEu,
    0x0EE7940Fu,
    0x148F983Eu,
    0x1CCA882Cu,
    0x22AA36CEu,
    0x25C6F1CBu,
    0x2BA00F54u,
    0x308383A4u,
    0x3338EFB8u,
    0x396E0F75u,
    0x42DFDB2Fu,
    0x47C1D36Du,
    0x4DCA3442u,
    0x509649B1u,
    0x58AAE7A8u,
    0x6209F42Du,
    0x65012BC5u,
    0x66666DC8u,
    0x6A465054u,
    0x6AD404FFu,
    0x719CCA1Du,
    0x73A12483u,
    0x75B0D22Bu,
    0x766C6A6Eu,
    0x7B129988u,
    0x7D2B68BDu,
    0x7DF7F613u,
    0x8212EEB0u,
    0x83ED76FEu,
    0x86D32FBBu,
    0x87DB3D2Cu,
    0x885F756Eu,
    0x8C424B17u,
    0x8DA05B3Du,
    0x8E60A642u,
    0x8E8B60DEu,
    0x97EB86D4u,
    0x9F79A4EDu,
    0xA18E1896u,
    0xA3CFBFECu,
    0xA629B821u,
    0xA87E176Du,
    0xAE37AF4Au,
    0xB27B8608u,
    0xB680DFD9u,
    0xBBE323C4u,
    0xBD2F6FF1u,
    0xC1AF4FDDu,
    0xC6D64D12u,
    0xC945BC1Fu,
    0xD1703F59u,
    0xD84AB50Fu,
    0xDE59505Au,
    0xE2A5B82Au,
    0xE3C86F4Cu,
    0xEB348F62u,
    0xEFFECDD6u,
    0xF0D05F9Au,
    0xF2D10992u,
    0xF650FA09u,
    0xF6E5EBDAu,
    0xFA777CFAu,
    0xFC382D92u,
    0x00EB198Bu,
    0x03419522u,
    0x0713D2FAu,
    0x08EEAA09u,
    0x0A6B1ABDu,
    0x0F803EFEu,
    0x10CCA629u,
    0x1670C5CBu,
    0x16AF830Du,
    0x1CEC643Eu,
    0x216AC2FAu,
    0x2554C48Au,
    0x25B87D1Fu,
    0x26522D72u,
    0x2AF7332Bu,
    0x2D04B9E8u,
    0x3081837Du,
    0x312E1E33u,
    0x3223154Cu,
    0x34E26D9Eu,
    0x37A3EE72u,
    0x3B6225C9u,
    0x41D652BBu,
    0x45CFC754u,
    0x479BEC5Cu,
    0x49A7AFEFu,
    0x4C7A247Au,
    0x4DD829EAu,
    0x4FD8F6DCu,
    0x522D67DBu,
    0x54E8FC2Bu,
    0x5E565165u,
    0x60B06742u,
    0x62F10875u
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
        Hermes::Handler::PcCreateFunction<MEnterFreeRoam>(&MEnterFreeRoam::HandleMessage_LuaBinding,UCrc32(0x20D60DBFu),0),
        Hermes::Handler::PcCreateFunction<MNotifyRaceTimeSecTick>(&MNotifyRaceTimeSecTick::HandleMessage_LuaBinding,UCrc32(0x20D60DBFu),0),
        Hermes::Handler::PcCreateFunction<MNotifyMilestoneProgress>(&MNotifyMilestoneProgress::HandleMessage_LuaBinding,UCrc32(0x20D60DBFu),0),
        Hermes::Handler::PcCreateFunction<MNotifyPlayerRep>(&MNotifyPlayerRep::HandleMessage_LuaBinding,UCrc32(0x20D60DBFu),0),
        Hermes::Handler::PcCreateFunction<MNotifyMilestoneReached>(&MNotifyMilestoneReached::HandleMessage_LuaBinding,UCrc32(0x20D60DBFu),0),
        Hermes::Handler::PcCreateFunction<MTriggerExit>(&MTriggerExit::HandleMessage_LuaBinding,UCrc32(0x20D60DBFu),0),
        Hermes::Handler::PcCreateFunction<MICECameraFinished>(&MICECameraFinished::HandleMessage_LuaBinding,UCrc32(0x20D60DBFu),0),
        Hermes::Handler::PcCreateFunction<MNotifyCellCallComplete>(&MNotifyCellCallComplete::HandleMessage_LuaBinding,UCrc32(0x20D60DBFu),0),
        Hermes::Handler::PcCreateFunction<MEnteringGameplay>(&MEnteringGameplay::HandleMessage_LuaBinding,UCrc32(0x20D60DBFu),0),
        Hermes::Handler::PcCreateFunction<MNotifyEngineBlown>(&MNotifyEngineBlown::HandleMessage_LuaBinding,UCrc32(0x20D60DBFu),0),
        Hermes::Handler::PcCreateFunction<MJackKnife>(&MJackKnife::HandleMessage_LuaBinding,UCrc32(0x20D60DBFu),0),
        Hermes::Handler::PcCreateFunction<MNotifyMusicFlow>(&MNotifyMusicFlow::HandleMessage_LuaBinding,UCrc32(0x20D60DBFu),0),
        Hermes::Handler::PcCreateFunction<MTriggerInside>(&MTriggerInside::HandleMessage_LuaBinding,UCrc32(0x20D60DBFu),0),
        Hermes::Handler::PcCreateFunction<MPerpBusted>(&MPerpBusted::HandleMessage_LuaBinding,UCrc32(0x20D60DBFu),0),
        Hermes::Handler::PcCreateFunction<MUnspawnCop>(&MUnspawnCop::HandleMessage_LuaBinding,UCrc32(0x20D60DBFu),0),
        Hermes::Handler::PcCreateFunction<MNotifyFinished>(&MNotifyFinished::HandleMessage_LuaBinding,UCrc32(0x20D60DBFu),0),
        Hermes::Handler::PcCreateFunction<MNotifyChallengePassed>(&MNotifyChallengePassed::HandleMessage_LuaBinding,UCrc32(0x20D60DBFu),0),
        Hermes::Handler::PcCreateFunction<MAudioReflection>(&MAudioReflection::HandleMessage_LuaBinding,UCrc32(0x20D60DBFu),0),
        Hermes::Handler::PcCreateFunction<MJumpCut>(&MJumpCut::HandleMessage_LuaBinding,UCrc32(0x20D60DBFu),0),
        Hermes::Handler::PcCreateFunction<MFlowReadyForOutro>(&MFlowReadyForOutro::HandleMessage_LuaBinding,UCrc32(0x20D60DBFu),0),
        Hermes::Handler::PcCreateFunction<MNotifyCellCallStarted>(&MNotifyCellCallStarted::HandleMessage_LuaBinding,UCrc32(0x20D60DBFu),0),
        Hermes::Handler::PcCreateFunction<MNISComplete>(&MNISComplete::HandleMessage_LuaBinding,UCrc32(0x20D60DBFu),0),
        Hermes::Handler::PcCreateFunction<MQuitToFrontEnd>(&MQuitToFrontEnd::HandleMessage_LuaBinding,UCrc32(0x20D60DBFu),0),
        Hermes::Handler::PcCreateFunction<MNotifyMovieFinished>(&MNotifyMovieFinished::HandleMessage_LuaBinding,UCrc32(0x20D60DBFu),0),
        Hermes::Handler::PcCreateFunction<MNotifyRaceTime>(&MNotifyRaceTime::HandleMessage_LuaBinding,UCrc32(0x20D60DBFu),0),
        Hermes::Handler::PcCreateFunction<MAcceptEnterCareerEvent>(&MAcceptEnterCareerEvent::HandleMessage_LuaBinding,UCrc32(0x20D60DBFu),0),
        Hermes::Handler::PcCreateFunction<MNotifyRaceAbandoned>(&MNotifyRaceAbandoned::HandleMessage_LuaBinding,UCrc32(0x20D60DBFu),0),
        Hermes::Handler::PcCreateFunction<MSetCopsEnabled>(&MSetCopsEnabled::HandleMessage_LuaBinding,UCrc32(0x20D60DBFu),0),
        Hermes::Handler::PcCreateFunction<MEnterSafeHouse>(&MEnterSafeHouse::HandleMessage_LuaBinding,UCrc32(0x20D60DBFu),0),
        Hermes::Handler::PcCreateFunction<MEnterRaceOverFlow>(&MEnterRaceOverFlow::HandleMessage_LuaBinding,UCrc32(0x20D60DBFu),0),
        Hermes::Handler::PcCreateFunction<MAIEngineRev>(&MAIEngineRev::HandleMessage_LuaBinding,UCrc32(0x20D60DBFu),0),
        Hermes::Handler::PcCreateFunction<MNotifyVehicleDestroyed>(&MNotifyVehicleDestroyed::HandleMessage_LuaBinding,UCrc32(0x20D60DBFu),0),
        Hermes::Handler::PcCreateFunction<MNotifyRacePlacement>(&MNotifyRacePlacement::HandleMessage_LuaBinding,UCrc32(0x20D60DBFu),0),
        Hermes::Handler::PcCreateFunction<MNotifySpeechStatus>(&MNotifySpeechStatus::HandleMessage_LuaBinding,UCrc32(0x20D60DBFu),0),
        Hermes::Handler::PcCreateFunction<MReqRoadBlock>(&MReqRoadBlock::HandleMessage_LuaBinding,UCrc32(0x20D60DBFu),0),
        Hermes::Handler::PcCreateFunction<MNotifySimTick>(&MNotifySimTick::HandleMessage_LuaBinding,UCrc32(0x20D60DBFu),0),
        Hermes::Handler::PcCreateFunction<MLoadingComplete>(&MLoadingComplete::HandleMessage_LuaBinding,UCrc32(0x20D60DBFu),0),
        Hermes::Handler::PcCreateFunction<MBreakerStopCops>(&MBreakerStopCops::HandleMessage_LuaBinding,UCrc32(0x20D60DBFu),0),
        Hermes::Handler::PcCreateFunction<MSpawnTraffic>(&MSpawnTraffic::HandleMessage_LuaBinding,UCrc32(0x20D60DBFu),0),
        Hermes::Handler::PcCreateFunction<MTriggerEnter>(&MTriggerEnter::HandleMessage_LuaBinding,UCrc32(0x20D60DBFu),0),
        Hermes::Handler::PcCreateFunction<MNotifyMessageDone>(&MNotifyMessageDone::HandleMessage_LuaBinding,UCrc32(0x20D60DBFu),0),
        Hermes::Handler::PcCreateFunction<MStateEnter>(&MStateEnter::HandleMessage_LuaBinding,UCrc32(0x20D60DBFu),0),
        Hermes::Handler::PcCreateFunction<MNotifySpeedTrap>(&MNotifySpeedTrap::HandleMessage_LuaBinding,UCrc32(0x20D60DBFu),0),
        Hermes::Handler::PcCreateFunction<MEnterPostRaceFlow>(&MEnterPostRaceFlow::HandleMessage_LuaBinding,UCrc32(0x20D60DBFu),0),
        Hermes::Handler::PcCreateFunction<MRestartRace>(&MRestartRace::HandleMessage_LuaBinding,UCrc32(0x20D60DBFu),0),
        Hermes::Handler::PcCreateFunction<MSetTrafficSpeed>(&MSetTrafficSpeed::HandleMessage_LuaBinding,UCrc32(0x20D60DBFu),0),
        Hermes::Handler::PcCreateFunction<MControlPathfinder>(&MControlPathfinder::HandleMessage_LuaBinding,UCrc32(0x20D60DBFu),0),
        Hermes::Handler::PcCreateFunction<MDeclineEnterCareerEvent>(&MDeclineEnterCareerEvent::HandleMessage_LuaBinding,UCrc32(0x20D60DBFu),0),
        Hermes::Handler::PcCreateFunction<MPerpEscaped>(&MPerpEscaped::HandleMessage_LuaBinding,UCrc32(0x20D60DBFu),0),
        Hermes::Handler::PcCreateFunction<MPursuitOver>(&MPursuitOver::HandleMessage_LuaBinding,UCrc32(0x20D60DBFu),0),
        Hermes::Handler::PcCreateFunction<MStateExit>(&MStateExit::HandleMessage_LuaBinding,UCrc32(0x20D60DBFu),0),
        Hermes::Handler::PcCreateFunction<MNotifyRaceTimeExpired>(&MNotifyRaceTimeExpired::HandleMessage_LuaBinding,UCrc32(0x20D60DBFu),0),
        Hermes::Handler::PcCreateFunction<MNotifyOnlineRaceOver>(&MNotifyOnlineRaceOver::HandleMessage_LuaBinding,UCrc32(0x20D60DBFu),0),
        Hermes::Handler::PcCreateFunction<MGamePlayMoment>(&MGamePlayMoment::HandleMessage_LuaBinding,UCrc32(0x20D60DBFu),0),
        Hermes::Handler::PcCreateFunction<MPlayerEnterPursuit>(&MPlayerEnterPursuit::HandleMessage_LuaBinding,UCrc32(0x20D60DBFu),0),
        Hermes::Handler::PcCreateFunction<MPursuitBreaker>(&MPursuitBreaker::HandleMessage_LuaBinding,UCrc32(0x20D60DBFu),0),
        Hermes::Handler::PcCreateFunction<MSetCopAutoSpawnMode>(&MSetCopAutoSpawnMode::HandleMessage_LuaBinding,UCrc32(0x20D60DBFu),0),
        Hermes::Handler::PcCreateFunction<MMiscSound>(&MMiscSound::HandleMessage_LuaBinding,UCrc32(0x20D60DBFu),0),
        Hermes::Handler::PcCreateFunction<MCountdownDone>(&MCountdownDone::HandleMessage_LuaBinding,UCrc32(0x20D60DBFu),0),
        Hermes::Handler::PcCreateFunction<MNotifyPursuitLength>(&MNotifyPursuitLength::HandleMessage_LuaBinding,UCrc32(0x20D60DBFu),0),
        Hermes::Handler::PcCreateFunction<MForcePursuitStart>(&MForcePursuitStart::HandleMessage_LuaBinding,UCrc32(0x20D60DBFu),0),
        Hermes::Handler::PcCreateFunction<MSpawnCop>(&MSpawnCop::HandleMessage_LuaBinding,UCrc32(0x20D60DBFu),0),
        Hermes::Handler::PcCreateFunction<MReqBackup>(&MReqBackup::HandleMessage_LuaBinding,UCrc32(0x20D60DBFu),0),
        Hermes::Handler::PcCreateFunction<MNotifyTimer>(&MNotifyTimer::HandleMessage_LuaBinding,UCrc32(0x20D60DBFu),0),
        Hermes::Handler::PcCreateFunction<MNotifyKnockedOut>(&MNotifyKnockedOut::HandleMessage_LuaBinding,UCrc32(0x20D60DBFu),0)
    };
    handlers.reserve(65);
    for(unsigned int i=0;i<65;++i) handlers.push_back(bindings[i]);
}
