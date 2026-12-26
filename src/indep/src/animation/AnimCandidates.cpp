#include "../Identifiers/EngineLimits.hpp"
#include "../Identifiers/Vehicles.hpp"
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

#pragma bss_seg(".bss$096")
CAnimCandidateData* TheAnimCandidateData;
#pragma bss_seg(MW_ZERO_SECTION)

#include "../world/Track.hpp"
#include "../../bware/inc/bware.hpp"
int CAnimCandidateData::GetSceneMomentMarkerType(unsigned int sceneHash)
{
    for(int i=0;i<static_cast<int>(mMomentAnimCount);++i)
        if(mMomentAnim[i].mSceneHash==sceneHash) return static_cast<int>(mMomentAnim[i].mMomentType);
    return -1;
}
int CAnimCandidateData::GetSpecialCarList(unsigned int scene)
{
    for(int i=0;i<static_cast<int>(mSpecialCarListCount);++i)
        if(mSpecialCarListAnim[i].mSceneHash==scene) return static_cast<int>(mSpecialCarListAnim[i].mSpecialCarList);
    return -1;
}
TrackPositionMarker* CAnimCandidateData::GetClosestMarker(unsigned int sceneHash,bVector3& position,
                                                         int* markerIndex,float* markerDist,unsigned short angle)
{
    int markerType=GetSceneMomentMarkerType(sceneHash);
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
        if(static_cast<unsigned short>(difference)>B_ANGLE_HALF_TURN)
            difference=static_cast<int>(angle)-marker->Angle;
        const float angularDistance=static_cast<float>(static_cast<unsigned short>(difference))*0.0000152587890625f*25.0f;
        const long double candidate=static_cast<long double>(PcDistanceVector3(&marker->Position,&position))+angularDistance;
        if(!closest || candidate<best) {
            best=static_cast<float>(candidate);
            closest=marker;
            if(markerIndex) *markerIndex=index;
            if(markerDist) *markerDist=static_cast<float>(candidate);
        }
        ++index;
    }
    return closest;
}

unsigned int SpecialCarList1[8]={VEHICLE_COLLECTION_KEY_COP_MIDSIZE_NIS,VEHICLE_COLLECTION_KEY_COP_MIDSIZE_NIS_LOW_DETAIL,VEHICLE_COLLECTION_KEY_COP_MIDSIZE_NIS_LOW_DETAIL,VEHICLE_COLLECTION_KEY_TRAFFIC_MINIVAN,VEHICLE_COLLECTION_KEY_COP_GHOST,VEHICLE_COLLECTION_KEY_TRAFFIC_SUV_A,VEHICLE_COLLECTION_KEY_TRAFFIC_STATION_WAGON,VEHICLE_COLLECTION_KEY_TRAFFIC_TAXI};

unsigned int SpecialCarList2[8]={VEHICLE_COLLECTION_KEY_COP_MIDSIZE_NIS_LOW_DETAIL,VEHICLE_COLLECTION_KEY_COP_MIDSIZE_NIS_LOW_DETAIL,VEHICLE_COLLECTION_KEY_TRAFFIC_COUPE,VEHICLE_COLLECTION_KEY_TRAFFIC_PIZZA,VEHICLE_COLLECTION_KEY_TRAFFIC_MINIVAN,VEHICLE_COLLECTION_KEY_TRAFFIC_STATION_WAGON,VEHICLE_COLLECTION_KEY_TRAFFIC_SUV_A,VEHICLE_COLLECTION_KEY_TRAFFIC_TAXI};

unsigned int SpecialCarList3[8]={VEHICLE_COLLECTION_KEY_COP_MIDSIZE_NIS_LOW_DETAIL,VEHICLE_COLLECTION_KEY_COP_MIDSIZE_NIS_LOW_DETAIL,VEHICLE_COLLECTION_KEY_COP_MIDSIZE_NIS_LOW_DETAIL,VEHICLE_COLLECTION_KEY_COP_SUV,VEHICLE_COLLECTION_KEY_COP_MIDSIZE_NIS_LOW_DETAIL,VEHICLE_COLLECTION_KEY_COP_SUV,VEHICLE_COLLECTION_KEY_COP_MIDSIZE_NIS,VEHICLE_COLLECTION_KEY_SEMI_LOG};

unsigned int SpecialCarList4[8]={VEHICLE_COLLECTION_KEY_ECLIPSE_GT,VEHICLE_COLLECTION_KEY_IMPREZA_WRX,VEHICLE_COLLECTION_KEY_TRAFFIC_COUPE,VEHICLE_COLLECTION_KEY_TRAFFIC_COUPE,VEHICLE_COLLECTION_KEY_TRAFFIC_PIZZA,VEHICLE_COLLECTION_KEY_TRAFFIC_MINIVAN,VEHICLE_COLLECTION_KEY_SEMI_B,VEHICLE_COLLECTION_KEY_TRAFFIC_PIZZA};

unsigned int SpecialCarList5[8]={VEHICLE_COLLECTION_KEY_ECLIPSE_GT,VEHICLE_COLLECTION_KEY_ECLIPSE_GT,VEHICLE_COLLECTION_KEY_SEMI_LOG,VEHICLE_COLLECTION_KEY_TRAFFIC_COUPE,VEHICLE_COLLECTION_KEY_TRAFFIC_SEDAN_C,VEHICLE_COLLECTION_KEY_TRAFFIC_MINIVAN,VEHICLE_COLLECTION_KEY_COP_MIDSIZE_NIS,VEHICLE_COLLECTION_KEY_TRAFFIC_STATION_WAGON};

unsigned int SpecialCarList6[8]={VEHICLE_COLLECTION_KEY_COP_SPORT_GHOST,VEHICLE_COLLECTION_KEY_COP_SPORT_GHOST,VEHICLE_COLLECTION_KEY_COP_SPORT_GHOST,VEHICLE_COLLECTION_KEY_COP_SPORT_GHOST,VEHICLE_COLLECTION_KEY_COP_SPORT_GHOST,VEHICLE_COLLECTION_KEY_COP_SPORT_GHOST,VEHICLE_COLLECTION_KEY_COP_SPORT_GHOST,VEHICLE_COLLECTION_KEY_COP_CROSS};

unsigned int SpecialCarList7[8]={VEHICLE_COLLECTION_KEY_COP_MIDSIZE_NIS_LOW_DETAIL,VEHICLE_COLLECTION_KEY_COP_MIDSIZE_NIS_LOW_DETAIL,VEHICLE_COLLECTION_KEY_COP_MIDSIZE_NIS_LOW_DETAIL,VEHICLE_COLLECTION_KEY_TRAFFIC_STATION_WAGON,VEHICLE_COLLECTION_KEY_TRAFFIC_COUPE,VEHICLE_COLLECTION_KEY_TRAFFIC_SEDAN_C,VEHICLE_COLLECTION_KEY_TRAFFIC_MINIVAN,VEHICLE_COLLECTION_KEY_TRAFFIC_PIZZA};

unsigned int SpecialCarList8[8]={VEHICLE_COLLECTION_KEY_TRAFFIC_AMBULANCE,VEHICLE_COLLECTION_KEY_TRAFFIC_STATION_WAGON,VEHICLE_COLLECTION_KEY_TRAFFIC_PIZZA,VEHICLE_COLLECTION_KEY_TRAFFIC_MINIVAN,VEHICLE_COLLECTION_KEY_TRAFFIC_COUPE,VEHICLE_COLLECTION_KEY_TRAFFIC_SEDAN_C,VEHICLE_COLLECTION_KEY_TRAFFIC_STATION_WAGON,VEHICLE_COLLECTION_KEY_TRAFFIC_PIZZA};

unsigned int SpecialCarList9[8]={VEHICLE_COLLECTION_KEY_COP_MIDSIZE_NIS_LOW_DETAIL,VEHICLE_COLLECTION_KEY_COP_MIDSIZE_NIS_LOW_DETAIL,VEHICLE_COLLECTION_KEY_COP_MIDSIZE_NIS_LOW_DETAIL,VEHICLE_COLLECTION_KEY_TRAFFIC_MINIVAN,VEHICLE_COLLECTION_KEY_TRAFFIC_COUPE,VEHICLE_COLLECTION_KEY_TRAFFIC_SEDAN_C,VEHICLE_COLLECTION_KEY_TRAFFIC_STATION_WAGON,VEHICLE_COLLECTION_KEY_TRAFFIC_PIZZA};
