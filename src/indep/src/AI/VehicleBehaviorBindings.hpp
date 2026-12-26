#pragma once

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
extern "C" float rsqrt(float x);
void PcCrossUMathVector3(const UMath::Vector3& first,const UMath::Vector3& second,UMath::Vector3& destination);
float PcDistanceSquaredUMathVector3(const UMath::Vector3& first,const UMath::Vector3& second);
float PcClampedRangeFraction(float value,float minimum,float maximum);
void PcScaleUMathVector3(const UMath::Vector3& source,float scale,UMath::Vector3& destination);
void PcMultiplyAddUMathVector3(const UMath::Vector3& first,float scale,const UMath::Vector3& second,UMath::Vector3& destination);
void PcSubtractUMathVector3(const UMath::Vector3& first,const UMath::Vector3& second,UMath::Vector3& destination);
float PcScalarAbsoluteOrdered(float value);float PcClampScalarSymmetric(float value,float limit);
float PcClampScalarUpperFirst(float value,float minimum,float maximum);float PcClampScalar(float value,float minimum,float maximum);
void PcNormalizeUMathVector3Threshold(const UMath::Vector3& source,UMath::Vector3& destination);
void PcNormalizeUMathVector3(const UMath::Vector3& source,UMath::Vector3& destination);
float PcDistanceUMathVector3(const UMath::Vector3& first,const UMath::Vector3& second);
float PcMagnitudeUMathVector3(const UMath::Vector3& vector);
float PcNormalizeUMathVector3InPlace(UMath::Vector3& vector);
void PcNormalizedCrossUMathVector3(const UMath::Vector3& first,const UMath::Vector3& second,UMath::Vector3& destination);
bVector3* PcNormalizeVector3(bVector3* destination,const bVector3* source);
bVector3* PcCrossVector3(bVector3* destination,const bVector3* first,const bVector3* second);
int AmIinATunnel(eView* view,int CheckOverPass);
const WRoadSegment* GetAttachedDirectionalSegment(const WRoadNode* node,short segInd);
struct VehicleFamilyBindings;
