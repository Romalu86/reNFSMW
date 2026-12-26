#include "../Identifiers/GraphicsValues.hpp"
#include "../Identifiers/AnimationFlags.hpp"
#include "../Identifiers/WorldFlags.hpp"
#include "../Identifiers/Gameplay.hpp"
#include "../Identifiers/Resources.hpp"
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
    unsigned char* GetByte(int section_number) { return &BitField[section_number>>3]; }
    unsigned char GetBit(int section_number) { return static_cast<unsigned char>(1u<<(section_number&7)); }
};
PrecullerBooBooManager gPrecullerBooBooManager;
#pragma bss_seg(push, ".bss$864")
eModel* pVisibleZoneBoundaryModel;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$863")
unsigned int SeeulatorToolActive;
#pragma bss_seg(pop)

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

void LoadPrecullerBooBooScripts()
{
    LoadPrecullerBooBooScript("TRACKS\\PrecullerBooBooScript.hoo",true);
}

void InitVisibleZones()
{
    if(!pVisibleZoneBoundaryModel)pVisibleZoneBoundaryModel=new eModel(bStringHash("MARKER_BOUNDARY"));
}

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

SceneryOverrideInfo* FindSceneryOverrideInfo(short section_number,short instance_number)
{
    int bucket=section_number&255;
    SceneryOverrideInfo* item=SceneryOverrideInfoTable+SceneryOverrideHashTable[bucket];
    SceneryOverrideInfo* last=SceneryOverrideInfoTable+SceneryOverrideHashTable[bucket+1];
    for(;item<last;++item)
        if(item->InstanceNumber==instance_number&&item->SectionNumber==section_number)return item;
    return 0;
}

SceneryOverrideInfo* GetSceneryOverrideInfo(int override_info_number)
{
    return SceneryOverrideInfoTable+override_info_number;
}

int LoaderSceneryGroup(bChunk* chunk)
{
    if(chunk->ID!=WORLD_CHUNK_SCENERY_GROUP)return 0;
    for(int offset=0;offset<chunk->Size;)
    {
        SceneryGroup* group=reinterpret_cast<SceneryGroup*>(reinterpret_cast<char*>(chunk+1)+offset);
        SceneryGroupList.AddTail(group);
        offset+=(group->NumObjects*2+23)&~3;
    }
    return 1;
}

int UnloaderSceneryGroup(bChunk* chunk)
{
    if(chunk->ID==WORLD_CHUNK_SCENERY_GROUP)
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

SceneryGroup* FindSceneryGroup(unsigned int name_hash)
{
    for(bNode* listNode=SceneryGroupList.HeadNode.Next;listNode!=&SceneryGroupList.HeadNode;listNode=listNode->Next)
    {
        SceneryGroup* group=static_cast<SceneryGroup*>(listNode);
        if(group->NameHash==name_hash)return group;
    }
    return 0;
}

void EnableSceneryGroup(unsigned int group_name_hash,bool flip_artwork)
{
    SceneryGroup* group=FindSceneryGroup(group_name_hash);
    if(!group)return;
    group->EnableRendering(flip_artwork);
    SceneryGroupEnabledTable[group->GroupNumber]=1;
    if(flip_artwork)SceneryGroupEnabledTable[group->GroupNumber]|=2;
    if(group->DriveThroughBarrierFlag)SceneryGroupEnabledTable[group->GroupNumber]|=4;
}

void DisableSceneryGroup(unsigned int group_name_hash)
{
    SceneryGroup* group=FindSceneryGroup(group_name_hash);
    if(!group)return;
    group->DisableRendering();
    SceneryGroupEnabledTable[group->GroupNumber]=0;
}

void DisableAllSceneryGroups()
{
    for(bNode* listNode=SceneryGroupList.HeadNode.Next;listNode!=&SceneryGroupList.HeadNode;listNode=listNode->Next)
    {
        SceneryGroup* group=static_cast<SceneryGroup*>(listNode);
        if(SceneryGroupEnabledTable[group->GroupNumber])
        {
            group->DisableRendering();
            SceneryGroupEnabledTable[group->GroupNumber]=0;
        }
    }
}

ScenerySectionHeader* GetScenerySectionHeader(int section_number)
{
    VisibleSectionUserInfo* info=TheVisibleSectionManager.GetUserInfo(section_number);
    return info?info->pScenerySectionHeader:0;
}

void SceneryOverrideInfo::AssignOverrides()
{
    ScenerySectionHeader* section=GetScenerySectionHeader(SectionNumber);
    if(section)AssignOverrides(section);
}

SceneryInfo* FindSceneryInfo(unsigned int name_hash)
{
    for(bNode* listNode=ScenerySectionHeaderList.HeadNode.Next;listNode!=&ScenerySectionHeaderList.HeadNode;listNode=listNode->Next)
    {
        ScenerySectionHeader* section=static_cast<ScenerySectionHeader*>(listNode);
        for(int i=0;i<section->NumSceneryInfo;++i)
        {
            SceneryInfo* info=section->pSceneryInfo+i;
            if(info->pModel[0]&&info->pModel[0]->NameHash==name_hash)return info;
        }
    }
    return 0;
}

char* GetSceneryInfoName(SceneryInfo* scenery_info)
{
    for(int i=0;i<4;++i)if(scenery_info->pModel[i])return const_cast<char*>(scenery_info->pModel[i]->GetName());
    return const_cast<char*>("Unknown");
}

SceneryInstance* FindSceneryInstance(unsigned int name_hash)
{
    for(bNode* listNode=ScenerySectionHeaderList.HeadNode.Next;listNode!=&ScenerySectionHeaderList.HeadNode;listNode=listNode->Next)
    {
        ScenerySectionHeader* section=static_cast<ScenerySectionHeader*>(listNode);
        for(int i=0;i<section->NumSceneryInstances;++i)
        {
            SceneryInstance* instance=section->pSceneryInstance+i;
            eModel* model=section->pSceneryInfo[instance->SceneryInfoNumber].pModel[0];
            if(model&&model->NameHash==name_hash)return instance;
        }
    }
    return 0;
}

SceneryInstance* FindSceneryInstance(int section_number,int scenery_instance_number)
{
    ScenerySectionHeader* header=GetScenerySectionHeader(section_number);
    if(!header||scenery_instance_number<0||scenery_instance_number>=header->NumSceneryInstances)return 0;
    return header->pSceneryInstance+scenery_instance_number;
}

int IsInTable(short* table,int num_entries,int entry)
{
    for(int i=0;i<num_entries;++i)if(table[i]==entry)return i;
    return -1;
}

int ToggleIsInTable(short* table,int num_entries,int max_entries,int entry)
{
    int index=IsInTable(table,num_entries,entry);
    if (index<0)
    {
        table[num_entries%max_entries]=static_cast<short>(entry);
        ++num_entries;
    }
    else table[index]=-1;
    return num_entries;
}

void ServicePreculler()
{
}

void SceneryOverrideInfo::AssignOverrides(ScenerySectionHeader* section_header)
{
    SceneryInstance* scenery_instance = section_header->pSceneryInstance + InstanceNumber;
    if ((scenery_instance->ExcludeFlags & SCENERY_INSTANCE_CAN_FLIP) &&
        ((scenery_instance->ExcludeFlags ^ ExcludeFlags) & SCENERY_OVERRIDE_FLIP)) {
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
    scenery_instance->ExcludeFlags = (scenery_instance->ExcludeFlags & SCENERY_PRESERVE_INSTANCE_FLAGS) + ExcludeFlags;
}

class HashToHeirarchyMap : public UTL::Std::map<unsigned int, ModelHeirarchy*> {};

HashToHeirarchyMap HeirarchyMap;
void (*ModelConnectionCallback)(ScenerySectionHeader*,int,eModel*);
void (*ModelDisconnectionCallback)(ScenerySectionHeader*,int,eModel*);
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

eLight* LightTable;
int MaxSceneryLightContexts;
eSceneryLightContext** SceneryLightContextTable;

ModelHeirarchy* FindSceneryHeirarchyByName(unsigned int name_hash)
{
    HashToHeirarchyMap::iterator iter = HeirarchyMap.find(name_hash);
    if (iter != HeirarchyMap.end()) return iter->second;
    return 0;
}

int LoaderScenery(bChunk* chunk)
{
    if (chunk->ID == WORLD_CHUNK_SCENERY_OVERRIDES) {
        SceneryOverrideInfoTable = reinterpret_cast<SceneryOverrideInfo*>(chunk + 1);
        NumSceneryOverrideInfos = static_cast<unsigned int>(chunk->Size) / 6u;
        BuildSceneryOverrideHashTable();
        return 1;
    }
    if (chunk->ID == WORLD_CHUNK_SCENERY_SECTION) {
        bChunk* last_chunk = reinterpret_cast<bChunk*>(reinterpret_cast<char*>(chunk + 1) + chunk->Size);
        ScenerySectionHeader* section_header = 0;
        for (chunk = chunk + 1; chunk != last_chunk;
             chunk = reinterpret_cast<bChunk*>(reinterpret_cast<char*>(chunk + 1) + chunk->Size)) {
            switch (chunk->ID) {
            case WORLD_CHUNK_SCENERY_SECTION_HEADER: {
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
            case WORLD_CHUNK_SCENERY_INFO:
                section_header->pSceneryInfo = reinterpret_cast<SceneryInfo*>(chunk + 1);
                section_header->NumSceneryInfo = static_cast<unsigned int>(chunk->Size) / 72u;
                for (int i = 0; i < section_header->NumSceneryInfo; ++i) {
                    SceneryInfo* scenery_info = section_header->pSceneryInfo + i;
                    if (scenery_info->mHeirarchyNameHash)
                        scenery_info->mHeirarchy = FindSceneryHeirarchyByName(scenery_info->mHeirarchyNameHash);
                }
                break;
            case WORLD_CHUNK_SCENERY_INSTANCES: {
                const std::uintptr_t pcAlignedData =
                    (reinterpret_cast<std::uintptr_t>(chunk + 1) + 15u) & ~std::uintptr_t(15u);
                section_header->pSceneryInstance = reinterpret_cast<SceneryInstance*>(pcAlignedData);
                section_header->NumSceneryInstances = static_cast<unsigned int>(
                    reinterpret_cast<std::uintptr_t>(chunk + 1) + static_cast<unsigned int>(chunk->Size) - pcAlignedData) / 64u;
                break;
            }
            case WORLD_CHUNK_SCENERY_TREE_NODES:
                section_header->SceneryTreeNodeTable = reinterpret_cast<SceneryTreeNode*>(chunk + 1);
                section_header->NumSceneryTreeNodes = static_cast<unsigned int>(chunk->Size) / 36u;
                break;
            case WORLD_CHUNK_SCENERY_OVERRIDE_HOOKUPS: {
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
            case WORLD_CHUNK_SCENERY_PRECULLER:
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
                    if (!name_hash || name_hash == WORLD_VISUAL_KEY_SKY_DOME || name_hash == WORLD_VISUAL_KEY_EXCLUDED_SCENERY_MODEL)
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
    if (chunk->ID == WORLD_CHUNK_SCENERY_MODEL_HIERARCHY) {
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
    if (chunk->ID == WORLD_CHUNK_SCENERY_LIGHTING) {
        bChunk* last_chunk = reinterpret_cast<bChunk*>(reinterpret_cast<char*>(chunk + 1) + chunk->Size);
        for (chunk = chunk + 1; chunk < last_chunk;
             chunk = reinterpret_cast<bChunk*>(reinterpret_cast<char*>(chunk + 1) + chunk->Size)) {
            if (chunk->ID == WORLD_CHUNK_LIGHT_TABLE)
                LightTable = reinterpret_cast<eLight*>(chunk + 1);
            else if (chunk->ID == WORLD_CHUNK_LIGHT_CONTEXT_TABLE) {
                SceneryLightContextTable = reinterpret_cast<eSceneryLightContext**>(chunk + 1);
                MaxSceneryLightContexts = chunk->Size / 4;
            } else if (chunk->ID == WORLD_CHUNK_SCENERY_LIGHT_CONTEXT) {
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

int UnloaderScenery(bChunk* chunk)
{
    if (chunk->ID == WORLD_CHUNK_SCENERY_OVERRIDES) {
        SceneryOverrideInfoTable = 0;
        NumSceneryOverrideInfos = 0;
        BuildSceneryOverrideHashTable();
        return 1;
    }
    if (chunk->ID == WORLD_CHUNK_SCENERY_SECTION) {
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
    if (chunk->ID == WORLD_CHUNK_SCENERY_MODEL_HIERARCHY) {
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
    if (chunk->ID == WORLD_CHUNK_SCENERY_LIGHTING) {
        LightTable = 0;
        SceneryLightContextTable = 0;
        MaxSceneryLightContexts = 0;
        return 1;
    }
    return 0;
}

ePrecullerMode PrecullerMode=PRECULLER_MODE_ON;
float pcSceneryPrecullingMinSpeed;
#pragma bss_seg(".bss$531")
int DisablePrecullerCounter;
#pragma bss_seg()
extern int pcSceneryRenderVariant;
eModel* pDebugModel;

int ScenerySectionHeader::IsVisible(SceneryCullInfo* scenery_cull_info)
{
    if (!SceneryTreeNodeTable) return 0;
    bVector3 bbox_min, bbox_max;
    SceneryTreeNodeTable->GetBBox(&bbox_min, &bbox_max);
    return scenery_cull_info->pView->GetVisibleState(&bbox_min, &bbox_max, 0) != EVISIBLESTATE_NOT;
}

void ScenerySectionHeader::CullBruteForce(SceneryCullInfo* scenery_cull_info)
{
    if (IsVisible(scenery_cull_info))
        for (int pcInstance = 0; pcInstance < NumSceneryInstances; ++pcInstance)
            DrawAScenery(pcInstance, scenery_cull_info, 1);
}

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

void GrandSceneryCullInfo::StuffScenery(eView* view, int stuff_flags)
{
    unsigned int extra_flags = 0, exclusive_flags = 0, exclude_flags = 0;
    if (stuff_flags & 1) extra_flags = SCENERY_DRAW_REAR_VIEW;
    if (stuff_flags & SCENERY_PASS_SKIP_DETAIL_GEOMETRY) exclude_flags = SCENERY_DRAW_DETAIL_GEOMETRY;
    if (stuff_flags & SCENERY_PASS_EXTRA_RENDER_FLAGS) extra_flags |= SCENERY_DRAW_EXTRA_RENDER_FLAGS;
    if (stuff_flags & SCENERY_PASS_SKIP_REFLECTED_INSTANCES) exclude_flags = SCENERY_DRAW_REFLECTED_INSTANCE;
    else if (stuff_flags & 8) exclusive_flags = SCENERY_DRAW_REFLECTED_INSTANCE;
    if (stuff_flags & SCENERY_SHADOW_PASS_MASK) exclude_flags = SCENERY_DRAW_SKIP_SHADOW;
    if (stuff_flags & SCENERY_PASS_ONLY_STANDARD_VARIANT) exclusive_flags |= SCENERY_DRAW_STANDARD_VARIANT;
    if (stuff_flags & SCENERY_PASS_SKIP_HIGH_DETAIL) exclude_flags = SCENERY_DRAW_HIGH_DETAIL;
    for (int n = 0; n < NumCullInfos; ++n) {
        SceneryCullInfo* scenery_cull_info = &SceneryCullInfos[n];
        if (scenery_cull_info->pView != view) continue;
        for (SceneryDrawInfo* info = scenery_cull_info->pFirstDrawInfo;
             info < scenery_cull_info->pCurrentDrawInfo; ++info) {
            unsigned int pcInstanceFlags = info->SceneryInst->ExcludeFlags;
            if ((pcInstanceFlags & SCENERY_INSTANCE_STANDARD_VARIANT) && pcSceneryRenderVariant) continue;
            if ((pcInstanceFlags & SCENERY_INSTANCE_ALTERNATE_VARIANT) && !pcSceneryRenderVariant &&
                !(pcInstanceFlags & SCENERY_INSTANCE_DETAIL)) continue;
            const unsigned int vis_state = reinterpret_cast<std::uintptr_t>(info->pModel) & 3u;
            eModel* pcModel = reinterpret_cast<eModel*>(reinterpret_cast<std::uintptr_t>(info->pModel) & ~std::uintptr_t(3u));
            pDebugModel = pcModel;
            pcInstanceFlags = info->SceneryInst->ExcludeFlags;
            unsigned int flags = extra_flags;
            if (pcInstanceFlags & SCENERY_INSTANCE_REFLECTED) flags |= SCENERY_DRAW_REFLECTED_INSTANCE;
            if (pcInstanceFlags & SCENERY_INSTANCE_DETAIL_GEOMETRY) flags |= SCENERY_DRAW_DETAIL_GEOMETRY;
            if (pcInstanceFlags & SCENERY_INSTANCE_DETAIL) flags |= SCENERY_DRAW_DETAIL_MASK;
            if (pcInstanceFlags & SCENERY_INSTANCE_EXCLUSIVE_DRAW) flags |= SCENERY_DRAW_EXCLUSIVE;
            if (pcInstanceFlags & SCENERY_INSTANCE_EXTRA_DRAW) flags |= SCENERY_DRAW_EXTRA;
            if (pcInstanceFlags & SCENERY_INSTANCE_STANDARD_VARIANT) flags |= SCENERY_DRAW_STANDARD_VARIANT;
            if (stuff_flags & SCENERY_PASS_MERGED_SHADOWS) {
                const bool isShadowMapMesh = (pcInstanceFlags & SCENERY_INSTANCE_SHADOW_MAP_MESH) != 0;
                if ((pcInstanceFlags & SCENERY_INSTANCE_SKIP_SHADOW_PRIMARY) && !isShadowMapMesh) flags |= SCENERY_DRAW_SKIP_SHADOW;
                if ((pcInstanceFlags & SCENERY_INSTANCE_SKIP_SHADOW_SECONDARY) && !isShadowMapMesh) flags |= SCENERY_DRAW_SKIP_SHADOW;
                if (pcInstanceFlags & SCENERY_INSTANCE_SKIP_ALL_SHADOWS) flags |= SCENERY_DRAW_SKIP_SHADOW;
            }
            if ((stuff_flags & SCENERY_PASS_LOW_MERGED_SHADOWS) && (pcInstanceFlags & SCENERY_INSTANCE_SKIP_ALL_SHADOWS)) flags |= SCENERY_DRAW_SKIP_SHADOW;
            if (stuff_flags & SCENERY_PASS_SEPARATE_SHADOWS) {
                if (pcInstanceFlags & SCENERY_INSTANCE_SKIP_SHADOW_PRIMARY) flags |= SCENERY_DRAW_SKIP_SHADOW;
                if (pcInstanceFlags & SCENERY_INSTANCE_SKIP_SHADOW_SECONDARY) flags |= SCENERY_DRAW_SKIP_SHADOW;
                if (pcInstanceFlags & SCENERY_INSTANCE_SKIP_ALL_SHADOWS) flags |= SCENERY_DRAW_SKIP_SHADOW;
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
unsigned int ScenerySectionToBlink;
unsigned int ShowSectionBoarder;
unsigned int SeeulatorRefreshTrackStreamer;
#pragma data_seg(push, ".data$E6$2")
float pcSceneryHeightOffset=2.0f;
int pcSceneryLastZone=-1;
#pragma data_seg(pop)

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

bool PcCanRenderSceneryDetail()
{
    return static_cast<int>(pcVideoSettingsWords[32]) < 2;
}

int PcGetSceneryGeometryQuality()
{
    const int pcSetting = static_cast<int>(pcVideoSettingsWords[17]);
    if (pcSetting == 3 || pcSetting == 2) return 2;
    return pcSetting == 1;
}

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

void RenderVisibleZones(eView* view)
{
    if (!ShowSectionBoarder || !pVisibleZoneBoundaryModel) return;
    DrivableScenerySection* pcSection = TheVisibleSectionManager.FindDrivableSection(
        reinterpret_cast<const bVector2*>(view->pCamera->GetPosition()));
    if (pcSection) RenderVisibleSectionBoundary(pcSection->pBoundary, view);
}

void ScenerySectionHeader::DrawAScenery(int scenery_instance_number, SceneryCullInfo* scenery_cull_info,
                                      int visibility_state)
{
    SceneryInstance* pcInstance = pSceneryInstance + scenery_instance_number;
    if (scenery_cull_info->PrecullerSectionNumber >= 0 &&
        GetPrecullerInfo(static_cast<short>(pcInstance->PrecullerInfoIndex))->IsNotVisible(scenery_cull_info->PrecullerSectionNumber))
        return;
    unsigned int pcInstanceFlags = pcInstance->ExcludeFlags;
    if ((pcInstanceFlags & SCENERY_INSTANCE_DETAIL) && !PcCanRenderSceneryDetail()) return;
    if (pcInstanceFlags & SCENERY_SHARED_CULL_FLAGS) pcInstanceFlags |= SCENERY_SHARED_CULL_FLAGS;
    if (((pcInstanceFlags ^ SCENERY_INVERT_CULL_MASK) & static_cast<unsigned int>(scenery_cull_info->ExcludeFlags)) & SCENERY_CULL_MATCH_MASK) return;
    SceneryInfo* pcScenery = pSceneryInfo + pcInstance->SceneryInfoNumber;
    if (visibility_state == 1) {
        bVector3 pcMin, pcMax;
        pcInstance->GetBBox(&pcMin, &pcMax);
        visibility_state = scenery_cull_info->pView->GetVisibleState(&pcMin, &pcMax, 0);
        if (!visibility_state) return;
    }
    float pcDistance;
    int pcPixelSize = PcSceneryProjectedSize(scenery_cull_info, pcInstance->GetPosition(),
        static_cast<float>(pcScenery->Radius + 6.0f), &pcDistance);
    if (pcPixelSize <= 1) return;
    pcInstanceFlags = pcInstance->ExcludeFlags;
    if (pcInstanceFlags & SCENERY_INSTANCE_BOOST_PIXEL_SIZE)
        pcPixelSize = static_cast<int>(static_cast<unsigned int>(pcPixelSize) + 10u);
    eModel* pcModel;
    if (scenery_cull_info->ExcludeFlags & SCENERY_REFLECTION_PASS_MASK) {
        if (pcPixelSize < 32) return;
        if (pcInstanceFlags & SCENERY_INSTANCE_REFLECTED) pcModel = pcScenery->pModel[2];
        else if (pcInstanceFlags & SCENERY_REFLECTION_HIGH_DETAIL_MASK) pcModel = pcScenery->pModel[0];
        else pcModel = pcScenery->pModel[3];
    } else if (scenery_cull_info->ExcludeFlags & SCENERY_CULL_LOW_DETAIL_PASS) {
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
    if (pcInstance->ExcludeFlags & SCENERY_INSTANCE_NO_MATRIX) {
        SceneryDrawInfo* pcDraw = scenery_cull_info->pCurrentDrawInfo;
        if (pcDraw >= scenery_cull_info->pTopDrawInfo) return;
        scenery_cull_info->pCurrentDrawInfo = pcDraw + 1;
        pcDraw->pModel = reinterpret_cast<eModel*>(reinterpret_cast<std::uintptr_t>(pcModel) + static_cast<unsigned int>(visibility_state));
        pcDraw->pMatrix = 0;
        pcDraw->SceneryInst = pcInstance;
        return;
    }
    bMatrix4* pcMatrix = PcAllocateSceneryMatrices(1);
    if (!pcMatrix) return;
    pcInstance->GetRotation(pcMatrix);
    pcInstance->GetPosition(&pcMatrix->v3);
    if ((pcInstance->ExcludeFlags & static_cast<unsigned int>(scenery_cull_info->ExcludeFlags)) & SCENERY_INSTANCE_DETAIL)
        pcMatrix->v3.z = static_cast<float>(pcSceneryHeightOffset + pcMatrix->v3.z);
    if (scenery_cull_info->ExcludeFlags & RENDER_EXCLUDE_REFLECTION) pcMatrix->v2.z = -pcMatrix->v2.z;
    SceneryDrawInfo* pcDraw = scenery_cull_info->pCurrentDrawInfo;
    if (pcDraw >= scenery_cull_info->pTopDrawInfo) return;
    scenery_cull_info->pCurrentDrawInfo = pcDraw + 1;
    pcDraw->pModel = reinterpret_cast<eModel*>(reinterpret_cast<std::uintptr_t>(pcModel) + static_cast<unsigned int>(visibility_state));
    if ((scenery_cull_info->ExcludeFlags & SCENERY_CULL_WIND_ENABLED) && pcModel->Solid && (pcModel->Solid->Flags & SCENERY_SOLID_AFFECTED_BY_WIND)) {
        bMatrix4 pcWind;
        const int pcAngle = static_cast<int>(pcMatrix->v3.x * 60.0f) % 360;
        CreateWindRotMatrix(scenery_cull_info->pView, &pcWind, pcAngle, pcMatrix);
        bMulMatrix(pcMatrix, pcMatrix, &pcWind);
    }
    pcDraw->pMatrix = pcMatrix;
    pcDraw->SceneryInst = pcInstance;
    if (scenery_cull_info->pView != &eViews[1] && scenery_cull_info->pView != &eViews[2]) return;
    for (ePositionMarker* pcMarker = pcModel->GetPostionMarker(static_cast<ePositionMarker*>(0));
         pcMarker; pcMarker = pcModel->GetPostionMarker(pcMarker)) {
        if (!pcModel->Solid) continue;
        eLightFlare* pcFlare = eGetNextLightFlareInPool(scenery_cull_info->pView == &eViews[1] ? 1u : 2u);
        if (!pcFlare) continue;
        bVector4 pcPosition;
        pcPosition.x = static_cast<float>(pcMarker->Matrix.v3.x - pcModel->Solid->PivotMatrix.v3.x);
        pcPosition.y = static_cast<float>(pcMarker->Matrix.v3.y - pcModel->Solid->PivotMatrix.v3.y);
        pcPosition.z = static_cast<float>(pcMarker->Matrix.v3.z - pcModel->Solid->PivotMatrix.v3.z);
        pcPosition.w = 1.0f;
        eMulVector(&pcPosition, pcDraw->pMatrix, &pcPosition);
        Rain* pcRain = scenery_cull_info->pView->Precipitation;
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

#pragma bss_seg(".bss$515")
SceneryDrawInfo GrandSceneryCullInfo::SceneryDrawInfoTable[5000];
#pragma bss_seg()

#pragma data_seg(push, ".data$E6$1")
SceneryDetailLevel ForceAllSceneryDetailLevels=SCENERY_DETAIL_NONE;
#pragma data_seg(pop)

void RenderVisibleSectionBoundary(VisibleSectionBoundary* boundary,eView* view)
{
    static const float ticksPerCycle=65536.0f;
    static const float spacing=4.0f;
    const long long ticks=static_cast<long long>(static_cast<float>(WorldTimer.GetPackedTime())*
        0.0010000000474974513f*static_cast<const volatile float&>(ticksPerCycle));
    float distance=static_cast<float>(static_cast<float>(static_cast<unsigned int>(ticks)&VISIBLE_BOUNDARY_TICK_MASK)*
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

bChunkLoader bChunkLoaderSceneryGroup(WORLD_CHUNK_SCENERY_GROUP_UINT, LoaderSceneryGroup, UnloaderSceneryGroup);
bChunkLoader bChunkLoaderScenerySection(WORLD_CHUNK_SCENERY_SECTION, LoaderScenery, UnloaderScenery);
bChunkLoader bChunkLoaderOverrideInfos(WORLD_CHUNK_SCENERY_OVERRIDES, LoaderScenery, UnloaderScenery);
bChunkLoader bChunkLoaderSceneryHeirarchy(WORLD_CHUNK_SCENERY_MODEL_HIERARCHY, LoaderScenery, UnloaderScenery);
bChunkLoader bChunkLoaderSceneryLighting(WORLD_CHUNK_SCENERY_LIGHTING, LoaderScenery, UnloaderScenery);
