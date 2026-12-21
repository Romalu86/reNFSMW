#include "Scenery.hpp"
#include "TrackInfo.hpp"
#include "../../bware/inc/SpeedScript.hpp"
#include "../../bware/inc/bware.hpp"
#include "../../bware/inc/bFunk.hpp"
#include "VisibleSection.hpp"
#include "../ecstasy/Ecstasy.hpp"
#include <cstring>
#include <cstdint>
#include <cmath>
#include "Track.hpp"
#include "TrackStreamer.hpp"
#include "Rain.hpp"
#include "../camera/Camera.hpp"
#include "../ecstasy/eMath.hpp"
#include "../../libs/support/utility/UStandard.h"
#include "../ecstasy/eLight.hpp"
#include "../misc/Timer.hpp"
#include "../../../pc/src/ecstasy/GraphicsResources.hpp"

class PrecullerBooBooManager
{
    unsigned char BitField[2048];
public:
    void Reset() { std::memset(BitField,0,sizeof(BitField)); }
    void Set(bVector3& position)
    {
        const int section=GetSectionNumber(position);
        *GetByte(section)|=GetBit(section);
    }
    void Clr(bVector3& position)
    {
        const int section=GetSectionNumber(position);
        const unsigned char mask=GetBit(section);
        unsigned char* value=GetByte(section);
        *value&=static_cast<unsigned char>(0xFFu-mask);
    }
    bool IsSet(bVector3& position)
    {
        const int section=GetSectionNumber(position);
        return (*GetByte(section) & GetBit(section)) ? true : false;
    }
private:
    int GetSectionNumber(bVector3& position)
    {
        const int y=(static_cast<int>(position.y)>>5)&127;
        const int x=(static_cast<int>(position.x)>>5)&127;
        return (y<<7)+x;
    }
    unsigned char* GetByte(int section) { return &BitField[section>>3]; }
    unsigned char GetBit(int section) { return static_cast<unsigned char>(1u<<(section&7)); }
};
PrecullerBooBooManager gPrecullerBooBooManager;
#pragma bss_seg(push, ".bss$864")
eModel* pVisibleZoneBoundaryModel;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$863")
unsigned int SeeulatorToolActive;
#pragma bss_seg(pop)

// PC 00728A30 | PS2 LoadPrecullerBooBooScript__FPCcb
void LoadPrecullerBooBooScript(const char* filename,bool reset)
{
    if(reset)gPrecullerBooBooManager.Reset();
    SpeedScript script(filename,1);
    while(script.GetNextCommand("BOOBOO:"))
    {
        char* region=script.GetNextArgumentString();
        if(!bStrICmp(region,TrackInfo::LoadedTrackInfo->RegionName))
        {
            script.GetNextArgumentString();
            char* operation=script.GetNextArgumentString();
            const bool set=bStrICmp(operation,"SET")==0;
            const bool clear=bStrICmp(operation,"CLR")==0;
            script.GetNextArgumentString();
            bVector3 position=script.GetNextArgumentVector3();
            if(set)gPrecullerBooBooManager.Set(position);
            else if(clear)gPrecullerBooBooManager.Clr(position);
        }
    }
}
// PC 00728BF0 | PS2 LoadPrecullerBooBooScripts__Fv
void LoadPrecullerBooBooScripts()
{
    LoadPrecullerBooBooScript("TRACKS\\PrecullerBooBooScript.hoo",true);
}
// PC 00728F60 | PS2 InitVisibleZones__Fv
void InitVisibleZones()
{
    if(!pVisibleZoneBoundaryModel)pVisibleZoneBoundaryModel=new eModel(bStringHash("MARKER_BOUNDARY"));
}
// PC 00728FE0 | PS2 CloseVisibleZones__Fv
void CloseVisibleZones()
{
    delete pVisibleZoneBoundaryModel;
    pVisibleZoneBoundaryModel=0;
    if(SeeulatorToolActive)
    {
        int number=0;
        bFunkCallASync("Seeulator",4,&number,sizeof(number));
        bFunkCallASync("Seeulator",5,&number,sizeof(number));
        bFunkCallASync("Seeulator",6,&number,sizeof(number));
    }
}

#pragma bss_seg(push, ".bss$W48")
bTList<SceneryGroup> SceneryGroupList;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$W49")
bTList<ScenerySectionHeader> ScenerySectionHeaderList;
#pragma bss_seg(pop)
signed char SceneryGroupEnabledTable[4096]={1};
#pragma bss_seg(".bss$528")
SceneryOverrideInfo* SceneryOverrideInfoTable;
#pragma bss_seg()
#pragma bss_seg(".bss$529")
int NumSceneryOverrideInfos;
#pragma bss_seg()
#pragma bss_seg(".bss$519")
unsigned short SceneryOverrideHashTable[257];
#pragma bss_seg()

// PC 00723BF0 | PS2 BuildSceneryOverrideHashTable__Fv
void BuildSceneryOverrideHashTable()
{
    int index=0;
    for(int bucket=0;bucket<256;++bucket)
    {
        SceneryOverrideHashTable[bucket]=static_cast<unsigned short>(index);
        while(index<NumSceneryOverrideInfos&&(SceneryOverrideInfoTable[index].SectionNumber&255)==bucket)++index;
    }
    SceneryOverrideHashTable[256]=static_cast<unsigned short>(index);
}
// PC 00723C40 | PS2 FindSceneryOverrideInfo__Fss
SceneryOverrideInfo* FindSceneryOverrideInfo(short section_number,short instance_number)
{
    int bucket=section_number&255;
    SceneryOverrideInfo* item=SceneryOverrideInfoTable+SceneryOverrideHashTable[bucket];
    SceneryOverrideInfo* last=SceneryOverrideInfoTable+SceneryOverrideHashTable[bucket+1];
    for(;item<last;++item)
        if(item->InstanceNumber==instance_number&&item->SectionNumber==section_number)return item;
    return 0;
}
// PC 00723C90 | PS2 GetSceneryOverrideInfo__Fi
SceneryOverrideInfo* GetSceneryOverrideInfo(int override_info_number)
{
    return SceneryOverrideInfoTable+override_info_number;
}
// PC 00728C00 | PS2 LoaderSceneryGroup__FP6bChunk
int LoaderSceneryGroup(bChunk* chunk)
{
    if(chunk->ID!=0x34109)return 0;
    for(int offset=0;offset<chunk->Size;)
    {
        SceneryGroup* group=reinterpret_cast<SceneryGroup*>(reinterpret_cast<char*>(chunk+1)+offset);
        SceneryGroupList.AddTail(group);
        offset+=(group->NumObjects*2+23)&~3;
    }
    return 1;
}
// PC 00723D30 | PS2 UnloaderSceneryGroup__FP6bChunk
int UnloaderSceneryGroup(bChunk* chunk)
{
    if(chunk->ID==0x34109)
    {
        std::memset(SceneryGroupEnabledTable,0,sizeof(SceneryGroupEnabledTable));
        bNode* head=&SceneryGroupList.HeadNode;
        head->Next=head;
        head->Prev=head;
        SceneryGroupEnabledTable[0]=1;
        return 1;
    }
    return 0;
}
// PC 00728C60 | PS2 FindSceneryGroup__FUi
SceneryGroup* FindSceneryGroup(unsigned int name_hash)
{
    for(bNode* node=SceneryGroupList.HeadNode.Next;node!=&SceneryGroupList.HeadNode;node=node->Next)
    {
        SceneryGroup* group=static_cast<SceneryGroup*>(node);
        if(group->NameHash==name_hash)return group;
    }
    return 0;
}
// PC 0072C5C0 | PS2 EnableSceneryGroup__FUib
void EnableSceneryGroup(unsigned int group_name_hash,bool flip_artwork)
{
    SceneryGroup* group=FindSceneryGroup(group_name_hash);
    if(!group)return;
    group->EnableRendering(flip_artwork);
    SceneryGroupEnabledTable[group->GroupNumber]=1;
    if(flip_artwork)SceneryGroupEnabledTable[group->GroupNumber]|=2;
    if(group->DriveThroughBarrierFlag)SceneryGroupEnabledTable[group->GroupNumber]|=4;
}
// PC 0072C620 | PS2 DisableSceneryGroup__FUi
void DisableSceneryGroup(unsigned int group_name_hash)
{
    SceneryGroup* group=FindSceneryGroup(group_name_hash);
    if(!group)return;
    group->DisableRendering();
    SceneryGroupEnabledTable[group->GroupNumber]=0;
}
// PC 0072C660 | PS2 DisableAllSceneryGroups__Fv
void DisableAllSceneryGroups()
{
    for(bNode* node=SceneryGroupList.HeadNode.Next;node!=&SceneryGroupList.HeadNode;node=node->Next)
    {
        SceneryGroup* group=static_cast<SceneryGroup*>(node);
        if(SceneryGroupEnabledTable[group->GroupNumber])
        {
            group->DisableRendering();
            SceneryGroupEnabledTable[group->GroupNumber]=0;
        }
    }
}
// PC 00723D80 | PS2 GetScenerySectionHeader__Fi
ScenerySectionHeader* GetScenerySectionHeader(int section_number)
{
    VisibleSectionUserInfo* info=TheVisibleSectionManager.GetUserInfo(section_number);
    return info?info->pScenerySectionHeader:0;
}
// PC 00728920 | PS2 AssignOverrides__19SceneryOverrideInfo
void SceneryOverrideInfo::AssignOverrides()
{
    ScenerySectionHeader* section=GetScenerySectionHeader(SectionNumber);
    if(section)AssignOverrides(section);
}
// PC 00728C90 | PS2 FindSceneryInfo__FUi
SceneryInfo* FindSceneryInfo(unsigned int name_hash)
{
    for(bNode* node=ScenerySectionHeaderList.HeadNode.Next;node!=&ScenerySectionHeaderList.HeadNode;node=node->Next)
    {
        ScenerySectionHeader* section=static_cast<ScenerySectionHeader*>(node);
        for(int i=0;i<section->NumSceneryInfo;++i)
        {
            SceneryInfo* info=section->pSceneryInfo+i;
            if(info->pModel[0]&&info->pModel[0]->NameHash==name_hash)return info;
        }
    }
    return 0;
}
// PC 00723DA0 | PS2 GetSceneryInfoName__FP11SceneryInfo
char* GetSceneryInfoName(SceneryInfo* scenery_info)
{
    for(int i=0;i<4;++i)if(scenery_info->pModel[i])return const_cast<char*>(scenery_info->pModel[i]->GetName());
    return const_cast<char*>("Unknown");
}
// PC 00728CE0 | PS2 FindSceneryInstance__FUi
SceneryInstance* FindSceneryInstance(unsigned int name_hash)
{
    for(bNode* node=ScenerySectionHeaderList.HeadNode.Next;node!=&ScenerySectionHeaderList.HeadNode;node=node->Next)
    {
        ScenerySectionHeader* section=static_cast<ScenerySectionHeader*>(node);
        for(int i=0;i<section->NumSceneryInstances;++i)
        {
            SceneryInstance* instance=section->pSceneryInstance+i;
            eModel* model=section->pSceneryInfo[instance->SceneryInfoNumber].pModel[0];
            if(model&&model->NameHash==name_hash)return instance;
        }
    }
    return 0;
}
// PC 00723DD0 | PS2 FindSceneryInstance__Fii
SceneryInstance* FindSceneryInstance(int section_number,int scenery_instance_number)
{
    ScenerySectionHeader* header=GetScenerySectionHeader(section_number);
    if(!header||scenery_instance_number<0||scenery_instance_number>=header->NumSceneryInstances)return 0;
    return header->pSceneryInstance+scenery_instance_number;
}
// PC 00723E10 | PS2 IsInTable__FPsii
int IsInTable(short* table,int num_entries,int entry)
{
    for(int i=0;i<num_entries;++i)if(table[i]==entry)return i;
    return -1;
}
// PC 00723E40 | PS2 ToggleIsInTable__FPsiii
int ToggleIsInTable(short* table,int count,int capacity,int value)
{
    int index=IsInTable(table,count,value);
    if (index<0)
    {
        table[count%capacity]=static_cast<short>(value);
        ++count;
    }
    else table[index]=-1;
    return count;
}

// PC 00724290..00724291; original own ServicePreculler definition.
void ServicePreculler()
{
}


// PC00728850..0072891E; original overload called by AssignOverrides().
void SceneryOverrideInfo::AssignOverrides(ScenerySectionHeader* section_header)
{
    SceneryInstance* scenery_instance = section_header->pSceneryInstance + InstanceNumber;
    if ((scenery_instance->ExcludeFlags & 0x00800000u) &&
        ((scenery_instance->ExcludeFlags ^ ExcludeFlags) & 0x400u)) {
        __declspec(align(16)) bMatrix4 matrix;
        scenery_instance->GetRotation(&matrix);
        matrix.v3.x = 0.0f; matrix.v3.y = 0.0f; matrix.v3.z = 0.0f; matrix.v3.w = 1.0f;
        bMatrix4 flip_matrix;
        PcIdentityMatrix4(&flip_matrix);
        flip_matrix.v0.x = -1.0f;
        bMulMatrix(&matrix, &matrix, &flip_matrix);
        matrix.v3.x = scenery_instance->Position[0];
        matrix.v3.y = scenery_instance->Position[1];
        matrix.v3.z = scenery_instance->Position[2];
        matrix.v3.w = 1.0f;
        scenery_instance->SetMatrix(&matrix);
    }
    scenery_instance->ExcludeFlags = (scenery_instance->ExcludeFlags & 0xFFFF0000u) + ExcludeFlags;
}


// Original map/type names, with provisional native global binding and source
// placement. Standard-library implementation and container ABI receive no credit.
class HashToHeirarchyMap : public UTL::Std::map<unsigned int, ModelHeirarchy*> {};
static_assert(sizeof(HashToHeirarchyMap)==12,"Native hierarchy map head+4,size+8");
HashToHeirarchyMap HeirarchyMap; // Native009AA4C4; actual FastMem24-byte sentinel ctor7320D0.
void (*ModelConnectionCallback)(ScenerySectionHeader*,int,eModel*); //009A3A38
void (*ModelDisconnectionCallback)(ScenerySectionHeader*,int,eModel*); //009A3A3C
extern void (*SectionConnectionCallback)(ScenerySectionHeader*);
extern void (*SectionDisconnectionCallback)(ScenerySectionHeader*);
struct eLight;
struct eSceneryLightContext : public eLightContext
{
    char Name[34];
    short LightingContextNumber;
    bMatrix4* LocalLights;
    unsigned int NumLights;
};
static_assert(sizeof(eSceneryLightContext) == 48, "PC scenery light context header");
eLight* LightTable; //009A3A58; actual LoaderScenery/UnloaderScenery owner
int MaxSceneryLightContexts; //009A3A5C
eSceneryLightContext** SceneryLightContextTable; //009A3A60

// PC0072E9B0..0072E9D9.
ModelHeirarchy* FindSceneryHeirarchyByName(unsigned int name_hash)
{
    HashToHeirarchyMap::iterator iter = HeirarchyMap.find(name_hash);
    if (iter != HeirarchyMap.end()) return iter->second;
    return 0;
}

// PC007311F0..0073171F. Native chunk counts and list ordering are preserved.
int LoaderScenery(bChunk* chunk)
{
    if (chunk->ID == 0x34108u) {
        SceneryOverrideInfoTable = reinterpret_cast<SceneryOverrideInfo*>(chunk + 1);
        NumSceneryOverrideInfos = static_cast<unsigned int>(chunk->Size) / 6u;
        BuildSceneryOverrideHashTable();
        return 1;
    }
    if (chunk->ID == 0x80034100u) {
        bChunk* last_chunk = reinterpret_cast<bChunk*>(reinterpret_cast<char*>(chunk + 1) + chunk->Size);
        ScenerySectionHeader* section_header = 0;
        for (chunk = chunk + 1; chunk != last_chunk;
             chunk = reinterpret_cast<bChunk*>(reinterpret_cast<char*>(chunk + 1) + chunk->Size)) {
            switch (chunk->ID) {
            case 0x34101u: {
                section_header = reinterpret_cast<ScenerySectionHeader*>(
                    (reinterpret_cast<std::uintptr_t>(chunk + 1) + 15u) & ~std::uintptr_t(15u));
                TheVisibleSectionManager.AllocateUserInfo(section_header->SectionNumber)->pScenerySectionHeader = section_header;
                const int section_number = section_header->SectionNumber;
                if (static_cast<unsigned char>(section_number / 100 + 64) == 90)
                    ScenerySectionHeaderList.AddHead(section_header);
                else
                    ScenerySectionHeaderList.AddTail(section_header);
                break;
            }
            case 0x34102u:
                section_header->pSceneryInfo = reinterpret_cast<SceneryInfo*>(chunk + 1);
                section_header->NumSceneryInfo = static_cast<unsigned int>(chunk->Size) / 72u;
                for (int i = 0; i < section_header->NumSceneryInfo; ++i) {
                    SceneryInfo* scenery_info = section_header->pSceneryInfo + i;
                    if (scenery_info->mHeirarchyNameHash)
                        scenery_info->mHeirarchy = FindSceneryHeirarchyByName(scenery_info->mHeirarchyNameHash);
                }
                break;
            case 0x34103u: {
                const std::uintptr_t pcAlignedData =
                    (reinterpret_cast<std::uintptr_t>(chunk + 1) + 15u) & ~std::uintptr_t(15u);
                section_header->pSceneryInstance = reinterpret_cast<SceneryInstance*>(pcAlignedData);
                section_header->NumSceneryInstances = static_cast<unsigned int>(
                    reinterpret_cast<std::uintptr_t>(chunk + 1) + static_cast<unsigned int>(chunk->Size) - pcAlignedData) / 64u;
                break;
            }
            case 0x34105u:
                section_header->SceneryTreeNodeTable = reinterpret_cast<SceneryTreeNode*>(chunk + 1);
                section_header->NumSceneryTreeNodes = static_cast<unsigned int>(chunk->Size) / 36u;
                break;
            case 0x34106u: {
                const unsigned short* hookup_table = reinterpret_cast<const unsigned short*>(chunk + 1);
                const int num_hookups = static_cast<unsigned int>(chunk->Size) >> 2;
                for (int n = 0; n < num_hookups; ++n) {
                    const unsigned short* hookup = hookup_table + n * 2;
                    SceneryOverrideInfo* override_info = SceneryOverrideInfoTable + hookup[0];
                    if (override_info->InstanceNumber == hookup[1] &&
                        override_info->SectionNumber == section_header->SectionNumber)
                        override_info->AssignOverrides(section_header);
                }
                break;
            }
            case 0x34107u:
                section_header->PrecullerInfoTable = reinterpret_cast<tPrecullerInfo*>(chunk + 1);
                section_header->NumPrecullerInfos = static_cast<unsigned int>(chunk->Size) >> 7;
                break;
            }
        }
        if (!ChunkMovementOffset) {
            for (int n = 0; n < section_header->NumSceneryInfo; ++n) {
                SceneryInfo* scenery_info = section_header->pSceneryInfo + n;
                for (int detail_level = 0; detail_level < 4; ++detail_level) {
                    const unsigned int name_hash = scenery_info->NameHash[detail_level];
                    if (!name_hash || name_hash == 0xBE43EDBBu || name_hash == 0x90F70174u)
                        continue;
                    eModel* model = 0;
                    for (int i = 0; i < detail_level; ++i) {
                        if (scenery_info->pModel[i] && scenery_info->pModel[i]->NameHash == name_hash) {
                            model = scenery_info->pModel[i];
                            break;
                        }
                    }
                    if (!model) {
                        model = new eModel(scenery_info->NameHash[detail_level]);
                        if (ModelConnectionCallback)
                            ModelConnectionCallback(section_header, n, model);
                    }
                    scenery_info->pModel[detail_level] = model;
                }
                if (!scenery_info->pModel[2] && scenery_info->pModel[1])
                    scenery_info->pModel[2] = scenery_info->pModel[1];
                if (!scenery_info->pModel[0] && scenery_info->pModel[1])
                    scenery_info->pModel[0] = scenery_info->pModel[1];
            }
            if (SectionConnectionCallback)
                SectionConnectionCallback(section_header);
        }
        section_header->ChunksLoaded = 1;
        return 1;
    }
    if (chunk->ID == 0x8003410Bu) {
        bChunk* last_chunk = reinterpret_cast<bChunk*>(reinterpret_cast<char*>(chunk + 1) + chunk->Size);
        for (chunk = chunk + 1; chunk < last_chunk;
             chunk = reinterpret_cast<bChunk*>(reinterpret_cast<char*>(chunk + 1) + chunk->Size)) {
            ModelHeirarchy* mH = reinterpret_cast<ModelHeirarchy*>(chunk + 1);
            ModelHeirarchy::Node* node = reinterpret_cast<ModelHeirarchy::Node*>(mH + 1);
            HeirarchyMap[mH->mNameHash] = mH;
            for (unsigned int i = 0; i < mH->mNumNodes; ++i, ++node)
                node->mModel = node->mModelHash ? new eModel(node->mModelHash) : 0;
        }
        return 1;
    }
    if (chunk->ID == 0x80034115u) {
        bChunk* last_chunk = reinterpret_cast<bChunk*>(reinterpret_cast<char*>(chunk + 1) + chunk->Size);
        for (chunk = chunk + 1; chunk < last_chunk;
             chunk = reinterpret_cast<bChunk*>(reinterpret_cast<char*>(chunk + 1) + chunk->Size)) {
            if (chunk->ID == 0x34116u)
                LightTable = reinterpret_cast<eLight*>(chunk + 1);
            else if (chunk->ID == 0x34117u) {
                SceneryLightContextTable = reinterpret_cast<eSceneryLightContext**>(chunk + 1);
                MaxSceneryLightContexts = chunk->Size / 4;
            } else if (chunk->ID == 0x34118u) {
                eSceneryLightContext* sceneryLightContext = reinterpret_cast<eSceneryLightContext*>(
                    (reinterpret_cast<std::uintptr_t>(chunk + 1) + 15u) & ~std::uintptr_t(15u));
                sceneryLightContext->LocalLights = reinterpret_cast<bMatrix4*>(sceneryLightContext + 1);
                SceneryLightContextTable[sceneryLightContext->LightingContextNumber] = sceneryLightContext;
            }
        }
        return 1;
    }
    return 0;
}

// PC007307E0..00730A2D. Callback order and duplicate model clearing are native.
int UnloaderScenery(bChunk* chunk)
{
    if (chunk->ID == 0x34108u) {
        SceneryOverrideInfoTable = 0;
        NumSceneryOverrideInfos = 0;
        BuildSceneryOverrideHashTable();
        return 1;
    }
    if (chunk->ID == 0x80034100u) {
        ScenerySectionHeader* section_header = reinterpret_cast<ScenerySectionHeader*>(
            (reinterpret_cast<std::uintptr_t>(chunk) + 31u) & ~std::uintptr_t(15u));
        TheVisibleSectionManager.GetUserInfo(section_header->SectionNumber)->pScenerySectionHeader = 0;
        TheVisibleSectionManager.UnallocateUserInfo(section_header->SectionNumber);
        section_header->Remove();
        if (!ChunkMovementOffset) {
            for (int n = 0; n < section_header->NumSceneryInfo; ++n) {
                SceneryInfo* scenery_info = section_header->pSceneryInfo + n;
                for (int detail_level = 0; detail_level < 4; ++detail_level) {
                    if (ChunkMovementOffset) break;
                    if (scenery_info->pModel[detail_level]) {
                        for (int i = detail_level + 1; i < 4; ++i)
                            if (scenery_info->pModel[i] == scenery_info->pModel[detail_level])
                                scenery_info->pModel[i] = 0;
                        if (ModelDisconnectionCallback)
                            ModelDisconnectionCallback(section_header, n, scenery_info->pModel[detail_level]);
                        delete scenery_info->pModel[detail_level];
                        scenery_info->pModel[detail_level] = 0;
                    }
                }
            }
            if (SectionDisconnectionCallback)
                SectionDisconnectionCallback(section_header);
        }
        return 1;
    }
    if (chunk->ID == 0x8003410Bu) {
        bChunk* last_chunk = reinterpret_cast<bChunk*>(reinterpret_cast<char*>(chunk + 1) + chunk->Size);
        for (chunk = chunk + 1; chunk < last_chunk;
             chunk = reinterpret_cast<bChunk*>(reinterpret_cast<char*>(chunk + 1) + chunk->Size)) {
            ModelHeirarchy* mH = reinterpret_cast<ModelHeirarchy*>(chunk + 1);
            ModelHeirarchy::Node* node = reinterpret_cast<ModelHeirarchy::Node*>(mH + 1);
            for (unsigned int i = 0; i < mH->mNumNodes; ++i, ++node) {
                if (node->mModel) {
                    delete node->mModel;
                    node->mModel = 0;
                }
            }
            HashToHeirarchyMap::iterator iter = HeirarchyMap.find(mH->mNameHash);
            HeirarchyMap.erase(iter);
        }
        return 1;
    }
    if (chunk->ID == 0x80034115u) {
        LightTable = 0;
        SceneryLightContextTable = 0;
        MaxSceneryLightContexts = 0;
        return 1;
    }
    return 0;
}


// Native globals; declaration-only bindings, no speculative initializers.
ePrecullerMode PrecullerMode=PRECULLER_MODE_ON; //00903160,one original owner
float pcSceneryPrecullingMinSpeed; //009AB254,actual native BSS threshold
#pragma bss_seg(".bss$531")
int DisablePrecullerCounter; //009A3A70,one original owner shared with camera/NIS/overlay
#pragma bss_seg()
extern int pcSceneryRenderVariant;
eModel* pDebugModel; //009A3A78

// PC00723F00..00723F6A.
int ScenerySectionHeader::IsVisible(SceneryCullInfo* scenery_cull_info)
{
    if (!SceneryTreeNodeTable) return 0;
    bVector3 bbox_min, bbox_max;
    SceneryTreeNodeTable->GetBBox(&bbox_min, &bbox_max);
    return scenery_cull_info->pView->GetVisibleState(&bbox_min, &bbox_max, 0) != EVISIBLESTATE_NOT;
}

// PC00729600..00729639.
void ScenerySectionHeader::CullBruteForce(SceneryCullInfo* scenery_cull_info)
{
    if (IsVisible(scenery_cull_info))
        for (int pcInstance = 0; pcInstance < NumSceneryInstances; ++pcInstance)
            DrawAScenery(pcInstance, scenery_cull_info, 1);
}

// PC00729640..0072975C; original64-entry explicit depth-first stacks.
void ScenerySectionHeader::TreeCull(SceneryCullInfo* scenery_cull_info)
{
    SceneryTreeNode* node_stack[64];
    unsigned char visibility_state_stack[64];
    SceneryTreeNode** pnode = node_stack;
    unsigned char* pvisibility_state = visibility_state_stack;
    *pnode++ = SceneryTreeNodeTable;
    *pvisibility_state++ = 1;
    do {
        unsigned char visibility_state = *--pvisibility_state;
        SceneryTreeNode* node = *--pnode;
        if (visibility_state == 1) {
            bVector3 bbox_min, bbox_max;
            node->GetBBox(&bbox_min, &bbox_max);
            visibility_state = static_cast<unsigned char>(
                scenery_cull_info->pView->GetVisibleState(&bbox_min, &bbox_max, 0));
        }
        if (visibility_state) {
            for (int child_number = 0; child_number < node->NumChildren; ++child_number) {
                const short child_code = node->ChildCodes[child_number];
                if (child_code >= 0)
                    DrawAScenery(child_code, scenery_cull_info, visibility_state);
                else {
                    SceneryTreeNode* child_node = SceneryTreeNodeTable - child_code;
                    *pnode++ = child_node;
                    *pvisibility_state++ = visibility_state;
                }
            }
        }
    } while (pnode != node_stack);
}

// PC00731B10..00731B79.
void GrandSceneryCullInfo::CullView(SceneryCullInfo* scenery_cull_info)
{
    short visibleSections[128];
    const int sectionCount = WhatSectionsShouldWeDraw(visibleSections, 128, scenery_cull_info);
    for (int sectionIndex = 0; sectionIndex < sectionCount; ++sectionIndex) {
        const int section=visibleSections[sectionIndex];
        if (section < 0) continue;
        VisibleSectionUserInfo* userInfo = TheVisibleSectionManager.GetUserInfo(section);
        if (userInfo && userInfo->pScenerySectionHeader &&
            userInfo->pScenerySectionHeader->SceneryTreeNodeTable)
            userInfo->pScenerySectionHeader->TreeCull(scenery_cull_info);
    }
}

// PC00731B80..00731D78. Position padding is not copied or initialized.
void GrandSceneryCullInfo::DoCulling()
{
    pFirstDrawInfo = SceneryDrawInfoTable;
    pCurrentDrawInfo = SceneryDrawInfoTable;
    pTopDrawInfo = SceneryDrawInfoTable + 5000;
    for (int n = 0; n < NumCullInfos; ++n) {
        SceneryCullInfo* scenery_cull_info = &SceneryCullInfos[n];
        const bVector3* pcPosition = scenery_cull_info->pView->pCamera->GetPosition();
        const float pcPositionY = pcPosition->y, pcPositionZ = pcPosition->z;
        scenery_cull_info->Position.x = pcPosition->x;
        scenery_cull_info->Position.y = pcPositionY;
        scenery_cull_info->Position.z = pcPositionZ;
        const bVector3* pcDirection = scenery_cull_info->pView->pCamera->GetDirection();
        const float pcDirectionY = pcDirection->y, pcDirectionZ = pcDirection->z;
        scenery_cull_info->Direction.x = pcDirection->x;
        scenery_cull_info->Direction.y = pcDirectionY;
        scenery_cull_info->Direction.z = pcDirectionZ;
        scenery_cull_info->H = scenery_cull_info->pView->H;
        const int pcMode = PrecullerMode;
        bool enable_preculling = true;
        if (pcMode == 0)
            enable_preculling = false;
        else if (pcMode == 2) {
            if (RealTimeFrames % 61 < 15) enable_preculling = false;
        } else if (pcMode == 3) {
            const bVector3* pcVelocity = scenery_cull_info->pView->pCamera->GetVelocityPosition();
            const long double pcX = pcVelocity->x;
            const long double pcY = pcVelocity->y;
            const long double pcZ = pcVelocity->z;
            const long double pcSpeed = std::sqrt(pcX * pcX + pcY * pcY + pcZ * pcZ);
            if (pcSpeed < pcSceneryPrecullingMinSpeed) enable_preculling = false;
        }
        if (DisablePrecullerCounter > 0 && pcMode != 2) enable_preculling = false;
        if (gPrecullerBooBooManager.IsSet(scenery_cull_info->Position)) enable_preculling = false;
        const int pcViewID = scenery_cull_info->pView->ID;
        if (pcViewID == 15 || pcViewID == 16) enable_preculling = false;
        scenery_cull_info->PrecullerSectionNumber = -1;
        if (enable_preculling) {
            const int pcY = (static_cast<int>(scenery_cull_info->Position.y) >> 5) & 31;
            const int pcX = (static_cast<int>(scenery_cull_info->Position.x) >> 5) & 31;
            scenery_cull_info->PrecullerSectionNumber = pcY * 32 + pcX;
        }
    }
    for (int n = 0; n < NumCullInfos; ++n) {
        SceneryCullInfo* scenery_cull_info = &SceneryCullInfos[n];
        scenery_cull_info->pFirstDrawInfo = pCurrentDrawInfo;
        scenery_cull_info->pCurrentDrawInfo = pCurrentDrawInfo;
        scenery_cull_info->pTopDrawInfo = pTopDrawInfo;
        CullView(scenery_cull_info);
        pCurrentDrawInfo = scenery_cull_info->pCurrentDrawInfo;
    }
}

// PC00723FA0..00724230. Filtered entries intentionally retain pDebugModel.
void GrandSceneryCullInfo::StuffScenery(eView* view, int stuff_flags)
{
    unsigned int extra_flags = 0, exclusive_flags = 0, exclude_flags = 0;
    if (stuff_flags & 1) extra_flags = 0x1000u;
    if (stuff_flags & 0x400) exclude_flags = 0x100000u;
    if (stuff_flags & 0x80) extra_flags |= 0x100u;
    if (stuff_flags & 0x10) exclude_flags = 0x2000u;
    else if (stuff_flags & 8) exclusive_flags = 0x2000u;
    if (stuff_flags & 0x2300) exclude_flags = 0x10000u;
    if (stuff_flags & 0x800) exclusive_flags |= 0x400000u;
    if (stuff_flags & 0x1000) exclude_flags = 0x1000000u;
    for (int n = 0; n < NumCullInfos; ++n) {
        SceneryCullInfo* scenery_cull_info = &SceneryCullInfos[n];
        if (scenery_cull_info->pView != view) continue;
        for (SceneryDrawInfo* info = scenery_cull_info->pFirstDrawInfo;
             info < scenery_cull_info->pCurrentDrawInfo; ++info) {
            unsigned int pcInstanceFlags = info->SceneryInst->ExcludeFlags;
            if ((pcInstanceFlags & 0x80000u) && pcSceneryRenderVariant) continue;
            if ((pcInstanceFlags & 0x40000u) && !pcSceneryRenderVariant &&
                !(pcInstanceFlags & 0x100u)) continue;
            const unsigned int vis_state = reinterpret_cast<std::uintptr_t>(info->pModel) & 3u;
            eModel* pcModel = reinterpret_cast<eModel*>(reinterpret_cast<std::uintptr_t>(info->pModel) & ~std::uintptr_t(3u));
            pDebugModel = pcModel;
            pcInstanceFlags = info->SceneryInst->ExcludeFlags;
            unsigned int flags = extra_flags;
            if (pcInstanceFlags & 0x80u) flags |= 0x2000u;
            if (pcInstanceFlags & 0x1000000u) flags |= 0x100000u;
            if (pcInstanceFlags & 0x100u) flags |= 0x1020000u;
            if (pcInstanceFlags & 0x400000u) flags |= 0x40000u;
            if (pcInstanceFlags & 0x20000u) flags |= 0x800000u;
            if (pcInstanceFlags & 0x80000u) flags |= 0x400000u;
            if (stuff_flags & 0x200) {
                const bool isShadowMapMesh = (pcInstanceFlags & 0x4000000u) != 0;
                if ((pcInstanceFlags & 0x100000u) && !isShadowMapMesh) flags |= 0x10000u;
                if ((pcInstanceFlags & 0x200000u) && !isShadowMapMesh) flags |= 0x10000u;
                if (pcInstanceFlags & 0x40000000u) flags |= 0x10000u;
            }
            if ((stuff_flags & 0x2000) && (pcInstanceFlags & 0x40000000u)) flags |= 0x10000u;
            if (stuff_flags & 0x100) {
                if (pcInstanceFlags & 0x100000u) flags |= 0x10000u;
                if (pcInstanceFlags & 0x200000u) flags |= 0x10000u;
                if (pcInstanceFlags & 0x40000000u) flags |= 0x10000u;
            }
            if (vis_state == 2) flags |= 4u;
            const bool A = !exclude_flags && !exclusive_flags;
            const bool B = exclude_flags && (exclude_flags & flags);
            const bool C = exclusive_flags && !(exclusive_flags & flags);
            if (A || B || C) {
                view->Render(pcModel, info->pMatrix ? info->pMatrix : &eMathIdentityMatrix, 0, flags, 0);
                pDebugModel = 0;
            }
        }
        return;
    }
}


extern unsigned char *CurrentBufferPos, *CurrentBufferEnd;
extern unsigned int FrameMallocFailed, FrameMallocFailAmount;
extern eView eViews[];
unsigned int ScenerySectionToBlink; //009A3A4C
unsigned int ShowSectionBoarder; //native009A3A50
unsigned int SeeulatorRefreshTrackStreamer; //009A3A54
#pragma data_seg(push, ".data$E6$2")
float pcSceneryHeightOffset=2.0f; //native00902148
int pcSceneryLastZone=-1; //0090214C
#pragma data_seg(pop)

// PC00405ED0..00405F16. The exact-end allocation fails and is accounted.
bMatrix4* PcAllocateSceneryMatrices(int pcCount)
{
    const unsigned int pcBytes = ((static_cast<unsigned int>(pcCount) << 6) + 15u) & ~15u;
    unsigned char* pcOld = CurrentBufferPos;
    const std::uintptr_t pcNext = reinterpret_cast<std::uintptr_t>(pcOld) + pcBytes;
    if (pcNext >= reinterpret_cast<std::uintptr_t>(CurrentBufferEnd)) {
        FrameMallocFailed = 1;
        FrameMallocFailAmount += pcBytes;
        return 0;
    }
    CurrentBufferPos = reinterpret_cast<unsigned char*>(pcNext);
    return reinterpret_cast<bMatrix4*>(pcOld);
}

// PC00729060..00729111; this real call stores distance only after its front test.
int PcSceneryProjectedSize(const SceneryCullInfo* pcCull, const bVector3* pcPosition,
                             float pcRadius, float* pcDistance)
{
    const float pcX = pcPosition->x - pcCull->Position.x;
    const float pcY = pcPosition->y - pcCull->Position.y;
    const float pcZ = pcPosition->z - pcCull->Position.z;
    const float pcProjection = (pcZ * pcCull->Direction.z + pcY * pcCull->Direction.y) +
                                        pcX * pcCull->Direction.x;
    if (pcProjection < -pcRadius) return 0;
    const float pcRange = std::sqrt((pcX * pcX + pcZ * pcZ) + pcY * pcY);
    *pcDistance = static_cast<float>(pcRange);
    const float pcNearRange = static_cast<float>(pcRange - pcRadius);
    float pcPixels = pcCull->H;
    if (pcNearRange > pcRadius)
        pcPixels = (pcRadius / pcNearRange) * pcCull->H;
    return static_cast<int>(pcPixels);
}

// PC006C29A0..006C29AF; observed normalized predicate, original prototype unknown.
bool PcCanRenderSceneryDetail()
{
    return static_cast<int>(pcVideoSettingsWords[32]) < 2;
}

// PC006C13F0..006C1410.
int PcGetSceneryGeometryQuality()
{
    const int pcSetting = static_cast<int>(pcVideoSettingsWords[17]);
    if (pcSetting == 3 || pcSetting == 2) return 2;
    return pcSetting == 1;
}

// PC00731870..00731B0F; RefreshLoading is the complete original public boundary.
int GrandSceneryCullInfo::WhatSectionsShouldWeDraw(short* sections_to_draw, int max_sections_to_draw,
                                                  SceneryCullInfo* scenery_cull_info)
{
    eView* pcView = scenery_cull_info->pView;
    const int pcViewID = pcView->ID;
    Camera* pcCamera = (pcViewID == 15 || pcViewID == 16)
        ? eViews[pcViewID - 14].pCamera : pcView->pCamera;
    DrivableScenerySection* drivable_scenery_section = TheVisibleSectionManager.FindDrivableSection(
        reinterpret_cast<const bVector2*>(pcCamera->GetPosition()));
    int num_sections_to_draw = 0;
    if (!drivable_scenery_section) {
        for (bNode* pcNode = ScenerySectionHeaderList.HeadNode.Next;
             pcNode != &ScenerySectionHeaderList.HeadNode; pcNode = pcNode->Next) {
            ScenerySectionHeader* section_header = static_cast<ScenerySectionHeader*>(pcNode);
            if (section_header->SectionNumber % 100 < 10 && num_sections_to_draw < max_sections_to_draw)
                sections_to_draw[num_sections_to_draw++] = static_cast<short>(section_header->SectionNumber);
        }
    } else {
        for (int section_number = 2600; section_number < 2700; ++section_number) {
            VisibleSectionUserInfo* pcUser = TheVisibleSectionManager.GetUserInfo(section_number);
            if (pcUser && pcUser->pScenerySectionHeader && num_sections_to_draw < max_sections_to_draw)
                sections_to_draw[num_sections_to_draw++] = static_cast<short>(section_number);
        }
        for (int i = 0; i < drivable_scenery_section->NumVisibleSections; ++i) {
            const int section_number = drivable_scenery_section->VisibleSections[i];
            if (section_number < 0) continue;
            VisibleSectionUserInfo* pcUser = TheVisibleSectionManager.GetUserInfo(section_number);
            if (pcUser && pcUser->pScenerySectionHeader && num_sections_to_draw < max_sections_to_draw)
                sections_to_draw[num_sections_to_draw++] = static_cast<short>(section_number);
        }
    }
    if (scenery_cull_info->pView->ID == 1) {
        const int current_zone_number = drivable_scenery_section ? drivable_scenery_section->SectionNumber : -1;
        if (current_zone_number != pcSceneryLastZone) {
            pcSceneryLastZone = current_zone_number;
            if (!SeeulatorToolActive) return num_sections_to_draw;
            if (drivable_scenery_section)
                bFunkCallASync("Seeulator", 1, &pcSceneryLastZone, 4);
        }
        if (SeeulatorToolActive) {
            const unsigned int pcBlink = ScenerySectionToBlink;
            if (pcBlink && ((RealTimeFrames / 5) & 1))
                num_sections_to_draw = ToggleIsInTable(sections_to_draw, num_sections_to_draw,
                    max_sections_to_draw, static_cast<int>(pcBlink));
            if (SeeulatorToolActive && SeeulatorRefreshTrackStreamer) {
                TheTrackStreamer.RefreshLoading();
                SeeulatorRefreshTrackStreamer = 0;
            }
        }
    }
    return num_sections_to_draw;
}


// Whole native00728D40..00728F5D. The retail caller contains no topology
// constructor/destructor calls or EH cleanup. Its GetElevation receiver is the
// original unused stack slot; the complete existing method ignores the receiver.
// This native preservation removes artificial C++ ctor/dtor link dependencies.

// PC0072DFB0..0072DFEB.
void RenderVisibleZones(eView* view)
{
    if (!ShowSectionBoarder || !pVisibleZoneBoundaryModel) return;
    DrivableScenerySection* pcSection = TheVisibleSectionManager.FindDrivableSection(
        reinterpret_cast<const bVector2*>(view->pCamera->GetPosition()));
    if (pcSection) RenderVisibleSectionBoundary(pcSection->pBoundary, view);
}

// PC00729120..007295FE. Full model selection, matrix submission and flare loop.
void ScenerySectionHeader::DrawAScenery(int pcInstanceIndex, SceneryCullInfo* pcCull,
                                      int pcVisibility)
{
    SceneryInstance* pcInstance = pSceneryInstance + pcInstanceIndex;
    if (pcCull->PrecullerSectionNumber >= 0 &&
        GetPrecullerInfo(static_cast<short>(pcInstance->PrecullerInfoIndex))->IsNotVisible(pcCull->PrecullerSectionNumber))
        return;
    unsigned int pcInstanceFlags = pcInstance->ExcludeFlags;
    if ((pcInstanceFlags & 0x100u) && !PcCanRenderSceneryDetail()) return;
    if (pcInstanceFlags & 0x08000040u) pcInstanceFlags |= 0x08000040u;
    if (((pcInstanceFlags ^ 0xFFFFFF60u) & static_cast<unsigned int>(pcCull->ExcludeFlags)) & 0x080000FFu) return;
    SceneryInfo* pcScenery = pSceneryInfo + pcInstance->SceneryInfoNumber;
    if (pcVisibility == 1) {
        bVector3 pcMin, pcMax;
        pcInstance->GetBBox(&pcMin, &pcMax);
        pcVisibility = pcCull->pView->GetVisibleState(&pcMin, &pcMax, 0);
        if (!pcVisibility) return;
    }
    float pcDistance;
    int pcPixelSize = PcSceneryProjectedSize(pcCull, pcInstance->GetPosition(),
        static_cast<float>(pcScenery->Radius + 6.0f), &pcDistance);
    if (pcPixelSize <= 1) return;
    pcInstanceFlags = pcInstance->ExcludeFlags;
    if (pcInstanceFlags & 0x02000000u)
        pcPixelSize = static_cast<int>(static_cast<unsigned int>(pcPixelSize) + 10u);
    eModel* pcModel;
    if (pcCull->ExcludeFlags & 0x1800) {
        if (pcPixelSize < 32) return;
        if (pcInstanceFlags & 0x80u) pcModel = pcScenery->pModel[2];
        else if (pcInstanceFlags & 0x01000100u) pcModel = pcScenery->pModel[0];
        else pcModel = pcScenery->pModel[3];
    } else if (pcCull->ExcludeFlags & 0x20) {
        if (pcPixelSize < 32) return;
        pcModel = pcScenery->pModel[2];
    } else if (eGetCurrentViewMode() >= 3) {
        if (pcPixelSize < 23) return;
        pcModel = pcScenery->pModel[2];
    } else {
        if (pcPixelSize < 18) return;
        bool pcUseLow = false;
        eModel* pcHigh = pcScenery->pModel[0];
        if (pcHigh && pcHigh->Solid && pcHigh->Solid->NumPolys >= 40) {
            float pcDensity = pcHigh->Solid->Density;
            if (pcDensity < 6.0f) pcDensity = 6.0f;
            const float pcRatio = pcPixelSize / pcDensity;
            if (!(pcDistance < 25.0f) && !(pcRatio >= 8.7f)) pcUseLow = true;
        }
        if (pcUseLow) pcModel = pcScenery->pModel[2];
        else pcModel = pcScenery->pModel[PcGetSceneryGeometryQuality() == 2 ? 0 : 2];
    }
    if (!pcModel) return;
    if (pcInstance->ExcludeFlags & 0x200u) {
        SceneryDrawInfo* pcDraw = pcCull->pCurrentDrawInfo;
        if (pcDraw >= pcCull->pTopDrawInfo) return;
        pcCull->pCurrentDrawInfo = pcDraw + 1;
        pcDraw->pModel = reinterpret_cast<eModel*>(reinterpret_cast<std::uintptr_t>(pcModel) + static_cast<unsigned int>(pcVisibility));
        pcDraw->pMatrix = 0;
        pcDraw->SceneryInst = pcInstance;
        return;
    }
    bMatrix4* pcMatrix = PcAllocateSceneryMatrices(1);
    if (!pcMatrix) return;
    pcInstance->GetRotation(pcMatrix);
    pcInstance->GetPosition(&pcMatrix->v3);
    if ((pcInstance->ExcludeFlags & static_cast<unsigned int>(pcCull->ExcludeFlags)) & 0x100u)
        pcMatrix->v3.z = static_cast<float>(pcSceneryHeightOffset + pcMatrix->v3.z);
    if (pcCull->ExcludeFlags & 0x800) pcMatrix->v2.z = -pcMatrix->v2.z;
    SceneryDrawInfo* pcDraw = pcCull->pCurrentDrawInfo;
    if (pcDraw >= pcCull->pTopDrawInfo) return;
    pcCull->pCurrentDrawInfo = pcDraw + 1;
    pcDraw->pModel = reinterpret_cast<eModel*>(reinterpret_cast<std::uintptr_t>(pcModel) + static_cast<unsigned int>(pcVisibility));
    if ((pcCull->ExcludeFlags & 0x4000) && pcModel->Solid && (pcModel->Solid->Flags & 0x8000)) {
        bMatrix4 pcWind;
        const int pcAngle = static_cast<int>(pcMatrix->v3.x * 60.0f) % 360;
        CreateWindRotMatrix(pcCull->pView, &pcWind, pcAngle, pcMatrix);
        bMulMatrix(pcMatrix, pcMatrix, &pcWind);
    }
    pcDraw->pMatrix = pcMatrix;
    pcDraw->SceneryInst = pcInstance;
    if (pcCull->pView != &eViews[1] && pcCull->pView != &eViews[2]) return;
    for (ePositionMarker* pcMarker = pcModel->GetPostionMarker(static_cast<ePositionMarker*>(0));
         pcMarker; pcMarker = pcModel->GetPostionMarker(pcMarker)) {
        if (!pcModel->Solid) continue;
        eLightFlare* pcFlare = eGetNextLightFlareInPool(pcCull->pView == &eViews[1] ? 1u : 2u);
        if (!pcFlare) continue;
        bVector4 pcPosition;
        pcPosition.x = static_cast<float>(pcMarker->Matrix.v3.x - pcModel->Solid->PivotMatrix.v3.x);
        pcPosition.y = static_cast<float>(pcMarker->Matrix.v3.y - pcModel->Solid->PivotMatrix.v3.y);
        pcPosition.z = static_cast<float>(pcMarker->Matrix.v3.z - pcModel->Solid->PivotMatrix.v3.z);
        pcPosition.w = 1.0f;
        eMulVector(&pcPosition, pcDraw->pMatrix, &pcPosition);
        Rain* pcRain = pcCull->pView->Precipitation;
        if (pcRain && pcRain->GetRoadDampness() > 0.0f &&
            (pcFlare->PositionX != pcPosition.x || pcFlare->PositionY != pcPosition.y || pcFlare->PositionZ != pcPosition.z))
            pcFlare->ReflectPosZ = 999.0f;
        pcFlare->PositionX = pcPosition.x;
        pcFlare->PositionY = pcPosition.y;
        pcFlare->PositionZ = pcPosition.z;
        pcFlare->Type = static_cast<unsigned char>(static_cast<unsigned char>(pcMarker->iParam0) + 14u);
        if (pcMarker->iParam0 == 3 || pcMarker->iParam0 == 4 || pcMarker->iParam0 == 5) {
            pcFlare->Flags = 4;
            bVector2 pcDirection;
            pcDirection.x = static_cast<float>(pcPosition.x - pcDraw->pMatrix->v3.x);
            pcDirection.y = static_cast<float>(pcPosition.y - pcDraw->pMatrix->v3.y);
            bNormalize(&pcDirection, &pcDirection);
            pcFlare->DirectionX = pcDirection.x;
            pcFlare->DirectionY = pcDirection.y;
            pcFlare->DirectionZ = 0.0f;
        } else pcFlare->Flags = 2;
    }
}

// PC00724230..00724289; original own CallbackScenery scope0177A01C.
void GrandSceneryCullInfo::CallbackScenery(eView* view,void (*callback)(SceneryDrawInfo*))
{
    for (int i=0;i<NumCullInfos;++i)
    {
        SceneryCullInfo& info=SceneryCullInfos[i];
        if (info.pView!=view) continue;
        SceneryDrawInfo* current=info.pFirstDrawInfo;
        while (reinterpret_cast<uintptr_t>(current)<reinterpret_cast<uintptr_t>(info.pCurrentDrawInfo))
        {
            callback(current);
            ++current;
        }
        return;
    }
}

// Original static draw table; DoCulling uses994368..9A2DC8 (5000x12 bytes).
#pragma bss_seg(".bss$515")
SceneryDrawInfo GrandSceneryCullInfo::SceneryDrawInfoTable[5000];
#pragma bss_seg()

// Original named enum/global; native00902144 starts at-1.
#pragma data_seg(push, ".data$E6$1")
SceneryDetailLevel ForceAllSceneryDetailLevels=SCENERY_DETAIL_NONE;
#pragma data_seg(pop)

void RenderVisibleSectionBoundary(VisibleSectionBoundary* boundary,eView* view)
{
    static const float ticksPerCycle=65536.0f;
    static const float spacing=4.0f;
    const long long ticks=static_cast<long long>(static_cast<float>(WorldTimer.GetPackedTime())*
        0.0010000000474974513f*static_cast<const volatile float&>(ticksPerCycle));
    float distance=static_cast<float>(static_cast<float>(static_cast<unsigned int>(ticks)&0xffffu)*
        0.0000152587890625f*static_cast<const volatile float&>(spacing));
    for (int index=0;index<boundary->NumPoints;++index) {
        const bVector2& start=boundary->Points[index];
        const bVector2& end=boundary->Points[(index+1)%boundary->NumPoints];
        bVector2 direction(end.x-start.x, end.y-start.y);
        const float length=static_cast<float>(std::sqrt(static_cast<float>(direction.x)*direction.x+
            static_cast<float>(direction.y)*direction.y));
        bNormalize(&direction,&direction);
        while (distance<=length) {
            bVector2 point;
            bScaleAdd(&point,&start,&direction,distance);
            bVector3 position(point.x, point.y, 99999.1015625f, 0.0f);
            bool valid;
            QueryTopologyElevation(&position,0,0,&valid);
            if (valid) {
                position.z=9999.0f;
                position.z=QueryTopologyElevation(&position,0,0,0);
                if (view->GetPixelSize(&position,1.0f)>0) {
                    bMatrix4* matrix=PcAllocateSceneryMatrices(1);
                    if (matrix) {
                        std::memset(matrix,0,sizeof(*matrix));
                        matrix->v0.x=1.0f;matrix->v1.y=1.0f;matrix->v2.z=1.0f;
                        { const bVector4 row = {position.x,position.y,position.z,1.0f}; matrix->v3 = row; }
                        view->Render(pVisibleZoneBoundaryModel,matrix,0,0,0);
                    }
                }
            }
            distance=static_cast<float>(static_cast<float>(distance)+4.0f);
        }
        distance=static_cast<float>(static_cast<float>(distance)-length);
    }
}

bChunkLoader bChunkLoaderSceneryGroup(0x00034109u, LoaderSceneryGroup, UnloaderSceneryGroup);
bChunkLoader bChunkLoaderScenerySection(0x80034100u, LoaderScenery, UnloaderScenery);
bChunkLoader bChunkLoaderOverrideInfos(0x00034108u, LoaderScenery, UnloaderScenery);
bChunkLoader bChunkLoaderSceneryHeirarchy(0x8003410Bu, LoaderScenery, UnloaderScenery);
bChunkLoader bChunkLoaderSceneryLighting(0x80034115u, LoaderScenery, UnloaderScenery);
