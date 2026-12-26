#include "../Sim/SimServer.h"
#include "../Render/RenderConn.h"
#include "../Physics/Bounds.h"
#include "../World/WorldConn.h"
#include "WorldModel.hpp"
#include "../ecstasy/eMath.hpp"

class SmackableRenderConn : public Sim::Connection,public bTNode<SmackableRenderConn>
{
public:
    static void* operator new(std::size_t size)
    { return gFastMem.Alloc(static_cast<unsigned int>(size),0); }
    static void operator delete(void* memory,std::size_t size)
    { if(memory) gFastMem.Free(memory,static_cast<unsigned int>(size),0); }
    static void* operator new(std::size_t size,void* ptr);
    static void operator delete(void* memory,void* placementMemory);
    static void* operator new(std::size_t size,const char* allocationName);
    static void operator delete(void* memory,const char* allocationName);
    static void operator delete(void* memory,std::size_t size,const char* allocationName);
    SmackableRenderConn(const Sim::ConnectionData& data);
    virtual ~SmackableRenderConn();
    virtual void OnClose() { delete this; }
    virtual Sim::ConnStatus OnStatusCheck() { return Sim::CONNSTATUS_READY; }
    static bool IsEmpty();
    static Sim::Connection* Construct(const Sim::ConnectionData& data)
    { return new SmackableRenderConn(data); }
    static void UpdateAll(float dT);
private:
    void Update(float dT);
    bHash32 mModelHash;
    const ModelHeirarchy* mHeirarchy;
    WorldConn::Reference mTarget;
    WorldModel* mModel;
    unsigned int mRenderNode;
    __declspec(align(16)) bVector4 mModelOffset;
    bMatrix4 mRenderMatrix;
    int mLOD;
    static bTList<SmackableRenderConn> mList;
};

Sim::Connection::Prototype _SmackableRenderConn(UCrc32("SmackableRenderConn"),&SmackableRenderConn::Construct);

#pragma bss_seg(push, ".bss$W66")
bTList<SmackableRenderConn> SmackableRenderConn::mList;
#pragma bss_seg(pop)

SmackableRenderConn::SmackableRenderConn(const Sim::ConnectionData& data)
    : Sim::Connection(data),mModelHash(),mTarget(0),mModel(0),mModelOffset(),mLOD(0)
{
    mList.AddTail(this);
    RenderConn::Pkt_Smackable_Open* packet=static_cast<RenderConn::Pkt_Smackable_Open*>(data.pkt);
    mTarget.Set(packet->mObjectWUID);
    mHeirarchy=packet->mHeirarchy;
    mModelHash=packet->mModelHash;
    const CollisionGeometry::Bounds* bounds=packet->mCollisionNode;
    mRenderNode=packet->mRenderNode;
    UMath::Vector3 pivot;
    bounds->GetPivot(pivot);
    mModelOffset.x=-pivot.z;
    mModelOffset.y=pivot.x;
    mModelOffset.z=-pivot.y;
}

SmackableRenderConn::~SmackableRenderConn()
{
    Remove();
    if(mModel)
    {
        delete mModel;
        mModel=0;
    }
    mTarget.Set(0);
}

void SmackableRenderConn::UpdateAll(float dT)
{
    for(SmackableRenderConn* connection=mList.GetHead();
        connection!=mList.EndOfList();connection=connection->GetNext())
        connection->Update(dT);
}

void SmackableRenderConn::Update(float dT)
{
    const bMatrix4* world=mTarget.GetMatrix();
    if (!world) return;
    PcCopyMatrix4(&mRenderMatrix,world);
    bVector4 offset;
    eMulVector(&offset,world,&mModelOffset);
    mRenderMatrix.v3.x+=offset.x;
    mRenderMatrix.v3.y+=offset.y;
    mRenderMatrix.v3.z+=offset.z;
    mRenderMatrix.v3.w=1.0f;
    bool visible=false;
    float distance=0.0f;
    if (mModel && mModel->IsEnabled()) {
        visible=mModel->GetLastVisibleFrame()>=mModel->GetLastRenderFrame() && mModel->GetLastRenderFrame()!=0;
        distance=mModel->DistanceToGameView();
    }
    RenderConn::Pkt_Smackable_Service packet(visible,distance);
    if (!Service(&packet)) {
        delete mModel;
        mModel=0;
        return;
    }
    if (!mModel) {
        if (mHeirarchy && mRenderNode) mModel=new WorldModel(mHeirarchy,mRenderNode,true);
        else mModel=new WorldModel(mModelHash.GetValue(),0,true);
    }
    mModel->SetChildVisibility(packet.mChildVisibility);
    mModel->SetMatrix(&mRenderMatrix);
}

void SmackableRender_Service(float dT)
{
    SmackableRenderConn::UpdateAll(dT);
}

void SmackableRender_Init()
{
}

void SmackableRender_Shutdown()
{
}
