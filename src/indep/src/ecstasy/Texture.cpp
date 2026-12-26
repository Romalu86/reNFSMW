#include "../Identifiers/GraphicsValues.hpp"
#include "../Identifiers/MediaLimits.hpp"
#include "../Identifiers/RenderingFlags.hpp"
#include "../Identifiers/Gameplay.hpp"
#include "../Identifiers/Graphics.hpp"
#include "../Identifiers/Resources.hpp"
#include <cstring>
#include "Texture.hpp"
#include "bware.hpp"
#include "../misc/ResourceLoader.hpp"
#include "../misc/bFile.hpp"
#include <stddef.h>
#include <new>

#pragma bss_seg(".bss$168")
SlotPool* TexturePackSlotPool;
#pragma bss_seg()

#pragma bss_seg(push, ".bss$W22")
bTList<TexturePack> TexturePackList;
#pragma bss_seg(pop)
bTList<TextureAnimPack> TextureAnimPackList;
#pragma bss_seg(push, ".bss$W23")
bTList<TextureVRAMDataHeader> TextureVRAMDataHeaderList;
#pragma bss_seg(pop)
#pragma data_seg(push, ".data$511")
int DuplicateTextureWarningEnabled=1;
#pragma data_seg(pop)
TexturePack* PrevLoadedTexturePack;
#pragma bss_seg(push, ".bss$714")
TextureInfo* DefaultTextureInfo;
#pragma bss_seg(pop)
#pragma bss_seg(".bss$180")
LoadedTable TextureLoadedTable;
#pragma bss_seg()
#pragma bss_seg(".bss$478")
TextureInfo* TextureInfoCache[256];
#pragma bss_seg()
#pragma bss_seg(".bss$147")
unsigned int TextureInfoCacheSafety[256];
#pragma bss_seg()

TexturePack::TexturePack(TexturePackHeader* pack_header,int num_textures,const char* pack_name,const char* filename)
{
    if (!pack_name && pack_header) pack_name=reinterpret_cast<const char*>(pack_header)+4;
    if (!filename && pack_header) filename=reinterpret_cast<const char*>(pack_header)+TEXTURE_PACK_OFFSET_FILENAME;
    if (!pack_name) pack_name="<null>";
    if (!filename) filename="<null>";
    Name=bAllocateSharedString(pack_name);Filename=bAllocateSharedString(filename);
    pPackHeader=pack_header;NameHash=bStringHash(Name);NumTextures=num_textures;TextureDataSize=0;
    bNode* tail=TexturePackList.HeadNode.Prev;
    tail->Next=this;TexturePackList.HeadNode.Prev=this;Prev=tail;Next=&TexturePackList.HeadNode;
}

TexturePack::~TexturePack()
{
    bNode::Remove();
    bFreeSharedString(Name);bFreeSharedString(Filename);
}

TextureIndexEntry* TexturePack::GetTextureIndexEntry(unsigned int name_hash)
{
    if (!pPackHeader || !pPackHeader->TextureIndexEntryTable) return 0;
    return static_cast<TextureIndexEntry*>(ScanHashTableKey32(name_hash,pPackHeader->TextureIndexEntryTable,NumTextures,0,8));
}

TextureInfo* TexturePack::GetTexture(unsigned int name_hash)
{
    if (!pPackHeader || !pPackHeader->TextureIndexEntryTable) return 0;
    TextureIndexEntry* entry=static_cast<TextureIndexEntry*>(ScanHashTableKey32(name_hash,pPackHeader->TextureIndexEntryTable,NumTextures,0,8));
    return entry?entry->pTextureInfo:0;
}

TextureInfo* TexturePack::GetNthTexture(int count)
{
    return count<NumTextures?pPackHeader->TextureIndexEntryTable[count].pTextureInfo:0;
}

void TexturePack::PrintNameHashes(unsigned int* name_hash_table,int num_hashes,const char* caption)
{
    int column=1;
    for (int i=0;i<num_hashes;++i) if (--column==0) column=1;
}

TextureInfo* TexturePack::GetLoadedTexture(unsigned int name_hash)
{
    if (!TextureLoadedTable.Counts[name_hash&TEXTURE_LOADED_TABLE_INDEX_MASK] || !pPackHeader || !pPackHeader->TextureIndexEntryTable) return 0;
    TextureIndexEntry* entry=static_cast<TextureIndexEntry*>(ScanHashTableKey32(name_hash,pPackHeader->TextureIndexEntryTable,NumTextures,0,8));
    TextureInfo* textureInfo=entry?entry->pTextureInfo:0;
    return textureInfo && textureInfo->ImageData && (!textureInfo->PaletteSize || textureInfo->PaletteData)?textureInfo:0;
}

void TexturePack::AttachTextureInfo(TextureInfo* texture_info,TextureInfoPlatInfo* plat_info,TextureIndexEntry* index_entry)
{
    if (!index_entry && pPackHeader && pPackHeader->TextureIndexEntryTable)
        index_entry=static_cast<TextureIndexEntry*>(ScanHashTableKey32(texture_info->NameHash,pPackHeader->TextureIndexEntryTable,NumTextures,0,8));
    if (index_entry)
    {
        index_entry->pTextureInfo=texture_info;
        unsigned int hash=texture_info->NameHash;
        ++TextureLoadedTable.NumLoaded;
        unsigned char* referenceCount=&TextureLoadedTable.Counts[hash&TEXTURE_LOADED_TABLE_INDEX_MASK];
        ++*referenceCount;
    }
    if (texture_info->ImageParentHash)
    {
        TextureIndexEntry* parent=0;
        if (pPackHeader && pPackHeader->TextureIndexEntryTable)
            parent=static_cast<TextureIndexEntry*>(ScanHashTableKey32(texture_info->ImageParentHash,pPackHeader->TextureIndexEntryTable,NumTextures,0,8));
        texture_info->pImageParent=parent?parent->pTextureInfo:0;
    }
    else texture_info->pImageParent=texture_info;
    texture_info->pTexturePack=this;texture_info->ImageData=0;texture_info->PaletteData=0;texture_info->SetPlatInfo(plat_info);
    if (texture_info->NameHash==TEXTURE_KEY_DEFAULTALPHA) {
        eDirtyTextures=1;
        DefaultTextureInfo=texture_info;
    } else eDirtyTextures=1;
}

void TexturePack::UnattachTextureInfo(TextureInfo* texture_info,TextureInfoPlatInfo* plat_info,TextureIndexEntry* index_entry)
{
    if (!index_entry && pPackHeader && pPackHeader->TextureIndexEntryTable)
        index_entry=static_cast<TextureIndexEntry*>(ScanHashTableKey32(texture_info->NameHash,pPackHeader->TextureIndexEntryTable,NumTextures,0,8));
    if (index_entry)
    {
        index_entry->pTextureInfo=0;
        unsigned int hash=texture_info->NameHash;
        --TextureLoadedTable.NumLoaded;
        unsigned char* referenceCount=&TextureLoadedTable.Counts[hash&TEXTURE_LOADED_TABLE_INDEX_MASK];
        --*referenceCount;
    }
    if (texture_info==DefaultTextureInfo) DefaultTextureInfo=0;
}

void TexturePack::AttachTextureTable(TextureInfo* texture_info_table,TextureInfoPlatInfo* plat_info_table,int num_texture_info)
{
    for (int i=0;i<num_texture_info;++i)
        AttachTextureInfo(texture_info_table+i,reinterpret_cast<TextureInfoPlatInfo*>(
            reinterpret_cast<unsigned char*>(plat_info_table)+i*32),pPackHeader->TextureIndexEntryTable+i);
}

void TexturePack::UnattachTextureTable(TextureInfo* texture_info_table,TextureInfoPlatInfo* plat_info_table,int num_texture_info)
{
    for (int i=0;i<num_texture_info;++i)
    {
        TextureIndexEntry* entry=pPackHeader->TextureIndexEntryTable+i;
        if (!entry && pPackHeader && pPackHeader->TextureIndexEntryTable)
            entry=static_cast<TextureIndexEntry*>(ScanHashTableKey32(texture_info_table[i].NameHash,pPackHeader->TextureIndexEntryTable,NumTextures,0,8));
        if (entry)
        {
            entry->pTextureInfo=0;
            unsigned int hash=texture_info_table[i].NameHash;
            --TextureLoadedTable.NumLoaded;
            unsigned char* referenceCount=&TextureLoadedTable.Counts[hash&TEXTURE_LOADED_TABLE_INDEX_MASK];
            --*referenceCount;
        }
        if (texture_info_table+i==DefaultTextureInfo) DefaultTextureInfo=0;
    }
}

void TexturePack::AssignTextureData(char* texture_data,int begin_pos,int num_bytes)
{
    int changed=0;TextureInfo* single=0;
    const int end=static_cast<int>(static_cast<unsigned int>(begin_pos)+static_cast<unsigned int>(num_bytes));
    for (int i=0;i<NumTextures;++i)
    {
        TextureInfo* textureInfo=pPackHeader->TextureIndexEntryTable[i].pTextureInfo;
        if (!textureInfo) continue;
        bool assigned=false;
        if (textureInfo->ImageSize && textureInfo->ImagePlacement>=begin_pos && textureInfo->ImagePlacement<end)
        {
            textureInfo->ImageData=texture_data+textureInfo->ImagePlacement-begin_pos;assigned=true;
        }
        if (textureInfo->PaletteSize && textureInfo->PalettePlacement>=begin_pos && textureInfo->PalettePlacement<end)
        {
            textureInfo->PaletteData=texture_data+textureInfo->PalettePlacement-begin_pos;assigned=true;
        }
        if (assigned && textureInfo->ImageData) { textureInfo->Init();++changed;single=textureInfo; }
    }
    eSolidNotifyTextureLoading(this,changed==1?single:0,true);
    FEngFontNotifyTextureLoading(this,true);eDirtyTextures=1;
}

void TexturePack::UnAssignTextureData(int begin_pos,int num_bytes)
{
    int changed=0;TextureInfo* single=0;
    const int end=static_cast<int>(static_cast<unsigned int>(begin_pos)+static_cast<unsigned int>(num_bytes));
    for (int i=0;i<NumTextures;++i)
    {
        TextureInfo* textureInfo=pPackHeader->TextureIndexEntryTable[i].pTextureInfo;
        if (!textureInfo) continue;
        bool removed=false;
        if (textureInfo->ImageSize && textureInfo->ImagePlacement>=begin_pos && textureInfo->ImagePlacement<end)
        {
            textureInfo->ImageData=0;removed=true;
        }
        if (textureInfo->PaletteSize && textureInfo->PalettePlacement>=begin_pos && textureInfo->PalettePlacement<end)
        {
            textureInfo->PaletteData=0;removed=true;
        }
        if (removed && !textureInfo->ImageData)
        {
            textureInfo->Close();TextureInfoCache[textureInfo->NameHash&255]=0;
            if (textureInfo->NameHash>=WORLD_VISUAL_KEY_DUMMY_SKIN1 && textureInfo->NameHash<=WORLD_VISUAL_KEY_DUMMY_SKIN4) FlushFromSkinCompositeCache(textureInfo->NameHash);
            ++changed;single=textureInfo;
        }
    }
    eSolidNotifyTextureLoading(this,changed==1?single:0,false);
    FEngFontNotifyTextureLoading(this,false);eDirtyTextures=1;
}

void TextureLoadedStreamingEntryCallback(bChunk* chunk,eStreamingEntry* streaming_entry,eStreamingPack* streaming_pack)
{
    char* end=reinterpret_cast<char*>(chunk)+streaming_entry->UncompressedSize;
    TextureInfo* textureInfo=reinterpret_cast<TextureInfo*>(end-TEXTURE_INFO_TRAILER_BYTES);
    TexturePack* texturePack=streaming_pack->pTexturePackHeader->pTexturePack;
    texturePack->AttachTextureInfo(textureInfo,reinterpret_cast<TextureInfoPlatInfo*>(end-TEXTURE_PLATFORM_INFO_BYTES),0);
    int bytes=textureInfo->PalettePlacement==-1?textureInfo->ImageSize:textureInfo->PalettePlacement+textureInfo->PaletteSize-textureInfo->ImagePlacement;
    texturePack->AssignTextureData(reinterpret_cast<char*>(chunk),textureInfo->ImagePlacement,bytes);
}

void TextureUnloadedStreamingEntryCallback(bChunk* chunk,eStreamingEntry* streaming_entry,eStreamingPack* streaming_pack)
{
    TextureInfo* textureInfo=reinterpret_cast<TextureInfo*>(reinterpret_cast<char*>(chunk)+streaming_entry->UncompressedSize-TEXTURE_INFO_TRAILER_BYTES);
    TexturePack* texturePack=streaming_pack->pTexturePackHeader->pTexturePack;
    int offset=textureInfo->ImagePlacement;
    int bytes=textureInfo->PalettePlacement==-1?textureInfo->ImageSize:textureInfo->PalettePlacement+textureInfo->PaletteSize-offset;
    eFixupReplacementTexturesAfterUnloading(textureInfo);texturePack->UnAssignTextureData(offset,bytes);
    TextureIndexEntry* index=0;
    if (texturePack->pPackHeader && texturePack->pPackHeader->TextureIndexEntryTable)
        index=static_cast<TextureIndexEntry*>(ScanHashTableKey32(textureInfo->NameHash,texturePack->pPackHeader->TextureIndexEntryTable,texturePack->NumTextures,0,8));
    if (index)
    {
        index->pTextureInfo=0;--TextureLoadedTable.NumLoaded;--TextureLoadedTable.Counts[textureInfo->NameHash&TEXTURE_LOADED_TABLE_INDEX_MASK];
    }
    if (textureInfo==DefaultTextureInfo) DefaultTextureInfo=0;
}

#pragma optimize("s", on)
TextureInfo* GetTextureInfo(unsigned int name_hash,int return_default_texture_if_not_found,int include_unloaded_textures)
{
    if (name_hash)
    {
        TextureInfo* cached=TextureInfoCache[name_hash&255];
        if (cached && cached->NameHash==name_hash) return cached;
        for (bNode* listNode=TexturePackList.HeadNode.Next;listNode!=&TexturePackList.HeadNode;listNode=listNode->Next)
        {
            if (!TextureLoadedTable.Counts[name_hash&TEXTURE_LOADED_TABLE_INDEX_MASK]) break;
            TexturePack* pack=static_cast<TexturePack*>(listNode);
            TextureInfo* info=0;
            if (include_unloaded_textures)
            {
                if (pack->pPackHeader && pack->pPackHeader->TextureIndexEntryTable)
                {
                    TextureIndexEntry* entry=static_cast<TextureIndexEntry*>(ScanHashTableKey32(name_hash,pack->pPackHeader->TextureIndexEntryTable,pack->NumTextures,0,8));
                    if (entry) info=entry->pTextureInfo;
                }
            }
            else info=pack->GetLoadedTexture(name_hash);
            if (info)
            {
                listNode->Prev->Next=listNode->Next;listNode->Next->Prev=listNode->Prev;
                listNode->Next=TexturePackList.HeadNode.Next;TexturePackList.HeadNode.Next=listNode;
                listNode->Next->Prev=listNode;listNode->Prev=&TexturePackList.HeadNode;
                info->UsedFlag=1;TextureInfoCache[info->NameHash&255]=info;TextureInfoCacheSafety[info->NameHash&255]=info->NameHash;
                return info;
            }
        }
        TextureInfo* info=eGetRenderTargetTextureInfo(static_cast<int>(name_hash));
        if (info) return info;
        for (unsigned int i=0;i<numOtherTex;++i)
            if (OtherEcstacyTextures_name_hash[i]==name_hash) { info=OtherEcstacyTextures[i];break; }
        if (info) return info;
    }
    if (return_default_texture_if_not_found)
    {
        if (DefaultTextureInfo) return DefaultTextureInfo;
        bBreak();
    }
    return 0;
}
#pragma optimize("", on)

TextureInfo* FixupTextureInfo(TextureInfo* texture_info,unsigned int name_hash,TexturePack* texture_pack,bool loading)
{
    if (loading)
    {
        if (texture_info==DefaultTextureInfo)
        {
            TextureInfo* found=texture_pack->GetLoadedTexture(name_hash);
            if (found) { found->UsedFlag=1;return found; }
        }
    }
    else if (texture_info->pTexturePack==texture_pack && !texture_pack->GetLoadedTexture(name_hash))
    {
        TextureInfo* found=GetTextureInfo(name_hash,0,0);
        if (found) return found;
        found=DefaultTextureInfo;
        if (!found) bBreak();
        return found;
    }
    return texture_info;
}

TextureInfo* FixupTextureInfoNull(TextureInfo* texture_info,unsigned int name_hash,TexturePack* texture_pack,bool loading)
{
    if (loading)
    {
        if (!texture_info)
        {
            TextureInfo* found=texture_pack->GetLoadedTexture(name_hash);
            if (found) { found->UsedFlag=1;return found; }
        }
    }
    else if (texture_info && texture_info->pTexturePack==texture_pack && !texture_pack->GetLoadedTexture(name_hash)) return GetTextureInfo(name_hash,0,0);
    return texture_info;
}

void eLoadStreamingTexture(unsigned int* name_hash_table,int num_hashes,void (*callback)(unsigned int),unsigned int parameter,int memory_pool_num)
{
    StreamingTexturePackLoader.LoadStreamingEntry(name_hash_table,num_hashes,callback,parameter,memory_pool_num);
}

void eUnloadStreamingTexture(unsigned int* name_hash_table,int num_hashes) { StreamingTexturePackLoader.UnloadStreamingEntry(name_hash_table,num_hashes); }

void eWaitForStreamingTexturePackLoading(const char* filename)
{
    while (StreamingTexturePackLoader.IsLoading(filename)) { bThreadYield(8);ServiceResourceLoading(); }
}

void eUnloadAllStreamingTextures(const char* filename) { StreamingTexturePackLoader.UnloadAllStreamingEntries(filename); }

int eIsStreamingTexturePackLoading(const char* filename) { return StreamingTexturePackLoader.IsLoading(filename); }

int eIsStreamingTexturePackLoaded(const char* filename) { return StreamingTexturePackLoader.GetLoadedStreamingPack(filename)!=0; }

int eLoadStreamingTexturePack(const char* filename,void (*callback_function)(unsigned int),unsigned int callback_param,int memory_pool_num)
{
    return StreamingTexturePackLoader.CreateStreamingPack(filename,callback_function,callback_param,memory_pool_num)!=0;
}

int eUnloadStreamingTexturePack(const char* filename)
{
    return StreamingTexturePackLoader.DeleteStreamingPack(filename);
}

#pragma optimize("s", on)
#pragma inline_depth(1)
void TextureLoadingStreamingPackPhase1(eStreamingPackHeaderLoadingInfoPhase1* loading_info)
{
    bChunk* first=loading_info->TempHeaderChunks;EndianSwapChunkHeader(first);
    bChunk* next=first+1;EndianSwapChunkHeader(next);
    next=reinterpret_cast<bChunk*>(reinterpret_cast<unsigned char*>(next)+next->Size+8);EndianSwapChunkHeader(next);
    loading_info->NextLoadPosition=static_cast<int>(reinterpret_cast<unsigned char*>(next)-reinterpret_cast<unsigned char*>(first));
    loading_info->NextLoadAmount=next->Size+16;
}
#pragma inline_depth()
#pragma optimize("", on)

void TextureLoadingStreamingPackPhase2(eStreamingPackHeaderLoadingInfoPhase2* loading_info)
{
    bChunk* chunk=loading_info->HeaderChunks;
    if (!loading_info->HeaderChunksMemCopied) EndianSwapChunkHeader(chunk);
    EndianSwapChunkHeadersRecursive(chunk+1,reinterpret_cast<bChunk*>(reinterpret_cast<unsigned char*>(chunk)+chunk->Size+8));
    TexturePackHeader* header=InternalLoadTexturePackHeaderChunks(chunk);
    loading_info->StreamingEntryTable=header->TextureStreamEntryTable;
    loading_info->StreamingEntryNumEntries=header->pTexturePack->NumTextures;
    loading_info->pTexturePackHeader=header;
}

void TextureUnloadingStreamingPack(eStreamingPack* streaming_pack) { InternalUnloadTexturePackHeaderChunks(streaming_pack->HeaderChunks); }

#pragma bss_seg(push, ".bss$A27")
eStreamPackLoader StreamingTexturePackLoader(128,TextureLoadedStreamingEntryCallback,
    TextureUnloadedStreamingEntryCallback,TextureLoadingStreamingPackPhase1,
    TextureLoadingStreamingPackPhase2,TextureUnloadingStreamingPack);
#pragma bss_seg(pop)

void eInitTextures() { TexturePackSlotPool=bNewSlotPool(32,128,"TexturePackSlotPool",0); }

void eCloseTextures() { bDeleteSlotPool(TexturePackSlotPool);TexturePackSlotPool=0; }

void SetDuplicateTextureWarning(int enabled) { DuplicateTextureWarningEnabled=enabled; }

TexturePack* FindTexturePack(unsigned int filename_hash)
{
    for (bNode* listNode=TexturePackList.HeadNode.Next;listNode!=&TexturePackList.HeadNode;listNode=listNode->Next)
    {
        TexturePack* pack=static_cast<TexturePack*>(listNode);
        if (pack->pPackHeader->FilenameHash==filename_hash) return pack;
    }
    return 0;
}

TextureVRAMDataHeader* FindVRAMData(unsigned int filename_hash)
{
    for (bNode* listNode=TextureVRAMDataHeaderList.HeadNode.Next;listNode!=&TextureVRAMDataHeaderList.HeadNode;listNode=listNode->Next)
    {
        TextureVRAMDataHeader* header=static_cast<TextureVRAMDataHeader*>(listNode);
        if (header->FilenameHash==filename_hash) return header;
    }
    return 0;
}

void InternalLoadVRAMDataChunks(bChunk* chunk)
{
    bChunk* first=chunk+1;
    bChunk* second=reinterpret_cast<bChunk*>(reinterpret_cast<char*>(first+1)+first->Size);
    TextureVRAMDataHeader* header=reinterpret_cast<TextureVRAMDataHeader*>(first+1);
    bChunk* dataChunk=second->GetNext();
    if (!header->EndianSwapped) header->EndianSwapped=1;
    header->VRAMDataChunk=dataChunk;
    bNode* tail=TextureVRAMDataHeaderList.HeadNode.Prev;
    tail->Next=header;TextureVRAMDataHeaderList.HeadNode.Prev=header;header->Prev=tail;header->Next=&TextureVRAMDataHeaderList.HeadNode;
}

TexturePackHeader* InternalLoadTexturePackHeaderChunks(bChunk* chunks)
{
    bChunk* end=reinterpret_cast<bChunk*>(reinterpret_cast<char*>(chunks+1)+chunks->Size);
    TexturePackHeader* header=0;TextureInfo* info=0;TextureInfoPlatInfo* plat=0;
    unsigned int numIndices=0,numInfo=0,numPlat=0;
    for (bChunk* chunk=chunks+1;chunk!=end;chunk=reinterpret_cast<bChunk*>(reinterpret_cast<char*>(chunk+1)+chunk->Size))
    {
        switch (chunk->ID)
        {
        case CHUNK_TEXTURE_PACK_HEADER: header=reinterpret_cast<TexturePackHeader*>(chunk+1);break;
        case CHUNK_TEXTURE_INDEX:
            header->TextureIndexEntryTable=reinterpret_cast<TextureIndexEntry*>(chunk+1);numIndices=chunk->Size/8;break;
        case CHUNK_TEXTURE_STREAM_ENTRIES: header->TextureStreamEntryTable=reinterpret_cast<eStreamingEntry*>(chunk+1);break;
        case CHUNK_TEXTURE_INFO: info=reinterpret_cast<TextureInfo*>(chunk+1);numInfo=chunk->Size/TEXTURE_INFO_BYTES;break;
        case CHUNK_TEXTURE_PLATFORM_INFO: plat=reinterpret_cast<TextureInfoPlatInfo*>(chunk+1);numPlat=chunk->Size/TEXTURE_PLATFORM_INFO_BYTES;break;
        }
    }
    header->EndianSwapped=1;
    if (numInfo!=numPlat) return 0;
    TexturePack* pack=static_cast<TexturePack*>(bMalloc(TexturePackSlotPool));
    if (pack)
    {

        const char* name=reinterpret_cast<const char*>(header)+4;
        const char* filename=reinterpret_cast<const char*>(header)+TEXTURE_PACK_OFFSET_FILENAME;
        if (!name) name="<null>";
        if (!filename) filename="<null>";
        pack->Name=bAllocateSharedString(name);pack->Filename=bAllocateSharedString(filename);
        pack->pPackHeader=header;pack->NameHash=bStringHash(pack->Name);pack->NumTextures=static_cast<int>(numIndices);pack->TextureDataSize=0;
        bNode* tail=TexturePackList.HeadNode.Prev;
        tail->Next=pack;TexturePackList.HeadNode.Prev=pack;pack->Prev=tail;pack->Next=&TexturePackList.HeadNode;
    }
    header->pTexturePack=pack;
    if (info) pack->AttachTextureTable(info,plat,static_cast<int>(numInfo));
    return header;
}

#pragma optimize("y", off)
void InternalUnloadTexturePackHeaderChunks(bChunk* chunks)
{
    bChunk* end=reinterpret_cast<bChunk*>(reinterpret_cast<char*>(chunks+1)+chunks->Size);
    TexturePackHeader* header=0;TextureInfo* info=0;TextureInfoPlatInfo* plat=0;unsigned int number=0;
    for (bChunk* chunk=chunks+1;chunk!=end;chunk=reinterpret_cast<bChunk*>(reinterpret_cast<char*>(chunk+1)+chunk->Size))
    {
        switch (chunk->ID)
        {
        case CHUNK_TEXTURE_PACK_HEADER: header=reinterpret_cast<TexturePackHeader*>(chunk+1);break;
        case CHUNK_TEXTURE_INFO: info=reinterpret_cast<TextureInfo*>(chunk+1);number=chunk->Size/TEXTURE_INFO_BYTES;break;
        case CHUNK_TEXTURE_PLATFORM_INFO: plat=reinterpret_cast<TextureInfoPlatInfo*>(chunk+1);break;
        }
    }
    TexturePack* pack=header->pTexturePack;
    pack->UnAssignTextureData(0,pack->TextureDataSize);
    if (info) header->pTexturePack->UnattachTextureTable(info,plat,static_cast<int>(number));
    pack=header->pTexturePack;
    if (pack) { pack->~TexturePack();bFree(TexturePackSlotPool,pack); }
    header->pTexturePack=0;
}
#pragma optimize("", on)

TextureAnimPack::TextureAnimPack(TexturePack* parent_texture_pack,TextureAnim* texture_anim_table,TextureAnimEntry* texture_anim_entry_table,int num_anims,int num_anim_entries)
{
    ParentTexturePack=parent_texture_pack;TextureAnimTable=texture_anim_table;TextureAnimEntryTable=texture_anim_entry_table;NumTextureAnims=num_anims;NumTextureAnimEntries=num_anim_entries;
    for (int i=0;i<num_anims;++i)
    {
        TextureAnimTable[i].TextureAnimTable=texture_anim_entry_table;texture_anim_entry_table+=TextureAnimTable[i].NumFrames;
    }
    bNode* tail=TextureAnimPackList.HeadNode.Prev;
    tail->Next=this;TextureAnimPackList.HeadNode.Prev=this;Prev=tail;Next=&TextureAnimPackList.HeadNode;
}

TextureAnimPack::~TextureAnimPack()
{
    for (int i=0;i<NumTextureAnims;++i)
        for (int j=0;j<TextureAnimTable[i].NumFrames;++j)
        {
            TextureAnimEntry* entry=TextureAnimTable[i].TextureAnimTable+j;
            if (entry->pTextureInfo) entry->pTextureInfo->ReleaseAnimData(entry->pPlatAnimData);
        }
    Prev->Next=Next;Next->Prev=Prev;
}

#pragma optimize("s", on)
void TextureAnimPack::InitAnims()
{
    for (int i=0;i<NumTextureAnims;++i)
    {
        TextureAnim* anim=TextureAnimTable+i;int valid=1;
        for (int j=0;j<anim->NumFrames;++j)
        {
            TextureAnimEntry* entry=anim->TextureAnimTable+j;
            TextureInfo* textureInfo=0;
            if (TextureLoadedTable.Counts[entry->NameHash&TEXTURE_LOADED_TABLE_INDEX_MASK] && ParentTexturePack->pPackHeader && ParentTexturePack->pPackHeader->TextureIndexEntryTable)
            {
                TextureIndexEntry* index=static_cast<TextureIndexEntry*>(ScanHashTableKey32(entry->NameHash,ParentTexturePack->pPackHeader->TextureIndexEntryTable,ParentTexturePack->NumTextures,0,8));
                if (index && index->pTextureInfo && index->pTextureInfo->ImageData && (!index->pTextureInfo->PaletteSize || index->pTextureInfo->PaletteData)) textureInfo=index->pTextureInfo;
            }
            entry->pTextureInfo=textureInfo;
            if (textureInfo) entry->pPlatAnimData=textureInfo->CreateAnimData();
            else { entry->pPlatAnimData=0;valid=0; }
        }
        anim->Valid=valid;anim->CurrentFrame=0;
    }
}
#pragma optimize("", on)

TextureAnim* GetTextureAnim(unsigned int name_hash)
{
    for (bNode* listNode=TextureAnimPackList.HeadNode.Next;listNode!=&TextureAnimPackList.HeadNode;listNode=listNode->Next)
    {
        TextureAnimPack* pack=static_cast<TextureAnimPack*>(listNode);
        for (int i=0;i<pack->NumTextureAnims;++i) if (pack->TextureAnimTable[i].NameHash==name_hash) return pack->TextureAnimTable+i;
    }
    return 0;
}

#pragma optimize("y", off)
int LoaderTexturePack(bChunk* chunks)
{
    if (chunks->ID==CHUNK_TEXTURE_PACK_NATIVE)
    {
        bChunk* end=reinterpret_cast<bChunk*>(reinterpret_cast<char*>(chunks+1)+chunks->Size);
        TexturePackHeader* header=0;
        for (bChunk* chunk=chunks+1;chunk!=end;chunk=reinterpret_cast<bChunk*>(reinterpret_cast<char*>(chunk+1)+chunk->Size))
        {
            if (chunk->ID==CHUNK_TEXTURE_PACK_INFO)
            {
                header=InternalLoadTexturePackHeaderChunks(chunk);PrevLoadedTexturePack=header->pTexturePack;
            }
            else if (chunk->ID==CHUNK_TEXTURE_PACK_DATA)
            {

                bChunk* first=chunk+1;
                bChunk* second=reinterpret_cast<bChunk*>(reinterpret_cast<char*>(first+1)+first->Size);
                TextureVRAMDataHeader* vram=reinterpret_cast<TextureVRAMDataHeader*>(first+1);
                if (!vram->EndianSwapped) vram->EndianSwapped=1;
                vram->VRAMDataChunk=reinterpret_cast<bChunk*>(reinterpret_cast<char*>(second+1)+second->Size);
                bNode* tail=TextureVRAMDataHeaderList.HeadNode.Prev;
                tail->Next=vram;TextureVRAMDataHeaderList.HeadNode.Prev=vram;vram->Prev=tail;vram->Next=&TextureVRAMDataHeaderList.HeadNode;
            }
        }
        for (bNode* listNode=TextureVRAMDataHeaderList.HeadNode.Next;listNode!=&TextureVRAMDataHeaderList.HeadNode;listNode=listNode->Next)
        {
            TextureVRAMDataHeader* vram=static_cast<TextureVRAMDataHeader*>(listNode);
            if (vram->FilenameHash==header->FilenameHash)
            {
                TexturePack* pack=header->pTexturePack;bChunk* dataChunk=vram->VRAMDataChunk;
                char* data=reinterpret_cast<char*>((reinterpret_cast<uintptr_t>(dataChunk)+TEXTURE_CHUNK_PAYLOAD_ALIGNMENT_BIAS)&~static_cast<uintptr_t>(TEXTURE_CHUNK_PAYLOAD_ALIGNMENT_MASK));
                int size=static_cast<int>(reinterpret_cast<char*>(dataChunk+1)+dataChunk->Size-data);
                pack->AssignTextureData(data,0,size);pack->TextureDataSize=size;
                vram->Prev->Next=vram->Next;vram->Next->Prev=vram->Prev;break;
            }
        }
        return 1;
    }
    if (chunks->ID==CHUNK_TEXTURE_PACK_DATA) { InternalLoadVRAMDataChunks(chunks);return 1; }
    if (chunks->ID==CHUNK_TEXTURE_ANIMATIONS)
    {
        bChunk* first=chunks+1;
        bChunk* second=reinterpret_cast<bChunk*>(reinterpret_cast<char*>(first+1)+first->Size);
        bChunk* third=reinterpret_cast<bChunk*>(reinterpret_cast<char*>(second+1)+second->Size);
        TextureAnimPackHeader* header=reinterpret_cast<TextureAnimPackHeader*>(first+1);
        if (header->Version==1)
        {
            void* memory=bMalloc(TexturePackSlotPool);
            TextureAnimPack* pack=memory?::new (memory) TextureAnimPack(PrevLoadedTexturePack,reinterpret_cast<TextureAnim*>(second+1),reinterpret_cast<TextureAnimEntry*>(third+1),static_cast<int>(second->Size/TEXTURE_ANIMATION_BYTES),static_cast<int>(third->Size/TEXTURE_ANIMATION_ENTRY_BYTES)):0;
            header->pTextureAnimPack=pack;pack->InitAnims();header->EndianSwapped=1;
        }
        else { header->pTextureAnimPack=0;header->EndianSwapped=1; }
        return 1;
    }
    return 0;
}
#pragma optimize("", on)

int UnloaderTexturePack(bChunk* chunks)
{
    if (chunks->ID==CHUNK_TEXTURE_PACK_NATIVE)
    {
        bChunk* chunk=chunks+1;
        bChunk* end=reinterpret_cast<bChunk*>(reinterpret_cast<char*>(chunks+1)+chunks->Size);
        for (;chunk!=end;chunk=reinterpret_cast<bChunk*>(reinterpret_cast<char*>(chunk+1)+chunk->Size))
            if (chunk->ID==CHUNK_TEXTURE_PACK_INFO) { InternalUnloadTexturePackHeaderChunks(chunk);PrevLoadedTexturePack=0; }
        return 1;
    }
    if (chunks->ID==CHUNK_TEXTURE_PACK_DATA) return 1;
    if (chunks->ID==CHUNK_TEXTURE_ANIMATIONS)
    {
        TextureAnimPackHeader* header=reinterpret_cast<TextureAnimPackHeader*>(chunks+2);
        if (header->Version==1 && header->pTextureAnimPack)
        {
            TextureAnimPack* pack=header->pTextureAnimPack;pack->~TextureAnimPack();bFree(TexturePackSlotPool,pack);
        }
        return 1;
    }
    return 0;
}

#pragma optimize("s", on)
#pragma inline_depth(1)
void TextureInfo::Setup(const char* name,void* image_data,int image_width,int image_height,int comp_type,void* palette_data,int num_palette_entries,int alpha_usage,int alpha_blend,int alpha_sort)
{
    unsigned int shiftWidth=0,shiftHeight=0;
    if (image_width>1) do { ++shiftWidth; } while (static_cast<int>(1u<<(shiftWidth&31))<image_width);
    if (image_height>1) do { ++shiftHeight; } while (static_cast<int>(1u<<(shiftHeight&31))<image_height);
    unsigned int size=0;
    switch (comp_type)
    {
    case 4:case 33:case 34:case 36: size=(static_cast<unsigned int>(image_width)-1)&1;size*=image_height;break;
    case 8:case 128:case 129: size=static_cast<unsigned int>(image_width)*image_height;break;
    case 16:case 17:case 18:case 19: size=static_cast<unsigned int>(image_width)*image_height*2;break;
    case 24: size=static_cast<unsigned int>(image_width)*image_height*3;break;
    case 32: size=static_cast<unsigned int>(image_width)*image_height*4;break;
    }
    std::memcpy(DebugName,name,sizeof(DebugName));
    DebugName[23]=0;NameHash=bStringHash(name);
    ImageCompressionType=static_cast<unsigned char>(comp_type);Width=static_cast<unsigned short>(image_width);Height=static_cast<unsigned short>(image_height);
    NumPaletteEntries=static_cast<unsigned short>(num_palette_entries);ShiftWidth=static_cast<unsigned char>(shiftWidth);ShiftHeight=static_cast<unsigned char>(shiftHeight);
    BaseImageSize=ImageSize=static_cast<int>(size);ImagePlacement=0;PalettePlacement=0;PaletteSize=0;PaletteCompressionType=0;
    ApplyAlphaSorting=0;RenderingOrder=0;TilableUV=0;Flags=0;ScrollType=0;OffsetS=0;OffsetT=0;ScaleS=256;ScaleT=256;
    AlphaUsageType=static_cast<unsigned char>(alpha_usage);AlphaBlendType=static_cast<unsigned char>(alpha_blend);NumMipMapLevels=1;
    pTexturePack=0;pImageParent=this;ImageData=image_data;PaletteData=palette_data;ReferenceCount=1;
}
#pragma inline_depth()
#pragma optimize("", on)

float TextureInfo::GetScroll(float time,float speed,int scroll_type,float time_step)
{
    if (!scroll_type) return 0.0f;
    if (scroll_type==2) time=static_cast<float>(static_cast<int>(time/time_step));
    const float value=time*speed;
    return value-static_cast<int>(value);
}

void TextureInfo::Print() {}

void MaybePrintUnusedTextures() {}

void eDestroyTextureInfo(TextureInfo* texture_info)
{
    if (texture_info->PlatInfo) ::operator delete(texture_info->PlatInfo);
    ::operator delete(texture_info);
}

#include "../misc/GameFlow.hpp"
#include "../misc/Timer.hpp"

void UpdateTextureAnimations()
{
    if (!TheGameFlowManager.IsInFrontend() && WorldTimeElapsed == 0.0f) return;
    float world_time=WorldTimeFrames*(1.0f/60.0f);
    float real_time=RealTimeFrames*(1.0f/60.0f);
    for (bNode* listNode=TextureAnimPackList.HeadNode.Next;listNode!=&TextureAnimPackList.HeadNode;listNode=listNode->Next)
    {
        TextureAnimPack* pack=static_cast<TextureAnimPack*>(listNode);
        const int numAnimations = pack->NumTextureAnims;
        TextureAnim* animations = pack->TextureAnimTable;
        for (int i = 0; i < numAnimations; ++i)
        {
            TextureAnim& anim = animations[i];
            if (!anim.Valid) continue;
            float time=anim.TimeBase==1?real_time:world_time;
            const int numFrames = anim.NumFrames;
            const int frame = static_cast<int>(static_cast<long long>(anim.FramesPerSecond * time)) % numFrames;
            if (frame==anim.CurrentFrame) continue;
            anim.CurrentFrame=frame;
            TextureAnimEntry* entries=anim.TextureAnimTable;
            for (int j = 0; j < numFrames; ++j)
                entries[j].pTextureInfo->SetAnimData(entries[(j + frame) % numFrames].pPlatAnimData);
        }
    }
}

TextureInfo* GetNthTextureInfo(int texture_number)
{
    bNode* head=&TexturePackList.HeadNode;
    for (bNode* listNode=head->Next;listNode!=head;listNode=listNode->Next)
    {
        TexturePack* pack=static_cast<TexturePack*>(listNode);
        if (texture_number<pack->NumTextures) return pack->GetNthTexture(texture_number);
        texture_number-=pack->NumTextures;
    }
    return 0;
}

int ChangeTextureName(unsigned int name_hash,const char* new_name)
{
    TextureInfo* texture_info=GetTextureInfo(name_hash,0,1);
    if (!texture_info) return 0;
    std::memcpy(texture_info->DebugName, new_name, 24);
    texture_info->NameHash=bStringHash(texture_info->DebugName);
    return 1;
}

int SwapTextureName(unsigned int name_hash1,unsigned int name_hash2)
{
    TextureInfo* textureInfo=GetTextureInfo(name_hash1,0,1);
    TextureInfo* second=GetTextureInfo(name_hash2,0,1);
    if (!textureInfo || !second) return 0;
    char saved[24];
    for (int i=0;i<24;++i) saved[i]=textureInfo->DebugName[i];
    for (int i=0;i<24;++i) textureInfo->DebugName[i]=second->DebugName[i];
    textureInfo->NameHash=bStringHash(textureInfo->DebugName);
    for (int i=0;i<24;++i) second->DebugName[i]=saved[i];
    second->NameHash=bStringHash(second->DebugName);
    return 1;
}

#pragma inline_depth(0)
void eLoadStreamingTexture(unsigned int name_hash,void (*callback)(unsigned int),unsigned int param0,int memory_pool_num)
{
    eLoadStreamingTexture(&name_hash,1,callback,param0,memory_pool_num);
}
#pragma inline_depth()

#pragma inline_depth(0)
void eUnloadStreamingTexture(unsigned int name_hash)
{
    eUnloadStreamingTexture(&name_hash,1);
}
#pragma inline_depth()

void PcCacheTextureInfo(TextureInfo* info)
{
    unsigned int index = info->NameHash & 255u;
    TextureInfoCache[index] = info;
    TextureInfoCacheSafety[index] = info->NameHash;
}
void PcClearTextureInfoCacheEntry(unsigned int hash)
{
    TextureInfoCache[hash & 255u] = 0;
}
TextureInfo* PcGetTextureInfoCacheEntry(unsigned int hash)
{
    TextureInfo* textureInfo = TextureInfoCache[hash & 255u];
    if (textureInfo && textureInfo->NameHash == hash) return textureInfo;
    return 0;
}

float TextureInfo::GetScrollTimeStep()
{
    return static_cast<float>(static_cast<float>(ScrollTimeStep) * 0.00390625f);
}

float TextureInfo::GetScrollSpeedS()
{
    return static_cast<float>(static_cast<float>(ScrollSpeedS) * 0.0009765625f);
}

float TextureInfo::GetScrollSpeedT()
{
    return static_cast<float>(static_cast<float>(ScrollSpeedT) * 0.0009765625f);
}

float TextureInfo::GetOffsetS()
{
    return static_cast<float>(static_cast<float>(OffsetS) * 0.0009765625f);
}

float TextureInfo::GetOffsetT()
{
    return static_cast<float>(static_cast<float>(OffsetT) * 0.0009765625f);
}

#pragma inline_depth(0)
float TextureInfo::GetScrollS(float time)
{
    const short step_value = ScrollTimeStep;
    const int type = static_cast<signed char>(ScrollType);
    const short speed_value = ScrollSpeedS;
    const float step = static_cast<float>(static_cast<float>(step_value) * 0.00390625f);
    const float speed = static_cast<float>(static_cast<float>(speed_value) * 0.0009765625f);
    return GetScroll(time, speed, type, step);
}
#pragma inline_depth()

#pragma inline_depth(0)
float TextureInfo::GetScrollT(float time)
{
    const short step_value = ScrollTimeStep;
    const int type = static_cast<signed char>(ScrollType);
    const short speed_value = ScrollSpeedT;
    const float step = static_cast<float>(static_cast<float>(step_value) * 0.00390625f);
    const float speed = static_cast<float>(static_cast<float>(speed_value) * 0.0009765625f);
    return GetScroll(time, speed, type, step);
}
#pragma inline_depth()

bool TextureInfo::PcHasFlagBitOne()
{
    return (Flags & 2) != 0;
}

bChunkLoader bChunkLoaderTexturePackList(CHUNK_TEXTURE_PACK, LoaderTexturePack, UnloaderTexturePack);
bChunkLoader bChunkLoaderVramDataChunks(CHUNK_TEXTURE_PACK_DATA_UINT, LoaderTexturePack, UnloaderTexturePack);
bChunkLoader bChunkLoaderTextureAnimPack(CHUNK_TEXTURE_ANIMATIONS_UINT, LoaderTexturePack, UnloaderTexturePack);
