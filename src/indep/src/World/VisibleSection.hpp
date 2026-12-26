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
    float GetDistanceOutside(const bVector2* point,float max_distance);
    float GetDistanceInside(const bVector2* point);
    void GetCentre(bVector2* centre);
};
struct DrivableScenerySection : public bTNode<DrivableScenerySection>
{
    VisibleSectionBoundary* pBoundary;
    short SectionNumber;
    signed char MostVisibleSections,MaxVisibleSections;
    short NumVisibleSections,VisibleSections[72];

    int GetSectionNumber() { return SectionNumber; }
    int GetNumVisibleSections() { return NumVisibleSections; }
    int GetVisibleSection(int index) { return VisibleSections[index]; }
    void AddVisibleSection(int section_number);
    bool IsSectionVisible(int section_number);
    void RemoveVisibleSection(int section_number);
    void SortVisibleSections();
};
struct VisibleTextureSection : public bTNode<VisibleTextureSection>
{
    short SectionNumber,NumVisibleFromSections,VisibleFromSections[128];
    short NumSuperSections,SuperSections[32];
    void AddVisibleTextureSection(short section_number);
    void AddSuperTextureSection(short section_number);
    void RemoveVisibleTextureSection(short section_number);
    void RemoveSuperTextureSection(short section_number);
};
struct LoadingSection : public bTNode<LoadingSection>
{
    char Name[15];
    signed char DefaultFlag;
    short NumDrivableSections,DrivableSections[16],NumExtraSections,ExtraSections[8];
    void RemoveDrivableSection(int section_number);
    void RemoveExtraSection(int section_number);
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
    static int SortFunction(OverrideSectionObject* before,OverrideSectionObject* after);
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

    ~VisibleSectionOverlay() {}
    void EndianSwap();
    int GetMemoryImageSize();
};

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

    bool IsLoaded() { return pInfo!=0; }

    int GetLODOffset() { return pInfo->LODOffset; }
    void ActivateOverlay(VisibleSectionOverlay* overlay,VisibleSectionOverlay* undo_overlay);
    void ActivateOverlay(const char* name);
    void UnactivateOverlay();
    int Loader(bChunk* chunk);
    int Unloader(bChunk* chunk);
    VisibleSectionBoundary* FindBoundary(int section);
    VisibleSectionBoundary* FindBoundary(const bVector2* point);

    int GetDrivableSectionNumber(const bVector2* point)
    {
        VisibleSectionBoundary* b=FindBoundary(point);
        return b?b->SectionNumber:0;
    }
    VisibleSectionBoundary* FindClosestBoundary(const bVector2* point,float* distance_outside);
    int FindCloseBoundaries(VisibleSectionBoundary** boundaries,int max_boundaries,const bVector2* point,float distance_outside);
    DrivableScenerySection* FindDrivableSection(int section);
    DrivableScenerySection* FindDrivableSection(const bVector2* point);
    VisibleTextureSection* FindVisibleTextureSection(int section_number);
    LoadingSection* FindLoadingSection(int section);
    LoadingSection* FindLoadingSection(const char* name);
    int GetSectionsToLoad(LoadingSection* loading_section,short* section_numbers,int max_sections);
    OverrideSectionObject* FindOverrideSectionObject(const char* name,OverrideSectionObject* previous,bool prefix);
    VisibleSectionUserInfo* AllocateUserInfo(int section_number);

    VisibleSectionUserInfo* GetUserInfo(int section) { return UserInfoTable[section]; }
    void UnallocateUserInfo(int section_number);
    unsigned int GetVisibleSectionChecksum(int section_number);
    static VisibleGroupInfo* GetGroupInfo(const char* name);
    bool IsGroupEnabled(unsigned int group_name_hash);
    void EnableGroup(unsigned int group_name_hash);
    void DisableGroup(unsigned int group_name_hash);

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

int PcIsSectionBandWY(int section);

int PcIsSectionBandUX(int section);

int PcIsSectionInSecondNumericBand(int section);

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
