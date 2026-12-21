#include "CarRenderInfo.hpp"
#include "VehicleRenderConn.h"
#include "CarLoader.hpp"
#include "Damagezones.h"
#include "../World/interfaces/IVehicleDamageBehaviour.h"
#include "../ecstasy/Ecstasy.hpp"
#include "../ecstasy/eMath.hpp"
#include "../camera/CameraMover.hpp"
#include "Rain.hpp"
#include "WCollider.h"
#include "../frontend/Database/VehicleDB.hpp"
#include <cstdint>
#include <cmath>
#include <new>

namespace VehicleFX { enum ID; }
extern float RealTimeElapsed;
extern int UsePrecompositeVinyls;

// Original static member0182C3A8; PC903690 initial value is0x0FFF.
int VehicleRenderConn::mOpenSkinSlots=0x0FFF;




void RefreshAllFrontEndCarRenderInfos(CarType type);

// Original own constructor01826DEC; complete PC inlining00750BF8..00750C14
// copies exactly the local matrix and initializes the two observed fields.
VehicleRenderConn::Effect::Effect(const bMatrix4* matrix)
{
    PcCopyMatrix4(&mLocalMatrix,matrix);
    mEmitterGroup=0;mKey=0;
}

// Original class allocation interface; native OnLoaded calls FastMem::Alloc
// with the actual96-byte object size and zero allocation parameters.
void* VehicleRenderConn::Effect::operator new(std::size_t size)
{
    return gFastMem.Alloc(static_cast<unsigned int>(size),0);
}

VehicleRenderConn::Effect::~Effect()
{
    if (mEmitterGroup)
    {
        mEmitterGroup->UnSubscribe();
        delete mEmitterGroup;
        mEmitterGroup=0;
    }
}

void VehicleRenderConn::Effect::Stop()
{
    if (mEmitterGroup) mEmitterGroup->Disable();
}

void HandleEmitterGroupDelete(void* parameter, EmitterGroup*)
{
    static_cast<VehicleRenderConn::Effect*>(parameter)->ResetEmitterGroup();
}

void VehicleRenderConn::Effect::Fire(const bMatrix4* worldmatrix,
    unsigned int emitterkey, float intensity, const bVector3* velocity) const
{
    Attrib::Gen::emittergroup attributes(emitterkey,0,0);
    if (attributes.GetCollection())
    {
        EmitterGroup* group=gEmitterSystem.CreateEmitterGroup(attributes.GetCollection(),0x10C00000u);
        if (group)
        {
            group->SetIntensity(intensity);
            group->MakeOneShot(true);
            group->SetAutoUpdate(true);
            if (worldmatrix)
            {
                bMatrix4 matrix;
                eMulMatrix(&matrix,const_cast<bMatrix4*>(&mLocalMatrix),const_cast<bMatrix4*>(worldmatrix));
                group->SetLocalWorld(&matrix);
            }
            else group->SetLocalWorld(&mLocalMatrix);
            if (!(velocity)) return;
            group->SetInheritVelocity(velocity);
        }
    }
}

void VehicleRenderConn::Effect::Update(const bMatrix4* worldmatrix,
    unsigned int emitterkey, float dT, float intensity, const bVector3* velocity)
{
    if (emitterkey != mKey)
    {
        if (mEmitterGroup)
        {
            mEmitterGroup->UnSubscribe();
            delete mEmitterGroup;
            mEmitterGroup=0;
        }
        mKey=emitterkey;
        if (!emitterkey) return;
        Attrib::Gen::emittergroup attributes(emitterkey,0,0);
        if (!attributes.GetCollection()) return;
        mEmitterGroup=gEmitterSystem.CreateEmitterGroup(attributes.GetCollection(),0x10800000u);
        if (mEmitterGroup)
            mEmitterGroup->SubscribeToDeletion(this,HandleEmitterGroupDelete);
    }
    if (mEmitterGroup)
    {
        if (worldmatrix)
        {
            bMatrix4 matrix;
            eMulMatrix(&matrix,&mLocalMatrix,const_cast<bMatrix4*>(worldmatrix));
            mEmitterGroup->SetLocalWorld(&matrix);
        }
        else mEmitterGroup->SetLocalWorld(&mLocalMatrix);
        mEmitterGroup->Enable();
        mEmitterGroup->SetIntensity(intensity);
        mEmitterGroup->MakeOneShot(false);
        if (velocity) mEmitterGroup->SetInheritVelocity(velocity);
        mEmitterGroup->Update(dT);
    }
}

VehicleRenderConn::VehicleRenderConn(const Sim::ConnectionData& data, CarType type)
    : Sim::Connection(data), mAttributes(static_cast<const Attrib::Collection*>(0),0,0),
      mState(S_None), mCarType(type), mWorldRef(0), mRideInfo(0), mRenderInfo(0),
      mHide(false), mWCollider(0), mSkinSlot(0)
{
    mModelOffset.x=0.0f; mModelOffset.y=0.0f;
    mModelOffset.z=0.0f; mModelOffset.w=0.0f;
    mAttributes.ChangeWithDefault(Attrib::StringToLowerCaseKey(CarTypeInfoArray[type].BaseModelName));
}

void VehicleRenderConn::OnClose() { delete this; }

// PC0075D100..0075D19A; own PS2 destructor0182AADC.
VehicleRenderConn::~VehicleRenderConn()
{
    if(mRenderInfo) mRenderInfo->SetCollider(0);
    if(mWCollider) {
        WCollider::Destroy(mWCollider);
        mWCollider=0;
    }
    Unload();
}

// PC0075D220..0075D31F; own PS2 Load0182C3CC.
bool VehicleRenderConn::Load(unsigned int worldid,CarRenderUsage usage,bool commit,
    const FECustomizationRecord* customizations)
{
    if(mRenderInfo || mCarType==static_cast<CarType>(-1)) return false;
    mWorldRef.Set(worldid);
    void* memory=::operator new[](sizeof(RideInfo));
    mRideInfo=memory ? new(memory) RideInfo : 0;
    mRideInfo->Init(mCarType,usage,0,0);
    if(CarInfo_IsSkinned(mCarType)) {
        const int first=UsePrecompositeVinyls ? 5 : 1;
        const int last=UsePrecompositeVinyls ? 12 : 4;
        for(int slot=first;slot<=last;++slot) {
            const unsigned int mask=1u<<(slot-1);
            if((mOpenSkinSlots&mask)!=0) {
                mOpenSkinSlots&=~mask;
                mSkinSlot=slot;
                break;
            }
        }
        if(mSkinSlot) mRideInfo->SetCompositeNameHash(mSkinSlot);
    }
    mRideInfo->SetStockParts();
    if(customizations) customizations->WriteRecordIntoRide(mRideInfo);
    SetupLoading(commit);
    return true;
}

// PC007605B0..007606C6; own PS2 UpdateLoading0182A7AC. The native caller
// RenderConn::UpdateLoading tail-jumps here; its loaded test is inlined.
void VehicleRenderConn::UpdateLoading()
{
    List& list=GetList();
    for(VehicleRenderConn** current=list.begin();current!=list.end();++current) {
        VehicleRenderConn* connection=*current;
        if(connection->mState==S_Loading &&
            TheCarLoader.IsLoaded(connection->mRideInfo->GetCarLoaderHandle())) {
            CarRenderInfo* info=new("CarRenderInfo", 0) CarRenderInfo(connection->mRideInfo);
            connection->OnLoaded(info);
        }
    }
}

bool VehicleRenderConn::IsViewAnchor(eView* view) const
{
    if (view)
    {
        CameraMover* mover=view->GetCameraMover();
        if (mover)
        {
            CameraAnchor* anchor=mover->GetAnchor();
            if (anchor && anchor->GetWorldID()==GetWorldID()) return true;
        }
    }
    return false;
}

bool VehicleRenderConn::IsViewAnchor() const
{
    return IsViewAnchor(eGetView(1,false)) || IsViewAnchor(eGetView(2,false));
}

#pragma optimize("s", on)
#pragma optimize("y", off)
bool VehicleRenderConn::CheckForRain(eView* view) const
{
    if (!view) return false;
    Rain* rain=view->Precipitation;
    if (rain && rain->GetRainIntensity()>0.0f)
    {
        CameraMover* mover=view->GetCameraMover();
        if (mover)
        {
            float distance=mover->GetDistanceTo(GetPosition());
            if (distance<60.0f)
            {
                if (distance<10.0f || mover->GetAnchorID()==GetWorldID())
                    return !rain->NoRain;
                return !rain->NoRainAhead;
            }
        }
    }
    return false;
}
#pragma optimize("", on)

bool VehicleRenderConn::CheckForRain() const
{
    return CheckForRain(eGetView(1,false)) || CheckForRain(eGetView(2,false));
}

VehicleRenderConn* VehicleRenderConn::Find(unsigned int worldid)
{
    const List& list=GetList();
    for (VehicleRenderConn* const* current=list.begin();current!=list.end();++current)
    {
        VehicleRenderConn* connection=*current;
        if (connection->GetWorldID()==worldid) return connection;
    }
    return 0;
}

void VehicleRenderConn::HandleEvent(EventID id)
{
    if (mState>=S_Loaded) OnEvent(id);
}

void VehicleRenderConn::FetchData(float dT)
{
    List& list=GetList();
    for (VehicleRenderConn** current=list.begin();current!=list.end();++current)
        (*current)->OnFetch(dT);
}


unsigned int VehicleRenderConn::FindPart(CAR_PART_ID slot)
{
    unsigned int modelid=0;
    if (slot>=0) {
        CarRenderInfo* info=mRenderInfo;
        if (info && slot<=76) {
            eModel* model=reinterpret_cast<eModel*>(info->mCarPartModels[slot][0][info->mMinLodLevel].mModel & ~3u);
            if (model) modelid=model->NameHash;
        }
    }
    return modelid;
}

unsigned int VehicleRenderConn::HidePart(CAR_PART_ID slot)
{
    unsigned int result=0;
    if (slot>=0 && mRenderInfo) result=mRenderInfo->HideCarPart(slot,true);
    return result;
}

void VehicleRenderConn::ShowPart(CAR_PART_ID slot)
{
    if (mRenderInfo) mRenderInfo->HideCarPart(slot,false);
}



void VehicleRenderConn::RefreshRenderInfo() { mRenderInfo->Refresh(); }

void VehicleRenderConn::Unload()
{
    if (mState!=S_None)
    {
        if (mRideInfo)
        {
            TheCarLoader.Unload(mRideInfo->GetCarLoaderHandle());
            delete mRideInfo;
            mRideInfo=0;
            if (mSkinSlot)
            {
                mOpenSkinSlots |= 1u << (mSkinSlot-1);
                mSkinSlot=0;
            }
        }
        mWorldRef.Unlock();
        if (mRenderInfo)
        {
            delete mRenderInfo;
            mRenderInfo=0;
        }
        mState=S_None;
    }
}

void VehicleRenderConn::RenderAll(eView* view, int reflection)
{
    List& list=GetList();
    for (VehicleRenderConn** current=list.begin();current!=list.end();++current)
        (*current)->OnRender(view,reflection);
}

void RefreshAllRenderInfo(CarType type)
{
    VehicleRenderConn::List& list=VehicleRenderConn::GetList();
    for (VehicleRenderConn** iter=list.begin();iter!=list.end();++iter) {
        VehicleRenderConn* conn = *iter;
        if ((type==static_cast<CarType>(-1) || conn->GetCarType()==type) && conn->IsLoaded())
            conn->RefreshRenderInfo();
    }
    RefreshAllFrontEndCarRenderInfos(type);
}

#include "../Main/Event.h"
// Original generated event consumer declaration, matching the existing
// Generated/Events/ECommitRenderAssets.cpp. Declaration-only, zero credit.
class ECommitRenderAssets : public Event {
public:
    struct StaticData : public Event::StaticData {};
    ECommitRenderAssets();
    virtual ~ECommitRenderAssets();
    virtual const char* GetEventName() const;
};


void VehicleRenderConn::SetupLoading(bool commit)
{
    mRideInfo->SetCarLoaderHandle(TheCarLoader.Load(mRideInfo));
    mRideInfo->InstanceIndex=0;
    if (commit) new ECommitRenderAssets;
    mState=S_Loading;
}

#include "../Physics/Bounds.h"
#include "../World/WCollider.h"


void VehicleRenderConn::OnLoaded(CarRenderInfo* render_info)
{
    mState=S_Loaded;
    if (render_info) {
        if (!mWCollider) mWCollider=WCollider::Create(mWorldRef.GetWorldID(),WCollider::kColliderShape_Cylinder,0x1Cu,0);
        render_info->SetCollider(mWCollider);
    }
    mRenderInfo=render_info;
    render_info->Init();
    const CollisionGeometry::Collection* col=CollisionGeometry::Lookup(UCrc32(GetCarTypeName(mCarType)));
    if (col) {
        const CollisionGeometry::Bounds* root=col->GetRoot();
        if (root) {
            UMath::Vector3 pivot;
            root->GetPivot(pivot);
            mModelOffset.x=pivot.z;
            mModelOffset.y=-pivot.x;
            mModelOffset.z=pivot.y;
            mRenderInfo->SetRadius(root->fRadius);
        }
    } else {
        float x=mRenderInfo->ModelOffset.x,y=mRenderInfo->ModelOffset.y,z=mRenderInfo->ModelOffset.z;
        mModelOffset.x=x; mModelOffset.z=z; mModelOffset.w=0.0f; mModelOffset.y=y;
    }
}

// PC00738B40..00738BB2; complete operation, original binding provisional.
void VehicleRenderConn::GetRenderMatrix(bMatrix4* matrix)
{
    PcCopyMatrix4(matrix, mWorldRef.GetMatrix());
    bVector4 offset = mModelOffset;
    bVector4 rotOffset;
    eMulVector(&rotOffset, mWorldRef.GetMatrix(), &offset);
    matrix->v3.x -= rotOffset.x;
    matrix->v3.y -= rotOffset.y;
    matrix->v3.z -= rotOffset.z;
}

int FlareDiv=8; // Native00903694; original global FDR30 0182CCE4.

// Native00744E20..00745137; original own source scope0182D3EC.
void VehicleRenderConn::RenderFlares(eView* view,int reflection,int renderFlareFlags)
{
    List& list=GetList();
    for (VehicleRenderConn** iter=list.begin();iter!=list.end();++iter)
    {
        VehicleRenderConn* conn=*iter;
        if (!conn->CanRender()) continue;
        CarRenderInfo* car_render_info=conn->mRenderInfo;
        if (!car_render_info) continue;
        bMatrix4 render_matrix;
        conn->GetRenderMatrix(&render_matrix);
        bVector3 offset2;
        offset2.x=render_matrix.v3.x;
        offset2.y=render_matrix.v3.y;
        offset2.z=render_matrix.v3.z;
        CameraMover* mover=view->GetCameraMover();
        if (mover && !mover->RenderCarPOV())
        {
            CameraAnchor* anchor=mover->GetAnchor();
            if (anchor && anchor->GetWorldID()==conn->GetWorldID()) continue;
        }
        car_render_info->RenderFlaresOnCar(view,&offset2,&render_matrix,
            0,reflection,renderFlareFlags);
        CarRenderInfo* info=conn->mRenderInfo;
        if (reflection) continue;
        if (view->ID==EVIEW_PLAYER1 || view->ID==EVIEW_PLAYER2)
        {
            if (info->matrixIndex<0) info->matrixIndex=0;
            ++info->matrixIndex;
            if (info->matrixIndex>=3) info->matrixIndex=0;
            PcCopyMatrix4(&info->LastFewMatrices[info->matrixIndex],&render_matrix);
            info->LastFewPositions[info->matrixIndex].x=offset2.x;
            info->LastFewPositions[info->matrixIndex].y=offset2.y;
            info->LastFewPositions[info->matrixIndex].z=offset2.z;
        }
        const bVector3* velocity=conn->GetVelocity();
        const long double speed=std::sqrt(
            (static_cast<long double>(velocity->x)*velocity->x
                +static_cast<long double>(velocity->y)*velocity->y)
                +static_cast<long double>(velocity->z)*velocity->z);
        if (!(speed>0.20000000298023224f) || !car_render_info->NOSstate) continue;
        for (int i=3;i>0;--i)
        {
            const int first=(info->matrixIndex+i+1)%3;
            const int second=(info->matrixIndex+i+2)%3;
            bVector3 delta;
            delta.x=info->LastFewPositions[second].x-info->LastFewPositions[first].x;
            delta.y=info->LastFewPositions[second].y-info->LastFewPositions[first].y;
            delta.z=info->LastFewPositions[second].z-info->LastFewPositions[first].z;
            for (int j=0;j<FlareDiv;)
            {
                ++j;
                const float mul=static_cast<float>(static_cast<long double>(j)/FlareDiv);
                bVector3* d2=static_cast<bVector3*>(AllocateFrameMemory(16));
                if (!d2) continue;
                const long double scaledX=static_cast<long double>(delta.x)*mul;
                const long double scaledY=static_cast<long double>(delta.y)*mul;
                const float scaledZ=static_cast<float>(static_cast<long double>(delta.z)*mul);
                d2->x=static_cast<float>(scaledX);
                d2->y=static_cast<float>(scaledY);
                d2->z=scaledZ;
                d2->x=static_cast<float>(scaledX+info->LastFewPositions[first].x);
                d2->y=static_cast<float>(scaledY+info->LastFewPositions[first].y);
                d2->z=scaledZ+info->LastFewPositions[first].z;
                info->RenderFlaresOnCar(view,d2,&info->LastFewMatrices[first],8,0,2);
            }
        }
    }
}
