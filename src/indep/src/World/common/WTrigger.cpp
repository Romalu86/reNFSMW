#include "../../world/WTrigger.h"
#include <cstring>
#include <new>

WTrigger::WTrigger()
{
    memset(this, 0, sizeof(*this));
}

WTrigger::~WTrigger()
{
    if (!(fFlags&0x100u) && fEvents) ::operator delete(fEvents);
    if (WTriggerManager::Exists()) WTriggerManager::Get().DeleteRefs(this);
}

bool WTrigger::TestDirection(const UMath::Vector3& vec) const
{ if (!(!(fMatRow2Length.z * vec.z + fMatRow2Length.y * vec.y
             + fMatRow2Length.x * vec.x < 0.0f))) return false; return true; }

#include "../WGridManagedDynamicElem.h"
#include "WGrid.h"
#include "../../Main/Event.h"
#include "../../Main/EventDynamicData.h"
#include "../../interfaces/simables/IRigidBody.h"
#include "../../../libs/support/utility/UTLFastVector.h"

WTrigger::WTrigger(const UMath::Matrix4& matrix,float radius,float height,CARP::EventList* events,unsigned int flags)
{
    std::memcpy(this,&matrix,sizeof(matrix));
    if(matrix.v1.y<0.999f)flags|=0x1000U;
    fType=0;fShape=3;fFlags=flags;
    fEvents=events;fHeight=height;
    fPosRadius.x=matrix.v3.x;fPosRadius.y=matrix.v3.y;fPosRadius.z=matrix.v3.z;
    fPosRadius.w=radius;fMatRow2Length.w=radius;fMatRow0Width.w=radius;
}
void WTrigger::FireEvents(HSIMABLE__* simable)
{
    if(fEvents)
    {
        gEventDynamicData.Clear();
        gEventDynamicData.fhSimable=reinterpret_cast<unsigned int>(simable);
        gEventDynamicData.fPosition=fPosRadius;
        gEventDynamicData.fPosition.w=1.0f;
        gEventDynamicData.fTrigger=this;
        gEventDynamicData.fTriggerStimulus=WTriggerManager::Get().GetCurrentStimulus();
        EventManager::FireEventList(fEvents,false);
    }
    if(fFlags&2)Disable();
}
bool WTrigger::HasEvent(unsigned int event,const CARP::EventStaticData** result) const
{
    if(fEvents)return EventManager::ListHasEvent(fEvents,event,result);
    return false;
}
bool WTrigger::TestDirection(const UMath::Vector4* line) const
{
    const float x=line[1].x-line[0].x,y=line[1].y-line[0].y,z=line[1].z-line[0].z;
    return !((y*fMatRow2Length.y+z*fMatRow2Length.z)+x*fMatRow2Length.x<0.0f);
}
bool WTrigger::UpdatePos(const UMath::Vector3& position,unsigned int index)
{
    UMath::Vector4 oldPosition=fPosRadius;
    fPosRadius.x=position.x;fPosRadius.y=position.y;fPosRadius.z=position.z;
    WGridManagedDynamicElem::AddElem(&oldPosition,&fPosRadius,WGrid_kTrigger,index);
    return true;
}
bool WTriggerManager::CheckCollide(const UMath::Vector3& pos,float radius,const WTrigger* trig) const
{
    const float x=pos.x-trig->fPosRadius.x;
    const float z=pos.z-trig->fPosRadius.z;
    if (x*x+z*z<radius*radius)
    {
        const float halfHeight=trig->fHeight*0.5f;
        if (radius+pos.y>=trig->fPosRadius.y-halfHeight &&
           pos.y-radius<trig->fPosRadius.y+halfHeight)return true;
    }
    return false;
}
bool WTriggerManager::CheckCollide(const UMath::Vector3& pos,float radius,float height,float depth,const WTrigger* trig) const
{
    const float x=pos.x-trig->fPosRadius.x;
    const float z=pos.z-trig->fPosRadius.z;
    if (x*x+z*z<radius*radius)
    {
        const float halfHeight=trig->fHeight*0.5f;
        if (height+pos.y>=trig->fPosRadius.y-halfHeight &&
           pos.y-depth<trig->fPosRadius.y+halfHeight)return true;
    }
    return false;
}
void WTriggerManager::ProcessRB(IRigidBody* body,float dT)
{
    ++fIterCount;
    const unsigned int flags=body->GetTriggerFlags();
    if(!flags)return;
    const float radius=body->GetRadius();
    UTL::FastVector<unsigned int,16> nodes;
    nodes.reserve(64);
    WGrid& grid=WGrid::Get();
    grid.FindNodes(body->GetPosition(),radius,nodes);
    for(const unsigned int* ni=nodes.begin();ni!=nodes.end();++ni)
    {
        WGridNode* node=grid.fNodes[*ni];
        if(!node)continue;
        WGridNode::iterator it(node,WGrid_kTrigger);
        for(const unsigned int* index=it.GetIndPtr();index;index=it.GetIndPtr())
        {
            WTrigger* trigger=reinterpret_cast<WTrigger*>(*index);
            if(trigger->fIterStamp==fIterCount)continue;
            trigger->fIterStamp=fIterCount;
            if(trigger->IsEnabled(fSilencableEnabled) && (trigger->fFlags&flags) && CheckCollideRB(body,trigger,dT))
                SubmitForFire(*trigger,body->GetOwner()->GetInstanceHandle());
        }
    }
}
void WTriggerManager::ProcessSRB(IRigidBody* body,float dT)
{
    ++fIterCount;
    const unsigned int flags=body->GetTriggerFlags();
    if(!flags)return;
    float radius=body->GetRadius();
    if(1.5f>radius)radius=1.5f;
    UTL::FastVector<unsigned int,16> nodes;
    nodes.reserve(64);
    WGrid& grid=WGrid::Get();
    grid.FindNodes(body->GetPosition(),radius,nodes);
    for(const unsigned int* ni=nodes.begin();ni!=nodes.end();++ni)
    {
        WGridNode* node=grid.fNodes[*ni];
        if(!node)continue;
        WGridNode::iterator it(node,WGrid_kTrigger);
        for(const unsigned int* index=it.GetIndPtr();index;index=it.GetIndPtr())
        {
            WTrigger* trigger=reinterpret_cast<WTrigger*>(*index);
            if(trigger->fIterStamp==fIterCount)continue;
            trigger->fIterStamp=fIterCount;
            if(!trigger->IsEnabled(fSilencableEnabled) || !(trigger->fFlags&flags))continue;
            if(!body->GetOwner()->IsOwnedByPlayer() && (trigger->fFlags&0x80))continue;
            if(CheckCollideSRB(body,trigger,dT))SubmitForFire(*trigger,body->GetOwner()->GetInstanceHandle());
        }
    }
}

#include "../../physics/dynamics/collision.h"

bool WTriggerManager::CheckCollideRB(const IRigidBody* rb,const WTrigger* trigger,float dt) const
{
    const float radius=rb->GetRadius();
    const float range=radius+rb->GetSpeed()*dt+trigger->fPosRadius.w;
    const float rangeSquared=range*range;
    const UMath::Vector3& velocity=rb->GetLinearVelocity();
    UMath::Vector3 delta;
    delta.x=dt*velocity.x;delta.y=dt*velocity.y;delta.z=dt*velocity.z;
    const UMath::Vector3& current=rb->GetPosition();
    UMath::Vector3 position;
    position.x=delta.x+current.x;position.y=delta.y+current.y;position.z=delta.z+current.z;
    float x=trigger->fPosRadius.x-position.x,z=trigger->fPosRadius.z-position.z;
    if(trigger->fShape==2)
    {
        float y=trigger->fPosRadius.y-position.y;
        if((x*x+z*z)+y*y>rangeSquared)return false;
        if (!((trigger->fFlags&0x800U)&&!trigger->TestDirection(rb->GetLinearVelocity()))) return true;
        return false;
    }
    if(x*x+z*z>rangeSquared)return false;
    if((trigger->fFlags&0x800U)&&!trigger->TestDirection(rb->GetLinearVelocity()))return false;
    if(trigger->fShape==3)
    {
        float halfHeight=trigger->fHeight*0.5f;
        if (!(!(trigger->fPosRadius.y-halfHeight<=position.y+radius))) return trigger->fPosRadius.y+halfHeight>position.y-radius;
        return false;
    }
    if(trigger->fShape!=1)return false;
    UMath::Vector3 dimension;
    UMath::Matrix4 orientation;
    rb->GetDimension(dimension);rb->GetMatrix4(orientation);
    Dynamics::Collision::Geometry a(orientation,position,dimension,Dynamics::Collision::Geometry::BOX,delta);
    UMath::Matrix4 triggerMatrix;
    trigger->MakeMatrix(triggerMatrix,false,false);
    UMath::Vector3 extent;UMath::Vector4 center;
    extent.x=trigger->fMatRow0Width.w*0.5f;extent.y=trigger->fHeight*0.5f;extent.z=trigger->fMatRow2Length.w*0.5f;
    center=trigger->fPosRadius;center.w=1.0f;
    const UMath::Vector3 boxCenter={center.x,center.y,center.z};
    Dynamics::Collision::Geometry b(triggerMatrix,boxCenter,extent,Dynamics::Collision::Geometry::BOX,UMath::Vector3::kZero);
    return Dynamics::Collision::Geometry::FindIntersection(&a,&b,&a);
}
bool WTriggerManager::CheckCollideSRB(const IRigidBody* rb,const WTrigger* trigger,float dt) const
{
    UMath::Vector3 position=rb->GetPosition();
    const float radius=rb->GetRadius();
    float range=radius+rb->GetSpeed()*dt;
    const UMath::Vector3& velocity=rb->GetLinearVelocity();
    UMath::Vector3 delta;
    delta.x=dt*velocity.x;delta.y=dt*velocity.y;delta.z=dt*velocity.z;
    position.x+=delta.x;position.y+=delta.y;position.z+=delta.z;
    range+=trigger->fPosRadius.w;
    float rangeSquared=range*range;
    if(trigger->fShape==1)
    {
        if(trigger->fFlags&0x800U)
        {
            const UMath::Vector3& direction=rb->GetLinearVelocity();
            if((trigger->fMatRow2Length.z*direction.z+trigger->fMatRow2Length.y*direction.y)+direction.x*trigger->fMatRow2Length.x<0.0f)return false;
        }
        UMath::Vector3 dimension;
        dimension.x=radius;dimension.y=radius;dimension.z=radius;
        UMath::Matrix4 orientation;
        rb->GetMatrix4(orientation);
        Dynamics::Collision::Geometry sphere(orientation,position,dimension,Dynamics::Collision::Geometry::SPHERE,delta);
        UMath::Matrix4 triggerMatrix;
        trigger->MakeMatrix(triggerMatrix,false,false);
        UMath::Vector3 extent;UMath::Vector4 center;
        extent.x=trigger->fMatRow0Width.w*0.5f;extent.y=trigger->fHeight*0.5f;extent.z=trigger->fMatRow2Length.w*0.5f;
        center=trigger->fPosRadius;center.w=1.0f;
        const UMath::Vector3 boxCenter={center.x,center.y,center.z};
        Dynamics::Collision::Geometry box(triggerMatrix,boxCenter,extent,Dynamics::Collision::Geometry::BOX,UMath::Vector3::kZero);
        return Dynamics::Collision::Geometry::FindIntersection(&box,&sphere,&box);
    }
    if(trigger->fShape==2)
    {
        float z=trigger->fPosRadius.z-position.z,x=trigger->fPosRadius.x-position.x,y=trigger->fPosRadius.y-position.y;
        if(!((y*y+x*x)+z*z<rangeSquared))return false;
        if((trigger->fFlags&0x800U)&&!trigger->TestDirection(rb->GetLinearVelocity()))return false;
        return true;
    }
    if(trigger->fShape!=3)return false;
    float z=trigger->fPosRadius.z-position.z,x=trigger->fPosRadius.x-position.x;
    if(!(x*x+z*z<rangeSquared))return false;
    if((trigger->fFlags&0x800U)&&!trigger->TestDirection(rb->GetLinearVelocity()))return false;
    float halfHeight=trigger->fHeight*0.5f;
    if(!(trigger->fPosRadius.y-halfHeight<=position.y+radius))return false;
    return trigger->fPosRadius.y+halfHeight>position.y-radius;
}

extern "C" float rsqrt(float);
WTrigger::WTrigger(const UMath::Matrix4& mat, const UMath::Vector3& dimensions,
    CARP::EventList* eventList, unsigned int flags)
{
    std::memcpy(this, &mat, sizeof(mat));
    fShape = 1;
    fHeight = dimensions.y + dimensions.y;
    fEvents = eventList;
    fFlags = flags;
    fType = 0;
    fPosRadius.x = mat.v3.x;
    fPosRadius.y = mat.v3.y;
    fPosRadius.z = mat.v3.z;
    fPosRadius.w = rsqrt((dimensions.x * dimensions.x
        + dimensions.z * dimensions.z) + dimensions.y * dimensions.y);
    fMatRow0Width.w = dimensions.x + dimensions.x;
    fMatRow2Length.w = dimensions.z + dimensions.z;
}

void WTrigger::UpdateBox(const UMath::Matrix4& mat, const UMath::Vector3& dimension)
{
    const UMath::Vector4 oldPosition = fPosRadius;
    unsigned int flags = fFlags;
    CARP::EventList* events = fEvents;
    std::memcpy(this, &mat, sizeof(mat));
    fShape = 1;
    if (mat.v1.y < 0.999f)
        flags |= 0x1000u;
    else
        flags &= ~0x1000u;
    fHeight = dimension.y + dimension.y;
    fFlags = flags;
    fType = 0;
    fEvents = events;
    fPosRadius.x = mat.v3.x;
    fPosRadius.y = mat.v3.y;
    fPosRadius.z = mat.v3.z;
    fPosRadius.w = rsqrt((dimension.x * dimension.x
        + dimension.z * dimension.z) + dimension.y * dimension.y);
    fMatRow0Width.w = dimension.x + dimension.x;
    fMatRow2Length.w = dimension.z + dimension.z;
    WGridManagedDynamicElem::AddElem(&oldPosition, &fPosRadius,
        WGrid_kTrigger, reinterpret_cast<unsigned int>(this));
}


#include "../../world/WCollisionAssets.h"
#include <set>

// Original CPP-local records and standard-set base. Historical STL node/layout
// details remain a separate ABI dependency; no substitute allocator is introduced.
struct FireOnExitRec
{
    FireOnExitRec(WTrigger& trigger, HSIMABLE__* hSimable)
        : mTrigger(trigger), mhSimable(hSimable) {}
    bool operator==(const FireOnExitRec& rhs) const;
    bool operator<(const FireOnExitRec& rhs) const
    {
        if (mhSimable < rhs.mhSimable) return true;
        return &mTrigger < &rhs.mTrigger;
    }
    WTrigger& mTrigger;
    HSIMABLE__* mhSimable;
};
// Original0196691C/01966940: standard allocator set,12-byte tree. Reuse the
// existing native standard-allocator provider, including its STL allocation
// label, instead of exposing a modern standard-library container layout.
class FireOnExitList : public UTL::Std::NativeSet<FireOnExitRec>
{
public:
    static void* operator new(std::size_t size)
    { return gFastMem.Alloc(static_cast<unsigned int>(size), 0); }
    static void operator delete(void* mem, std::size_t size)
    { if (mem) gFastMem.Free(mem, static_cast<unsigned int>(size), 0); }
};
static_assert(sizeof(FireOnExitList)==12,"Native fire-on-exit tree extent");

WTriggerManager* WTriggerManager::fgTriggerManager = 0;

WTriggerManager::WTriggerManager()
    : fSilencableEnabled(true), fgFireOnExitList(0), fIterCount(0)
{
    fgFireOnExitList = new FireOnExitList;
}
WTriggerManager::~WTriggerManager()
{
    delete fgFireOnExitList;
}
void WTriggerManager::Init()
{
    fgTriggerManager = new WTriggerManager;
    Restart();
    for (unsigned int i = 0; i < WCollisionAssets::Get().NumTriggers(); ++i)
    {
        if (WCollisionAssets::Get().Trigger(i).fFlags & 0x200u)
            WCollisionAssets::Get().Trigger(i).fFlags &= ~0x400u;
    }
}
// Whole native shutdown in0078A07C..0078A0BD. Manager destructor and both
// original FastMem allocations retain their real typed ownership.
void WTriggerManager::Shutdown()
{
    delete fgTriggerManager;
    fgTriggerManager=0;
}
void WTriggerManager::Restart()
{
    fgTriggerManager->fgFireOnExitList->clear();
    Get().EnableSilencables();
}
void WTriggerManager::ClearAllFireOnExit()
{
    if (fgFireOnExitList) fgFireOnExitList->clear();
}
void WTriggerManager::SubmitForFire(WTrigger& trig, HSIMABLE__* hSimable)
{
    if (trig.fFlags & 0x8000u)
    {
        ISimable* iSimable = ISimable::FindInstance(hSimable);
        if (iSimable) fgFireOnExitList->insert(FireOnExitRec(trig, hSimable));
        else trig.FireEvents(hSimable);
    }
    if (trig.fFlags & 0x40000u) trig.FireEvents(hSimable);
    if (!(trig.fFlags & 0x48000u)) trig.FireEvents(hSimable);
}
void WTriggerManager::DeleteRefs(const WTrigger* trig)
{
    for (FireOnExitList::const_iterator iter = fgFireOnExitList->begin();
         iter != fgFireOnExitList->end();)
    {
        if (trig == &iter->mTrigger)
        {
            FireOnExitList::const_iterator newlocation = iter;
            ++newlocation;
            fgFireOnExitList->erase(iter);
            iter = newlocation;
            if (iter == fgFireOnExitList->end()) return;
        }
        ++iter;
    }
}
void WTriggerManager::Update(float dT)
{
    fProcessingStimulus = 1;
    IRigidBody* const* enditer = IRigidBody::GetList().end();
    for (IRigidBody* const* iter = IRigidBody::GetList().begin();
         iter != enditer; ++iter)
    {
        IRigidBody* rigidBody = *iter;
        if (rigidBody->IsSimple()) ProcessSRB(rigidBody, dT);
        else ProcessRB(rigidBody, dT);
    }
    fProcessingStimulus = 2;
    for (FireOnExitList::iterator iter = fgFireOnExitList->begin();
         iter != fgFireOnExitList->end();)
    {
        ISimable* iSimable = ISimable::FindInstance(iter->mhSimable);
        if (iSimable)
        {
            IRigidBody* iRigidBody = iSimable->GetRigidBody();
            if (iRigidBody)
            {
                bool result;
                if (iRigidBody->IsSimple())
                    result = CheckCollideSRB(iRigidBody, &iter->mTrigger, dT);
                else
                    result = CheckCollideRB(iRigidBody, &iter->mTrigger, dT);
                if (result == true) { ++iter; continue; }
                iter->mTrigger.FireEvents(iter->mhSimable);
            }
        }
        FireOnExitList::iterator newlocation = iter;
        ++newlocation;
        fgFireOnExitList->erase(iter);
        iter = newlocation;
        if (iter == fgFireOnExitList->end()) return;
    }
}
void WTriggerManager::GetIntersectingTriggers(const UMath::Vector3& pt,
    float radius, WTriggerList* triggerList) const
{
    ++fIterCount;
    UTL::FastVector<unsigned int, 16> nodeInds;
    nodeInds.reserve(64);
    const WGrid& grid = WGrid::Get();
    grid.FindNodes(pt, radius, nodeInds);
    for (unsigned int* iter = nodeInds.begin(); iter != nodeInds.end(); ++iter)
    {
        WGridNode* gridNode = grid.fNodes[*iter];
        if (gridNode)
        {
            WGridNode::iterator eIter(gridNode, WGrid_kTrigger);
            const unsigned int* indPtr;
            while ((indPtr = eIter.GetIndPtr()) != 0)
            {
                WTrigger& trig = *reinterpret_cast<WTrigger*>(*indPtr);
                if (trig.fIterStamp != fIterCount)
                {
                    trig.fIterStamp = fIterCount;
                    const long double x = static_cast<float>(pt.x) - trig.fPosRadius.x;
                    const long double z = static_cast<float>(pt.z) - trig.fPosRadius.z;
                    const long double range = static_cast<float>(radius) + trig.fPosRadius.w;
                    if (z*z + x*x < range*range) triggerList->push_back(&trig);
                }
            }
        }
    }
}

class bChunk;

// Original slot23 in LoaderTable/UnloaderTable; complete PC handlers.
int LoaderTrigger(bChunk* chunk ) { return 0; }
int UnloaderTrigger(bChunk* chunk ) { return 0; }
