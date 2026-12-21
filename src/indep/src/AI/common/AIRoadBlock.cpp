#include "../AIRoadBlock.h"
#include "../../Sim/SimTypes.h"

// Explicit constructor on the named partial class; allocating factory is pending.
AIRoadBlock::AIRoadBlock(Sim::Param params )
    : Sim::Activity(1), IRoadBlock(this), VehicleList(), RoadblockSmackableList(),
      Pursuit(0), mDodged(false), mNumCopsDamaged(0), mNumCopsDestroyed(0),
      mNumSpikeStrips(0), mPerpCheatPoint(UMath::Vector3::kZero),
      mPerpCheatTime(0.0f), mPerpCheating(false)
{
}

#if defined(_MSC_VER) && defined(_M_IX86)
static_assert(sizeof(AIRoadBlock)==0xA8,"Complete roadblock allocation");
#endif

Sim::IActivity* AIRoadBlock::Construct(Sim::Param params)
{
    return new AIRoadBlock(params);
}

Sim::IActivity::Prototype _AIRoadBlock(UCrc32("AIRoadBlock"),&AIRoadBlock::Construct);

// PC 00432820..00432914. Both original vector members and bases are destroyed
// implicitly after DetachAll; the deleting wrapper is a separate zero-credit body.
AIRoadBlock::~AIRoadBlock()
{
    DetachAll();
}

bool AIRoadBlock::RemoveVehicle(IVehicle* vehicle)
{
    return Detach(vehicle);
}

int AIRoadBlock::GetNumCops()
{
    if (!VehicleList.data()) return 0;
    return static_cast<int>(VehicleList.end() - VehicleList.begin());
}

IVehicle* AIRoadBlock::IsComprisedOf(HSIMABLE obj)
{
    if (VehicleList.empty()) return 0;
    for (Vehicles::iterator iter = VehicleList.begin(); iter != VehicleList.end(); ++iter) {
        IVehicle* car = *iter;
        if (car->GetSimable()->GetOwnerHandle() == obj) return car;
    }
    return 0;
}

#pragma inline_depth(0)
void AIRoadBlock::AddSmackable(IPlaceableScenery* smackable, bool isSpikeStrip)
{
    RoadblockSmackableList.push_back(smackable);
    if (isSpikeStrip) ++mNumSpikeStrips;
}
#pragma inline_depth()


#include <algorithm>

bool AIRoadBlock::AddVehicle(IVehicle* vehicle)
{
    const bool attached=Attach(vehicle);
    IPursuitAI* pursuit=vehicle->PcQueryInterface<IPursuitAI>();
    if(pursuit) pursuit->StartRoadBlock();
    return attached;
}

#pragma optimize("s", on)
void AIRoadBlock::OnAttached(IAttachable* other)
{
    IVehicle* vehicle=other->PcQueryInterface<IVehicle>();
    if(vehicle) VehicleList.push_back(vehicle);
}
#pragma optimize("", on)

void AIRoadBlock::OnDetached(IAttachable* other)
{
    if(UTL::COM::Comparator(Pursuit)(other))
    {
        Pursuit=0;
        return;
    }
    IVehicle* vehicle;
    other->PcQueryInterface(&vehicle);
    if(vehicle) VehicleList.erase(std::find(VehicleList.begin(),VehicleList.end(),vehicle));
}

#include "../AITarget.h"
#include "../../interfaces/simables/IVehicle.h"
#include "../../interfaces/simmodels/IPlaceableScenery.h"
#include <cmath>
#include <cfloat>
extern "C" float rsqrt(float);

float AIRoadBlock::GetMinDistanceToTarget(float dT,float& distance,IVehicle** nearest)
{
    if (!GetPursuit() || !GetPursuit()->GetTarget()) return 200.0f;
    const UMath::Vector3& target=GetPursuit()->GetTarget()->GetPosition();
    (void)GetPursuit()->GetPursuitLevelAttrib();
    float closest=FLT_MAX,closestXZ=FLT_MAX;
    for (Vehicles::iterator it=VehicleList.begin();it!=VehicleList.end();++it) {
        IVehicle* vehicle=*it;
        if (!vehicle->IsActive() || vehicle->IsDestroyed()) continue;
        const float height=std::fabs(vehicle->GetPosition().y-target.y);
        const UMath::Vector3& point=vehicle->GetPosition();
        const float x=point.x-target.x,y=point.y-target.y,z=point.z-target.z;
        const float spatial=rsqrt((z*z+x*x)+y*y);
        const UMath::Vector3& planarPoint=vehicle->GetPosition();
        const float px=planarPoint.x-target.x,pz=planarPoint.z-target.z;
        const float planar=rsqrt(px*px+pz*pz);
        if (spatial<closest) {
            closest=spatial;
            if (nearest) *nearest=vehicle;
        }
        if (height<1.5f && planar<closestXZ) closestXZ=planar;
        if (spatial<300.0f) {
            IPursuitAI* pursuitAI=vehicle->PcQueryInterface<IPursuitAI>();
            if (pursuitAI) pursuitAI->SetWithinEngagementRadius();
        }
    }
    distance=closestXZ;
    if (dT>0.0f) {
        mPerpCheating=false;
        if (closestXZ<500.0f) {
            const float x=target.x-mRoadBlockCentre.x;
            const float y=target.y-mRoadBlockCentre.y;
            const float z=target.z-mRoadBlockCentre.z;
            if ((x*x+y*y)+z*z<90000.0f) {
                mPerpCheatTime+=dT;
                if (mPerpCheatTime>20.0f || GetPursuit()->GetPursuitStatus()==PS_COOL_DOWN)
                    mPerpCheating=true;
            }
            else {
                mPerpCheatPoint=target;
                mPerpCheatTime=0.0f;
            }
        }
    }
    return closest;
}

void AIRoadBlock::ReleaseAllSmackables()
{
    for (Smackables::iterator it=RoadblockSmackableList.begin();it!=RoadblockSmackableList.end();++it)
        (*it)->Destroy();
    Smackables empty;
    empty.swap(RoadblockSmackableList);
    mNumSpikeStrips=0;
}
