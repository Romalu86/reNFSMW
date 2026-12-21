#include "WeatherMan.hpp"
#include "../ecstasy/Ecstasy.hpp"
#include "../camera/Camera.hpp"
#include <cmath>

// Original globals. PC RegionLists=009AA380, RegionCount=009A3A88,
// cPos=009A3B40, BaseFog* and BaseWeather* at00903190..009031AC.
#pragma bss_seg(push, ".bss$865")
bTList<GenericRegion> RegionLists[NUM_REGION_TYPES];
#pragma bss_seg(pop)
#pragma bss_seg(".bss$533")
int RegionCount[NUM_REGION_TYPES];
#pragma bss_seg(MW_ZERO_SECTION)
bVector3 cPos;
float BaseFogFalloff=0.62f;
float BaseFogFalloffX=0.31f;
float BaseFogFalloffY=1.3f;
float BaseWeatherFog=0.74f;
float BaseWeatherFogStart=212.0f;
int BaseWeatherFogColourR=75;
int BaseWeatherFogColourG=105;
int BaseWeatherFogColourB=110;

// PC 0072CAB0..0072CB3E. PC data is native endian.
int LoaderWeatherMan(bChunk* bchunk)
{
    if (bchunk->GetID()!=0x34250) return 0;
    WeatherRegionPack* region_pack=reinterpret_cast<WeatherRegionPack*>(bchunk->GetAlignedData(16));
    if (region_pack->Version==2)
    {
        GenericRegion* region=reinterpret_cast<GenericRegion*>(region_pack+1);
        int num_regions=region_pack->NumRegions;
        for (int i=0;i<num_regions;++i,++region) AddRegion(region);
    }
    return 1;
}

// PC 0072CB40..0072CB89.
int UnloaderWeatherMan(bChunk* bchunk)
{
    if (bchunk->GetID()!=0x34250) return 0;
    WeatherRegionPack* region_pack=reinterpret_cast<WeatherRegionPack*>(bchunk->GetAlignedData(16));
    if (region_pack->Version==2)
    {
        GenericRegion* region=reinterpret_cast<GenericRegion*>(region_pack+1);
        int num_regions=region_pack->NumRegions;
        for (int i=0;i<num_regions;++i,++region) RemoveRegion(region);
    }
    return 1;
}

// PC 00729E40..00729E8C.
void AddRegion(GenericRegion* region)
{
    RegionType type=region->GetType();
    if (type==REGION_RAIN && region->Intensity==0.0f)
    {
        region->SetType(REGION_TUNNEL);
        type=REGION_TUNNEL;
    }
    if (type>=0 && type<NUM_REGION_TYPES)
    {
        RegionLists[type].AddTail(region);
        ++RegionCount[type];
    }
}

// PC 00729EA0..00729EAF. Removal does not decrement RegionCount.
void RemoveRegion(GenericRegion* region)
{
    region->Remove();
}

// PC 007250F0..00725150.
void ChangeRegion(GenericRegion* region,bVector3* position,float intensity,unsigned int colour,
                  float radius,float far_falloff_start,float fog_falloff,float fog_falloff_x,
                  float fog_falloff_y,float fog_start,float modifier)
{
    if (!region) return;
    region->FogColour=colour;
    region->Intensity=intensity;
    region->Radius=radius;
    region->FarFalloffStart=far_falloff_start;
    region->PositionX=position->x;
    region->PositionY=position->y;
    region->PositionZ=position->z;
    region->FogFalloff=fog_falloff;
    region->FogFalloffX=fog_falloff_x;
    region->FogFalloffY=fog_falloff_y;
    region->FogStart=fog_start;
    region->modifier=modifier;
}

// PC 00729EB0..00729F30. Full 3D test; strict radius boundary.
GenericRegion* GenericRegionQuery(bVector3* position,RegionType Rtype)
{
    bTList<GenericRegion>& region_list=RegionLists[Rtype];
    const float px=position->x, py=position->y, pz=position->z;
    for (GenericRegion* region=region_list.GetHead(); region!=region_list.EndOfList(); region=region->GetNext())
    {
        float dx=std::fabs(px-region->PositionX);
        float dy=std::fabs(py-region->PositionY);
        float dz=std::fabs(pz-region->PositionZ);
        if ((dz*dz+dy*dy)+dx*dx<region->Radius*region->Radius) return region;
    }
    return 0;
}

// PC 00725150..007251A0.
unsigned int InRegion(bVector3* position,GenericRegion* region)
{
    float dx=std::fabs(position->x-region->PositionX);
    float dy=std::fabs(position->y-region->PositionY);
    float dz=std::fabs(position->z-region->PositionZ);
    return (dz*dz+dy*dy)+dx*dx<region->Radius*region->Radius;
}

// PC 00729F30..00729FDB.
#pragma optimize("y", off)
#pragma inline_depth(0)
int DepthRegion(GenericRegion* before,GenericRegion* after)
{
    float bx=before->PositionX-cPos.x;
    float by=before->PositionY-cPos.y;
    float bz=before->PositionZ-cPos.z;
    float ax=after->PositionX-cPos.x;
    float ay=after->PositionY-cPos.y;
    float az=after->PositionZ-cPos.z;
    float distB=std::sqrt((bz*bz+by*by)+bx*bx);
    float distA=std::sqrt((az*az+ay*ay)+ax*ax);
    return distB<=distA;
}
#pragma inline_depth()
#pragma optimize("", on)

// PC 0072A170..0072A4FA. InFE is unused in this PC build.
int RegionQuery::CalculateRegionInfo(eView* view,RegionType regionKind,int InFE )
{
    static unsigned int oldDistFogColour=999;
    static float oldDistFogPower=999.0f;
    static float oldDistFogStart=999.0f;
    bVector3 cameraPosition;
    cameraPosition.x=view->GetCamera()->GetPosition()->x;
    cameraPosition.y=view->GetCamera()->GetPosition()->y;
    unsigned int colr_r=0,colr_g=0,colr_b=0;
    if (FogControlOverRide)
    {
        FogFalloff=BaseFogFalloff;
        FogFalloffX=BaseFogFalloffX;
        FogFalloffY=BaseFogFalloffY;
        DistFogStart=BaseWeatherFogStart;
        DistFogPower=BaseWeatherFog;
        unsigned int fog_colour=((static_cast<unsigned int>(BaseWeatherFogColourB)<<16)
            |(static_cast<unsigned int>(BaseWeatherFogColourG)<<8)
            |static_cast<unsigned int>(BaseWeatherFogColourR))&0x00ffffffu;
        unsigned int retcol=fog_colour|0x80000000u;
        DistFogStart=BaseWeatherFogStart;
        DistFogColour=retcol;
        if (oldDistFogColour==retcol && oldDistFogPower==DistFogPower && oldDistFogStart==DistFogStart)
            return 0;
        oldDistFogColour=DistFogColour;
        oldDistFogPower=DistFogPower;
        oldDistFogStart=DistFogStart;
        return 1;
    }
    DistFogStart=0.0f;
    DistFogPower=0.0f;
    FogFalloff=0.0f;
    FogFalloffX=0.0f;
    FogFalloffY=0.0f;
    float smallest=9999999.0f;
    bTList<GenericRegion>& region_list=RegionLists[regionKind];
    for (bNode* node=region_list.HeadNode.Next;node!=&region_list.HeadNode;node=node->Next)
    {
        GenericRegion* currentRegion=static_cast<GenericRegion*>(node);
        float dx=currentRegion->PositionX-cameraPosition.x;
        float dy=currentRegion->PositionY-cameraPosition.y;
        float distanceSq=dy*dy+dx*dx;
        if (distanceSq<currentRegion->Radius*currentRegion->Radius)
        {
            float distance=std::sqrt(distanceSq);
            float ratio;
            if (distance<currentRegion->FarFalloffStart) ratio=0.0f;
            else ratio=(distance-currentRegion->FarFalloffStart)/(currentRegion->Radius-currentRegion->FarFalloffStart);
            currentRegion->effect=1.0f-ratio;
            if (ratio==0.0f)
            {
                currentRegion->inFlags=1;
                if (smallest>currentRegion->Radius) smallest=currentRegion->Radius;
            }
            else currentRegion->inFlags=2;
        }
        else
        {
            currentRegion->inFlags=4;
            currentRegion->effect=0.0f;
        }
    }
    float totaleffex=0.0f;
    for (bNode* node=region_list.HeadNode.Next;node!=&region_list.HeadNode;node=node->Next)
    {
        GenericRegion* currentRegion=static_cast<GenericRegion*>(node);
        currentRegion->effect=currentRegion->modifier*currentRegion->effect;
        totaleffex+=currentRegion->effect;
    }
    for (bNode* node=region_list.HeadNode.Next;node!=&region_list.HeadNode;node=node->Next)
    {
        GenericRegion* currentRegion=static_cast<GenericRegion*>(node);
        if (totaleffex==0.0f) currentRegion->effect=0.0f;
        else currentRegion->effect/=totaleffex;
        if (currentRegion->effect!=0.0f)
        {
            FogFalloff+=currentRegion->FogFalloff*currentRegion->effect;
            FogFalloffX+=currentRegion->FogFalloffX*currentRegion->effect;
            FogFalloffY+=currentRegion->FogFalloffY*currentRegion->effect;
            DistFogStart+=currentRegion->FogStart*currentRegion->effect;
            DistFogPower+=currentRegion->Intensity*currentRegion->effect;
            colr_r+=static_cast<unsigned int>((currentRegion->FogColour&0xffu)*currentRegion->effect);
            colr_g+=static_cast<unsigned int>(((currentRegion->FogColour>>8)&0xffu)*currentRegion->effect);
            colr_b+=static_cast<unsigned int>(((currentRegion->FogColour>>16)&0xffu)*currentRegion->effect);
        }
    }
    unsigned int retcol=(colr_b<<16)|(colr_g<<8)|colr_r|0x80000000u;
    DistFogColour=retcol;
    if (oldDistFogColour==retcol && oldDistFogPower==DistFogPower && oldDistFogStart==DistFogStart)
        return 0;
    oldDistFogStart=DistFogStart;
    oldDistFogColour=DistFogColour;
    oldDistFogPower=DistFogPower;
    return 1;
}

int WeatherUseCoolFogValues=0;
