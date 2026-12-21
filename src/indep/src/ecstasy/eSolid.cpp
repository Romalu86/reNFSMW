#include "Ecstasy.hpp"
#include "bware.hpp"
#include "../misc/ResourceLoader.hpp"
#include "../misc/bFile.hpp"
#include "Texture.hpp"
#include <stddef.h>
#include <string.h>
#include <new>

// Original PS2 scalar names/types; native zero-filled words00915FD8..00915FEB.
int AllowDuplicateSolids;
#pragma bss_seg(".bss$158")
int eDisableFixUpTables;
#pragma bss_seg()
#pragma bss_seg(".bss$159")
int eDirtySolids;
#pragma bss_seg()
#pragma bss_seg(".bss$160")
int eDirtyTextures;
#pragma bss_seg()
#pragma bss_seg(".bss$161")
int eDirtyAnimations;
#pragma bss_seg()

static_assert(sizeof(eSolidListHeader)==0x90,"PC solid-list header extent");
static_assert(offsetof(eSolidListHeader,SolidStreamEntryTable)==0x78,"PC streaming table offset");

// PC 00507680..005076C5. PS2 SolidLoadedStreamingEntryCallback__FP6bChunkP15eStreamingEntryP14eStreamingPack.
void SolidLoadedStreamingEntryCallback(bChunk* chunk,eStreamingEntry*,eStreamingPack* pack)
{
    if (chunk->ID!=0x80134010u)
    {
        EndianSwapChunkHeader(chunk);
        EndianSwapChunkHeadersRecursive(chunk+1,reinterpret_cast<bChunk*>(reinterpret_cast<unsigned char*>(chunk)+chunk->Size+8));
    }
    InternalLoaderSolidChunks(chunk,pack->SolidListHeader);
    NotifySolidLoader(pack->SolidListHeader);
}

// PC 005076D0..005076FB. PS2 SolidUnloadedStreamingEntryCallback__FP6bChunkP15eStreamingEntryP14eStreamingPack.
void SolidUnloadedStreamingEntryCallback(bChunk* chunk,eStreamingEntry* streaming_entry,eStreamingPack* streaming_pack)
{
    const unsigned int hash = streaming_entry->NameHash;
    if (!eFindSolid(hash,0)) return;
    InternalUnloaderSolidChunks(chunk,streaming_pack->SolidListHeader);
}

// PC 00508AE0..00508B04. PS2 eLoadStreamingSolid__FPUiiPFUi_vUii.
void eLoadStreamingSolid(unsigned int* hashes,int number,void (*callback)(unsigned int),unsigned int parameter,int pool)
{
    StreamingSolidPackLoader.LoadStreamingEntry(hashes,number,callback,parameter,pool);
}

// PC 00501800..00501815. PS2 eUnloadStreamingSolid__FPUii.
void eUnloadStreamingSolid(unsigned int* hashes,int number) { StreamingSolidPackLoader.UnloadStreamingEntry(hashes,number); }

// PC 00501820..00501854. PS2 eWaitForStreamingSolidPackLoading__FPCc.
void eWaitForStreamingSolidPackLoading(const char* filename)
{
    while (StreamingSolidPackLoader.IsLoading(filename)) { bThreadYield(8);ServiceResourceLoading(); }
}

// PC 00501860..00501870. PS2 eIsStreamingSolidPackLoading__FPCc.
int eIsStreamingSolidPackLoading(const char* filename) { return StreamingSolidPackLoader.IsLoading(filename); }

// PC 00507700..00507725. PS2 eLoadStreamingSolidPack__FPCcPFUi_vUii.
int eLoadStreamingSolidPack(const char* filename,void (*callback)(unsigned int),unsigned int parameter,int pool)
{
    return StreamingSolidPackLoader.CreateStreamingPack(filename,callback,parameter,pool)!=0;
}

// PC 00507730..00507740. PS2 eUnloadStreamingSolidPack__FPCcPFUi_vUi.
int eUnloadStreamingSolidPack(const char* filename,void (*)(unsigned int),unsigned int)
{
    return StreamingSolidPackLoader.DeleteStreamingPack(filename);
}

// PC 004FBEA0..004FBEDB. PS2 SolidLoadingStreamingPackPhase1__FP37eStreamingPackHeaderLoadingInfoPhase1.
#pragma optimize("s", on)
#pragma inline_depth(1)
void SolidLoadingStreamingPackPhase1(eStreamingPackHeaderLoadingInfoPhase1* loading_info)
{
    bChunk* first=loading_info->TempHeaderChunks;EndianSwapChunkHeader(first);
    bChunk* next=first+1;EndianSwapChunkHeader(next);
    next=reinterpret_cast<bChunk*>(reinterpret_cast<unsigned char*>(next)+next->Size+8);EndianSwapChunkHeader(next);
    loading_info->NextLoadPosition=static_cast<int>(reinterpret_cast<unsigned char*>(next)-reinterpret_cast<unsigned char*>(first));
    loading_info->NextLoadAmount=next->Size+16;
}
#pragma inline_depth()
#pragma optimize("", on)

// PC 00501870..005018C8. PS2 SolidLoadingStreamingPackPhase2__FP37eStreamingPackHeaderLoadingInfoPhase2.
void SolidLoadingStreamingPackPhase2(eStreamingPackHeaderLoadingInfoPhase2* loading_info)
{
    bChunk* chunk=loading_info->HeaderChunks;
    if (!loading_info->HeaderChunksMemCopied) EndianSwapChunkHeader(chunk);
    EndianSwapChunkHeadersRecursive(chunk+1,reinterpret_cast<bChunk*>(reinterpret_cast<unsigned char*>(chunk)+chunk->Size+8));
    eSolidListHeader* header=InternalLoaderSolidHeaderChunks(chunk);
    loading_info->StreamingEntryTable=header->SolidStreamEntryTable;loading_info->StreamingEntryNumEntries=header->NumSolids;loading_info->SolidListHeader=header;
    if (header->PermChunkByteSize)
    {
        loading_info->LoadResourceFilePosition=header->PermChunkByteOffset;
        loading_info->LoadResourceFileAmount=header->PermChunkByteSize;
    }
}

// PC 00507740..00507750. PS2 SolidUnloadingStreamingPack__FP14eStreamingPack.
void SolidUnloadingStreamingPack(eStreamingPack* pack) { InternalUnloaderSolidHeaderChunks(pack->HeaderChunks); }

// Native0091A060, complete56-byte loader. The original initializer886080
// supplies these exact five callbacks and128-byte alignment, then registers
// destruction88E370 -> eStreamPackLoader::~eStreamPackLoader().
#pragma bss_seg(push, ".bss$A28")
eStreamPackLoader StreamingSolidPackLoader(128,SolidLoadedStreamingEntryCallback,
    SolidUnloadedStreamingEntryCallback,SolidLoadingStreamingPackPhase1,
    SolidLoadingStreamingPackPhase2,SolidUnloadingStreamingPack);
#pragma bss_seg(pop)

static_assert(sizeof(eSolid)==0xE0,"PC solid header extent");
static_assert(offsetof(eSolid,pTextureTable)==0x2C,"PC texture-entry table");
static_assert(offsetof(eSolid,ModelList)==0x88,"PC model sentinel");
static_assert(offsetof(eSolid,Name)==0xA0,"PC name offset");
static_assert(sizeof(ePositionMarker)==0x50,"PC position-marker stride");
static_assert(sizeof(eSmoothVertex)==8 && sizeof(eSmoothVertexPlat)==12,"PC smoothing strides");

// PC 004FB8F0..004FB937. PS2 GetBoundingBox__6eSolidP8bVector3T1.
void eSolid::GetBoundingBox(bVector3* minimum,bVector3* maximum)
{
    const float x0=AABBMinX,y0=AABBMinY,z0=AABBMinZ;
    const float x1=AABBMaxX,y1=AABBMaxY,z1=AABBMaxZ;
    minimum->x=x0;minimum->y=y0;minimum->z=z0;
    maximum->x=x1;maximum->y=y1;maximum->z=z1;
}

// PC 004FB940..004FB992. PS2 GetBoundingBox__6eSolidP8bVector4T1.
void eSolid::GetBoundingBox(bVector4* minimum,bVector4* maximum)
{
    const float x0=AABBMinX,y0=AABBMinY,z0=AABBMinZ;
    const float x1=AABBMaxX,y1=AABBMaxY,z1=AABBMaxZ;
    minimum->x=x0;minimum->y=y0;minimum->z=z0;minimum->w=1.0f;
    maximum->x=x1;maximum->y=y1;maximum->z=z1;maximum->w=1.0f;
}

// PC 004FB9A0..004FB9C6. PS2 ChangeName__6eSolidPCc.
void eSolid::ChangeName(const char* new_name)
{
    bStrCpy(Name,new_name);
    NameHash=bStringHash(new_name);
}

// PC 00505190..005051C4. PS2 ReplaceLightMaterial__6eSolidUiUi.
void eSolid::ReplaceLightMaterial(unsigned int old_name_hash,unsigned int new_name_hash)
{
    eLightMaterial* replacement=elGetLightMaterial(new_name_hash);
    if (!replacement) return;
    eLightMaterialEntry* entry=LightMaterialTable;
    int count=NumLightMaterials;
    for (;count>0;--count,++entry)
        if (entry->NameHash==old_name_hash) entry->LightMaterial=replacement;
}

// PC 004FBA50..004FBA79. PS2 ReplaceLightMaterial__6eSolidUiP14eLightMaterial.
void eSolid::ReplaceLightMaterial(unsigned int old_name_hash,eLightMaterial* new_light_material)
{
    if (!new_light_material) return;
    eLightMaterialEntry* entry=LightMaterialTable;
    int count=NumLightMaterials;
    for (;count>0;--count,++entry)
        if (entry->NameHash==old_name_hash) entry->LightMaterial=new_light_material;
}

// PC 005051D0..0050520D. PS2 FixTextureTable__6eSolid.
void eSolid::FixTextureTable()
{
    if (ChunkMovementOffset) return;
    for (int i=0;i<NumTextureTableEntries;++i) {
        eTextureEntry* entry=pTextureTable+i;
        entry->pTextureInfo=GetTextureInfo(entry->NameHash,1,0);
    }
}

// PC 00505210..00505237. PS2 FixLightMaterialTable__6eSolid.
void eSolid::FixLightMaterialTable()
{
    eLightMaterialEntry* entry=LightMaterialTable;
    int count=NumLightMaterials;
    for (;count>0;--count,++entry)
        entry->LightMaterial=elGetLightMaterial(entry->NameHash);
}

// PC 00505240..005052A8. PS2 NotifyTextureLoading__6eSolidP11TexturePack.
bool eSolid::NotifyTextureLoading(TexturePack* texture_pack)
{
    bool changed=false;
    for (int i=0;i<NumTextureTableEntries;++i)
    {
        eTextureEntry* entry=pTextureTable+i;
        TextureInfo* info=entry->pTextureInfo;
        if (info==DefaultTextureInfo)
        {
            TextureInfo* loaded=texture_pack->GetLoadedTexture(entry->NameHash);
            if (loaded) { loaded->UsedFlag=1;info=loaded; }
        }
        if (info!=entry->pTextureInfo) { entry->pTextureInfo=info;changed=true; }
    }
    return changed;
}

// PC 005052B0..0050533E. PS2 NotifyTextureUnloading__6eSolidP11TexturePack.
#pragma optimize("y", off)
bool eSolid::NotifyTextureUnloading(TexturePack* texture_pack)
{
    bool changed=false;
    for (int i=0;i<NumTextureTableEntries;++i)
    {
        eTextureEntry* entry=pTextureTable+i;
        TextureInfo* info=entry->pTextureInfo;
        if (info->pTexturePack==texture_pack && !texture_pack->GetLoadedTexture(entry->NameHash))
        {
            TextureInfo* replacement=GetTextureInfo(entry->NameHash,0,0);
            if (replacement) info=replacement;
            else { info=DefaultTextureInfo;if (!info) bBreak(); }
        }
        if (info!=entry->pTextureInfo) { entry->pTextureInfo=info;changed=true; }
    }
    return changed;
}
#pragma optimize("", on)

// PC 004FB9D0..004FBA09. PS2 NotifyTextureMoving__6eSolidP11TexturePack.
void eSolid::NotifyTextureMoving(TexturePack* texture_pack)
{
    for (int i=0;i<NumTextureTableEntries;++i) {
        eTextureEntry* entry=pTextureTable+i;
        TextureInfo* texture=entry->pTextureInfo;
        if (texture->pTexturePack==texture_pack)
            entry->pTextureInfo=reinterpret_cast<TextureInfo*>(reinterpret_cast<unsigned char*>(texture)+ChunkMovementOffset);
    }
}

// PC 004FBA10..004FBA47. PS2 NotifyTextureMoving__6eSolidP11TexturePackP11TextureInfo.
void eSolid::NotifyTextureMoving(TexturePack*,TextureInfo* info)
{
    for (int i=0;i<NumTextureTableEntries;++i) {
        eTextureEntry* entry=pTextureTable+i;
        if (entry->pTextureInfo==info)
            entry->pTextureInfo=reinterpret_cast<TextureInfo*>(reinterpret_cast<unsigned char*>(info)+ChunkMovementOffset);
    }
}

// PC 004FBA80..004FBAB6. PS2 GetPostionMarker__6eSolidP15ePositionMarker.
ePositionMarker* eSolid::GetPostionMarker(ePositionMarker* prev_marker)
{
    ePositionMarker* table=PositionMarkerTable;
    int count=NumPositionMarkerTableEntries;
    if (!table || !count) return 0;
    if (!prev_marker) return table;
    uintptr_t begin=reinterpret_cast<uintptr_t>(table);
    uintptr_t last=begin+(count-1)*80;
    uintptr_t current=reinterpret_cast<uintptr_t>(prev_marker);
    return current>=begin && current<last?prev_marker+1:0;
}

// PC 004FBAC0..004FBB0A. PS2 GetPostionMarker__6eSolidUi.
#pragma optimize("s", on)
ePositionMarker* eSolid::GetPostionMarker(unsigned int namehash)
{
    ePositionMarker* marker=0;
    for (;;)
    {
        if (!PositionMarkerTable || !NumPositionMarkerTableEntries) return 0;
        if (!marker) marker=PositionMarkerTable;
        else
        {
            uintptr_t begin=reinterpret_cast<uintptr_t>(PositionMarkerTable);
            uintptr_t last=begin+(NumPositionMarkerTableEntries-1)*80;
            uintptr_t current=reinterpret_cast<uintptr_t>(marker);
            if (current<begin || current>=last) return 0;
            ++marker;
        }
        if (!marker) return 0;
        if (marker->NameHash==namehash) return marker;
    }
}
#pragma optimize("", on)

// PC 004FBB10..004FBB15. PS2 ApplyDamage__6eSolidP11eDamageInfo.
void eSolid::ApplyDamage(eDamageInfo* damage_info) { ApplyDamagePlat(damage_info); }

// PC 00506C90..00506CF9. PS2 EmptySolidTextureFixupInfo__FP16eSolidListHeader.
void EmptySolidTextureFixupInfo(eSolidListHeader* list_header)
{
    bNode* head=&list_header->TexturePackList.HeadNode;
    while (head->Next!=head)
    {
        bNode* node=head->Next;node->Prev->Next=node->Next;node->Next->Prev=node->Prev;bPNode::Free(node);
    }
    head=&list_header->DefaultTextureList.HeadNode;
    while (head->Next!=head)
    {
        bNode* node=head->Next;node->Prev->Next=node->Next;node->Next->Prev=node->Prev;bPNode::Free(node);
    }
    list_header->NumTexturePacks=0;list_header->NumDefaultTextures=0;
}

// PC 00506D00..00506DD8. PS2 RebuildSolidTextureFixupInfo__FP16eSolidListHeader.
#pragma inline_depth(0)
void RebuildSolidTextureFixupInfo(eSolidListHeader* list_header)
{
    EmptySolidTextureFixupInfo(list_header);
    for (int i=0;i<list_header->NumSolids;++i)
    {
        eSolid* solid=list_header->SolidIndexEntryTable[i].Solid;
        if (!solid) continue;
        for (int j=0;j<solid->NumTextureTableEntries;++j)
        {
            eTextureEntry* entry=solid->pTextureTable+j;
            TextureInfo* info=entry->pTextureInfo;
            if (info==DefaultTextureInfo)
            {
                bNode* head=&list_header->DefaultTextureList.HeadNode;
                bNode* node=head->Next;
                for (;node!=head;node=node->Next)
                    if (static_cast<eTextureEntry*>(static_cast<bPNode*>(node)->Object)->NameHash==info->NameHash) break;
                if (node==head) { list_header->DefaultTextureList.AddHead(entry);++list_header->NumDefaultTextures; }
            }
            else
            {
                bNode* head=&list_header->TexturePackList.HeadNode;
                bNode* node=head->Next;
                for (;node!=head;node=node->Next)
                    if (static_cast<bPNode*>(node)->Object==info->pTexturePack) break;
                if (node==head) { list_header->TexturePackList.AddHead(info->pTexturePack);++list_header->NumTexturePacks; }
            }
        }
    }
}
#pragma inline_depth()

// PC 004FBF40..004FBF63. PS2 GetSolidIndexEntry__FP16eSolidListHeaderUi.
eSolidIndexEntry* GetSolidIndexEntry(eSolidListHeader* list_header,unsigned int name_hash)
{
    if (!list_header) return 0;
    return static_cast<eSolidIndexEntry*>(ScanHashTableKey32(name_hash,list_header->SolidIndexEntryTable,list_header->NumSolids,0,8));
}

// PC 004FBF30..004FBF31. PS2 eCloseSolids__Fv.
void eCloseSolids() {}

#pragma bss_seg(push, ".bss$X03")
bTList<eSolid> SolidList;        // PC00916A70, native C-init886040
#pragma bss_seg(pop)
bTList<eSolid> InvalidSolidList; // PC0091C168, original self-linked sentinel
#pragma bss_seg(push, ".bss$W24")
bTList<eSolidListHeader> SolidListHeaderList; // PC0091A0D0, native C-init886000
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$A29")
eLoadedSolidStats LoadedSolidStats; // PC00915180; five native counters
#pragma bss_seg(pop)
#pragma bss_seg(".bss$420")
LoadedTable SolidLoadedTable; // PC009175D8; counter plus8192 byte buckets
#pragma bss_seg()
extern bTList<eLightMaterial> LightMaterialList; // PC 0091C170
extern eLightMaterial* DefaultLightMaterial;    // PC 008F23E8

// PC 00501760..00501800. PS2 InternalLoaderSolidHeaderChunks__FP6bChunk.
eSolidListHeader* InternalLoaderSolidHeaderChunks(bChunk* chunk)
{
    bChunk* child=chunk+1;
    unsigned char* end=reinterpret_cast<unsigned char*>(chunk+1)+chunk->Size;
    eSolidListHeader* header=0;
    for (;reinterpret_cast<unsigned char*>(child)<end;
         child=reinterpret_cast<bChunk*>(reinterpret_cast<unsigned char*>(child)+child->Size+8))
    {
        if (child->ID==0x134002u)
        {
            header=reinterpret_cast<eSolidListHeader*>(child+1);
            bNode* previous=SolidListHeaderList.HeadNode.Prev;
            previous->Next=header;SolidListHeaderList.HeadNode.Prev=header;
            header->Prev=previous;header->Next=&SolidListHeaderList.HeadNode;
            ++LoadedSolidStats.NumLoadedLists;
        }
        else if (child->ID==0x134003u) header->SolidIndexEntryTable=reinterpret_cast<eSolidIndexEntry*>(child+1);
        else if (child->ID==0x134004u) header->SolidStreamEntryTable=reinterpret_cast<eStreamingEntry*>(child+1);
        else if (child->ID==0x80134008u) eLoadSolidListPlatChunks(child);
    }
    if (header) header->EndianSwapped=1;
    {
        bNode* head=&header->TexturePackList.HeadNode;
        head->Next=head;
        head->Prev=head;
    }
    {
        bNode* head=&header->DefaultTextureList.HeadNode;
        head->Next=head;
        head->Prev=head;
    }
    return header;
}

// PC 005070E0..005073D9. PS2 InternalLoaderSolidChunks__FP6bChunkP16eSolidListHeader.
eSolid* InternalLoaderSolidChunks(bChunk* chunk,eSolidListHeader* solid_list_header)
{
    if (chunk->ID!=0x80134010u) return 0;
    unsigned char* end=reinterpret_cast<unsigned char*>(chunk)+chunk->Size+8;
    eSolid* solid=0;
    int valid=1;
    for (bChunk* child=chunk+1;reinterpret_cast<unsigned char*>(child)<end;
         child=reinterpret_cast<bChunk*>(reinterpret_cast<unsigned char*>(child)+child->Size+8))
    {
        if (child->ID==0x134011u)
        {
            solid=reinterpret_cast<eSolid*>((reinterpret_cast<uintptr_t>(child)+23)&~uintptr_t(15));
            solid->ModelList.HeadNode.Next=solid->ModelList.HeadNode.Prev=&solid->ModelList.HeadNode;
        }
        else if (child->ID==0x134012u)
        {
            solid->pTextureTable=reinterpret_cast<eTextureEntry*>(child+1);
            if (!solid->EndianSwapped)
                for (int i=0;i<solid->NumTextureTableEntries;++i) bStringHash("DEFAULT");
        }
        else if (child->ID==0x134013u) solid->LightMaterialTable=reinterpret_cast<eLightMaterialEntry*>(child+1);
        else if (child->ID==0x134017u)
        {
            solid->NormalSmoother=reinterpret_cast<eNormalSmoother*>(child+1);
            LoadedSolidStats.TotalNormalSmootherBytes+=child->Size;
        }
        else if (child->ID==0x134018u)
        {
            solid->NormalSmoother->SmoothVertexTable=reinterpret_cast<eSmoothVertex*>(child+1);
            solid->NormalSmoother->NumSmoothVertex=static_cast<short>(child->Size>>3);
            LoadedSolidStats.TotalNormalSmootherBytes+=child->Size;
        }
        else if (child->ID==0x134019u)
        {
            solid->NormalSmoother->SmoothVertexPlatTable=reinterpret_cast<eSmoothVertexPlat*>(child+1);
            solid->NormalSmoother->NumSmoothVertexPlat=static_cast<short>(child->Size/12u);
            LoadedSolidStats.TotalNormalSmootherBytes+=child->Size;
        }
        else if (child->ID==0x13401Bu)
        {
            solid->DamageVertexTable=reinterpret_cast<eDamageVertex*>(child+1);
            LoadedSolidStats.TotalDamageBytes+=child->Size;
        }
        else if (child->ID==0x13401Au)
        {
            uintptr_t aligned=(reinterpret_cast<uintptr_t>(child)+23)&~uintptr_t(15);
            solid->PositionMarkerTable=reinterpret_cast<ePositionMarker*>(aligned);
            unsigned int bytes=child->Size+static_cast<unsigned int>(reinterpret_cast<uintptr_t>(child)+8-aligned);
            solid->NumPositionMarkerTableEntries=static_cast<signed char>(bytes/80u);
        }
        else if (child->ID==0x80134100u && !solid->LoaderPlatChunks(child)) valid=0;
    }
    if (solid) solid->EndianSwapped=1;
    solid_list_header->NumTexturePacks=-1;
    solid->FixTextureTable();
    for (int i=0;i<solid->NumLightMaterials;++i)
    {
        eLightMaterial* material=DefaultLightMaterial;
        for (bNode* node=LightMaterialList.HeadNode.Next;node!=&LightMaterialList.HeadNode;node=node->Next)
        {
            eLightMaterial* current=static_cast<eLightMaterial*>(node);
            if (current->NameHash==solid->LightMaterialTable[i].NameHash) { material=current;break; }
        }
        solid->LightMaterialTable[i].LightMaterial=material;
    }
    if (!ChunkMovementOffset && !(solid->Flags&0x10))
    {
        eSolid* duplicate=eFindSolid(solid->NameHash,0);
        if (duplicate)
        {
            solid->Flags|=0x100;duplicate->Flags|=0x100;
            if (!AllowDuplicateSolids) { solid->Flags|=0x200;duplicate->Flags|=0x200; }
        }
    }
    if (!solid->FixPlatInfo()) valid=0;
    eSolidIndexEntry* entry=static_cast<eSolidIndexEntry*>(ScanHashTableKey32(solid->NameHash,solid_list_header->SolidIndexEntryTable,solid_list_header->NumSolids,0,8));
    bNode* node=solid;
    if (valid)
    {
        if (entry) entry->Solid=solid;
        bNode* previous=SolidList.HeadNode.Prev;
        previous->Next=node;SolidList.HeadNode.Prev=node;node->Prev=previous;node->Next=&SolidList.HeadNode;
        ++SolidLoadedTable.NumLoaded;++SolidLoadedTable.Counts[solid->NameHash&8191];
    }
    else
    {
        if (entry) entry->Solid=0;
        bNode* previous=InvalidSolidList.HeadNode.Prev;
        previous->Next=node;InvalidSolidList.HeadNode.Prev=node;node->Prev=previous;node->Next=&InvalidSolidList.HeadNode;
    }
    ++LoadedSolidStats.NumLoadedSolids;
    eDirtySolids=1;
    LoadedSolidStats.TotalSolidsByteSize+=chunk->Size;
    return solid;
}

// PC 005073E0..0050745E. PS2 InternalUnloaderSolidHeaderChunks__FP6bChunk.
eSolidListHeader* InternalUnloaderSolidHeaderChunks(bChunk* chunk)
{
    if (chunk->ID!=0x80134001u) return 0;
    unsigned char* end=reinterpret_cast<unsigned char*>(chunk)+chunk->Size+8;
    eSolidListHeader* header=0;
    for (bChunk* child=chunk+1;reinterpret_cast<unsigned char*>(child)<end;
         child=reinterpret_cast<bChunk*>(reinterpret_cast<unsigned char*>(child)+child->Size+8))
    {
        if (child->ID==0x134002u)
        {
            header=reinterpret_cast<eSolidListHeader*>(child+1);
            header->Prev->Next=header->Next;header->Next->Prev=header->Prev;
            EmptySolidTextureFixupInfo(header);
            --LoadedSolidStats.NumLoadedLists;
        }
        else if (child->ID==0x80134008u) eUnloadSolidListPlatChunks(child);
    }
    return header;
}

// PC 00507460..0050759C. PS2 InternalUnloaderSolidChunks__FP6bChunkP16eSolidListHeader.
void InternalUnloaderSolidChunks(bChunk* chunk,eSolidListHeader* solid_list_header)
{
    if (chunk->ID!=0x80134010u) return;
    unsigned char* end=reinterpret_cast<unsigned char*>(chunk)+chunk->Size+8;
    eSolid* solid=0;
    for (bChunk* child=chunk+1;reinterpret_cast<unsigned char*>(child)<end;
         child=reinterpret_cast<bChunk*>(reinterpret_cast<unsigned char*>(child)+child->Size+8))
    {
        if (child->ID==0x134011u) solid=reinterpret_cast<eSolid*>((reinterpret_cast<uintptr_t>(child)+23)&~uintptr_t(15));
        else if (child->ID==0x134017u || child->ID==0x134018u || child->ID==0x134019u)
            LoadedSolidStats.TotalNormalSmootherBytes-=child->Size;
        else if (child->ID==0x13401Bu) LoadedSolidStats.TotalDamageBytes-=child->Size;
        else if (child->ID==0x80134100u) solid->UnloaderPlatChunks(child);
    }
    if (solid_list_header)
    {
        eSolidIndexEntry* entry=static_cast<eSolidIndexEntry*>(ScanHashTableKey32(solid->NameHash,solid_list_header->SolidIndexEntryTable,solid_list_header->NumSolids,0,8));
        if (entry)
        {
            entry->Solid=0;
            --SolidLoadedTable.NumLoaded;--SolidLoadedTable.Counts[solid->NameHash&8191];
        }
    }
    solid_list_header->NumTexturePacks=-1;
    NotifySolidUnloader(solid);
    solid->Prev->Next=solid->Next;solid->Next->Prev=solid->Prev;
    eDirtySolids=1;
    --LoadedSolidStats.NumLoadedSolids;
    LoadedSolidStats.TotalSolidsByteSize-=chunk->Size;
}

// PC 005075A0..00507617. PS2 LoaderSolidList__FP6bChunk.
int LoaderSolidList(bChunk* chunk)
{
    if (chunk->ID!=0x80134000u) return 0;
    bChunk* child=chunk+1;
    unsigned char* end=reinterpret_cast<unsigned char*>(chunk+1)+chunk->Size;
    eSolidListHeader* header=0;
    for (;reinterpret_cast<unsigned char*>(child)<end;
         child=reinterpret_cast<bChunk*>(reinterpret_cast<unsigned char*>(child)+child->Size+8))
    {
        if (child->ID==0x80134001u)
        {
            if (header) NotifySolidLoader(header);
            header=InternalLoaderSolidHeaderChunks(child);
        }
        else if (child->ID==0x80134010u) InternalLoaderSolidChunks(child,header);
    }
    if (header) NotifySolidLoader(header);
    return 1;
}

// PC 00507620..0050767D. PS2 UnloaderSolidList__FP6bChunk.
int UnloaderSolidList(bChunk* chunk)
{
    if (chunk->ID!=0x80134000u) return 0;
    bChunk* child=chunk+1;
    unsigned char* end=reinterpret_cast<unsigned char*>(chunk+1)+chunk->Size;
    eSolidListHeader* header=0;
    for (;reinterpret_cast<unsigned char*>(child)<end;
         child=reinterpret_cast<bChunk*>(reinterpret_cast<unsigned char*>(child)+child->Size+8))
    {
        if (child->ID==0x80134001u) header=InternalUnloaderSolidHeaderChunks(child);
        else if (child->ID==0x80134010u) InternalUnloaderSolidChunks(child,header);
    }
    return 1;
}

// PC 00506DE0..00506EEE (three CFG ranges). PS2 eSolidNotifyTextureMoving__FP11TexturePackP11TextureInfo.
void eSolidNotifyTextureMoving(TexturePack* pack,TextureInfo* info)
{
    for (bNode* listNode=SolidListHeaderList.HeadNode.Next;listNode!=&SolidListHeaderList.HeadNode;listNode=listNode->Next)
    {
        eSolidListHeader* header=static_cast<eSolidListHeader*>(listNode);
        if (header->NumTexturePacks==-1) RebuildSolidTextureFixupInfo(header);
        bNode* head=&header->TexturePackList.HeadNode;
        bNode* node=head->Next;
        for (;node!=head;node=node->Next) if (static_cast<bPNode*>(node)->Object==pack) break;
        if (node==head) continue;
        for (int i=0;i<header->NumSolids;++i)
        {
            eSolid* solid=header->SolidIndexEntryTable[i].Solid;
            if (!solid) continue;
            for (int j=0;j<solid->NumTextureTableEntries;++j)
            {
                eTextureEntry* entry=solid->pTextureTable+j;
                if (info)
                {
                    if (entry->pTextureInfo==info)
                        entry->pTextureInfo=reinterpret_cast<TextureInfo*>(reinterpret_cast<unsigned char*>(info)+ChunkMovementOffset);
                }
                else if (entry->pTextureInfo->pTexturePack==pack)
                    entry->pTextureInfo=reinterpret_cast<TextureInfo*>(reinterpret_cast<unsigned char*>(entry->pTextureInfo)+ChunkMovementOffset);
            }
        }
    }
}

// PC 00506EF0..005070DC (four CFG ranges). PS2 eSolidNotifyTextureLoading__FP11TexturePackP11TextureInfob.
void eSolidNotifyTextureLoading(TexturePack* pack,TextureInfo* info,bool loading)
{
    if (loading)
    {
        if (ChunkMovementOffset) return;
        for (bNode* listNode=SolidListHeaderList.HeadNode.Next;listNode!=&SolidListHeaderList.HeadNode;listNode=listNode->Next)
        {
            eSolidListHeader* header=static_cast<eSolidListHeader*>(listNode);
            if (header->NumTexturePacks==-1) RebuildSolidTextureFixupInfo(header);
            bool changed=false;
            bNode* head=&header->DefaultTextureList.HeadNode;
            for (bNode* node=head->Next;node!=head;)
            {
                bNode* next=node->Next;
                eTextureEntry* entry=static_cast<eTextureEntry*>(static_cast<bPNode*>(node)->Object);
                TextureInfo* previous=entry->pTextureInfo;
                TextureInfo* replacement=previous;
                if (previous==DefaultTextureInfo)
                {
                    TextureInfo* loaded=pack->GetLoadedTexture(entry->NameHash);
                    if (loaded) { loaded->UsedFlag=1;replacement=loaded; }
                }
                if (replacement!=entry->pTextureInfo)
                {
                    node->Prev->Next=node->Next;node->Next->Prev=node->Prev;
                    bPNode::Free(node);--header->NumDefaultTextures;changed=true;
                }
                node=next;
            }
            if (changed)
            {
                head=&header->TexturePackList.HeadNode;
                bNode* node=head->Next;
                for (;node!=head;node=node->Next) if (static_cast<bPNode*>(node)->Object==pack) break;
                if (node==head) { header->TexturePackList.AddHead(pack);++header->NumTexturePacks; }
                for (int i=0;i<header->NumSolids;++i)
                {
                    eSolid* solid=header->SolidIndexEntryTable[i].Solid;
                    if (solid) solid->NotifyTextureLoading(pack);
                }
            }
        }
    }
    else if (ChunkMovementOffset) eSolidNotifyTextureMoving(pack,info);
    else
    {
        for (bNode* listNode=SolidListHeaderList.HeadNode.Next;listNode!=&SolidListHeaderList.HeadNode;listNode=listNode->Next)
        {
            eSolidListHeader* header=static_cast<eSolidListHeader*>(listNode);
            if (header->NumTexturePacks==-1) RebuildSolidTextureFixupInfo(header);
            bNode* head=&header->TexturePackList.HeadNode;
            bNode* node=head->Next;
            for (;node!=head;node=node->Next) if (static_cast<bPNode*>(node)->Object==pack) break;
            if (node==head) continue;
            bool changed=false;
            for (int i=0;i<header->NumSolids;++i)
            {
                eSolid* solid=header->SolidIndexEntryTable[i].Solid;
                if (solid && solid->NotifyTextureUnloading(pack)) changed=true;
            }
            if (changed) RebuildSolidTextureFixupInfo(header);
        }
    }
}

// PC 005018D0..005018EA. PS2 PrintSolidListHeaders__Fv.
void PrintSolidListHeaders()
{
    for (bNode* node=SolidListHeaderList.HeadNode.Next;node!=&SolidListHeaderList.HeadNode;node=node->Next) {}
}

// PC 004FBEE0..004FBF21. PS2 eInitSolids__Fv.
void eInitSolids()
{
    LoadedSolidStats.NumLoadedLists=0;LoadedSolidStats.NumLoadedSolids=0;
    LoadedSolidStats.TotalSolidsByteSize=0;LoadedSolidStats.TotalNormalSmootherBytes=0;LoadedSolidStats.TotalDamageBytes=0;
    memset(QueuedLoadingTables,0,1024);
    eStreamingPackSlotPool=bNewSlotPool(68,64,"eStreamingPackSlotPool",0);
}

#pragma bss_seg(push, ".bss$W25")
float TotalFindSolidTime; // PC00915FF0; original PS2 global name, BSS0.
#pragma bss_seg(pop)

// PC 005018F0..005019C6. PS2 eFindSolid__FUiP16eSolidListHeader.
eSolid* eFindSolid(unsigned int name_hash,eSolidListHeader* solid_list_header)
{
    if (!SolidLoadedTable.Counts[name_hash&0x1FFF]) return 0;
    unsigned int start=bGetTicker();eSolid* found=0;
    if (solid_list_header)
    {
        eSolidIndexEntry* entry=static_cast<eSolidIndexEntry*>(ScanHashTableKey32(name_hash,solid_list_header->SolidIndexEntryTable,solid_list_header->NumSolids,0,8));
        if (entry) found=entry->Solid;
    }
    else
    {
        bNode* head=&SolidListHeaderList.HeadNode;
        for (bNode* node=head->Next;node!=head;node=node->Next)
        {
            eSolidListHeader* current=static_cast<eSolidListHeader*>(node);
            eSolidIndexEntry* entry=current?static_cast<eSolidIndexEntry*>(ScanHashTableKey32(name_hash,current->SolidIndexEntryTable,current->NumSolids,0,8)):0;
            if (entry && entry->Solid)
            {
                found=entry->Solid;node->Remove();
                bNode* first=head->Next;head->Next=node;first->Prev=node;node->Prev=head;node->Next=first;
                break;
            }
        }
    }
    TotalFindSolidTime+=bGetTickerDifference(start,bGetTicker());
    return found;
}

// PC 00505340..00505350. PS2 eFindSolid__FUi.
eSolid* eFindSolid(unsigned int name_hash) { return eFindSolid(name_hash,0); }


void eSolid::SmoothNormals(eSmoothVertex** smooth_vertex_table,int num_smooth_verts)
{
    eNormalSmoother* normal_smoother = NormalSmoother;
    if (!normal_smoother || !smooth_vertex_table || num_smooth_verts <= 0) return;
    int num_plat_verts = normal_smoother->NumSmoothVertexPlat;
    if (num_plat_verts <= 0) return;
    for (int i = 0; i < num_plat_verts; ++i)
    {
        eSmoothVertexPlat* smooth_vertex_plat = &normal_smoother->SmoothVertexPlatTable[i];
        unsigned int vertex_hash = smooth_vertex_plat->VertexHash;
        unsigned int smoothing_group = smooth_vertex_plat->SmoothingGroup;
        int smooth_vertex_index = -1;
        int low_index = 0;
        int high_index = num_smooth_verts - 1;
        bVector3 norm;
        norm.x = norm.y = norm.z = 0.0f;
        while (low_index <= high_index)
        {
            int mid_index = static_cast<int>(static_cast<unsigned int>(low_index) +
                                             static_cast<unsigned int>(high_index));
            mid_index = (mid_index + static_cast<int>(static_cast<unsigned int>(mid_index) >> 31)) >> 1;
            unsigned int mid_vertex_hash = smooth_vertex_table[mid_index]->VertexHash;
            if (vertex_hash < mid_vertex_hash) high_index = mid_index - 1;
            else if (vertex_hash > mid_vertex_hash) low_index = mid_index + 1;
            else { smooth_vertex_index = mid_index; break; }
        }
        if (smooth_vertex_index < 0) continue;
        while (smooth_vertex_index > 0 && smooth_vertex_table[smooth_vertex_index - 1]->VertexHash == vertex_hash)
            --smooth_vertex_index;
        while (smooth_vertex_index < num_smooth_verts)
        {
            eSmoothVertex* smv = smooth_vertex_table[smooth_vertex_index];
            if (smv->VertexHash != vertex_hash) break;
            if (smoothing_group & (1u << (smv->SmoothingGroupNumber & 31u)))
            {
                bVector3 tnorm;
                tnorm.x = static_cast<float>(static_cast<long double>(smv->NX) * 0.007874015718698502f);
                tnorm.y = static_cast<float>(static_cast<long double>(smv->NY) * 0.007874015718698502f);
                tnorm.z = static_cast<float>(static_cast<long double>(smv->NZ) * 0.007874015718698502f);
                PcNormalizeVector3(&tnorm,&tnorm);
                norm.x = static_cast<float>(static_cast<long double>(norm.x) + tnorm.x);
                norm.y = static_cast<float>(static_cast<long double>(norm.y) + tnorm.y);
                norm.z = static_cast<float>(static_cast<long double>(norm.z) + tnorm.z);
            }
            ++smooth_vertex_index;
        }
        PcNormalizeVector3(&norm,&norm);
        SetSmoothVertex(smooth_vertex_plat->VertexOffset,norm.x,norm.y,norm.z);
    }
}

int eSmoothNormals(eSolid** solid_table,int num_solids)
{
    if (!solid_table || num_solids < 0) return 0;
    if (num_solids == 0) return 1;
    int* smooth_vertex_index_table = static_cast<int*>(::operator new[](static_cast<unsigned int>(num_solids) * 4u));
    int num_verts_indep = 0;
    for (int i = 0; i < num_solids; ++i)
    {
        if (solid_table[i] && solid_table[i]->NormalSmoother)
            num_verts_indep = static_cast<int>(static_cast<unsigned int>(num_verts_indep) +
                static_cast<unsigned int>(static_cast<int>(solid_table[i]->NormalSmoother->NumSmoothVertex)));
        else solid_table[i] = 0;
        smooth_vertex_index_table[i] = 0;
    }
    bGetTicker();
    eSmoothVertex** smooth_vertex_table = static_cast<eSmoothVertex**>(::operator new[](static_cast<unsigned int>(num_verts_indep) * 4u));
    int num_smooth_verts = 0;
    for (int v = 0; v < num_verts_indep; ++v)
    {
        eSmoothVertex* smv = 0;
        int solid_index = 0;
        for (int j = 0; j < num_solids; ++j)
        {
            if (solid_table[j] && smooth_vertex_index_table[j] < solid_table[j]->NormalSmoother->NumSmoothVertex)
            {
                eSmoothVertex* test_smv = &solid_table[j]->NormalSmoother->SmoothVertexTable[smooth_vertex_index_table[j]];
                if (!smv || test_smv->VertexHash < smv->VertexHash)
                {
                    smv = test_smv;
                    solid_index = j;
                }
            }
        }
        if (smv)
        {
            smooth_vertex_table[num_smooth_verts++] = smv;
            ++smooth_vertex_index_table[solid_index];
        }
    }
    for (int s = 0; s < num_solids; ++s)
        if (solid_table[s]) solid_table[s]->SmoothNormals(smooth_vertex_table,num_smooth_verts);
    // The supplied PC calls scalar delete652B00 for both raw allocated tables.
    ::operator delete[](smooth_vertex_index_table);
    ::operator delete[](smooth_vertex_table);
    return 1;
}

bChunkLoader bChunkLoaderSolidList(0x80134000u, LoaderSolidList, UnloaderSolidList);
