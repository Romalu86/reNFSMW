#pragma once
#include "../../bware/inc/bMath.hpp"
#include "../../bware/inc/bList.hpp"
#include "../../bware/inc/bChunk.hpp"
#include <cstring>

struct VisibleSectionBoundary : public bTNode<VisibleSectionBoundary>
{
    short SectionNumber;
    signed char NumPoints,PanoramaBoundary;
    bVector2 BBoxMin,BBoxMax,Centre,Points[16];
    bool IsPointInside(const bVector2* point);
    float GetDistanceOutside(const bVector2* point,float maximum);
    float GetDistanceInside(const bVector2* point);
    void GetCentre(bVector2* centre);
};
struct DrivableScenerySection : public bTNode<DrivableScenerySection>
{
    VisibleSectionBoundary* pBoundary;
    short SectionNumber;
    signed char MostVisibleSections,MaxVisibleSections;
    short NumVisibleSections,VisibleSections[72];
    // Original inline definition, PC GIcon::FindSection carrier005DE5C7.
    int GetSectionNumber() { return SectionNumber; }
    int GetNumVisibleSections() { return NumVisibleSections; }
    int GetVisibleSection(int index) { return VisibleSections[index]; }
    void AddVisibleSection(int section);
    bool IsSectionVisible(int section);
    void RemoveVisibleSection(int section);
    void SortVisibleSections();
};
struct VisibleTextureSection : public bTNode<VisibleTextureSection>
{
    short SectionNumber,NumVisibleFromSections,VisibleFromSections[128];
    short NumSuperSections,SuperSections[32];
    void AddVisibleTextureSection(short section);
    void AddSuperTextureSection(short section);
    void RemoveVisibleTextureSection(short section);
    void RemoveSuperTextureSection(short section);
};
struct LoadingSection : public bTNode<LoadingSection>
{
    char Name[15];
    signed char DefaultFlag;
    short NumDrivableSections,DrivableSections[16],NumExtraSections,ExtraSections[8];
    void RemoveDrivableSection(int section);
    void RemoveExtraSection(int section);
    char* GetDrivableSectionNames(char* text,int size);
};
class VisibleSectionBitTable
{
    unsigned char Bits[350];
public:
    int BuildTable(short* sections,int maximum);
};
struct OverrideSectionObject : public bTNode<OverrideSectionObject>
{
    short SectionNumber,Touched;
    char ObjectName[64];
    static int SortFunction(OverrideSectionObject* first,OverrideSectionObject* second);
};
struct ScenerySectionHeader;
struct eLightFlarePackHeader;
struct eLightPack;
struct SmokeableSpawnerPack;
struct ParkedCarPack;
struct EventTriggerPack;
struct VisibleSectionUserInfo
{
    int ReferenceCount;
    ScenerySectionHeader* pScenerySectionHeader;
    eLightFlarePackHeader* pLightFlarePack;
    eLightPack* pLightPack;
    SmokeableSpawnerPack* pSmokeableSpawnerPack;
    ParkedCarPack* pParkedCarPack;
    EventTriggerPack* pEventTriggerPack;
};
class UnallocatedVisibleSectionUserInfo : public bTNode<UnallocatedVisibleSectionUserInfo> {};
struct VisibleGroupInfo
{
    char* SelectionSetName;
    bool UsedForTopology;
};
// Complete named declarations from original records01738454/01738478.
// These are not substitute list nodes. PC UsedInSectionInfo storage layout and
// constructor remain unverified; no PS2 sizeof/boolean offsets are imposed.
// PC manager destruction reaches ordinary delete without per-element work.
class SuperScenerySection : public bTNode<SuperScenerySection>
{
public:
    int SectionNumber;
    short NumSections,Sections[16];
    SuperScenerySection(int section);
    int GetSectionNumber();
    void AddSection(int section);
    void RemoveSection(int section);
    bool HasSection(int section);
    char* GetSectionNames(char* text,int size);
    static int SortFunction(SuperScenerySection* first,SuperScenerySection* second);
};
class UsedInSectionInfo : public bTNode<UsedInSectionInfo>
{
public:
    char Name[64];
    bool IsTexture,AlwaysVisible;
    int NumUsedInSections;
    short UsedInSections[128];
    int NumVisibleFromSections;
    short VisibleFromSections[256];
    int NumVisibleFromTextureSections;
    short VisibleFromTextureSections[100];
    int NumPlacedInSections;
    short PlacedInSections[256];
    float PlacementScore,MemoryScore,BandwidthScore;
    const char* PlacementReason;
    UsedInSectionInfo(const char* name,bool texture);
    char* GetName();
    void AddUsedInSection(short section);
    bool IsUsedInSection(short section);
    void AddVisibleFromSection(short section);
    bool IsVisibleFromSection(short section);
    void AddVisibleFromTextureSection(short section);
    bool IsVisibleFromTextureSection(short section);
    bool IsFull();
};
// Original declarations: FDR29 records017384B4/017384C0.
// PC constructor00726700: Name+8 (40 bytes), NumEntries+0x30;
// allocation00731E14:0x6034 bytes; activation0072C8E0: entries+0x34, stride6.
class VisibleSectionOverlay : public bTNode<VisibleSectionOverlay>
{
public:
    struct OverlayEntry
    {
        unsigned char AddRemove,Pad;
        short DrivableSectionNumber,SectionNumber;
    };
    char Name[40];
    int NumEntries;
    OverlayEntry EntryTable[4096];
    VisibleSectionOverlay(const char* name);
    // Own original header procedure017B14BC is JR RA/NOP. The complete PC
    // manager destructor72EAE0 deletes overlay nodes without per-object work.
    ~VisibleSectionOverlay() {}
    void EndianSwap();
    int GetMemoryImageSize();
};
// Original leading field (017384CC); remaining image fields/extent are not
// required by the loader and remain partial. No allocation/sizeof is inferred.
struct VisibleSectionManagerInfo { long LODOffset; };
class VisibleSectionManager
{
public:
    bTList<VisibleSectionBoundary> DrivableBoundaryList,NonDrivableBoundaryList;
    bTList<DrivableScenerySection> DrivableSectionList;
    bTList<VisibleTextureSection> VisibleTextureSectionList;
    bTList<LoadingSection> LoadingSectionList;
    bTList<SuperScenerySection> SuperScenerySectionList;
    bTList<OverrideSectionObject> OverrideSectionObjectList;
    bTList<UsedInSectionInfo> GeometryUsedInSectionInfoList,TextureUsedInSectionInfoList;
    bTList<VisibleSectionOverlay> OverlayList;
private:
    bChunk* pBoundaryChunks;
    VisibleSectionManagerInfo* pInfo;
    VisibleSectionOverlay* pActiveOverlay;
    VisibleSectionOverlay* pUndoOverlay;
    VisibleSectionUserInfo* UserInfoTable[2800];
    int NumAllocatedUserInfo;
    VisibleSectionUserInfo UserInfoStorageTable[512];
    bTList<UnallocatedVisibleSectionUserInfo> UnallocatedUserInfoList;
    VisibleSectionBitTable* VisibleBitTables;
    unsigned int EnabledGroups[256];
public:
    VisibleSectionManager();
    ~VisibleSectionManager();
    // Original VisibleSection.hpp line726; PC GIcon::FindSection005DE59D.
    bool IsLoaded() { return pInfo!=0; }
    // Original header line792; PC004FA3C9..004FA3D1.
    int GetLODOffset() { return pInfo->LODOffset; }
    void ActivateOverlay(VisibleSectionOverlay* overlay,VisibleSectionOverlay* undo);
    void ActivateOverlay(const char* name);
    void UnactivateOverlay();
    int Loader(bChunk* chunk);
    int Unloader(bChunk* chunk);
    VisibleSectionBoundary* FindBoundary(int section);
    VisibleSectionBoundary* FindBoundary(const bVector2* point);
    // Original inline header line741 in HeliSheetManager::FindHeliPoly.
    int GetDrivableSectionNumber(const bVector2* point)
    {
        VisibleSectionBoundary* b=FindBoundary(point);
        return b?b->SectionNumber:0;
    }
    VisibleSectionBoundary* FindClosestBoundary(const bVector2* point,float* distance);
    int FindCloseBoundaries(VisibleSectionBoundary** boundaries,int maximum,const bVector2* point,float distance);
    DrivableScenerySection* FindDrivableSection(int section);
    DrivableScenerySection* FindDrivableSection(const bVector2* point);
    VisibleTextureSection* FindVisibleTextureSection(int section);
    LoadingSection* FindLoadingSection(int section);
    LoadingSection* FindLoadingSection(const char* name);
    int GetSectionsToLoad(LoadingSection* loading,short* sections,int maximum);
    OverrideSectionObject* FindOverrideSectionObject(const char* name,OverrideSectionObject* previous,bool prefix);
    VisibleSectionUserInfo* AllocateUserInfo(int section);
    // PC inline00723D80..00723D8B; original header line800.
    VisibleSectionUserInfo* GetUserInfo(int section) { return UserInfoTable[section]; }
    void UnallocateUserInfo(int section);
    unsigned int GetVisibleSectionChecksum(int section);
    static VisibleGroupInfo* GetGroupInfo(const char* name);
    bool IsGroupEnabled(unsigned int group);
    void EnableGroup(unsigned int group);
    void DisableGroup(unsigned int group);
    // PC 00649AE0; original header procedure 0135CDF4, line813.
    void DisableAllGroups() { std::memset(EnabledGroups,0,sizeof(EnabledGroups)); }
};
extern VisibleSectionManager TheVisibleSectionManager;
extern int ScenerySectionLODOffset;
int Get2PlayerSectionNumber(int section,const char* platform);
int Get2PlayerSectionNumber(int section);
int Get1PlayerSectionNumber(int section,const char* platform);
int GetBoundarySectionNumber(int section,const char* platform);
int GetScenerySectionNumber(const char* name);
char* GetScenerySectionName(char* text,int section);
char* GetScenerySectionName(int section);
int LoaderVisibleSections(bChunk* chunk);
int UnloaderVisibleSections(bChunk* chunk);
static_assert(sizeof(VisibleSectionBoundary)==164,"PC point array starts at +0x24");
static_assert(sizeof(DrivableScenerySection)==164,"PC visible section array starts at +0x12");
static_assert(sizeof(LoadingSection)==76,"PC loading section counts at +0x18/+0x3A");
static_assert(sizeof(VisibleTextureSection)==336,"PC counts at +0xA/+0x10C");
static_assert(sizeof(VisibleSectionUserInfo)==28,"PC allocation clears seven words");
static_assert(sizeof(VisibleSectionOverlay::OverlayEntry)==6,"PC overlay entry stride6");
static_assert(sizeof(VisibleSectionOverlay)==24628,"PC overlay allocation0x6034");
static_assert(sizeof(VisibleSectionManager)==26672,"PC user storage +0x2C24 and groups +0x6430");

int PcIsSectionBandWY(int section);

int PcIsSectionBandUX(int section);

int PcIsSectionInSecondNumericBand(int section);

// PC 00729A30 | PS2 UnallocateUserInfo__21VisibleSectionManageri
inline void VisibleSectionManager::UnallocateUserInfo(int section)
{
    VisibleSectionUserInfo* info=UserInfoTable[section];
    if(info&&--info->ReferenceCount==0)
    {
        --NumAllocatedUserInfo;
        UnallocatedUserInfoList.AddTail(reinterpret_cast<UnallocatedVisibleSectionUserInfo*>(info));
        UserInfoTable[section]=0;
    }
}
