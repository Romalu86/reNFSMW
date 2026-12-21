#include "../AIAvoidable.h"

AvoidableList AIAvoidable::mAll;


void AIAvoidable::DrawAll()
{
}

#include "../../Sim/SimActivity.h"
#include "../../Sim/SimTypes.h"
#include "../../Sim/Simulation.h"
#include "../../Debug/Debugable.h"

// Original CPP-local declaration FDR0 00730AD8; native PC size4C.
class AvoidableManager : public Sim::Activity,public Debugable {
public:
    AvoidableManager(Sim::Param params);
    virtual ~AvoidableManager();
    static Sim::IActivity* Construct(Sim::Param);
    bool OnTask(HSIMTASK,float) ;
    virtual void OnDebugDraw();
private:
    HSIMTASK mSimulateTask;
};

#if defined(_MSC_VER) && defined(_M_IX86)
static_assert(sizeof(AvoidableManager)==0x4C,"Native AvoidableManager layout");
#endif

Sim::IActivity* AvoidableManager::Construct(Sim::Param params)
{
    return new AvoidableManager(params);
}

Sim::IActivity::Prototype _AvoidableManager(UCrc32("AvoidableManager"),&AvoidableManager::Construct);

// PC 00406560. The original params value is unused by this native body.
AvoidableManager::AvoidableManager(Sim::Param params ) : Sim::Activity(0)
{
    mSimulateTask=AddTask(UCrc32("AvoidableManager"),0.25f,0.0f,Sim::TASK_FRAME_FIXED);
    Sim::ProfileTask(mSimulateTask,"AvoidableManager");
}

// PC 00406660. Remaining destruction is the ordinary original base cleanup.
AvoidableManager::~AvoidableManager()
{
    RemoveTask(mSimulateTask);
}

// PC 0043CDC0; physical receiver is the original ITaskable base at +8.
bool AvoidableManager::OnTask(HSIMTASK htask,float dT)
{
    if(htask==mSimulateTask) {
        AIAvoidable::UpdateAllAvoidables(dT);
        return true;
    }
    return false;
}

// PC 00411530. Complete original release definition is empty.
void AvoidableManager::OnDebugDraw()
{
}

#include <algorithm>

AIAvoidable::AIAvoidable(UTL::COM::IUnknown* pUnkPersist)
    : mGridNode(0),mUnk(pUnkPersist)
{
    mAll.push_back(this);
}

#pragma inline_depth(1)
AIAvoidable::~AIAvoidable()
{
    for(Neighbors::iterator iter=mNeighbors.begin();iter!=mNeighbors.end();++iter)
    {
        AIAvoidable* pavoid=*iter;
        Neighbors::iterator found=std::find(pavoid->mNeighbors.begin(),pavoid->mNeighbors.end(),this);
        if(found!=pavoid->mNeighbors.end()) pavoid->mNeighbors.erase(found);
    }
    Neighbors::iterator found=std::find(mAll.begin(),mAll.end(),this);
    if(found!=mAll.end()) mAll.erase(found);
    delete mGridNode;
}
#pragma inline_depth()

// Original callback parameters a0/a1/dT; native0043A790.
void AIAvoidable::OnOverLap(AIAvoidable& a0,AIAvoidable& a1,float dT )
{
    a0.mNeighbors.push_back(&a1);
    a1.mNeighbors.push_back(&a0);
}

#include "../../../libs/support/utility/FastMem.h"
#include <new>

#pragma inline_depth(1)
void AIAvoidable::UpdateAllAvoidables(float dT)
{
    unsigned int overlapx=0,overlapz=0;
    for(AvoidableList::iterator iter=mAll.begin();iter!=mAll.end();++iter)
    {
        AIAvoidable* pavoid=*iter;
        UMath::Vector3 pos=UMath::Vector3::kZero;
        float sweep=0.0f;
        if(pavoid->OnUpdateAvoidable(pos,sweep))
        {
            if(!pavoid->mGridNode)
            {
                void* memory=gFastMem.Alloc(sizeof(Grid),0);
                pavoid->mGridNode=memory?::new(memory) Grid(*pavoid,pos,sweep):0;
            }
            else
            {
                pavoid->mGridNode->SetPosition(pos,sweep);
                if(pavoid->mGridNode->GetX().Overlaps()) ++overlapx;
                if(pavoid->mGridNode->GetZ().Overlaps()) ++overlapz;
            }
        }
        else if(pavoid->mGridNode)
        {
            pavoid->mGridNode->~Grid();
            gFastMem.Free(pavoid->mGridNode,sizeof(Grid),0);
            pavoid->mGridNode=0;
        }
        pavoid->mNeighbors.clear();
    }
    Grid::SweepZ();
    Grid::SweepX();
    SAP::PcForEachOverlap<AIAvoidable>(overlapx<overlapz,&AIAvoidable::OnOverLap,dT);
}
#pragma inline_depth()
