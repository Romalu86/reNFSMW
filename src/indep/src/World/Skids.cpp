#include "Skids.hpp"
#include "Clans.hpp"
#include "../ecstasy/Texture.hpp"
#include "../../bware/inc/bware.hpp"
#include "../ecstasy/Ecstasy.hpp"
#include "../ecstasy/eMath.hpp"
#include "../camera/Camera.hpp"
#include <cmath>

int SkidSet::AddSegment(bVector3* position,bVector3* delta_position,bool skid_is_flaming,float intensity)
{
    float distance=0.0f;
    bVector3 direction(0.0f, 0.0f, 0.0f, 0.0f);
    if(NumSkidSegments>=1) {
        bVector3* previous=SkidSegments[NumSkidSegments-1].GetPosition();
        const long double x=static_cast<long double>(position->x)-previous->x;
        const long double y=static_cast<long double>(position->y)-previous->y;
        const long double z=static_cast<long double>(position->z)-previous->z;
        bVector3 movement(static_cast<float>(x), static_cast<float>(y), static_cast<float>(z), 0.0f);
        distance=static_cast<float>(std::sqrt((z*z+y*y)+x*x));
        PcNormalizeVector3(&direction,&movement);
    }
    bool replace=false;
    float combinedDistance=0.0f;
    if(NumSkidSegments>=2) {
        const long double turn=1.0L-((static_cast<long double>(direction.y)*LastNormal.y+
            static_cast<long double>(direction.z)*LastNormal.z)+static_cast<long double>(direction.x)*LastNormal.x);
        combinedDistance=static_cast<float>(static_cast<long double>(distance)+LastSegmentLength);
        if(turn>0.20000000298023224f) { FinishedAddingSkids();return 0; }
        replace=combinedDistance<0.25f||turn<0.0020000000949949026f;
        if(combinedDistance>3.0f)replace=false;
    }
    SkidSegment* segment;
    if(replace) {
        segment=&SkidSegments[NumSkidSegments-1];LastSegmentLength=combinedDistance;
    } else {
        if(NumSkidSegments==8)return 1;
        segment=&SkidSegments[NumSkidSegments++];
        if(NumSkidSegments>=2) {
            LastNormal.x=direction.x;LastNormal.y=direction.y;LastNormal.z=direction.z;
        }
        LastSegmentLength=distance;
    }
    segment->SetPoints(position,delta_position);
    segment->SetIntensity(static_cast<unsigned char>(static_cast<int>(static_cast<long double>(intensity)*255.0f)));
    bExpandBoundingBox(&BBoxMin,&BBoxMax,position,distance);
    bExpandBoundingBox(pClan->GetBBoxMin(),pClan->GetBBoxMax(),&BBoxMin,&BBoxMax);
    BBoxCentre.x=BBoxMin.x+BBoxMax.x;BBoxCentre.y=BBoxMin.y+BBoxMax.y;BBoxCentre.z=BBoxMin.z+BBoxMax.z;
    BBoxCentre.x*=0.5f;BBoxCentre.y*=0.5f;BBoxCentre.z*=0.5f;
    return 0;
}

void SkidMaker::MakeSkid(Car* pCar,bVector3* position,bVector3* delta_position,int terrain_type,float intensity)
{

    if(pCar&&PcDistanceVector3(0,position)>4.0f)return;
    if(!pSkidSet) {
        pSkidSet=CreateNewSkidSet(this,position,delta_position,terrain_type,intensity);return;
    }
    if(pSkidSet->TheTerrainType==terrain_type&&!pSkidSet->AddSegment(position,delta_position,false,intensity))return;
    SkidSet* previous=pSkidSet;
    bVector3 lastPosition,lastWidth;
    previous->GetLastPoints(&lastPosition,&lastWidth);
    const float lastIntensity=previous->GetLastIntensity();
    previous->FinishedAddingSkids();
    SkidSet* next=CreateNewSkidSet(this,&lastPosition,&lastWidth,terrain_type,lastIntensity);
    next->AddSegment(position,delta_position,false,intensity);
    pSkidSet=next;
}

bTList<SkidSet> SkidSetList;
#pragma bss_seg(".bss$522")
SlotPool* SkidSetSlotPool;
#pragma bss_seg()
int PlotSkidsInCaffeine=0;
int PlotSkidPointsInCaffeine=0;
#pragma bss_seg(".bss$152")
TextureInfo* SkidTextureInfo[29];
#pragma bss_seg()

bVector3* SkidSet::GetBBoxMin() { return &BBoxMin; }
bVector3* SkidSet::GetBBoxMax() { return &BBoxMax; }

void SkidSet::Render(eView* view,unsigned char intensityReduction)
{
    if(!SkidTextureInfo[TheTerrainType])return;
    ePoly polygon;
    for(int index=0;index<NumSkidSegments-1;++index) {
        SkidSegment& previous=SkidSegments[index];
        SkidSegment& current=SkidSegments[index+1];
        previous.GetEndPoints(&polygon.Vertices[0],&polygon.Vertices[3]);
        current.GetEndPoints(&polygon.Vertices[1],&polygon.Vertices[2]);
        for(int vertex=0;vertex<4;++vertex)
            polygon.Vertices[vertex].z+=0.05000000074505806f;
        const unsigned char previousIntensity=previous.GetIntensity();
        const unsigned char currentIntensity=current.GetIntensity();
        const unsigned char previousAlpha=intensityReduction>previousIntensity?0:static_cast<unsigned char>(previousIntensity-intensityReduction);
        const unsigned char currentAlpha=intensityReduction>currentIntensity?0:static_cast<unsigned char>(currentIntensity-intensityReduction);
        for(int vertex=0;vertex<4;++vertex) {
            polygon.Colours[vertex][0]=128;polygon.Colours[vertex][1]=128;polygon.Colours[vertex][2]=128;
            polygon.Colours[vertex][3]=(vertex==0||vertex==3)?previousAlpha:currentAlpha;
        }
        view->Render(&polygon,SkidTextureInfo[TheTerrainType],&eMathIdentityMatrix,0,0.0f);
    }
}

void RenderSkids(eView* view,Clan* clan)
{
    bNode* const sentinel=&clan->SkidSetList.HeadNode;
    for(bNode* listNode=sentinel->Next;listNode!=sentinel;listNode=listNode->Next) {
        SkidSet* set=static_cast<SkidSet*>(static_cast<bPNode*>(listNode)->Object);
        if(view->GetVisibleState(set->GetBBoxMin(),set->GetBBoxMax(),0)==EVISIBLESTATE_NOT)continue;
        const float distance=PcDistanceVector3(set->GetBBoxCentre(),view->GetCamera()->GetPosition());
        const float pixels=static_cast<float>(view->GetPixelSize(distance,1.0f));
        if(!(pixels>4.0f))continue;
        unsigned char fade=0;
        if(!(pixels>10.0f))
            fade=static_cast<unsigned char>(static_cast<long long>(256.0L-
                ((static_cast<long double>(pixels)-4.0f)*256.0f)*0.1666666716337204f));
        set->Render(view,fade);
        set->Remove();
        bNode* first=SkidSetList.HeadNode.Next;
        SkidSetList.HeadNode.Next=set;first->Prev=set;set->Prev=&SkidSetList.HeadNode;set->Next=first;
    }
}

void SkidSegment::SetPoints(bVector3* position,bVector3* delta_position)
{
    float x=position->x;
    float y=position->y;
    float z=position->z;
    int dx=static_cast<int>(delta_position->x*64.0f);
    int dy=static_cast<int>(delta_position->y*64.0f);
    int dz=static_cast<int>(delta_position->z*64.0f);
    Position[0]=x;
    Position[1]=y;
    Position[2]=z;
    DeltaPosition[0]=static_cast<signed char>(dx);
    DeltaPosition[1]=static_cast<signed char>(dy);
    DeltaPosition[2]=static_cast<signed char>(dz);
}

void SkidSegment::GetPoints(bVector3* position,bVector3* delta_position)
{
    float x=Position[0];
    float y=Position[1];
    float z=Position[2];
    float dx=static_cast<float>(DeltaPosition[0])*(1.0f/64.0f);
    float dy=static_cast<float>(DeltaPosition[1])*(1.0f/64.0f);
    float dz=static_cast<float>(DeltaPosition[2])*(1.0f/64.0f);
    position->x=x;
    position->y=y;
    position->z=z;
    if (delta_position)
    {
        delta_position->x=dx;
        delta_position->y=dy;
        delta_position->z=dz;
    }
}

void SkidSegment::GetEndPoints(bVector3* left_point,bVector3* right_point)
{
    float x=Position[0];
    float y=Position[1];
    float z=Position[2];
    float dx=static_cast<float>(DeltaPosition[0])*(1.0f/64.0f);
    float dy=static_cast<float>(DeltaPosition[1])*(1.0f/64.0f);
    float dz=static_cast<float>(DeltaPosition[2])*(1.0f/64.0f);
    left_point->x=x+dx;
    left_point->y=y+dy;
    left_point->z=z+dz;
    right_point->x=x-dx;
    right_point->y=y-dy;
    right_point->z=z-dz;
}

#pragma inline_depth(0)
SkidSet::SkidSet(SkidMaker* skid_maker,bVector3* position,bVector3* delta_position,int terrain_type,float intensity)
{
    TheTerrainType=terrain_type;
    pSkidMaker=skid_maker;
    NumSkidSegments=0;
    Position.x=position->x;
    Position.y=position->y;
    Position.z=position->z;
    bInitializeBoundingBox(&BBoxMin,&BBoxMax,position);
    BBoxCentre.x=position->x;
    BBoxCentre.y=position->y;
    BBoxCentre.z=position->z;
    pClan=GetClan(position);
    pClanNode=pClan->SkidSetList.AddTail(this);
    AddSegment(position,delta_position,false,intensity);
}
#pragma inline_depth()

__declspec(noinline) SkidSet::~SkidSet()
{
    if (pSkidMaker) pSkidMaker->MakeNoSkid();
    bPNode* node=pClanNode;
    node->Remove();
    bPNode::Free(node);
}

void SkidSet::FinishedAddingSkids()
{
    if (pSkidMaker)
    {
        pSkidMaker->pSkidSet=0;
        pSkidMaker=0;
    }
}

void SkidMaker::MakeNoSkid()
{
    if (pSkidSet) pSkidSet->FinishedAddingSkids();
}

void InitSkids(int max_skids)
{
    if (!SkidSetSlotPool)
    {
        SkidSetSlotPool=bNewSlotPool(272,max_skids,"SkidSetSlotPool",0);
        SkidSetSlotPool->Flags&=~1u;
    }
    for (int n=0;n<29;++n)
    {
        SkidTextureInfo[n]=0;
        SkidTextureInfo[n]=GetTextureInfo(bStringHash("SKID_ROAD"),1,0);
    }
    PlotSkidsInCaffeine=0;
    PlotSkidPointsInCaffeine=0;
}

void CloseSkids()
{
    if (SkidSetSlotPool)
    {
        bDeleteSlotPool(SkidSetSlotPool);
        SkidSetSlotPool=0;
    }
    for (int n=0;n<29;++n) SkidTextureInfo[n]=0;
}

void DeleteThisSkid(SkidSet* skid_set)
{
    skid_set->Remove();
    delete skid_set;
}

void DeleteAllSkids()
{
    while (SkidSetList.HeadNode.Next!=&SkidSetList.HeadNode)
    {
        SkidSet* skid_set=static_cast<SkidSet*>(SkidSetList.HeadNode.Prev->Remove());
        delete skid_set;
    }
}

SkidSet* CreateNewSkidSet(SkidMaker* skid_maker,bVector3* position,bVector3* delta_position,int terrain_type,float intensity)
{
    if (bIsSlotPoolFull(SkidSetSlotPool))
    {
        SkidSet* oldest=static_cast<SkidSet*>(SkidSetList.HeadNode.Prev->Remove());
        delete oldest;
    }
    SkidSet* skid_set=new SkidSet(skid_maker,position,delta_position,terrain_type,intensity);
    bNode* next=SkidSetList.HeadNode.Next;
    SkidSetList.HeadNode.Next=skid_set;
    next->Prev=skid_set;
    skid_set->Next=next;
    skid_set->Prev=&SkidSetList.HeadNode;
    return skid_set;
}
