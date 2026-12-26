#include "../Identifiers/RenderingFlags.hpp"
#include "../Identifiers/Resources.hpp"
#include "Ecstasy.hpp"
#include "bware.hpp"
#include "../misc/ResourceLoader.hpp"
#include "../misc/bFile.hpp"
#include "Texture.hpp"
#include <stddef.h>
#include <string.h>
#include <new>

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

void SolidLoadedStreamingEntryCallback(bChunk* chunk,eStreamingEntry* streaming_entry,eStreamingPack* streaming_pack)
{
    if (chunk->ID!=CHUNK_SOLID)
    {
        EndianSwapChunkHeader(chunk);
        EndianSwapChunkHeadersRecursive(chunk+1,reinterpret_cast<bChunk*>(reinterpret_cast<unsigned char*>(chunk)+chunk->Size+8));
    }
    InternalLoaderSolidChunks(chunk,streaming_pack->SolidListHeader);
    NotifySolidLoader(streaming_pack->SolidListHeader);
}

void SolidUnloadedStreamingEntryCallback(bChunk* chunk,eStreamingEntry* streaming_entry,eStreamingPack* streaming_pack)
{
    const unsigned int hash = streaming_entry->NameHash;
    if (!eFindSolid(hash,0)) return;
    InternalUnloaderSolidChunks(chunk,streaming_pack->SolidListHeader);
}

void eLoadStreamingSolid(unsigned int* name_hash_table,int num_hashes,void (*callback)(unsigned int),unsigned int parameter,int memory_pool_num)
{
    StreamingSolidPackLoader.LoadStreamingEntry(name_hash_table,num_hashes,callback,parameter,memory_pool_num);
}

void eUnloadStreamingSolid(unsigned int* name_hash_table,int num_hashes) { StreamingSolidPackLoader.UnloadStreamingEntry(name_hash_table,num_hashes); }

void eWaitForStreamingSolidPackLoading(const char* filename)
{
    while (StreamingSolidPackLoader.IsLoading(filename)) { bThreadYield(8);ServiceResourceLoading(); }
}

int eIsStreamingSolidPackLoading(const char* filename) { return StreamingSolidPackLoader.IsLoading(filename); }

int eLoadStreamingSolidPack(const char* filename,void (*callback_function)(unsigned int),unsigned int callback_param,int memory_pool_num)
{
    return StreamingSolidPackLoader.CreateStreamingPack(filename,callback_function,callback_param,memory_pool_num)!=0;
}

int eUnloadStreamingSolidPack(const char* filename,void (*callback_func)(unsigned int),unsigned int callback_param)
{
    return StreamingSolidPackLoader.DeleteStreamingPack(filename);
}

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

void SolidUnloadingStreamingPack(eStreamingPack* streaming_pack) { InternalUnloaderSolidHeaderChunks(streaming_pack->HeaderChunks); }

#pragma bss_seg(push, ".bss$A28")
eStreamPackLoader StreamingSolidPackLoader(128,SolidLoadedStreamingEntryCallback,
    SolidUnloadedStreamingEntryCallback,SolidLoadingStreamingPackPhase1,
    SolidLoadingStreamingPackPhase2,SolidUnloadingStreamingPack);
#pragma bss_seg(pop)

void eSolid::GetBoundingBox(bVector3* minimum,bVector3* maximum)
{
    const float x0=AABBMinX,y0=AABBMinY,z0=AABBMinZ;
    const float x1=AABBMaxX,y1=AABBMaxY,z1=AABBMaxZ;
    minimum->x=x0;minimum->y=y0;minimum->z=z0;
    maximum->x=x1;maximum->y=y1;maximum->z=z1;
}

void eSolid::GetBoundingBox(bVector4* minimum,bVector4* maximum)
{
    const float x0=AABBMinX,y0=AABBMinY,z0=AABBMinZ;
    const float x1=AABBMaxX,y1=AABBMaxY,z1=AABBMaxZ;
    minimum->x=x0;minimum->y=y0;minimum->z=z0;minimum->w=1.0f;
    maximum->x=x1;maximum->y=y1;maximum->z=z1;maximum->w=1.0f;
}

void eSolid::ChangeName(const char* new_name)
{
    bStrCpy(Name,new_name);
    NameHash=bStringHash(new_name);
}

void eSolid::ReplaceLightMaterial(unsigned int old_name_hash,unsigned int new_name_hash)
{
    eLightMaterial* replacement=elGetLightMaterial(new_name_hash);
    if (!replacement) return;
    eLightMaterialEntry* entry=LightMaterialTable;
    int count=NumLightMaterials;
    for (;count>0;--count,++entry)
        if (entry->NameHash==old_name_hash) entry->LightMaterial=replacement;
}

void eSolid::ReplaceLightMaterial(unsigned int old_name_hash,eLightMaterial* new_light_material)
{
    if (!new_light_material) return;
    eLightMaterialEntry* entry=LightMaterialTable;
    int count=NumLightMaterials;
    for (;count>0;--count,++entry)
        if (entry->NameHash==old_name_hash) entry->LightMaterial=new_light_material;
}

void eSolid::FixTextureTable()
{
    if (ChunkMovementOffset) return;
    for (int i=0;i<NumTextureTableEntries;++i) {
        eTextureEntry* entry=pTextureTable+i;
        entry->pTextureInfo=GetTextureInfo(entry->NameHash,1,0);
    }
}

void eSolid::FixLightMaterialTable()
{
    eLightMaterialEntry* entry=LightMaterialTable;
    int count=NumLightMaterials;
    for (;count>0;--count,++entry)
        entry->LightMaterial=elGetLightMaterial(entry->NameHash);
}

bool eSolid::NotifyTextureLoading(TexturePack* texture_pack)
{
    bool changed=false;
    for (int i=0;i<NumTextureTableEntries;++i)
    {
        eTextureEntry* entry=pTextureTable+i;
        TextureInfo* textureInfo=entry->pTextureInfo;
        if (textureInfo==DefaultTextureInfo)
        {
            TextureInfo* loaded=texture_pack->GetLoadedTexture(entry->NameHash);
            if (loaded) { loaded->UsedFlag=1;textureInfo=loaded; }
        }
        if (textureInfo!=entry->pTextureInfo) { entry->pTextureInfo=textureInfo;changed=true; }
    }
    return changed;
}

#pragma optimize("y", off)
bool eSolid::NotifyTextureUnloading(TexturePack* texture_pack)
{
    bool changed=false;
    for (int i=0;i<NumTextureTableEntries;++i)
    {
        eTextureEntry* entry=pTextureTable+i;
        TextureInfo* textureInfo=entry->pTextureInfo;
        if (textureInfo->pTexturePack==texture_pack && !texture_pack->GetLoadedTexture(entry->NameHash))
        {
            TextureInfo* replacement=GetTextureInfo(entry->NameHash,0,0);
            if (replacement) textureInfo=replacement;
            else { textureInfo=DefaultTextureInfo;if (!textureInfo) bBreak(); }
        }
        if (textureInfo!=entry->pTextureInfo) { entry->pTextureInfo=textureInfo;changed=true; }
    }
    return changed;
}
#pragma optimize("", on)

void eSolid::NotifyTextureMoving(TexturePack* texture_pack)
{
    for (int i=0;i<NumTextureTableEntries;++i) {
        eTextureEntry* entry=pTextureTable+i;
        TextureInfo* texture=entry->pTextureInfo;
        if (texture->pTexturePack==texture_pack)
            entry->pTextureInfo=reinterpret_cast<TextureInfo*>(reinterpret_cast<unsigned char*>(texture)+ChunkMovementOffset);
    }
}

void eSolid::NotifyTextureMoving(TexturePack* texture_pack,TextureInfo* texture_info)
{
    for (int i=0;i<NumTextureTableEntries;++i) {
        eTextureEntry* entry=pTextureTable+i;
        if (entry->pTextureInfo==texture_info)
            entry->pTextureInfo=reinterpret_cast<TextureInfo*>(reinterpret_cast<unsigned char*>(texture_info)+ChunkMovementOffset);
    }
}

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

void eSolid::ApplyDamage(eDamageInfo* damage_info) { ApplyDamagePlat(damage_info); }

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
            TextureInfo* textureInfo=entry->pTextureInfo;
            if (textureInfo==DefaultTextureInfo)
            {
                bNode* head=&list_header->DefaultTextureList.HeadNode;
                bNode* node=head->Next;
                for (;node!=head;node=node->Next)
                    if (static_cast<eTextureEntry*>(static_cast<bPNode*>(node)->Object)->NameHash==textureInfo->NameHash) break;
                if (node==head) { list_header->DefaultTextureList.AddHead(entry);++list_header->NumDefaultTextures; }
            }
            else
            {
                bNode* head=&list_header->TexturePackList.HeadNode;
                bNode* node=head->Next;
                for (;node!=head;node=node->Next)
                    if (static_cast<bPNode*>(node)->Object==textureInfo->pTexturePack) break;
                if (node==head) { list_header->TexturePackList.AddHead(textureInfo->pTexturePack);++list_header->NumTexturePacks; }
            }
        }
    }
}
#pragma inline_depth()

eSolidIndexEntry* GetSolidIndexEntry(eSolidListHeader* list_header,unsigned int name_hash)
{
    if (!list_header) return 0;
    return static_cast<eSolidIndexEntry*>(ScanHashTableKey32(name_hash,list_header->SolidIndexEntryTable,list_header->NumSolids,0,8));
}

void eCloseSolids() {}

#pragma bss_seg(push, ".bss$X03")
bTList<eSolid> SolidList;
#pragma bss_seg(pop)
bTList<eSolid> InvalidSolidList;
#pragma bss_seg(push, ".bss$W24")
bTList<eSolidListHeader> SolidListHeaderList;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$A29")
eLoadedSolidStats LoadedSolidStats;
#pragma bss_seg(pop)
#pragma bss_seg(".bss$420")
LoadedTable SolidLoadedTable;
#pragma bss_seg()
extern bTList<eLightMaterial> LightMaterialList;
extern eLightMaterial* DefaultLightMaterial;

eSolidListHeader* InternalLoaderSolidHeaderChunks(bChunk* chunk)
{
    bChunk* child=chunk+1;
    unsigned char* end=reinterpret_cast<unsigned char*>(chunk+1)+chunk->Size;
    eSolidListHeader* header=0;
    for (;reinterpret_cast<unsigned char*>(child)<end;
         child=reinterpret_cast<bChunk*>(reinterpret_cast<unsigned char*>(child)+child->Size+8))
    {
        if (child->ID==CHUNK_SOLID_LIST_HEADER)
        {
            header=reinterpret_cast<eSolidListHeader*>(child+1);
            bNode* previous=SolidListHeaderList.HeadNode.Prev;
            previous->Next=header;SolidListHeaderList.HeadNode.Prev=header;
            header->Prev=previous;header->Next=&SolidListHeaderList.HeadNode;
            ++LoadedSolidStats.NumLoadedLists;
        }
        else if (child->ID==CHUNK_SOLID_INDEX) header->SolidIndexEntryTable=reinterpret_cast<eSolidIndexEntry*>(child+1);
        else if (child->ID==CHUNK_SOLID_STREAM_ENTRIES) header->SolidStreamEntryTable=reinterpret_cast<eStreamingEntry*>(child+1);
        else if (child->ID==CHUNK_SOLID_LIST_PLATFORM) eLoadSolidListPlatChunks(child);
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

eSolid* InternalLoaderSolidChunks(bChunk* chunk,eSolidListHeader* solid_list_header)
{
    if (chunk->ID!=CHUNK_SOLID) return 0;
    unsigned char* end=reinterpret_cast<unsigned char*>(chunk)+chunk->Size+8;
    eSolid* solid=0;
    int valid=1;
    for (bChunk* child=chunk+1;reinterpret_cast<unsigned char*>(child)<end;
         child=reinterpret_cast<bChunk*>(reinterpret_cast<unsigned char*>(child)+child->Size+8))
    {
        if (child->ID==CHUNK_SOLID_HEADER)
        {
            solid=reinterpret_cast<eSolid*>((reinterpret_cast<uintptr_t>(child)+23)&~uintptr_t(15));
            solid->ModelList.HeadNode.Next=solid->ModelList.HeadNode.Prev=&solid->ModelList.HeadNode;
        }
        else if (child->ID==CHUNK_SOLID_TEXTURES)
        {
            solid->pTextureTable=reinterpret_cast<eTextureEntry*>(child+1);
            if (!solid->EndianSwapped)
                for (int i=0;i<solid->NumTextureTableEntries;++i) bStringHash("DEFAULT");
        }
        else if (child->ID==CHUNK_SOLID_LIGHT_MATERIALS) solid->LightMaterialTable=reinterpret_cast<eLightMaterialEntry*>(child+1);
        else if (child->ID==CHUNK_NORMAL_SMOOTHER)
        {
            solid->NormalSmoother=reinterpret_cast<eNormalSmoother*>(child+1);
            LoadedSolidStats.TotalNormalSmootherBytes+=child->Size;
        }
        else if (child->ID==CHUNK_SMOOTH_VERTICES)
        {
            solid->NormalSmoother->SmoothVertexTable=reinterpret_cast<eSmoothVertex*>(child+1);
            solid->NormalSmoother->NumSmoothVertex=static_cast<short>(child->Size>>3);
            LoadedSolidStats.TotalNormalSmootherBytes+=child->Size;
        }
        else if (child->ID==CHUNK_SMOOTH_VERTICES_PLATFORM)
        {
            solid->NormalSmoother->SmoothVertexPlatTable=reinterpret_cast<eSmoothVertexPlat*>(child+1);
            solid->NormalSmoother->NumSmoothVertexPlat=static_cast<short>(child->Size/12u);
            LoadedSolidStats.TotalNormalSmootherBytes+=child->Size;
        }
        else if (child->ID==CHUNK_DAMAGE_VERTICES)
        {
            solid->DamageVertexTable=reinterpret_cast<eDamageVertex*>(child+1);
            LoadedSolidStats.TotalDamageBytes+=child->Size;
        }
        else if (child->ID==CHUNK_POSITION_MARKERS)
        {
            uintptr_t aligned=(reinterpret_cast<uintptr_t>(child)+23)&~uintptr_t(15);
            solid->PositionMarkerTable=reinterpret_cast<ePositionMarker*>(aligned);
            unsigned int bytes=child->Size+static_cast<unsigned int>(reinterpret_cast<uintptr_t>(child)+8-aligned);
            solid->NumPositionMarkerTableEntries=static_cast<signed char>(bytes/80u);
        }
        else if (child->ID==CHUNK_SOLID_PLATFORM && !solid->LoaderPlatChunks(child)) valid=0;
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
    if (!ChunkMovementOffset && !(solid->Flags&ESOLID_VERTEX_ANIMATION))
    {
        eSolid* duplicate=eFindSolid(solid->NameHash,0);
        if (duplicate)
        {
            solid->Flags|=ESOLID_DUPLICATE_NAME;duplicate->Flags|=ESOLID_DUPLICATE_NAME;
            if (!AllowDuplicateSolids) { solid->Flags|=ESOLID_DUPLICATE_NAME_ERROR;duplicate->Flags|=ESOLID_DUPLICATE_NAME_ERROR; }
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

eSolidListHeader* InternalUnloaderSolidHeaderChunks(bChunk* chunk)
{
    if (chunk->ID!=CHUNK_SOLID_LIST_INFO) return 0;
    unsigned char* end=reinterpret_cast<unsigned char*>(chunk)+chunk->Size+8;
    eSolidListHeader* header=0;
    for (bChunk* child=chunk+1;reinterpret_cast<unsigned char*>(child)<end;
         child=reinterpret_cast<bChunk*>(reinterpret_cast<unsigned char*>(child)+child->Size+8))
    {
        if (child->ID==CHUNK_SOLID_LIST_HEADER)
        {
            header=reinterpret_cast<eSolidListHeader*>(child+1);
            header->Prev->Next=header->Next;header->Next->Prev=header->Prev;
            EmptySolidTextureFixupInfo(header);
            --LoadedSolidStats.NumLoadedLists;
        }
        else if (child->ID==CHUNK_SOLID_LIST_PLATFORM) eUnloadSolidListPlatChunks(child);
    }
    return header;
}

void InternalUnloaderSolidChunks(bChunk* chunk,eSolidListHeader* solid_list_header)
{
    if (chunk->ID!=CHUNK_SOLID) return;
    unsigned char* end=reinterpret_cast<unsigned char*>(chunk)+chunk->Size+8;
    eSolid* solid=0;
    for (bChunk* child=chunk+1;reinterpret_cast<unsigned char*>(child)<end;
         child=reinterpret_cast<bChunk*>(reinterpret_cast<unsigned char*>(child)+child->Size+8))
    {
        if (child->ID==CHUNK_SOLID_HEADER) solid=reinterpret_cast<eSolid*>((reinterpret_cast<uintptr_t>(child)+23)&~uintptr_t(15));
        else if (child->ID==CHUNK_NORMAL_SMOOTHER || child->ID==CHUNK_SMOOTH_VERTICES || child->ID==CHUNK_SMOOTH_VERTICES_PLATFORM)
            LoadedSolidStats.TotalNormalSmootherBytes-=child->Size;
        else if (child->ID==CHUNK_DAMAGE_VERTICES) LoadedSolidStats.TotalDamageBytes-=child->Size;
        else if (child->ID==CHUNK_SOLID_PLATFORM) solid->UnloaderPlatChunks(child);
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

int LoaderSolidList(bChunk* chunk)
{
    if (chunk->ID!=CHUNK_SOLID_LIST) return 0;
    bChunk* child=chunk+1;
    unsigned char* end=reinterpret_cast<unsigned char*>(chunk+1)+chunk->Size;
    eSolidListHeader* header=0;
    for (;reinterpret_cast<unsigned char*>(child)<end;
         child=reinterpret_cast<bChunk*>(reinterpret_cast<unsigned char*>(child)+child->Size+8))
    {
        if (child->ID==CHUNK_SOLID_LIST_INFO)
        {
            if (header) NotifySolidLoader(header);
            header=InternalLoaderSolidHeaderChunks(child);
        }
        else if (child->ID==CHUNK_SOLID) InternalLoaderSolidChunks(child,header);
    }
    if (header) NotifySolidLoader(header);
    return 1;
}

int UnloaderSolidList(bChunk* chunk)
{
    if (chunk->ID!=CHUNK_SOLID_LIST) return 0;
    bChunk* child=chunk+1;
    unsigned char* end=reinterpret_cast<unsigned char*>(chunk+1)+chunk->Size;
    eSolidListHeader* header=0;
    for (;reinterpret_cast<unsigned char*>(child)<end;
         child=reinterpret_cast<bChunk*>(reinterpret_cast<unsigned char*>(child)+child->Size+8))
    {
        if (child->ID==CHUNK_SOLID_LIST_INFO) header=InternalUnloaderSolidHeaderChunks(child);
        else if (child->ID==CHUNK_SOLID) InternalUnloaderSolidChunks(child,header);
    }
    return 1;
}

void eSolidNotifyTextureMoving(TexturePack* texture_pack,TextureInfo* texture_info)
{
    for (bNode* listNode=SolidListHeaderList.HeadNode.Next;listNode!=&SolidListHeaderList.HeadNode;listNode=listNode->Next)
    {
        eSolidListHeader* header=static_cast<eSolidListHeader*>(listNode);
        if (header->NumTexturePacks==-1) RebuildSolidTextureFixupInfo(header);
        bNode* head=&header->TexturePackList.HeadNode;
        bNode* node=head->Next;
        for (;node!=head;node=node->Next) if (static_cast<bPNode*>(node)->Object==texture_pack) break;
        if (node==head) continue;
        for (int i=0;i<header->NumSolids;++i)
        {
            eSolid* solid=header->SolidIndexEntryTable[i].Solid;
            if (!solid) continue;
            for (int j=0;j<solid->NumTextureTableEntries;++j)
            {
                eTextureEntry* entry=solid->pTextureTable+j;
                if (texture_info)
                {
                    if (entry->pTextureInfo==texture_info)
                        entry->pTextureInfo=reinterpret_cast<TextureInfo*>(reinterpret_cast<unsigned char*>(texture_info)+ChunkMovementOffset);
                }
                else if (entry->pTextureInfo->pTexturePack==texture_pack)
                    entry->pTextureInfo=reinterpret_cast<TextureInfo*>(reinterpret_cast<unsigned char*>(entry->pTextureInfo)+ChunkMovementOffset);
            }
        }
    }
}

void eSolidNotifyTextureLoading(TexturePack* texture_pack,TextureInfo* texture_info,bool loading)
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
                    TextureInfo* loaded=texture_pack->GetLoadedTexture(entry->NameHash);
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
                for (;node!=head;node=node->Next) if (static_cast<bPNode*>(node)->Object==texture_pack) break;
                if (node==head) { header->TexturePackList.AddHead(texture_pack);++header->NumTexturePacks; }
                for (int i=0;i<header->NumSolids;++i)
                {
                    eSolid* solid=header->SolidIndexEntryTable[i].Solid;
                    if (solid) solid->NotifyTextureLoading(texture_pack);
                }
            }
        }
    }
    else if (ChunkMovementOffset) eSolidNotifyTextureMoving(texture_pack,texture_info);
    else
    {
        for (bNode* listNode=SolidListHeaderList.HeadNode.Next;listNode!=&SolidListHeaderList.HeadNode;listNode=listNode->Next)
        {
            eSolidListHeader* header=static_cast<eSolidListHeader*>(listNode);
            if (header->NumTexturePacks==-1) RebuildSolidTextureFixupInfo(header);
            bNode* head=&header->TexturePackList.HeadNode;
            bNode* node=head->Next;
            for (;node!=head;node=node->Next) if (static_cast<bPNode*>(node)->Object==texture_pack) break;
            if (node==head) continue;
            bool changed=false;
            for (int i=0;i<header->NumSolids;++i)
            {
                eSolid* solid=header->SolidIndexEntryTable[i].Solid;
                if (solid && solid->NotifyTextureUnloading(texture_pack)) changed=true;
            }
            if (changed) RebuildSolidTextureFixupInfo(header);
        }
    }
}

void PrintSolidListHeaders()
{
    for (bNode* listNode=SolidListHeaderList.HeadNode.Next;listNode!=&SolidListHeaderList.HeadNode;listNode=listNode->Next) {}
}

void eInitSolids()
{
    LoadedSolidStats.NumLoadedLists=0;LoadedSolidStats.NumLoadedSolids=0;
    LoadedSolidStats.TotalSolidsByteSize=0;LoadedSolidStats.TotalNormalSmootherBytes=0;LoadedSolidStats.TotalDamageBytes=0;
    memset(QueuedLoadingTables,0,1024);
    eStreamingPackSlotPool=bNewSlotPool(68,64,"eStreamingPackSlotPool",0);
}

#pragma bss_seg(push, ".bss$W25")
float TotalFindSolidTime;
#pragma bss_seg(pop)

eSolid* eFindSolid(unsigned int name_hash,eSolidListHeader* solid_list_header)
{
    if (!SolidLoadedTable.Counts[name_hash&SOLID_LOADED_TABLE_INDEX_MASK]) return 0;
    unsigned int start=bGetTicker();eSolid* found=0;
    if (solid_list_header)
    {
        eSolidIndexEntry* entry=static_cast<eSolidIndexEntry*>(ScanHashTableKey32(name_hash,solid_list_header->SolidIndexEntryTable,solid_list_header->NumSolids,0,8));
        if (entry) found=entry->Solid;
    }
    else
    {
        bNode* head=&SolidListHeaderList.HeadNode;
        for (bNode* listNode=head->Next;listNode!=head;listNode=listNode->Next)
        {
            eSolidListHeader* current=static_cast<eSolidListHeader*>(listNode);
            eSolidIndexEntry* entry=current?static_cast<eSolidIndexEntry*>(ScanHashTableKey32(name_hash,current->SolidIndexEntryTable,current->NumSolids,0,8)):0;
            if (entry && entry->Solid)
            {
                found=entry->Solid;listNode->Remove();
                bNode* first=head->Next;head->Next=listNode;first->Prev=listNode;listNode->Prev=head;listNode->Next=first;
                break;
            }
        }
    }
    TotalFindSolidTime+=bGetTickerDifference(start,bGetTicker());
    return found;
}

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

    ::operator delete[](smooth_vertex_index_table);
    ::operator delete[](smooth_vertex_table);
    return 1;
}

bChunkLoader bChunkLoaderSolidList(CHUNK_SOLID_LIST, LoaderSolidList, UnloaderSolidList);
