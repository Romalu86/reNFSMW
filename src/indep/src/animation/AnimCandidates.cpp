#include "AnimCandidates.hpp"

static const char MarkerNameList[21][28] = {
    "CameraCutMoment",
    "GasStationMoment",
    "FirehallMoment",
    "PoliceStationMoment",
    "WaterTowerMoment",
    "PorchCollapseMoment",
    "SignageCollapseMoment",
    "ScaffoldingCollapseMoment",
    "GazeboCollapseMoment",
    "FishMarketMoment",
    "BoatKnockdownMoment",
    "CopHitsObstructionMoment",
    "BustedMomentMarker",
    "TollboothMarker",
    "GarageMarker",
    "PoliceStationGroundMoment",
    "DriveInMoment",
    "TrailerParkMoment",
    "TorusRoofMoment",
    "AmphitheatreMoment",
    "StripMallMoment",
};

const char* CAnimCandidateData::GetMomentMarkerName(int markerType)
{
    if(markerType>=0 && markerType<21) return MarkerNameList[markerType];
    return "";
}

// Own original name0083687C; PC loader assigns the resource pointer.
// This does not allocate or assert the partial class instance geometry.
#pragma bss_seg(".bss$096")
CAnimCandidateData* TheAnimCandidateData;
#pragma bss_seg(MW_ZERO_SECTION)

#include "../world/Track.hpp"
#include "../../bware/inc/bware.hpp"
int CAnimCandidateData::GetSceneMomentMarkerType(unsigned int scene)
{
    for(int i=0;i<static_cast<int>(mMomentAnimCount);++i)
        if(mMomentAnim[i].mSceneHash==scene) return static_cast<int>(mMomentAnim[i].mMomentType);
    return -1;
}
int CAnimCandidateData::GetSpecialCarList(unsigned int scene)
{
    for(int i=0;i<static_cast<int>(mSpecialCarListCount);++i)
        if(mSpecialCarListAnim[i].mSceneHash==scene) return static_cast<int>(mSpecialCarListAnim[i].mSpecialCarList);
    return -1;
}
TrackPositionMarker* CAnimCandidateData::GetClosestMarker(unsigned int scene,bVector3& position,
                                                         int* markerIndex,float* distance,unsigned short angle)
{
    int markerType=GetSceneMomentMarkerType(scene);
    if(markerType<0 || markerType>=21 || !MarkerNameList[markerType][0]) return 0;
    unsigned int nameHash=bStringHash(MarkerNameList[markerType]);
    GetNumTrackPositionMarkers(0,nameHash);
    TrackPositionMarker* closest=0;
    float best=-1.0f;
    int index=0;
    for(TrackPositionMarker* marker=TrackPositionMarkerList.GetHead();
        marker!=TrackPositionMarkerList.EndOfList();marker=marker->GetNext()) {
        if(marker->NameHash!=nameHash) continue;
        int difference=static_cast<int>(marker->Angle)-angle;
        if(static_cast<unsigned short>(difference)>0x8000u)
            difference=static_cast<int>(angle)-marker->Angle;
        const float angularDistance=static_cast<float>(static_cast<unsigned short>(difference))*0.0000152587890625f*25.0f;
        const long double candidate=static_cast<long double>(PcDistanceVector3(&marker->Position,&position))+angularDistance;
        if(!closest || candidate<best) {
            best=static_cast<float>(candidate);
            closest=marker;
            if(markerIndex) *markerIndex=index;
            if(distance) *distance=static_cast<float>(candidate);
        }
        ++index;
    }
    return closest;
}

unsigned int SpecialCarList1[8]={0x9537ACB7u,0x5D6E3E54u,0x5D6E3E54u,0xE6D4BEE9u,0xA3A1D182u,0x3E8EA090u,0x43CE4BC3u,0xD601789Eu};

unsigned int SpecialCarList2[8]={0x5D6E3E54u,0x5D6E3E54u,0x531A3488u,0xEBAF2926u,0xE6D4BEE9u,0x43CE4BC3u,0x3E8EA090u,0xD601789Eu};

unsigned int SpecialCarList3[8]={0x5D6E3E54u,0x5D6E3E54u,0x5D6E3E54u,0x38B38226u,0x5D6E3E54u,0x38B38226u,0x9537ACB7u,0x0A92CC67u};

unsigned int SpecialCarList4[8]={0xA2D70BBDu,0x5F3B560Du,0x531A3488u,0x531A3488u,0xEBAF2926u,0xE6D4BEE9u,0xA9B509C4u,0xEBAF2926u};

unsigned int SpecialCarList5[8]={0xA2D70BBDu,0xA2D70BBDu,0x0A92CC67u,0x531A3488u,0x5EC98756u,0xE6D4BEE9u,0x9537ACB7u,0x43CE4BC3u};

unsigned int SpecialCarList6[8]={0xA4EB6688u,0xA4EB6688u,0xA4EB6688u,0xA4EB6688u,0xA4EB6688u,0xA4EB6688u,0xA4EB6688u,0xD37C806Du};

unsigned int SpecialCarList7[8]={0x5D6E3E54u,0x5D6E3E54u,0x5D6E3E54u,0x43CE4BC3u,0x531A3488u,0x5EC98756u,0xE6D4BEE9u,0xEBAF2926u};

unsigned int SpecialCarList8[8]={0x6F67F7F5u,0x43CE4BC3u,0xEBAF2926u,0xE6D4BEE9u,0x531A3488u,0x5EC98756u,0x43CE4BC3u,0xEBAF2926u};

unsigned int SpecialCarList9[8]={0x5D6E3E54u,0x5D6E3E54u,0x5D6E3E54u,0xE6D4BEE9u,0x531A3488u,0x5EC98756u,0x43CE4BC3u,0xEBAF2926u};
