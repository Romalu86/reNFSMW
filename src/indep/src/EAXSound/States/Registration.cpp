#include "Managers/STATEMGR_Base.hpp"
#include "../EAXAITunerCar.hpp"
#include "../EAXTrafficCar.hpp"
#include "../EAXTunerCar.hpp"
#include "../SFXCTL/SFXCTL_AccelTrans.hpp"
#include "../SFXCTL/SFXCTL_Collision.hpp"
#include "../SFXCTL/SFXCTL_Engine.hpp"
#include "../SFXCTL/SFXCTL_HybridMotor.hpp"
#include "../SFXCTL/SFXCTL_Pathfinder5.hpp"
#include "../SFXCTL/SFXCTL_Physics.hpp"
#include "../SFXCTL/SFXCTL_Shifting.hpp"
#include "../SFXCTL/SFXCTL_Wheel.hpp"
#include "../SFXCTL/sfxctl_helicopter.hpp"
#include "../SFXCTL/sfxctl_mastervol.hpp"
#include "../SFX_Common.hpp"
#include "Managers/STATEMGR_Enviro.hpp"
#include "Managers/STATEMGR_PlayerCar.hpp"
#include "STATE_Collision.hpp"
#include "STATE_DriveBy.hpp"
#include "STATE_Helicopter.hpp"
#include "STATE_Main.hpp"
#include "STATE_Music.hpp"
#include "../carsfx/CARSFX_BottomOut.hpp"
#include "../carsfx/CARSFX_Engine.hpp"
#include "../carsfx/CARSFX_Nitrous.hpp"
#include "../carsfx/CARSFX_PreColWoosh.hpp"
#include "../carsfx/CARSFX_Rain.hpp"
#include "../carsfx/CARSFX_RoadNoise.hpp"
#include "../carsfx/CARSFX_Shifting.hpp"
#include "../carsfx/CARSFX_Siren.hpp"
#include "../carsfx/CARSFX_Skids.hpp"
#include "../carsfx/CARSFX_SparkChatter.hpp"
#include "../carsfx/CARSFX_TrafficFX.hpp"
#include "../carsfx/CARSFX_Turbo.hpp"
#include "../carsfx/CARSFX_WindNoise.hpp"
#include "../carsfx/SFXObj_Ambience.hpp"
#include "../carsfx/SFXObj_Collision.hpp"
#include "../carsfx/SFXObj_FEHUD.hpp"
#include "../carsfx/SFXObj_Helicopter.hpp"
#include "../carsfx/SFXObj_MomentStrm.hpp"
#include "../carsfx/SFXObj_NISStream.hpp"
#include "../carsfx/SFXObj_Pathfinder.hpp"
#include "../carsfx/SFXObj_Reverb.hpp"
#include "../carsfx/SFXObj_Speech.hpp"
#include "../carsfx/SFXObj_TruckFX.hpp"
#include "../carsfx/SFXObj_Woosh.hpp"
#include "../carsfx/SFXObj_WorldObject.hpp"
#include "../sfxctl/SFXCTL_3DCarPos.hpp"
#include "../sfxctl/SFXCTL_Tunnel.hpp"


#pragma inline_depth(0)
void RegisterSFX()
{
    CSTATEMGR_Base::RegisterSFX(CARSFX_SingleGinsuEng::GetStaticTypeInfo());
    CSTATEMGR_Base::RegisterSFX(CARSFX_DualGinsuEng::GetStaticTypeInfo());
    CSTATEMGR_Base::RegisterSFX(CARSFX_AEMSEngine::GetStaticTypeInfo());
    CSTATEMGR_Base::RegisterSFX(SFXObj_TruckFX::GetStaticTypeInfo());
    CSTATEMGR_Base::RegisterSFX(CARSFX_TruckWoosh::GetStaticTypeInfo());
    CSTATEMGR_Base::RegisterSFX(CARSFX_PreColWoosh::GetStaticTypeInfo());
    CSTATEMGR_Base::RegisterSFX(CARSFX_Skids::GetStaticTypeInfo());
    CSTATEMGR_Base::RegisterSFX(CARSFX_RoadNoise::GetStaticTypeInfo());
    CSTATEMGR_Base::RegisterSFX(CARSFX_Shift::GetStaticTypeInfo());
    CSTATEMGR_Base::RegisterSFX(CARSFX_Turbo::GetStaticTypeInfo());
    CSTATEMGR_Base::RegisterSFX(CARSFX_Nitrous::GetStaticTypeInfo());
    CSTATEMGR_Base::RegisterSFX(CARSFX_SparkChatter::GetStaticTypeInfo());
    CSTATEMGR_Base::RegisterSFX(CARSFX_WindNoise::GetStaticTypeInfo());
    CSTATEMGR_Base::RegisterSFX(CARSFX_WindWeather::GetStaticTypeInfo());
    CSTATEMGR_Base::RegisterSFX(CARSFX_BottomOut::GetStaticTypeInfo());
    CSTATEMGR_Base::RegisterSFX(CARSFX_Rain::GetStaticTypeInfo());
    CSTATEMGR_Base::RegisterSFX(SFXObj_Ambience::GetStaticTypeInfo());
    CSTATEMGR_Base::RegisterSFX(SFXObj_Collision::GetStaticTypeInfo());
    CSTATEMGR_Base::RegisterSFX(SFX_Common::GetStaticTypeInfo());
    CSTATEMGR_Base::RegisterSFX(SFXObj_Woosh::GetStaticTypeInfo());
    CSTATEMGR_Base::RegisterSFX(SFXObj_Speech::GetStaticTypeInfo());
    CSTATEMGR_Base::RegisterSFX(SFXObj_FEHUD::GetStaticTypeInfo());
    CSTATEMGR_Base::RegisterSFX(CARSFX_Siren::GetStaticTypeInfo());
    CSTATEMGR_Base::RegisterSFX(SFXObj_PFEATrax::GetStaticTypeInfo());
    CSTATEMGR_Base::RegisterSFX(CARSFX_TrafficEngine::GetStaticTypeInfo());
    CSTATEMGR_Base::RegisterSFX(CARSFX_TrafficHorn::GetStaticTypeInfo());
    CSTATEMGR_Base::RegisterSFX(CARSFX_TrafficWoosh::GetStaticTypeInfo());
    CSTATEMGR_Base::RegisterSFX(CARSFX_TrafficSkids::GetStaticTypeInfo());
    CSTATEMGR_Base::RegisterSFX(SFXObj_Helicopter::GetStaticTypeInfo());
    CSTATEMGR_Base::RegisterSFX(SFXObj_NISStream::GetStaticTypeInfo());
    CSTATEMGR_Base::RegisterSFX(SFXObj_MomentStrm::GetStaticTypeInfo());
    CSTATEMGR_Base::RegisterSFX(SFXObj_Reverb::GetStaticTypeInfo());
    CSTATEMGR_Base::RegisterSFX(SFXObj_WorldObject::GetStaticTypeInfo());
    CSTATEMGR_Base::RegisterSFX(CARSFX_TruckHorn::GetStaticTypeInfo());
    CSTATEMGR_Base::RegisterSFXCTL(SFXCTL_Pathfinder::GetStaticTypeInfo());
    CSTATEMGR_Base::RegisterSFXCTL(SFXCTL_AccelTrans::GetStaticTypeInfo());
    CSTATEMGR_Base::RegisterSFXCTL(SFXCTL_Engine::GetStaticTypeInfo());
    CSTATEMGR_Base::RegisterSFXCTL(SFXCTL_HybridMotor::GetStaticTypeInfo());
    CSTATEMGR_Base::RegisterSFXCTL(SFXCTL_Physics::GetStaticTypeInfo());
    CSTATEMGR_Base::RegisterSFXCTL(SFXCTL_TruckPhysics::GetStaticTypeInfo());
    CSTATEMGR_Base::RegisterSFXCTL(SFXCTL_Shifting::GetStaticTypeInfo());
    CSTATEMGR_Base::RegisterSFXCTL(SFXCTL_Wheel::GetStaticTypeInfo());
    CSTATEMGR_Base::RegisterSFXCTL(SFXCTL_Tunnel::GetStaticTypeInfo());
    CSTATEMGR_Base::RegisterSFXCTL(SFXCTL_MasterVol::GetStaticTypeInfo());
    CSTATEMGR_Base::RegisterSFXCTL(SFXCTL_GameState::GetStaticTypeInfo());
    CSTATEMGR_Base::RegisterSFXCTL(SFXCTL_3DMomentPos::GetStaticTypeInfo());
    CSTATEMGR_Base::RegisterSFXCTL(SFXCTL_Helicopter::GetStaticTypeInfo());
    CSTATEMGR_Base::RegisterSFXCTL(SFXCTL_3DCarPos::GetStaticTypeInfo());
    CSTATEMGR_Base::RegisterSFXCTL(SFXCTL_3DRearPos::GetStaticTypeInfo());
    CSTATEMGR_Base::RegisterSFXCTL(SFXCTL_3DColPos::GetStaticTypeInfo());
    CSTATEMGR_Base::RegisterSFXCTL(SFXCTL_3DScrapePos::GetStaticTypeInfo());
    CSTATEMGR_Base::RegisterSFXCTL(SFXCTL_3DTrafficPos::GetStaticTypeInfo());
    CSTATEMGR_Base::RegisterSFXCTL(SFXCTL_3DFountainPos::GetStaticTypeInfo());
    CSTATEMGR_Base::RegisterSFXCTL(SFXCTL_3DWooshPos::GetStaticTypeInfo());
    CSTATEMGR_Base::RegisterSFXCTL(SFXCTL_3DRightWheelPos::GetStaticTypeInfo());
    CSTATEMGR_Base::RegisterSFXCTL(SFXCTL_3DLeftWheelPos::GetStaticTypeInfo());
    CSTATEMGR_Base::RegisterSFXCTL(SFXCTL_3DRightWindPos::GetStaticTypeInfo());
    CSTATEMGR_Base::RegisterSFXCTL(SFXCTL_3DLeftWindPos::GetStaticTypeInfo());
    CSTATEMGR_Base::RegisterSFXCTL(SFXCTL_3DTrailerPos::GetStaticTypeInfo());
    CSTATEMGR_Base::RegisterSFXCTL(SFXCTL_3DHeliPos::GetStaticTypeInfo());
    CSTATEMGR_Base::RegisterSFXCTL(SFXCTL_3DVoiceActorPos::GetStaticTypeInfo());
}
#pragma inline_depth()


void RegisterStates()
{
    CSTATEMGR_Base::RegisterSTATE(EAXAITunerCar::GetStaticStateInfo());
    CSTATEMGR_Base::RegisterSTATE(EAXTrafficCar::GetStaticStateInfo());
    CSTATEMGR_Base::RegisterSTATE(EAXTunerCar::GetStaticStateInfo());
    CSTATEMGR_Base::RegisterSTATE(EAXTruck::GetStaticStateInfo());
    CSTATEMGR_Base::RegisterSTATE(EAXCopCar::GetStaticStateInfo());
    CSTATEMGR_Base::RegisterSTATE(CSTATE_Collision::GetStaticStateInfo());
    CSTATEMGR_Base::RegisterSTATE(CSTATE_Main::GetStaticStateInfo());
    CSTATEMGR_Base::RegisterSTATE(CSTATE_DriveBy::GetStaticStateInfo());
    CSTATEMGR_Base::RegisterSTATE(CSTATE_Music::GetStaticStateInfo());
    CSTATEMGR_Base::RegisterSTATE(CSTATE_Helicopter::GetStaticStateInfo());
    CSTATEMGR_Base::RegisterSTATE(CSTATE_WorldObject::GetStaticStateInfo());
}
