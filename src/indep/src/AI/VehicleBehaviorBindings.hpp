#pragma once
// Private current-build bindings. Original game methods remain in their proven owners.
#include "AIVehicle.h"
#include "AIVehiclePursuit.h"
#include "AIVehicleCopCar.h"
#include "AIVehicleHelicopter.h"
#include "AdaptivePIDController.h"
#include "AITarget.h"
#include "../World/WCollisionMgr.h"
#include "../World/WWorldPos.h"
#include "../World/TrackPath.hpp"
#include "../World/HeliSheet.hpp"
#include "../Gameplay/GRaceStatus.h"
#include "../Gameplay/GRaceDatabase.h"
#include "../Gameplay/GManager.h"
#include "../Gameplay/GInfractionManager.h"
#include "../Frontend/Database/FEDatabase.hpp"
#include "../Generated/AttribSys/classes/smackable.h"
#include "../Generated/AttribSys/classes/collisionreactions.h"
#include "../Generated/AttribSys/classes/pursuitlevels.h"
#include "../Generated/AttribSys/classes/pursuitsupport.h"
#include "../Generated/Messages/MForcePursuitStart.h"
#include "../EAXSound/Stream/SpeechManager.hpp"
#include "../speech/SoundAI.h"
#include "../ecstasy/Ecstasy.hpp"
#include "../interfaces/simactivities/ICopMgr.h"
#include "../interfaces/simentities/IPlayer.h"
#include <new>
class AIVehicleHuman;
extern float Max_Chopper_Accel,Min_Chopper_Accel,Chopper_Ratio;
extern bool bIgnoreHeliSheet,bToggleAiControl;
extern float kHeliVisualSphere;
extern Table CatchupGlueTable,SlowDownGlueTable,PidProportionalTable,PidDerivativeTable,PidIntegralTable;
extern Table HumanDrivingLookAheadTable,HumanDragLookAheadTable;
extern Graph HeadingErrorModelGraph;
namespace VehicleClass { extern const UCrc32 CHOPPER; }
typedef UTL::Collections::ListableSet<IVehicle,20,eVehicleList,VEHICLE_MAX> VehicleLists;
typedef UTL::Collections::ListableSet<IPlayer,8,ePlayerList,PLAYER_MAX> PlayerLists;
typedef UTL::Collections::Listable<IRoadBlock,8> RoadBlockLists;
extern "C" float rsqrt(float);
void PcCrossUMathVector3(const UMath::Vector3&,const UMath::Vector3&,UMath::Vector3&);
float PcDistanceSquaredUMathVector3(const UMath::Vector3&,const UMath::Vector3&);
float PcClampedRangeFraction(float,float,float);
void PcScaleUMathVector3(const UMath::Vector3&,float,UMath::Vector3&);
void PcMultiplyAddUMathVector3(const UMath::Vector3&,float,const UMath::Vector3&,UMath::Vector3&);
void PcSubtractUMathVector3(const UMath::Vector3&,const UMath::Vector3&,UMath::Vector3&);
float PcScalarAbsoluteOrdered(float);float PcClampScalarSymmetric(float,float);
float PcClampScalarUpperFirst(float,float,float);float PcClampScalar(float,float,float);
void PcNormalizeUMathVector3Threshold(const UMath::Vector3&,UMath::Vector3&);
void PcNormalizeUMathVector3(const UMath::Vector3&,UMath::Vector3&);
float PcDistanceUMathVector3(const UMath::Vector3&,const UMath::Vector3&);
float PcMagnitudeUMathVector3(const UMath::Vector3&);
float PcNormalizeUMathVector3InPlace(UMath::Vector3&);
void PcNormalizedCrossUMathVector3(const UMath::Vector3&,const UMath::Vector3&,UMath::Vector3&);
bVector3* PcNormalizeVector3(bVector3*,const bVector3*);
bVector3* PcCrossVector3(bVector3*,const bVector3*,const bVector3*);
int AmIinATunnel(eView*,int);
const WRoadSegment* GetAttachedDirectionalSegment(const WRoadNode*,short);
struct VehicleFamilyBindings;
