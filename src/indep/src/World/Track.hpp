#pragma once
#include "../../bware/inc/bList.hpp"
#include "../../bware/inc/bMath.hpp"
#include "../../bware/inc/bChunk.hpp"

// Original class name and fields: FDR29 0x017386DC. Track.hpp is the
// PS2 definition owner; no new TrackPositionMarker.hpp path is introduced.
class TrackPositionMarker : public bTNode<TrackPositionMarker>
{
public:
    unsigned int NameHash;
    int Param;
    bVector3 Position;
    unsigned short Angle;
    short Padding0;
    int TrackNumber,Padding2,Padding3;
};
static_assert(sizeof(TrackPositionMarker)==48,"PC marker table stride 0x30");

typedef bool (*TrackPositionMarkerCallback)(TrackPositionMarker*,unsigned int);
extern bTList<TrackPositionMarker> TrackPositionMarkerList;
int LoaderTrackPositionMarkers(bChunk* chunk);
int UnloaderTrackPositionMarkers(bChunk* chunk);
int GetNumTrackPositionMarkers(int track,unsigned int hash);
int GetNumTrackPositionMarkers(int track,const char* name);
int GetNumTrackPositionMarkers(unsigned int hash);
int GetNumTrackPositionMarkers(const char* name);
void ForEachTrackPositionMarker(TrackPositionMarkerCallback callback,unsigned int tag);
TrackPositionMarker* GetTrackPositionMarker(int track,unsigned int hash,int index);
TrackPositionMarker* GetTrackPositionMarker(int track,const char* name,int index);
TrackPositionMarker* GetTrackPositionMarker(unsigned int hash,int index);
TrackPositionMarker* GetTrackPositionMarker(const char* name,int index);

// Original TopologyCoordinate type/base from FDR29 017386A0/017386AC.
enum TerrainType;
class TopologyCoordinate : public bTNode<TopologyCoordinate>
{
public:
    TopologyCoordinate();
    ~TopologyCoordinate();
    float GetElevation(const bVector3* position,TerrainType* type,bVector3* normal,bool* point_valid);
    int GetNumElevationLayers(float*,int,const bVector2*,float);
    int HasTopology(const bVector2*);
};

float QueryTopologyElevation(const bVector3* position,TerrainType* type,bVector3* normal,bool* point_valid);
