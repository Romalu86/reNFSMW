#pragma once
#include "../../bware/inc/bMath.hpp"
#include "../../bware/inc/bChunk.hpp"

class TSMemoryPool;
class ReplaySnapshot;
struct HoleMovement;
struct DiscBundleSection;
struct VisibleSectionBoundary;

enum eTrackStreamingFileType
{
    TRACK_STREAMING_FILE_PERMANENT,
    TRACK_STREAMING_FILE_REGION,
    NUM_TRACK_STREAMING_FILE_TYPES
};
// Original fields plus PC-only members whose provisional names are recorded in

struct TrackStreamingSection
{
    enum eStatus { UNLOADED,ALLOCATED,LOADING,LOADED,ACTIVATED };
    char SectionName[8];
    short SectionNumber;
    signed char WasRendered,CurrentlyVisible;
    eStatus Status;
    eTrackStreamingFileType FileType;
    int FileOffset,Size;
    int CompressedSize; // PC+1C; provisional name.
    int PermSize,SectionPriority;
    bVector2 Centre;
    float Radius;
    unsigned int Checksum;
    int LastNeededTimestamp;
    unsigned int UnactivatedFrameCount;
    int LoadedTime,BaseLoadingPriority,LoadingPriority;
    void* pMemory;
    DiscBundleSection* pDiscBundle;
    int LoadedSize;
    VisibleSectionBoundary* pBoundary; // PC+58; provisional member spelling.
};
struct DiscBundleSectionMember
{
    short SectionNumber,FileOffset;
    TrackStreamingSection* pSection;
};
struct DiscBundleSection
{
    int FileOffset,FileSize;
    char SectionName[11];
    signed char NumMembers;
    DiscBundleSectionMember Members[32];
    int GetMemoryImageSize() { return 20+NumMembers*8; }
    DiscBundleSection* GetMemoryImageNext()
    { return reinterpret_cast<DiscBundleSection*>(reinterpret_cast<unsigned char*>(this)+GetMemoryImageSize()); }
};
struct TrackStreamingInfo { int FileSize[2]; };
struct TrackStreamingBarrier
{
    bVector2 Points[2];
    void EndianSwap();
    bool Intersects(const bVector2* first,const bVector2* second);
};
struct StreamingPositionEntry
{
    bVector2 Position;
    float Elevation;
    bVector2 Velocity,Direction;
    bool PositionSet;
    bool FollowingCar; // PC+1D; provisional name.
    short CurrentZone,PredictedZone;
    int PredictedZoneValidTime;
    bVector2 BeginLoadingPosition;
    float BeginLoadingTime;
    int NumSectionsToLoad,NumSectionsLoaded,AmountToLoad,AmountLoaded;
    bool AudioReading;
    float AudioReadingTime;
    bVector2 AudioReadingPosition;
    bool AudioBlocking;
    float AudioBlockingTime;
    bVector2 AudioBlockingPosition;
};
// Source-declared layout with typed PC extensions. Their source spelling is
// provisional; bBitTable and the surrounding binary ABI still require verification.
class TrackStreamer
{
    friend class CWorldAnimEntity;
public:
    enum eLoadingPhase
    {
        LOADING_IDLE,ALLOCATING_TEXTURE_SECTIONS,LOADING_TEXTURE_SECTIONS,
        ALLOCATING_GEOMETRY_SECTIONS,LOADING_GEOMETRY_SECTIONS,
        ALLOCATING_REGULAR_SECTIONS,LOADING_REGULAR_SECTIONS,NUM_LOADING_PHASES
    };
private:
    TrackStreamingSection* pTrackStreamingSections;
    int NumTrackStreamingSections;
    DiscBundleSection* pDiscBundleSections;
    DiscBundleSection* pLastDiscBundleSection;
    TrackStreamingInfo* pInfo;
    int NumBarriers;
    TrackStreamingBarrier* pBarriers;
    int NumSectionsLoaded,NumSectionsLoading,NumSectionsActivated;
    int NumSectionsOutOfMemory,NumSectionsMoved;
    char StreamFilenames[2][64];
    bool SplitScreen;
public:
    bool PermFileLoading; // Native+B1; provisional members through+BC.
private:
    const char* PermFilename;
    bChunk* PermFileChunks;
    int PermFileSize;
    StreamingPositionEntry StreamingPositionEntries[2];
    eLoadingPhase LoadingPhase;
    float LoadingBacklog;
    bool CurrentZoneAllocatedButIncomplete,CurrentZoneOutOfMemory,CurrentZoneNonReplayLoad;
public:
    // This PC-only field's former private placement was unproved. The native
    // race-loading caller reads it directly; original private fields stay private.
    bool CurrentZoneFarLoad; // Native+193; provisional name.
private:
    char CurrentZoneName[8];
    float StartLoadingTime;
    int MemorySafetyMargin,AmountNotRendered,AmountJettisoned,NumJettisonedSections;
    TrackStreamingSection* JettisonedSections[64];
    bool CurrentZoneNeedsRefreshing,ZoneSwitchingDisabled;
    unsigned int LastWaitUntilRenderingDoneFrameCount,LastPrintedFrameCount;
    bool SkipNextHandleLoad;
    int NumCurrentStreamingSections;
    TrackStreamingSection* CurrentStreamingSections[256];
    int NumHibernatingSections;
    TrackStreamingSection HibernatingSections[4];
    void* pMemoryPoolMem;
    int MemoryPoolSize,UserMemoryAllocationSize;
    TSMemoryPool* pMemoryPool;
    bBitTable CurrentVisibleSectionTable;
    short KeepSectionTable[4];
    void (*pCallback)(int);
    int CallbackParam;
    void (*MakeSpaceInPoolCallback)(int);
    int MakeSpaceInPoolCallbackParam,MakeSpaceInPoolSize;
public:
    TrackStreamer();
    int Loader(bChunk* chunk);
    int Unloader(bChunk* chunk);
    void InitRegion(const char* name,bool splitScreen);
    void HibernateStreamingSections();
    void FlushHibernatingSections();
    void DoSnapshot(ReplaySnapshot* snapshot);
    void ServiceGameState();
    void ServiceNonGameState();
    void ClearStreamingPositions();
    void SetStreamingPosition(int index,const bVector2* position);
    void SetStreamingPosition(int index,const bVector3* position);
    void PredictStreamingPosition(int index,const bVector3* position,const bVector3* velocity,const bVector3* direction,bool valid);
    void UnloadEverything();
    void ForceSectionToUnload(int section);
    void RefreshLoading();
    void SetLoadingCallback(void (*callback)(int),int parameter);
    void InitMemoryPool(int size);
    void CloseMemoryPool();
    int GetMemoryPoolSize();
    int CountUserAllocations(const char** filename);
    void AddKeepSection(int section);
    void RemoveKeepSection(int section);
    void BlockUntilLoadingComplete();
    void WaitForCurrentLoadingToComplete();
    void DisableZoneSwitching() { ZoneSwitchingDisabled = true; }
    void EnableZoneSwitching() { ZoneSwitchingDisabled = false; }
    void SwitchZones(short* zones);
    void SetNonReplayLoad();
    bool IsLoadingInProgress();
    // Original header line233; native004B1DFC tests LoadingPhase against0.
    bool IsLoadingInProgressNonRepeatable() { return LoadingPhase!=LOADING_IDLE; }
    bool AreAllSectionsActivated();
    // Original header line237; native00709B36 and00713F28 load the float.
    float GetLoadingBacklog() { return LoadingBacklog; }
    char* GetCurrentZoneName();
    // Original header line246; native0051737B tests pMemoryPoolMem.
    bool HasMemoryPool() { return pMemoryPoolMem!=0; }
    bool MakeSpaceInPool(int size,bool force);
    void MakeSpaceInPool(int size,void (*callback)(int),int parameter);
    void* AllocateUserMemory(int size,const char* debugName,int alignment);
    void FreeUserMemory(void* memory);
    bool IsUserMemory(void* memory);
    bool HasUserMemoryAllocations();
    int GetMemorySafetyMargin();
    bool IsCurrentZoneOutOfMemory();
    TrackStreamingSection* FindSection(int section);
    TrackStreamingSection* FindSectionByAddress(int address);
    int IsSectionVisible(int section);
    int GetCombinedSectionNumber(int section);
private:
    void LoadDiscBundle(DiscBundleSection* section);
    static void DiscBundleLoadedCallback(int manager,int section);
    void DiscBundleLoadedCallback(DiscBundleSection* section);
    void LoadSection(TrackStreamingSection* section);
    void UnloadSection(TrackStreamingSection* section);
    bool WillUnloadBlock(TrackStreamingSection* section);
    void ActivateSection(TrackStreamingSection* section);
    void UnactivateSection(TrackStreamingSection* section);
    bool NeedsGameStateActivation(TrackStreamingSection* section);
    void ClearCurrentZones();
    void* AllocateMemory(TrackStreamingSection* section,int params);
    int AllocateSectionMemory(int* memoryNeeded);
    void FreeSectionMemory();
    void EmptyCaffeineLayers();
    static char* GetLoadingPhaseName(eLoadingPhase phase);
    void SetLoadingPhase(eLoadingPhase phase);
    const char* GetPrintHeader();
    int UnloadLeastRecentlyUsedSection();
    TrackStreamingSection* ChooseSectionToJettison();
    bool JettisonLeastImportantSection();
    void JettisonSection(TrackStreamingSection* section);
    void UnJettisonSections();
    bool DetermineCurrentZones(short* zones);
    short GetPredictedZone(StreamingPositionEntry* position);
    void DetermineStreamingSections();
    void RemoveCurrentStreamingSections();
    void AddCurrentStreamingSections(short* sections,int count,int priority);
    int DoHoleFilling(int size);
    int BuildHoleMovements(HoleMovement* movements,int size,int alignment,int count,int* result);
    bool HandleMemoryAllocation();
    void HandleLoading();
    int GetLoadingPriority(TrackStreamingSection* section,StreamingPositionEntry* position,bool priority);
    void AssignLoadingPriority();
    void CalculateLoadingBacklog();
    void StartLoadingSections();
    void FinishedLoading();
    void PlotLoadingMarker(StreamingPositionEntry* position);
    float GetTimeToSection(TrackStreamingSection* section,StreamingPositionEntry* position);
    float GetTimeToClosestSection(TrackStreamingSection** section);
    void CheckLoadingBar();
public:
    bool PcCheckLoadingBar(); // Complete PC bool-return boundary; original void method retained.
private:
    void PcOnPermanentFileLoaded();
    void HandleZoneSwitching();
    void HandleSectionActivation();
    int GetSectionToActivate(int priority);
    void ReadyToMakeSpaceInPool();
    static void ReadyToMakeSpaceInPoolBridge(int manager);
    static void SectionLoadedCallback(int manager,int section);
    void SectionLoadedCallback(TrackStreamingSection* section);
};
extern TrackStreamer TheTrackStreamer;


inline void TrackStreamer::ReadyToMakeSpaceInPoolBridge(int param)
{
    reinterpret_cast<TrackStreamer*>(param)->ReadyToMakeSpaceInPool();
}
