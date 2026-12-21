#include "Ecstasy.hpp"
#include "Texture.hpp"
#include "DefragFixer.hpp"
#include "bware.hpp"
#include <stddef.h>
#include <stdint.h>

#pragma bss_seg(".bss$156")
SlotPool* eModelSlotPool; // Original PS2 global; PC zero-initialized pointer at 00915FB4.
#pragma bss_seg()

struct ReplacementTextureTableFixup
{
    eReplacementTextureTable* pReplacementTextureTable;
    short NumReplacementTextures, RefCount;
};
#pragma bss_seg(".bss$072")
ReplacementTextureTableFixup ReplacementTextureTableFixups[182]; // PC 00914B60..00915110
#pragma bss_seg()
#pragma bss_seg(push, ".bss$W29")
int NumReplacementTextureTableFixups; // PC 00915FB8
#pragma bss_seg(pop)
// Original8-byte self-linked sentinel, native C-init885FC0/destructor88E3E0.
#pragma bss_seg(push, ".bss$W30")
bTList<eModel> UnattachedModelList; // PC00917400
#pragma bss_seg(pop)
static_assert(sizeof(eModel)==24,"PC eModel slot size");
static_assert(sizeof(eReplacementTextureTable)==12,"PC replacement-table stride");
static_assert(sizeof(ReplacementTextureTableFixup)==8,"PC fixup-table stride");

// PC 004FB600..004FB648. PS2 AddReplacementTextureTableFixup__FP24eReplacementTextureTablei.
void AddReplacementTextureTableFixup(eReplacementTextureTable* table,int count)
{
    ReplacementTextureTableFixup* empty=0;
    for (int i=0;i<182;++i)
    {
        ReplacementTextureTableFixup* entry=ReplacementTextureTableFixups+i;
        if (!empty && !entry->pReplacementTextureTable) empty=entry;
        else if (entry->pReplacementTextureTable==table) { ++entry->RefCount;return; }
    }
    ++NumReplacementTextureTableFixups;
    empty->pReplacementTextureTable=table;empty->NumReplacementTextures=static_cast<short>(count);empty->RefCount=1;
}

// PC 004FB650..004FB686. PS2 RemoveReplacementTextureTableFixup__FP24eReplacementTextureTable.
void RemoveReplacementTextureTableFixup(eReplacementTextureTable* r)
{
    for (ReplacementTextureTableFixup* entry=ReplacementTextureTableFixups;
         reinterpret_cast<int>(entry) < reinterpret_cast<int>(ReplacementTextureTableFixups+182);++entry)
        if (entry->pReplacementTextureTable==r)
        {
            --entry->RefCount;
            if (entry->RefCount==0)
            {
                entry->pReplacementTextureTable=0;
                --NumReplacementTextureTableFixups;
            }
            return;
        }
}

// PC 004FB690..004FB6DE. PS2 eFixupReplacementTexturesAfterUnloading__FP11TextureInfo.
void eFixupReplacementTexturesAfterUnloading(TextureInfo* texture_info)
{
    for (ReplacementTextureTableFixup* fixup=ReplacementTextureTableFixups;
         reinterpret_cast<int>(fixup) < reinterpret_cast<int>(ReplacementTextureTableFixups+182);++fixup)
        if (fixup->pReplacementTextureTable)
            for (int j=0;j<fixup->NumReplacementTextures;++j)
            {
                TextureInfo** current=&fixup->pReplacementTextureTable[j].pTextureInfo;
                if (*current==texture_info)
                    *current=reinterpret_cast<TextureInfo*>(~uintptr_t(0));
            }
}

// PC005013E0..00501471; PS2 eFixupReplacementTextureTables__Fv.
void eFixupReplacementTextureTables()
{
    for (int i=0;i<182;++i)
        if (ReplacementTextureTableFixups[i].pReplacementTextureTable)
            for (int n=0;n<ReplacementTextureTableFixups[i].NumReplacementTextures;++n)
            {
                eReplacementTextureTable& entry=ReplacementTextureTableFixups[i].pReplacementTextureTable[n];
                entry.SetCurrentTexture(static_cast<TextureInfo*>(gDefragFixer.Fix(entry.GetCurrentTexture())));
            }
}

// PC 00506AF0..00506B39. PS2 Init__6eModelUi.
void eModel::Init(unsigned int name_hash)
{
    NameHash=name_hash;pReplacementTextureTable=0;NumReplacementTextures=0;
    if (name_hash)
    {
        bNode* tail=UnattachedModelList.HeadNode.Prev;
        tail->Next=this;UnattachedModelList.HeadNode.Prev=this;Prev=tail;Next=&UnattachedModelList.HeadNode;
    }
    if (NameHash) ConnectSolid(eFindSolid(NameHash,0));
}

eModel::~eModel()
{
    UnInit();
}

// PC 00501480..005014B9. PS2 UnInit__6eModel.
void eModel::UnInit()
{
    if (NameHash || Solid) { bNode::Remove(); }
    Solid=0;NameHash=0;
    if (pReplacementTextureTable) RemoveReplacementTextureTableFixup(pReplacementTextureTable);
    pReplacementTextureTable=0;NumReplacementTextures=0;
}

// PC 00504EE0..00504F04. PS2 ReconnectSolid__6eModelP16eSolidListHeader.
void eModel::ReconnectSolid(eSolidListHeader* solid_list_header)
{
    if (NameHash) ConnectSolid(eFindSolid(NameHash,solid_list_header));
}

// PC 005014C0..0050151B. PS2 ConnectSolid__6eModelP6eSolid.
void eModel::ConnectSolid(eSolid* new_solid)
{
    if (!NameHash || new_solid==Solid) return;
    bNode* next=Next;
    bNode* previous=Prev;
    previous->Next=next;
    next->Prev=previous;
    if (new_solid)
    {
        bNode* head=&new_solid->ModelList.HeadNode;
        bNode* tail=head->Prev;
        tail->Next=this;
        head->Prev=this;
        Prev=tail;
        Next=head;
    }
    else
    {
        bNode* tail=UnattachedModelList.HeadNode.Prev;
        tail->Next=this;
        UnattachedModelList.HeadNode.Prev=this;
        Prev=tail;
        Next=&UnattachedModelList.HeadNode;
    }
    Solid=new_solid;
}

// PC 00501520..00501556. PS2 DisconnectSolid__6eModel.
void eModel::DisconnectSolid()
{
    if (Solid) { bNode::Remove(); }
    Solid=0;
    if (NameHash)
    {
        bNode* tail=UnattachedModelList.HeadNode.Prev;
        tail->Next=this;UnattachedModelList.HeadNode.Prev=this;Prev=tail;Next=&UnattachedModelList.HeadNode;
    }
}

// PC 004FB6E0..004FB70D. PS2 AttachReplacementTextureTable__6eModelP24eReplacementTextureTableii.
void eModel::AttachReplacementTextureTable(eReplacementTextureTable* table,int count,int)
{
    if (pReplacementTextureTable) RemoveReplacementTextureTableFixup(pReplacementTextureTable);
    pReplacementTextureTable=table;NumReplacementTextures=count;
    AddReplacementTextureTableFixup(table,count);
}

// PC 00504F10..00504F63. PS2 RenameTexture__6eModelUiUi.
int eModel::RenameTexture(unsigned int old_name_hash,unsigned int new_name_hash)
{
    if (!Solid) return 0;
    eTextureEntry* table=Solid->pTextureTable;
    for (int i=0;i<Solid->NumTextureTableEntries;++i)
        if (table[i].NameHash==old_name_hash)
        {
            table[i].NameHash=new_name_hash;table[i].pTextureInfo=GetTextureInfo(new_name_hash,1,0);return 1;
        }
    return 0;
}

// PC 004FB710..004FB754. PS2 RestoreReplacementTextureTable__6eModelPPP11TextureInfo.
void eModel::RestoreReplacementTextureTable(TextureInfo*** saved)
{
    eReplacementTextureTable* table=pReplacementTextureTable;
    const int count=NumReplacementTextures;
    if (!table || !Solid || !count) return;
    for (int i=0;i<count;++table,++i)
    {
        TextureInfo** destination=saved[i];
        if (destination)
        {
            TextureInfo* replacement=table->pTextureInfo;
            TextureInfo* previous=*destination;
            *destination=replacement;
            table->pTextureInfo=previous;
        }
    }
}

// PC 00504F70..00505046. PS2 ApplyReplacementTextureTable__6eModelPPP11TextureInfo.

void eModel::ApplyReplacementTextureTable(TextureInfo*** replaced_textures)
{
    const int count=NumReplacementTextures;
    eSolid* solid=Solid;
    const int textureCount=solid->NumTextureTableEntries;
    eReplacementTextureTable* table=pReplacementTextureTable;
    if (!table || !count) return;
    for (int i=0;i<count;++i)
    {
        replaced_textures[i]=0;
        if (table[i].pTextureInfo==reinterpret_cast<TextureInfo*>(~uintptr_t(0)))
            table[i].pTextureInfo=GetTextureInfo(table[i].hNewNameHash,1,0);
    }
    for (int i=0;i<textureCount;++i)
    {
        const unsigned int oldNameHash=solid->pTextureTable[i].NameHash;
        eReplacementTextureTable* entry=table;
        for (int j=0;j<count;++j,++entry)
            if (entry->hNewNameHash && entry->hOldNameHash==oldNameHash)
            {
                TextureInfo* previous=solid->pTextureTable[i].pTextureInfo;
                solid->pTextureTable[i].pTextureInfo=entry->pTextureInfo;
                replaced_textures[j]=&solid->pTextureTable[i].pTextureInfo;
                entry->pTextureInfo=previous;
                break;
            }
    }
}


// PC 00501560..0050156F. PS2 ApplyDamage__6eModelP11eDamageInfo.
void eModel::ApplyDamage(eDamageInfo* damage_info) { if (Solid) Solid->ApplyDamagePlat(damage_info); }

// PC 004FB760..004FB770. PS2 GetName__6eModel.
const char* eModel::GetName() { return Solid?Solid->Name:0; }

// PC 00501570..005015E9. PS2 GetBoundingBox__6eModelP8bVector3T1.
int eModel::GetBoundingBox(bVector3* minimum,bVector3* maximum)
{
    if (!Solid)
    {
        minimum->x=0;minimum->y=0;minimum->z=0;maximum->x=0;maximum->y=0;maximum->z=0;return 0;
    }
    const float x0=Solid->AABBMinX,y0=Solid->AABBMinY,z0=Solid->AABBMinZ;
    const float x1=Solid->AABBMaxX,y1=Solid->AABBMaxY,z1=Solid->AABBMaxZ;
    minimum->x=x0;minimum->y=y0;minimum->z=z0;maximum->x=x1;maximum->y=y1;maximum->z=z1;
    return 1;
}

// PC 005015F0..00501633. PS2 GetBoundingBox__6eModelP8bVector4T1.
int eModel::GetBoundingBox(bVector4* minimum,bVector4* maximum)
{
    if (Solid) { Solid->GetBoundingBox(minimum,maximum);return 1; }
    minimum->x=0;minimum->y=0;minimum->z=0;minimum->w=0;
    maximum->x=0;maximum->y=0;maximum->z=0;maximum->w=0;return 0;
}

// PC 004FB770..004FB79C. PS2 GetPivotPosition__6eModelP8bVector4.
void eModel::GetPivotPosition(bVector4* position)
{
    if (Solid)
    {
        const float x=Solid->PivotMatrix.v3.x,y=Solid->PivotMatrix.v3.y,z=Solid->PivotMatrix.v3.z,w=Solid->PivotMatrix.v3.w;
        position->x=x;position->y=y;position->z=z;position->w=w;
    }
}

// PC 004FB7A0..004FB7AE. PS2 GetPivotPosition__6eModel.
bVector4* eModel::GetPivotPosition() { return Solid?&Solid->PivotMatrix.v3:0; }

// PC 004FB7D0..004FB7DE. PS2 GetPivotMatrix__6eModel.
bMatrix4* eModel::GetPivotMatrix() { return Solid?&Solid->PivotMatrix:0; }

// PC 00501640..00501671. PS2 ReplaceLightMaterial__6eModelUiP14eLightMaterial.
void eModel::ReplaceLightMaterial(unsigned int old_name_hash,eLightMaterial* new_light_material)
{
    eSolid* solid=Solid;
    if (!solid || !new_light_material) return;
    eLightMaterialEntry* entry=solid->LightMaterialTable;
    int count=solid->NumLightMaterials;
    for (;count>0;--count,++entry)
        if (entry->NameHash==old_name_hash)
            entry->LightMaterial=new_light_material;
}

// PC 00506B40..00506B4F. PS2 ReplaceLightMaterial__6eModelUiUi.
void eModel::ReplaceLightMaterial(unsigned int old_name_hash,unsigned int new_name_hash)
{
    if (Solid) Solid->ReplaceLightMaterial(old_name_hash,new_name_hash);
}

// PC 004FB7E0..004FB7F2. PS2 IsLit__6eModel.
int eModel::IsLit() { return Solid?(Solid->Flags&0x40):0; }

// PC 004FB800..004FB80F. PS2 GetNumVerts__6eModel.
int eModel::GetNumVerts() { return Solid?Solid->NumVerts:0; }

// PC 00501680..005016C2. PS2 GetPostionMarker__6eModelP15ePositionMarker.
ePositionMarker* eModel::GetPostionMarker(ePositionMarker* prev_marker)
{
    eSolid* solid=Solid;
    if (!solid) return 0;
    ePositionMarker* first=solid->PositionMarkerTable;
    const int count=solid->NumPositionMarkerTableEntries;
    if (!first || !count) return 0;
    if (!prev_marker) return first;
    const uintptr_t begin=reinterpret_cast<uintptr_t>(first);
    const uintptr_t last=begin+(count-1)*80;
    const uintptr_t current=reinterpret_cast<uintptr_t>(prev_marker);
    return current>=begin && current<last ? prev_marker+1 : 0;
}

// PC 005016D0..005016E1. PS2 GetPostionMarker__6eModelUi.
ePositionMarker* eModel::GetPostionMarker(unsigned int namehash) { return Solid?Solid->GetPostionMarker(namehash):0; }

// PC 004FB810..004FB82C. PS2 eInitModels__Fv.
void eInitModels() { eModelSlotPool=bNewSlotPool(24,3700,"Ecstacy:ModelSlotPool",0); }

// PC 004FB830..004FB83D. PS2 eCloseModels__Fv.
void eCloseModels() { bDeleteSlotPool(eModelSlotPool); }

// PC 004FB840..004FB8C5. PS2 eSmoothNormals__FPP6eModeli.
int eSmoothNormals(eModel** model_table,int num_models)
{
    if (!model_table || num_models>=256 || num_models<0) return 0;
    if (!num_models) return 1;
    eSolid* solid_table[256];int num_solids=0;
    for (int i=0;i<num_models;++i)
        if (model_table[i] && model_table[i]->Solid && model_table[i]->Solid->NormalSmoother) solid_table[num_solids++]=model_table[i]->Solid;
    return eSmoothNormals(solid_table,num_solids);
}

bTList<eModel> MovedModelList; // PC009175D0, C-init885FE0/destructor88E3F0
float MaxNotifyTimeLoad,MaxNotifyTimeUnload,TotalNotifyTimeLoad,TotalNotifyTimeUnload,TotalNotifyTime;
unsigned int NumNotifyLoads,NumNotifyUnloads;

// PC 00505050..00505189. PS2 NotifySolidLoader__FP16eSolidListHeader.
void NotifySolidLoader(eSolidListHeader* solid_list_header)
{
    if (ChunkMovementOffset)
    {
        bNode* moved=&MovedModelList.HeadNode;
        while (moved->Next!=moved)
        {
            eModel* model=static_cast<eModel*>(moved->Next);
            model->Prev->Next=model->Next;model->Next->Prev=model->Prev;
            bNode* head=&model->Solid->ModelList.HeadNode;bNode* tail=head->Prev;
            tail->Next=model;head->Prev=model;model->Prev=tail;model->Next=head;
        }
        return;
    }
    unsigned int start=bGetTicker();bNode* head=&UnattachedModelList.HeadNode;
    for (bNode* node=head->Next;node!=head;)
    {
        eModel* model=static_cast<eModel*>(node);bNode* next=node->Next;
        if (model->NameHash)
        {
            eSolid* solid=eFindSolid(model->NameHash,solid_list_header);
            if (model->NameHash && model->Solid!=solid)
            {
                model->Prev->Next=model->Next;model->Next->Prev=model->Prev;
                bNode* target=solid?&solid->ModelList.HeadNode:head;bNode* tail=target->Prev;
                tail->Next=model;target->Prev=model;model->Prev=tail;model->Next=target;model->Solid=solid;
            }
        }
        node=next;
    }
    float elapsed=bGetTickerDifference(start,bGetTicker());
    MaxNotifyTimeLoad=MaxNotifyTimeLoad>elapsed?MaxNotifyTimeLoad:elapsed;
    TotalNotifyTimeLoad+=elapsed;++NumNotifyLoads;TotalNotifyTime=TotalNotifyTimeUnload+TotalNotifyTimeLoad;
}

// PC 00506B50..00506C87. PS2 NotifySolidUnloader__FP6eSolid.
void NotifySolidUnloader(eSolid* solid)
{
    bNode* head=&solid->ModelList.HeadNode;
    if (ChunkMovementOffset)
    {
        while (head->Next!=head)
        {
            eModel* model=static_cast<eModel*>(head->Next);
            model->Prev->Next=model->Next;model->Next->Prev=model->Prev;
            bNode* moved=&MovedModelList.HeadNode;bNode* tail=moved->Prev;
            tail->Next=model;moved->Prev=model;model->Prev=tail;model->Next=moved;
            model->Solid=reinterpret_cast<eSolid*>(reinterpret_cast<unsigned char*>(solid)+ChunkMovementOffset);
        }
        return;
    }
    unsigned int start=bGetTicker();
    if (head->Next!=head)
    {
        eSolid* replacement=(solid->Flags&0x100)?eFindSolid(solid->NameHash,0):0;
        while (head->Next!=head)
        {
            eModel* model=static_cast<eModel*>(head->Next);
            if (model->NameHash && model->Solid!=replacement)
            {
                model->Prev->Next=model->Next;model->Next->Prev=model->Prev;
                bNode* target=replacement?&replacement->ModelList.HeadNode:&UnattachedModelList.HeadNode;
                bNode* tail=target->Prev;tail->Next=model;target->Prev=model;model->Prev=tail;model->Next=target;
                model->Solid=replacement;
            }
        }
    }
    float elapsed=bGetTickerDifference(start,bGetTicker());
    MaxNotifyTimeUnload=MaxNotifyTimeUnload>elapsed?MaxNotifyTimeUnload:elapsed;
    TotalNotifyTimeUnload+=elapsed;++NumNotifyUnloads;TotalNotifyTime=TotalNotifyTimeLoad+TotalNotifyTimeUnload;
}


void eModel::GetPivotMatrix(bMatrix4* matrix)
{
    if (Solid) PcCopyMatrix4(matrix,&Solid->PivotMatrix);
}
