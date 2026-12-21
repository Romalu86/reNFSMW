#include "../../interfaces/simmodels/IPlaceableScenery.h"
#include "../../physics/Smackable.h"
#include "../../../libs/support/utility/UQueue.h"
#include "../../../libs/support/utility/UBitArray.h"
#include "../../physics/SmokeableInfo.hpp"
#include "../../Sim/SimModel.h"
#include "../../interfaces/IBody.h"
#include "../../interfaces/simmodels/ISceneryModel.h"
#include "../../interfaces/simmodels/ITriggerableModel.h"
#include "../../interfaces/simables/ISimable.h"
#include "../../interfaces/simables/IRigidBody.h"
#include "../../generated/attribsys/classes/smackable.h"
#include "../../physics/SmackableTrigger.h"
#include "../../world/WTrigger.h"
#include "../../Render/RenderConn.h"
#include "../../world/Scenery.hpp"
#include "../../camera/CameraAI.hpp"
#include "../../AI/AIAvoidable.h"
#include "../Bounds.h"
#include <new>
#include <cstring>
#include <cstddef>
#include <cstdint>
#include "../../ecstasy/Ecstasy.hpp"
#include "../../world/WCollisionMgr.h"

extern "C" float rsqrt(float); // Existing original UEALibs.cpp definition F01947.

// Original CPP-local declarations. PC section stride is 0x108 and the
// rebuild bitmap has 2048 bits; the PS2 instantiation has only 256 bits.
struct SmokeableSection
{
    float LastLoadTime;
    int SectionID;
    UTL::Collections::BitArray<unsigned int,2048> Rebuilds;
    SmokeableSection();
    explicit SmokeableSection(int);
};
class SmokeableSectionQ
{
    UCircularQueue<SmokeableSection,96> mQueue;
public:
    SmokeableSection* FindOrAdd(int);
    SmokeableSection* Find(int);
    void Reset();
};
// Original global, native BSS009261C0; full CRT construction00887BF0 routes
// to006743A0:96 records, each0x108, followed by queue state0/-1/0/96.
extern SmokeableSectionQ TheSmokeableSections;
static_assert(sizeof(SmokeableSection)==0x108,"Native section-state stride");
static_assert(sizeof(SmokeableSectionQ)==0x6310,"Native96-section queue");

class HeirarchyModel;
class SmackableAvoidable : public AIAvoidable
{
public:
    SmackableAvoidable(HeirarchyModel*);
    virtual ~SmackableAvoidable();
    static void* operator new(std::size_t size) noexcept
    { return gFastMem.Alloc(static_cast<unsigned int>(size),0); }
    static void operator delete(void* memory,std::size_t size) noexcept
    { if(memory) gFastMem.Free(memory,static_cast<unsigned int>(size),0); }
    void SetRefrence(UTL::COM::IUnknown*);
    virtual bool OnUpdateAvoidable(UMath::Vector3&,float&);
private:
    HeirarchyModel* mModel;
};
// Original hierarchy/member names; native full constructor and destructor
// independently establish the complete0xE4-byte object.
class HeirarchyModel : public Sim::Model, public IBody,
    public ITriggerableModel, public Attrib::Gen::smackable
{
public:
    virtual ~HeirarchyModel();
    virtual void OnProcessFrame(float dT);
    virtual bool OnUpdateAvoidable(UMath::Vector3&,float&);
protected:
    HeirarchyModel(bHash32,const CollisionGeometry::Bounds*,UCrc32,
        HeirarchyModel*,const Attrib::Collection*,const ModelHeirarchy*,unsigned int,bool);
    virtual void PlaceTrigger(const UMath::Matrix4&,bool);
    virtual void GetTransform(UMath::Matrix4&) const;
    virtual void GetAngularVelocity(UMath::Vector3&) const;
    virtual void GetDimension(UMath::Vector3&) const;
    virtual const Attrib::Instance& GetAttributes() const;
    virtual WUID GetWorldID() const;
    virtual void GetLinearVelocity(UMath::Vector3&) const;
    virtual IModel* SpawnModel(UCrc32,UCrc32,UCrc32);
    virtual void HidePart(const UCrc32&);
    virtual void ShowPart(const UCrc32&);
    virtual bool IsPartVisible(const UCrc32&) const;
    virtual void OnBeginSimulation();
    virtual void OnEndSimulation();
    virtual void OnBeginDraw();
    virtual bool OnDraw(Sim::Packet*);
    virtual void OnEndDraw();
    virtual bool OnRemoveOffScreen(float);
    void DisableTrigger();
    void SetTrigger(const UMath::Matrix4&,bool);
    void RemoveTrigger();
    int FindHeirarchyChild(const UCrc32&) const;
    int NumHeirarchyChildren() const;
    void SetAvoidable(bool);
    void SetCameraAvoidable(bool);
    SmackableTrigger* GetTrigger();
private:
    UMath::Vector4 mTriggerAvoid;
    const ModelHeirarchy* mHeirarchy;
    bHash32 mRenderMesh;
    SmackableTrigger* mTrigger;
    float mOffScreenTimer;
    unsigned short mHeirarchyNode,mFlags;
    unsigned int mChildVisibility;
    SmackableAvoidable* mAvoidable;
};
// Original two bases, no additional data members (raw013C7B58).
// Native interface subobject is+E4; inherited Model/COM ABI remains partial.
// No allocation/sizeof factory is emitted for this class.
class PlaceableScenery : public HeirarchyModel, public IPlaceableScenery
{
public:
    PlaceableScenery(bHash32,const CollisionGeometry::Bounds*,const Attrib::Collection*,const ModelHeirarchy*);
    virtual ~PlaceableScenery();
    virtual void PickUp();
    virtual bool Place(const UMath::Matrix4&,bool);
    virtual void Destroy();
    virtual bool OnRemoveOffScreen(float);
    virtual void ReleaseModel();
    static PlaceableScenery* Construct(const char*,unsigned int);
};

class SceneryModel : public HeirarchyModel, public ISceneryModel
{
    friend class SmokeableSpawner;
public:
    SceneryModel(SmokeableSpawner*,const CollisionGeometry::Bounds*,const Attrib::Collection*,bool);
    virtual ~SceneryModel();
    static void* operator new(std::size_t);
    static void operator delete(void*,std::size_t);
    static SceneryModel* Construct(SmokeableSpawner*,const Attrib::Collection*,bool);
    static int SceneryCount();
    virtual bool GetSceneryTransform(UMath::Matrix4&) const;
    virtual void RestoreScene();
    virtual void WakeUp();
    virtual bool IsHidden() const;
    virtual void GetTransform(UMath::Matrix4&) const;
    virtual bool IsExcluded(unsigned int) const;
    virtual unsigned int GetSpawnerID() const;
    virtual void ReleaseModel();
    virtual void OnEndSimulation();
    virtual void HideModel();
    virtual void OnBeginDraw();
    static void InitSystem();
    static void RestoreSystem();
private:
    bool mInstanceVisible;
    SmokeableSpawner* mSpawner;
    static int mSceneryCount;
    void InitScene();
    void StartOverride();
    void EndOverride();
    void ShowInstance(bool);
};
SmackableAvoidable::SmackableAvoidable(HeirarchyModel* model)
    : AIAvoidable(model?static_cast<IBody*>(model):0),mModel(model)
{
    SetAvoidableObject(model?static_cast<IBody*>(model):0);
}

// Native00672A20 delegates directly to AIAvoidable destruction; the native
// deleting wrapper006729F0 frees the same28-byte allocation through FastMem.
SmackableAvoidable::~SmackableAvoidable() {}
static_assert(sizeof(SmackableAvoidable)==0x1C,"Native avoidable object extent");

// PC00672220..006722B7, including the complete allocation/lifetime closure.
void HeirarchyModel::SetAvoidable(bool enable)
{
    if((mAvoidable!=0)==enable) return;
    if(enable) mAvoidable=new SmackableAvoidable(this);
    else {
        delete mAvoidable;
        mAvoidable=0;
    }
}

// Original raw static variable names, native BSS926180 /92617C.
static const Attrib::Class* TheSmackableClass;
int SceneryModel::mSceneryCount;

HeirarchyModel::HeirarchyModel(bHash32 mesh,const CollisionGeometry::Bounds* geometry,
    UCrc32 name,HeirarchyModel* parent,const Attrib::Collection* attributes,
    const ModelHeirarchy* hierarchy,unsigned int node,bool draw)
    : Sim::Model(parent,geometry,name,6),IBody(this),ITriggerableModel(this),
      Attrib::Gen::smackable(attributes,0,0),mTriggerAvoid(UMath::Vector4::kZero),
      mHeirarchy(hierarchy),mRenderMesh(mesh),mTrigger(0),mOffScreenTimer(0.0f),
      mHeirarchyNode(static_cast<unsigned short>(node)),mFlags(0),
      mChildVisibility(0xFFFFFFFFu),mAvoidable(0)
{
    Attrib::Gen::smackable specs(attributes,0,0);
    if(draw) {
        RenderConn::Pkt_Smackable_Open packet(mRenderMesh,GetWorldID(),geometry,
            mHeirarchy,mHeirarchyNode);
        BeginDraw(UCrc32(0x804C146Eu),&packet);
    }
    if(specs.AI_AVOIDABLE()) SetAvoidable(true);
    if(specs.CAMERA_AVOIDABLE()) SetCameraAvoidable(true);
}

HeirarchyModel::~HeirarchyModel()
{
    EndSimulation();
    RemoveTrigger();
    Sim::Model::ReleaseChildModels();
    if(mAvoidable) { delete mAvoidable; mAvoidable=0; }
    SetCameraAvoidable(false);
}
static_assert(sizeof(HeirarchyModel)==0xE4,"PC complete hierarchy-model extent");


const Attrib::Collection* SmokeableSpawner::FindAttributes(UCrc32 name)
{ return TheSmackableClass->GetCollection(name.GetValue()); }


void SmokeableSpawner::Init()
{ TheSmackableClass = Attrib::Database::Get()->GetClass(0xCE70D7DBu); }


void SmokeableSpawner::OnUnload()
{
    if (mSimModel) { delete mSimModel; mSimModel = 0; }
}


const ModelHeirarchy* SmokeableSpawner::GetRenderHeirarchy() const
{
    SceneryOverrideInfo* info = GetSceneryOverrideInfo(mSceneryOverrideInfoNumber);
    if (info)
    {
        ScenerySectionHeader* section_header = GetScenerySectionHeader(info->SectionNumber);
        if (section_header)
        {
            SceneryInstance* instance = section_header->pSceneryInstance + info->InstanceNumber;
            if (instance)
            {
                SceneryInfo* scenery_info = section_header->pSceneryInfo + instance->SceneryInfoNumber;
                if (scenery_info) return scenery_info->mHeirarchy;
            }
        }
    }
    return 0;
}


bHash32 SmokeableSpawner::GetRenderMesh() const
{
    SceneryOverrideInfo* soi = GetSceneryOverrideInfo(mSceneryOverrideInfoNumber);
    if (soi)
    {
        ScenerySectionHeader* section_header = GetScenerySectionHeader(soi->SectionNumber);
        if (section_header)
        {
            SceneryInstance* instance = section_header->pSceneryInstance + soi->InstanceNumber;
            if (instance)
            {
                SceneryInfo* scenery_info = section_header->pSceneryInfo + instance->SceneryInfoNumber;
                if (scenery_info)
                    for (int i=0; i<4; ++i)
                        if (scenery_info->NameHash[i]) return bHash32(scenery_info->NameHash[i]);
            }
        }
    }
    return bHash32(0x0C7395A8u);
}


void SmokeableSpawner::ShowInstance() const
{
    SceneryOverrideInfo* info = GetSceneryOverrideInfo(mSceneryOverrideInfoNumber);
    if (info) { info->ExcludeFlags &= static_cast<unsigned short>(~0x10u); info->AssignOverrides(); }
}


void SmokeableSpawner::HideInstance() const
{
    SceneryOverrideInfo* info = GetSceneryOverrideInfo(mSceneryOverrideInfoNumber);
    if (info) { info->ExcludeFlags |= 0x10u; info->AssignOverrides(); }
}


bool SmokeableSpawner::IsInstanceVisible() const
{
    SceneryOverrideInfo* info = GetSceneryOverrideInfo(mSceneryOverrideInfoNumber);
    if (info) return (info->ExcludeFlags & 0x10u)==0;
    return false;
}


void SmokeableSpawner::OnMoved()
{ if (mSimModel) mSimModel->mSpawner = this; }


void SmokeableSpawner::OnLoad(unsigned int exclude_flags, bool ignore)
{
    if ((mExcludeFlags & exclude_flags)==0)
    {
        ShowInstance();
        const Attrib::Collection* collection = FindAttributes(mAttributes);
        if (collection)
            mSimModel = SceneryModel::Construct(this,collection,ignore);
        else
            mSimModel = 0;
    }
    if (!mSimModel) HideInstance();
}


WUID HeirarchyModel::GetWorldID() const
{ return Sim::Model::GetWorldID(); }


const Attrib::Instance& HeirarchyModel::GetAttributes() const
{ return *reinterpret_cast<const Attrib::Instance*>(reinterpret_cast<const char*>(&mLayoutPtr) - offsetof(Attrib::Instance,mLayoutPtr)); }


void HeirarchyModel::GetLinearVelocity(UMath::Vector3& velocity) const
{ Sim::Model::GetLinearVelocity(velocity); }


void HeirarchyModel::GetAngularVelocity(UMath::Vector3& velocity) const
{
    if (GetSimable()) velocity = GetSimable()->GetRigidBody()->GetAngularVelocity();
    else velocity = UMath::Vector3::kZero;
}


void HeirarchyModel::GetDimension(UMath::Vector3& dim) const
{ GetCollisionGeometry()->fHalfDimensions.Decompress(dim); }


SmackableTrigger* HeirarchyModel::GetTrigger()
{ return mTrigger; }


int HeirarchyModel::NumHeirarchyChildren() const
{ return mHeirarchy ? mHeirarchy->GetNodes()[mHeirarchyNode].mNumChildren : 0; }


void HeirarchyModel::HidePart(const UCrc32& nodename)
{
    int index=FindHeirarchyChild(nodename);
    if (index>=0) mChildVisibility &= ~(1u << index);
}


void HeirarchyModel::ShowPart(const UCrc32& nodename)
{
    int index=FindHeirarchyChild(nodename);
    if (index>=0) mChildVisibility |= 1u << index;
}


bool HeirarchyModel::IsPartVisible(const UCrc32& nodename) const
{
    int index=FindHeirarchyChild(nodename);
    if(index<0) return false;
    return (mChildVisibility & (1u << (static_cast<unsigned int>(index)&31u)))!=0;
}


void HeirarchyModel::OnProcessFrame(float dT)
{ if (OnRemoveOffScreen(dT)) ReleaseModel(); }


bool HeirarchyModel::OnRemoveOffScreen(float dT)
{
    if (mOffScreenTimer>0.0f)
    {
        if (!InView())
        {
            mOffScreenTimer -= dT;
            if (mOffScreenTimer<0.0f) { mOffScreenTimer=0.0f; return true; }
        }
        else mOffScreenTimer=KILL_OFF_SCREEN();
    }
    return false;
}


void HeirarchyModel::GetTransform(UMath::Matrix4& matrix) const
{
    if (GetSimable()) GetSimable()->GetTransform(matrix);
    else if (mTrigger) mTrigger->GetObjectMatrix(matrix);
    else matrix=UMath::Matrix4::kIdentity;
}


void HeirarchyModel::OnBeginDraw()
{
    StartSequencer(UCrc32(Attrib::Gen::smackable::EventSequencer().GetHash32()));
    mOffScreenTimer=KILL_OFF_SCREEN();
}


void HeirarchyModel::OnEndDraw()
{
    mOffScreenTimer=0.0f;
    if (mFlags&1u)
    {
        CameraAI::RemoveAvoidable(this);
        mFlags &= static_cast<unsigned short>(~1u);
    }
}


void HeirarchyModel::SetCameraAvoidable(bool b)
{
    bool is_avoidable=(mFlags&1u)!=0;
    if (b!=is_avoidable)
    {
        if (b)
        {
            if (CAMERA_AVOIDABLE())
            {
                CameraAI::AddAvoidable(this);
                mFlags |= 1u;
            }
        }
        else
        {
            CameraAI::RemoveAvoidable(this);
            mFlags &= static_cast<unsigned short>(~1u);
        }
    }
}


void HeirarchyModel::OnEndSimulation()
{ if (mAvoidable) mAvoidable->SetRefrence(static_cast<IBody*>(this)); }


SceneryModel::SceneryModel(SmokeableSpawner* spawner,
    const CollisionGeometry::Bounds* geometry,const Attrib::Collection* attribs,
    bool pcHidden)
    : HeirarchyModel(spawner->GetRenderMesh(),geometry,UCrc32(0x9756DF79u),
                     0,attribs,spawner->GetRenderHeirarchy(),0,false),
      ISceneryModel(this),mInstanceVisible(true),mSpawner(spawner)
{
    if (!pcHidden) InitScene();
    else { spawner->HideInstance(); mInstanceVisible=false; }
    ++mSceneryCount;
}


SceneryModel::~SceneryModel()
{
    if (mSpawner)
    {
        mSpawner->mSimModel=0;
        if (mSpawner && mInstanceVisible!=true)
        {
            mSpawner->ShowInstance();
            mInstanceVisible=true;
        }
    }
    --mSceneryCount;
}


unsigned int SceneryModel::GetSpawnerID() const
{ return mSpawner ? mSpawner->GetUniqueID() : 0xFFFFFFFFu; }


bool SceneryModel::IsExcluded(unsigned int scenery_exclusion_flag) const
{
    unsigned int my_flags=mSpawner ? mSpawner->GetExcludeFlags() : 0;
    return (my_flags&scenery_exclusion_flag)!=0;
}


bool SceneryModel::IsHidden() const
{ return !mInstanceVisible && Sim::Model::IsHidden(); }


void SceneryModel::GetTransform(UMath::Matrix4& matrix) const
{
    if (mInstanceVisible)
    {
        if (!GetSceneryTransform(matrix)) matrix=UMath::Matrix4::kIdentity;
    }
    else HeirarchyModel::GetTransform(matrix);
}


void SceneryModel::OnBeginDraw()
{
    HeirarchyModel::OnBeginDraw();
    if (mSpawner && mInstanceVisible)
    {
        mSpawner->HideInstance();
        mInstanceVisible=false;
    }
}


void SceneryModel::HideModel()
{
    Sim::Model::HideModel();
    if (mSpawner && mInstanceVisible)
    {
        mSpawner->HideInstance();
        mInstanceVisible=false;
    }
}


void SceneryModel::RestoreScene()
{ InitScene(); }


void SceneryModel::OnEndSimulation()
{ HeirarchyModel::OnEndSimulation(); }


void HeirarchyModel::DisableTrigger()
{ if (mTrigger) mTrigger->mTrigger->Disable(); }


void HeirarchyModel::RemoveTrigger()
{ if (mTrigger) { delete mTrigger; mTrigger=0; } }


void HeirarchyModel::SetTrigger(const UMath::Matrix4& matrix, bool virgin)
{
    UMath::Vector3 dim;
    GetCollisionGeometry()->fHalfDimensions.Decompress(dim);
    if (!mTrigger)
        mTrigger = new SmackableTrigger(GetInstanceHandle(),virgin,matrix,dim,0);
    else
    {
        mTrigger->Move(matrix,dim,virgin);
        mTrigger->Enable();
    }
    mTriggerAvoid=matrix.v3;
    float x_len=((dim.z)*matrix.v2.x+
                       (dim.y)*matrix.v1.x)+
                       (dim.x)*matrix.v0.x;
    float z_len=((dim.z)*matrix.v2.z+
                       (dim.y)*matrix.v1.z)+
                       (dim.x)*matrix.v0.z;
    // Native x87 retains both lengths through the squares; the call argument
    // is the first float store. Modern MSVC long-double width is not byte-verified.
    mTriggerAvoid.w=rsqrt(static_cast<float>(z_len*z_len+x_len*x_len));
}


void HeirarchyModel::PlaceTrigger(const UMath::Matrix4& matrix, bool enable)
{
    SetTrigger(matrix,false);
    if (!enable) DisableTrigger();
}


bool HeirarchyModel::OnUpdateAvoidable(UMath::Vector3& pos, float& sweep)
{
    if (mTrigger && mTrigger->mTrigger->IsEnabled(true))
    {
        if (mTriggerAvoid.w>0.0f)
        {
            pos=reinterpret_cast<const UMath::Vector3&>(mTriggerAvoid);
            sweep=mTriggerAvoid.w;
            return true;
        }
    }
    else if (GetSimable())
    {
        IRigidBody* irb=GetSimable()->GetRigidBody();
        if (irb)
        {
            sweep=irb->GetRadius();
            pos=irb->GetPosition();
            return true;
        }
    }
    return false;
}


void HeirarchyModel::OnBeginSimulation()
{
    DisableTrigger();
    if (mAvoidable)
    {
        ISimable* simable=GetSimable();
        mAvoidable->SetRefrence(simable);
    }
    const ModelHeirarchy* heirarchy=mHeirarchy;
    bHash32 rendermesh=mRenderMesh;
    unsigned int rendernode=mHeirarchyNode;
    const CollisionGeometry::Bounds* geometry=GetCollisionGeometry();
    WUID worldid=GetWorldID();
    RenderConn::Pkt_Smackable_Open pkt(rendermesh,worldid,geometry,heirarchy,rendernode);
    BeginDraw(UCrc32(0x804C146Eu),&pkt);
}


bool HeirarchyModel::OnDraw(Sim::Packet* service)
{
    UpdateVisibility(static_cast<RenderConn::Pkt_Smackable_Service*>(service)->IsVisible(),
                     static_cast<RenderConn::Pkt_Smackable_Service*>(service)->DistanceToView());
    static_cast<RenderConn::Pkt_Smackable_Service*>(service)->SetChildVisibility(mChildVisibility);
    return true;
}


bool SmackableAvoidable::OnUpdateAvoidable(UMath::Vector3& pos, float& sweep)
{ return mModel->OnUpdateAvoidable(pos,sweep); }


void SceneryModel::ShowInstance(bool show)
{
    if (mSpawner && show!=mInstanceVisible)
    {
        if (show) mSpawner->ShowInstance();
        else mSpawner->HideInstance();
        mInstanceVisible=show;
    }
}


void SceneryModel::InitScene()
{
    ReleaseChildModels();
    StopEffects();
    EndDraw();
    EndSimulation();
    ReleaseSequencer();
    ShowInstance(true);
    SetCausality(0,0.0f);
    UMath::Matrix4 scenery_matrix;
    if (GetSceneryTransform(scenery_matrix)) SetTrigger(scenery_matrix,true);
    else RemoveTrigger();
    bool enable_sequencer=start_sequencer();
    if (no_trigger())
    {
        DisableTrigger();
        enable_sequencer=true;
    }
    if (enable_sequencer) StartSequencer(UCrc32(Attrib::Gen::smackable::EventSequencer().GetHash32()));
    SetCameraAvoidable(true);
}


void SmackableAvoidable::SetRefrence(UTL::COM::IUnknown* pUnk) { SetAvoidableObject(pUnk); }


void* SceneryModel::operator new(std::size_t size) { return gFastMem.Alloc(static_cast<unsigned int>(size),0); }


void SceneryModel::operator delete(void* mem,std::size_t size) { if(mem)gFastMem.Free(mem,static_cast<unsigned int>(size),0); }


inline SmokeableSection::SmokeableSection() : LastLoadTime(0.0f),SectionID(-1) {}


inline SmokeableSection::SmokeableSection(int section_id) : LastLoadTime(0.0f),SectionID(section_id) {}

#pragma bss_seg(".bss$391")
SmokeableSectionQ TheSmokeableSections;
#pragma bss_seg()


inline void SmokeableSectionQ::Reset() { mQueue.reset(); }


SmokeableSection* SmokeableSectionQ::Find(int section_id)
{
    for (int i=0;i<mQueue.size();++i)
    {
        SmokeableSection* section=&mQueue[i];
        if(section->SectionID==section_id) return section;
    }
    return 0;
}


SmokeableSection* SmokeableSectionQ::FindOrAdd(int section_id)
{
    SmokeableSection* section=0;
    for(int i=0;i<mQueue.size();++i)
    {
        if(mQueue[i].SectionID==section_id)
        {
            SmokeableSection new_section(mQueue[i]);
            mQueue.dequeue();
            mQueue.enqueue(new_section);
            section=&mQueue.head();
            break;
        }
    }
    if(!section)
    {
        SmokeableSection new_section(section_id);
        mQueue.enqueue(new_section);
        section=&mQueue.head();
    }
    return section;
}


void ResetPropTimers() { TheSmokeableSections.Reset(); }


void SceneryModel::StartOverride() { ShowInstance(false); }


void SceneryModel::EndOverride() { ShowInstance(true); }


PlaceableScenery::PlaceableScenery(bHash32 rendermesh,const CollisionGeometry::Bounds* geometry,const Attrib::Collection* attribs,const ModelHeirarchy* heirarchy)
    : HeirarchyModel(rendermesh,geometry,UCrc32(0x9756DF79u),0,attribs,heirarchy,0,false),
      IPlaceableScenery(static_cast<UTL::COM::Object*>(this)) {}

PlaceableScenery::~PlaceableScenery() {}

PlaceableScenery* PlaceableScenery::Construct(const char* name,unsigned int attributes)
{
    if(IModel::Count()>2296 || IPlaceableScenery::Count()>12) return 0;
    unsigned int renderHash=bStringHashUpper(name);
    const ModelHeirarchy* hierarchy=FindSceneryHeirarchyByName(renderHash);
    const CollisionGeometry::Collection* collection=CollisionGeometry::Lookup(UCrc32(name));
    if(!collection || collection->fNumBounds<1) return 0;
    const CollisionGeometry::Bounds* geometry=collection->GetRoot();
    if(!geometry) return 0;
    eModel model(renderHash);
    if(!model.GetSolid()) renderHash=0x0C7395A8u;
    Attrib::Gen::smackable specs(attributes,0,0);
    return new PlaceableScenery(bHash32(renderHash),geometry,specs.GetConstCollection(),hierarchy);
}

SceneryModel* SceneryModel::Construct(SmokeableSpawner* spawner,
    const Attrib::Collection* attributes,bool ignore)
{
    if(mSceneryCount>=2048) return 0;
    const CollisionGeometry::Collection* collection=CollisionGeometry::Lookup(spawner->GetCollisionName());
    if(!collection || collection->fNumBounds<1) return 0;
    const CollisionGeometry::Bounds* geometry=collection->GetRoot();
    if(!geometry || !attributes) return 0;
    UMath::Vector3 dimensions;
    geometry->GetHalfDimensions(dimensions);
    if(PcMagnitudeSquaredUMathVector3(dimensions)<=0.0f) return 0;
    return new SceneryModel(spawner,geometry,attributes,ignore);
}

bool PlaceableScenery::Place(const UMath::Matrix4& matrix,bool onGround)
{
    PickUp();
    UMath::Matrix4 adjusted(matrix);
    if(onGround) {
        float height;
        WCollisionMgr collision(0,3);
        if(!collision.GetWorldHeightAtPointRigorous(
            reinterpret_cast<const UMath::Vector3&>(adjusted.v3),height,0)) return false;
        UMath::Vector3 dimensions;
        GetDimension(dimensions);
        adjusted.v3.y=dimensions.y+height;
    }
    PlaceTrigger(adjusted,false);
    SmackableParams params(adjusted,true,this,false);
    if(!ISimable::CreateInstance(UCrc32("Smackable"),params)) { PickUp();return false; }
    return true;
}
static_assert(sizeof(PlaceableScenery)==0xEC && sizeof(SceneryModel)==0xF4,
    "PC complete scenery allocation extents");


void PlaceableScenery::PickUp()
{
    ReleaseChildModels();
    StopEffects();
    EndDraw();
    EndSimulation();
    ReleaseSequencer();
    DisableTrigger();
}


void PlaceableScenery::ReleaseModel() { PickUp(); }


void PlaceableScenery::Destroy() { Sim::Model::ReleaseModel(); }


bool PlaceableScenery::OnRemoveOffScreen(float dT ) { return false; }


IPlaceableScenery* IPlaceableScenery::CreateInstance(const char* name,unsigned int attributes) { return PlaceableScenery::Construct(name,attributes); }


int HeirarchyModel::FindHeirarchyChild(const UCrc32& nodename) const
{
    if (!mHeirarchy) return -1;
    const ModelHeirarchy::Node& node=mHeirarchy->GetNodes()[mHeirarchyNode];
    int childindex=-1;
    for (unsigned int i=0;i<node.mNumChildren;++i)
    {
        if (mHeirarchy->GetNodes()[node.mChildIndex+i].mNodeName.GetValue()==nodename.GetValue())
        {
            childindex=node.mChildIndex+i;
            break;
        }
    }
    return childindex;
}


void SceneryModel::InitSystem() { TheSmokeableSections.Reset(); }


void SceneryModel::RestoreSystem() { TheSmokeableSections.Reset(); }

#include "../../Sim/SimSubSystem.h"
// Original global013CB3BC; native initialized storage8F8910 and CRT887C00.
Sim::SubSystem _Physics_System_SceneryModel(
    "SceneryModel", &SceneryModel::InitSystem, &SceneryModel::RestoreSystem);

// PC 0066B600, native ISceneryModel receiver. Keep the same trigger across Fire.
void SceneryModel::WakeUp()
{
    SmackableTrigger* trigger=GetTrigger();
    if(trigger && !IsRendering() && !IsSimulating()) {
        trigger->mTrigger->FireEvents(0);
        trigger->mTrigger->Disable();
    }
}

// PC 0066B630, native IModel receiver.
void SceneryModel::ReleaseModel()
{
    EndDraw();
    EndSimulation();
    StopEffects();
    DisableTrigger();
}

bool SceneryModel::GetSceneryTransform(UMath::Matrix4& matrix) const
{
    const CollisionGeometry::Bounds* geometry=GetCollisionGeometry();
    if (!geometry) return false;
    UMath::Vector3 pivot;
    geometry->GetPivot(pivot);
    VU0_quattom4(mSpawner->GetOrientation(),matrix);
    UMath::Vector3 translation;
    PcRotateVector3ByMatrix4(pivot,matrix,translation);
    const UMath::Vector4& position=mSpawner->GetPosition();
    matrix.v3.x=translation.x+position.x;
    matrix.v3.y=translation.y+position.y;
    matrix.v3.z=translation.z+position.z;
    return true;
}

IModel* HeirarchyModel::SpawnModel(UCrc32 renderNode,UCrc32 collisionNode,UCrc32 attributes)
{
    if (!mHeirarchy || IsDirty() || IModel::Count()>2296) return 0;
    const int node=FindHeirarchyChild(renderNode);
    if (node<0) return 0;
    const CollisionGeometry::Bounds* geometry=GetCollisionGeometry();
    const CollisionGeometry::Bounds* child=geometry->fCollection->GetChild(geometry,collisionNode);
    if (!child) return 0;
    const Attrib::Collection* specs=SmokeableSpawner::FindAttributes(attributes);
    if (!specs) return 0;
    eModel* model=mHeirarchy->GetNodes()[node].mModel;
    if (!model) return 0;
    return new HeirarchyModel(bHash32(model->NameHash),child,renderNode,this,specs,mHeirarchy,node,true);
}

#include "../../Gameplay/GManager.h"
#include "../../Gameplay/GRaceStatus.h"
#include "../../Sim/Simulation.h"
#include "../../../bware/inc/bChunk.hpp"

extern int ChunkMovementOffset;
extern int lowDetailRendering;

// Serialized section data. The count determines how many records follow the header.
struct SmokeableSpawnerPack : bTNode<SmokeableSpawnerPack>
{
    short ScenerySectionNumber;
    short FirstSmokeableSpawnerID;
    short NumSmokeableSpawners;
    unsigned char EndianSwapped;
    unsigned char Pad;
    SmokeableSpawner SmokeableSpawners[512];

    static bChunkLoader mLoader;
    static int Loader(bChunk*);
    static int Unloader(bChunk*);
    void OnLoad(unsigned int exclude_flags);
    void OnUnload();
    void OnMoved();
    void EndianSwap();
};

static_assert(sizeof(SmokeableSpawner)==64,"sizeof(SmokeableSpawner)==64");
static_assert(sizeof(SmokeableSpawnerPack)==16+512*sizeof(SmokeableSpawner),"sizeof(SmokeableSpawnerPack)==16+512*sizeof(SmokeableSpawner)");

void SmokeableSpawnerPack::OnMoved()
{
    for(int i=0;i<NumSmokeableSpawners;++i)
        SmokeableSpawners[i].OnMoved();
}

void SmokeableSpawnerPack::EndianSwap()
{
    // The PC image is little endian. Only the resolved marker changes.
    EndianSwapped=1;
}

void SmokeableSpawnerPack::OnLoad(unsigned int exclude_flags)
{
    SmokeableSection* section=TheSmokeableSections.Find(ScenerySectionNumber);
    if (!(GRaceStatus::Exists() && GRaceStatus::Get().GetActivelyRacing()) && section)
    {
        const float expiry=section->LastLoadTime+180.0f;
        if (Sim::GetTime()>expiry)
        {
            section->Rebuilds.Clear();
            section=0;
        }
    }
    bool hasRebuilds=false;
    if(section)
        for(unsigned int index=0; index<sizeof(section->Rebuilds.Words)/sizeof(section->Rebuilds.Words[0]); ++index)
            if(section->Rebuilds.Words[index]) { hasRebuilds=true; break; }
    if(!hasRebuilds)
        GManager::Get().PcShowPursuitBreakerIcons(ScenerySectionNumber);
    for(int i=0;i<NumSmokeableSpawners;++i)
    {
        const bool ignore=section && i<2048 && section->Rebuilds.Test(static_cast<unsigned int>(i));
        SmokeableSpawners[i].OnLoad(exclude_flags,ignore);
    }
}

void SmokeableSpawnerPack::OnUnload()
{
    SmokeableSection* section=TheSmokeableSections.FindOrAdd(ScenerySectionNumber);
    section->LastLoadTime=Sim::GetTime();
    for(int i=0;i<NumSmokeableSpawners;++i)
    {
        SmokeableSpawner& spawner=SmokeableSpawners[i];
        if(i<2048)
        {
            if(spawner.IsInstanceVisible()) section->Rebuilds.Clear(static_cast<unsigned int>(i));
            else section->Rebuilds.Set(static_cast<unsigned int>(i));
        }
        spawner.OnUnload();
    }
}

int SmokeableSpawnerPack::Loader(bChunk* chunk)
{
    if(chunk->GetID()!=0x00034027u) return 0;
    SmokeableSpawnerPack* pack=reinterpret_cast<SmokeableSpawnerPack*>(chunk->GetAlignedData(16));
    if(ChunkMovementOffset)
    {
        pack->OnMoved();
        return 1;
    }
    if(!pack->EndianSwapped) pack->EndianSwap();
    if(Sim::Exists())
    {
        unsigned int exclude_flags=Sim::GetUserMode()==Sim::USER_SPLIT_SCREEN ? 1u : 0u;
        if(GRaceStatus::Exists() && GRaceStatus::Get().GetPlayMode()==GRaceStatus::kPlayMode_Racing)
            exclude_flags|=4u;
        exclude_flags|=lowDetailRendering ? 0x80000u : 0x40000u;
        pack->OnLoad(exclude_flags);
    }
    return 1;
}

int SmokeableSpawnerPack::Unloader(bChunk* chunk)
{
    if(chunk->GetID()!=0x00034027u) return 0;
    if(!ChunkMovementOffset && Sim::Exists())
        reinterpret_cast<SmokeableSpawnerPack*>(chunk->GetAlignedData(16))->OnUnload();
    return 1;
}

#pragma bss_seg(push, ".bss$006")
bChunkLoader SmokeableSpawnerPack::mLoader(0x00034027u, SmokeableSpawnerPack::Loader, SmokeableSpawnerPack::Unloader);
#pragma bss_seg(pop)
