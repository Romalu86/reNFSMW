#include "../../../libs/support/utility/UMath.h"
#include "../../ecstasy/Ecstasy.hpp"
#include "../../camera/Camera.hpp"
#include "../../world/WRoadNetwork.h"
#include "../../Math/SimRandom.h"
#include "../../Sim/Simulation.h"
#include "../AISpawnManager.hpp"
#include "../../interfaces/simables/IAI.h"

float AISpawnManager::mMaxGatherDist=0.0f;
int AISpawnManager::mSpawnSegment[AISpawnManager::kMaxSpawnSegments];
int AISpawnManager::mNumSpawnSegments=0;


AISpawnManager::AISpawnManager(float minSpawnDist,float maxSpawnDist)
    : mMinSpawnDist(minSpawnDist),mMaxSpawnDist(maxSpawnDist)
{
    mMaxGatherDist=maxSpawnDist>mMaxGatherDist ? maxSpawnDist : mMaxGatherDist;
    for (int i=0;i<kMaxSpawnSegments;++i) mSpawnSegment[i]=-1;
}


AISpawnManager::~AISpawnManager() {}


#pragma optimize("y", off)
#pragma inline_depth(0)
void AISpawnManager::GetBasePosition(UMath::Vector3& basePos)
{
    eView* view=eGetView(1,false);
    if (!view->IsActive()) { basePos=UMath::Vector3::kZero; return; }
    const bVector3& value=*view->GetCamera()->GetPosition();
    basePos.x=-value.y;
    basePos.y=value.z;
    basePos.z=value.x;
}
#pragma inline_depth()
#pragma optimize("", on)


#pragma optimize("y", off)
#pragma inline_depth(0)
void AISpawnManager::GetBaseForwardVector(UMath::Vector3& baseForwardVec)
{
    eView* view=eGetView(1,false);
    if (!view->IsActive()) { baseForwardVec=UMath::Vector3::kZero; return; }
    const bVector3& value=*view->GetCamera()->GetDirection();
    baseForwardVec.x=-value.y;
    baseForwardVec.y=value.z;
    baseForwardVec.z=value.x;
}
#pragma inline_depth()
#pragma optimize("", on)


#pragma optimize("y", off)
bool AISpawnManager::GetSpawnPointOnSegment(short& segInd,char& laneInd,float& timeStep)
{
    const WRoadSegment* segment=WRoadNetwork::Get().GetSegment(segInd);
    static unsigned int lastSpawnLane=0;
    timeStep=Sim::GetRandom()._SimRandom_Float();
    int lanes=WRoadNetwork::Get().GetSegmentNumTrafficLanes(*segment);
    if (lanes<1) lanes=1;
    unsigned int lane=lastSpawnLane++%lanes;
    laneInd=static_cast<char>(WRoadNetwork::Get().GetSegmentTrafficLaneInd(*segment,lane));
    return true;
}
#pragma optimize("", on)


// Whole native spawn search, road scanning and visibility checks. Native
// object/data geometry is retained; source-only bindings add no game fields.
#include "../../interfaces/simentities/IPlayer.h"
#include "../../interfaces/simables/IVehicle.h"
#include "../../world/TrackPath.hpp"
#include <new>
extern "C" float rsqrt(float);
float PcDistanceSquaredUMathVector3(const UMath::Vector3&,const UMath::Vector3&);
void PcNormalizeUMathVector3Threshold(const UMath::Vector3&,UMath::Vector3&);







#include "../../interfaces/simables/IRigidBody.h"

bool AISpawnManager::RespawnAvailable(const UMath::Vector3& position,float time )
{
    UMath::Vector3 base;
    GetBasePosition(base);
    const long double dx=(base.x)-position.x;
    const long double dz=(base.z)-position.z;
    const float squared=static_cast<float>(dx*dx+dz*dz);
    const long double distance=rsqrt(squared);
    if (!(distance>mMinSpawnDist)) return false;
    if (distance>(static_cast<long double>(mMaxSpawnDist)+mMinSpawnDist)*0.5f) return true;
    if (!eGetView(1,false)->IsActive()) return false;
    UMath::Vector3 forward;
    GetBaseForwardVector(forward);
    UMath::Vector3 direction={position.x-base.x,position.y-base.y,position.z-base.z};
    PcNormalizeUMathVector3Threshold(direction,direction);
    const long double facing=((forward.z)*direction.z+
        (direction.x)*forward.x)+(forward.y)*direction.y;
    if (!(facing<=0.800000011920929f)) return false;
    return facing>=-0.7070000171661377f;
}

#pragma optimize("y", off)
bool AISpawnManager::CheckSpawnPosition(const UMath::Vector3& position,bool checkTraffic,
                                       int lane,int node,bool checkDistance)
{
    UMath::Vector3 base;
    GetBasePosition(base);
    const long double dx=(base.x)-position.x;
    const long double dz=(base.z)-position.z;
    const float squared=static_cast<float>(dx*dx+dz*dz);
    const long double distance=rsqrt(squared);
    if (checkDistance && (!(distance>=mMinSpawnDist) || distance>mMaxSpawnDist)) return false;
    const bVector2 point(position.z, -position.x);
    if (TheTrackPathManager.FindZone(&point,TRACK_PACH_ZONE_NO_COP_SPAWN,0)) return false;
    const IVehicle::List& vehicles=IVehicle::GetList(VEHICLE_ALL);
    for (IVehicle* const* it=vehicles.begin();it!=vehicles.end();++it) {
        IVehicle* vehicle=*it;
        if (!vehicle->IsActive()) continue;
        ISimable* simable=vehicle->GetSimable();
        IVehicleAI* ai=vehicle->GetAIVehiclePtr();
        if (!simable || !ai) continue;
        WRoadNav* nav=ai->GetDriveToNav();
        if (!nav) continue;
        const UMath::Vector3 other_position=simable->GetRigidBody()->GetPosition();
        const float distance_squared=PcDistanceSquaredUMathVector3(position,other_position);
        float exclusion_squared=1600.0f;
        if (checkTraffic && nav->GetNavType()==WRoadNav::kTypeTraffic) {
            const bool same_lane=(nav->GetLaneInd()==lane || nav->GetToLaneInd()==lane) && nav->GetNodeInd()==node;
            exclusion_squared=vehicle->IsDestroyed() || same_lane?225.0f:25.0f;
        }
        if (distance_squared<exclusion_squared) return false;
    }
    return true;
}
#pragma optimize("", on)

void AISpawnManager::RefreshSpawnData()
{
    WRoadNetwork& network=WRoadNetwork::Get();
    if (!network.IsValid()) return;
    static int currentSpawnIndex=0;
    static int spawnSegmentIndex=0;
    static int currentSegmentIndex=0;
    const int segment_count=static_cast<int>(network.GetNumSegments());
    const int gather_end=segment_count<currentSegmentIndex+20?segment_count:currentSegmentIndex+20;
    network.IncSegmentStamp();
    const float gather_distance=mMaxGatherDist;
    UMath::Vector3 position;
    GetBasePosition(position);
    UMath::Vector3 velocity=UMath::Vector3::kZero;
    if (IPlayer::Count(PLAYER_ALL)) {
        IPlayer* player=IPlayer::First(PLAYER_ALL);
        if (player && player->GetSimable()) velocity=player->GetSimable()->GetRigidBody()->GetLinearVelocity();
    }
    position.x+=velocity.x;
    position.z+=velocity.z;
    for (int index=currentSegmentIndex;index<gather_end;++index) {
        const WRoadSegment* segment=network.GetSegment(index);
        if (segment->IsDecision() || !segment->IsTrafficAllowed() || !(segment->GetLength()>10.0f)) continue;
        float first;
        {
            const UMath::Vector3& node_position=network.GetNode(static_cast<unsigned short>(segment->fNodeIndex[0]))->fPosition;
            const float dx=static_cast<float>(position.x)-node_position.x;
            const float dy=static_cast<float>(position.y)-node_position.y;
            const float dz=static_cast<float>(position.z)-node_position.z;
            first=rsqrt(static_cast<float>((dz*dz+dy*dy)+dx*dx));
        }
        float second;
        {
            const UMath::Vector3& node_position=network.GetNode(static_cast<unsigned short>(segment->fNodeIndex[1]))->fPosition;
            const float dx=static_cast<float>(position.x)-node_position.x;
            const float dy=static_cast<float>(position.y)-node_position.y;
            const float dz=static_cast<float>(position.z)-node_position.z;
            second=rsqrt(static_cast<float>((dz*dz+dy*dy)+dx*dx));
        }
        const float radius=static_cast<float>(gather_distance)+50.0f;
        if (first>radius && second>radius) continue;
        mSpawnSegment[spawnSegmentIndex]=index;
        ++spawnSegmentIndex;
        if (mNumSpawnSegments<spawnSegmentIndex) mNumSpawnSegments=spawnSegmentIndex;
        if (spawnSegmentIndex>=kMaxSpawnSegments) spawnSegmentIndex=0;
    }
    currentSegmentIndex=gather_end<segment_count?gather_end:0;
    const int cleanup_end=currentSpawnIndex+5<kMaxSpawnSegments?currentSpawnIndex+5:kMaxSpawnSegments;
    for (int index=currentSpawnIndex;index<cleanup_end;++index) {
        if (mSpawnSegment[index]<0) continue;
        const WRoadSegment* segment=network.GetSegment(mSpawnSegment[index]);
        float first;
        {
            const UMath::Vector3& node_position=network.GetNode(static_cast<unsigned short>(segment->fNodeIndex[0]))->fPosition;
            const float dx=static_cast<float>(position.x)-node_position.x;
            const float dy=static_cast<float>(position.y)-node_position.y;
            const float dz=static_cast<float>(position.z)-node_position.z;
            first=rsqrt(static_cast<float>((dz*dz+dy*dy)+dx*dx));
        }
        float second;
        {
            const UMath::Vector3& node_position=network.GetNode(static_cast<unsigned short>(segment->fNodeIndex[1]))->fPosition;
            const float dx=static_cast<float>(position.x)-node_position.x;
            const float dy=static_cast<float>(position.y)-node_position.y;
            const float dz=static_cast<float>(position.z)-node_position.z;
            second=rsqrt(static_cast<float>((dz*dz+dy*dy)+dx*dx));
        }
        const float radius=static_cast<float>(gather_distance)+50.0f;
        if (first>radius && second>radius) mSpawnSegment[index]=-1;
    }
    currentSpawnIndex=cleanup_end<kMaxSpawnSegments?cleanup_end:0;
}

bool AISpawnManager::GetSpawnLocation(short& segInd,char& laneInd,float& timeStep)
{
    RefreshSpawnData();
    if (mNumSpawnSegments<=0) return false;
    segInd=static_cast<short>(mSpawnSegment[Sim::GetRandom()._SimRandom_IntRange(mNumSpawnSegments)]);
    if (segInd<0 || WRoadNetwork::Get().GetSegment(segInd)->fRoadID==-1) return false;
    if (!GetSpawnPointOnSegment(segInd,laneInd,timeStep)) return false;
    WRoadNav nav;
    nav.SetNavType(WRoadNav::kTypeTraffic);
    nav.SetLaneType(WRoadNav::kLaneTraffic);
    nav.InitAtSegment(segInd,laneInd,timeStep);
    const UMath::Vector3 position=nav.GetPosition();
    if (!(nav.IsValid())) return false;
    return CheckSpawnPosition(position,true,laneInd,nav.GetNodeInd(),true);
}
