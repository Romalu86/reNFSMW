#pragma once
#include "../../bware/inc/bMath.hpp"
#include "../../bware/inc/bChunk.hpp"

enum eTrackDifficulty { TRACK_DIFFICULTY_EASY,TRACK_DIFFICULTY_MEDIUM,TRACK_DIFFICULTY_HARD };
enum eLocationName { UPPER_CLASS,CITY_CORE,SUBURBAN_HILLS,INDUSTRIAL_PARK,AIRPORT,MODE_SPECIFIC };
enum eDriftType { VS_AI,DOWNHILL,TEAM };

class TrackInfo
{
public:
    char Name[32],TrackDirectory[32],RegionName[8],RegionDirectory[32];
    int LocationNumber;
    char LocationDirectory[16];
    eLocationName LocationName;
    eDriftType DriftType;
    signed char IsValid,Point2Point,ReverseVersionExists,Unused,IsPerformanceTuning;
    short TrackNumber,SameAsTrackNumber;
    unsigned int SunInfoNameHash,UsageFlags,TrackLength;
    float TimeToBeatForwards_ms,TimeToBeatReverse_ms;
    int ScoreToBeatForwards_DriftOnly,ScoreToBeatReverse_DriftOnly;
    bVector2 TrackMapCalibrationUpperLeft;
    float TrackMapCalibrationMapWidthMetres;
    unsigned short TrackMapCalibrationRotation,TrackMapStartLineAngle,TrackMapFinishLineAngle;
    float TrackMapZoomFactor;
    eTrackDifficulty ForwardDifficulty,ReverseDifficulty;
    short OverrideStartingRouteForAI[2][4];
    short NumSecondsBeforeShortcutsAllowed,nDriftSecondsMin,nDriftSecondsMax,pad2[1];
    signed char MaxTrafficCars[4][2],TrafficAllowedNearStartLine[2],CarRaceStartConfig,padbyte;
    float TrafficMinInitialDistanceFromStartLine[2],TrafficMinInitialDistanceBetweenCars[2],TrafficOncomingFraction[4];
    bVector2 TrackMapZoomTopLeft;
    float TrackMapZoomWidth;
    signed char TrackMapStartZoomed;

    static TrackInfo* TrackInfoTable;
    static int NumTrackInfo,MaxTrackInfo;
    static TrackInfo* LoadedTrackInfo;
    static TrackInfo* GetTrackInfo(int track);
    static TrackInfo* GetNthTrackInfo(int index);
    static int LoaderTrackInfo(bChunk* chunk);
    static int UnloaderTrackInfo(bChunk* chunk);
};
static_assert(sizeof(TrackInfo)==288,"PC TrackInfo loader and indexed lookup use a 0x120 byte record");
