#include <cstring>
#include "Texture.hpp"
#include "bware.hpp"
#include "../misc/ResourceLoader.hpp"
#include "../misc/bFile.hpp"
#include <stddef.h>
#include <new>

#pragma bss_seg(".bss$168")
SlotPool* TexturePackSlotPool; // Original PS2 global; PC zero-initialized pointer at 00916044.
#pragma bss_seg()

// Original singleton/list family: native initialization886240/60/80 and
// reverse destruction88E3B0/C0/420. Keep these before the streaming loader,
// whose original callback owner is initialized after all three lists.
#pragma bss_seg(push, ".bss$W22")
bTList<TexturePack> TexturePackList;                     //009173F8,8bytes.
#pragma bss_seg(pop)
bTList<TextureAnimPack> TextureAnimPackList;             //0091C160,8bytes.
#pragma bss_seg(push, ".bss$W23")
bTList<TextureVRAMDataHeader> TextureVRAMDataHeaderList; //0091C178,8bytes.
#pragma bss_seg(pop)
#pragma data_seg(push, ".data$511")
int DuplicateTextureWarningEnabled=1;                  //008F2928.
#pragma data_seg(pop)
TexturePack* PrevLoadedTexturePack;                    //00916048,BSS0.
#pragma bss_seg(push, ".bss$714")
TextureInfo* DefaultTextureInfo;                       //00916040,BSS0.
#pragma bss_seg(pop)
#pragma bss_seg(".bss$180")
LoadedTable TextureLoadedTable;                        //0091A0D8,0x2004.
#pragma bss_seg()
#pragma bss_seg(".bss$478")
TextureInfo* TextureInfoCache[256];                     //00915198..00915598.
#pragma bss_seg()
#pragma bss_seg(".bss$147")
unsigned int TextureInfoCacheSafety[256];               //00915598..00915998.
#pragma bss_seg()
static_assert(sizeof(TexturePackList)==8 && sizeof(TextureAnimPackList)==8 &&
    sizeof(TextureVRAMDataHeaderList)==8,"Native two-pointer list sentinels");

static_assert(sizeof(TexturePack)==32,"PC texture pack allocation");
static_assert(sizeof(TexturePackHeader)==124,"PC texture pack header extent");
static_assert(offsetof(TexturePack,NumTextures)==24,"PC texture count");
static_assert(sizeof(TextureInfo)==0x7C,"PC texture-info table stride");
static_assert(sizeof(TextureIndexEntry)==8,"PC texture index stride");
static_assert(sizeof(LoadedTable)==0x2004,"PC loaded-texture count table");
static_assert(offsetof(TextureInfo,NameHash)==0x24,"PC texture name hash");
static_assert(offsetof(TextureInfo,pTexturePack)==0x68,"PC texture pack pointer");
static_assert(offsetof(TextureInfo,ImageData)==0x70,"PC image data pointer");

// PC 00502C80..00502D09. PS2 __11TexturePackP17TexturePackHeaderiPCcT3.
TexturePack::TexturePack(TexturePackHeader* pack_header,int num_textures,const char* pack_name,const char* filename)
{
    if (!pack_name && pack_header) pack_name=reinterpret_cast<const char*>(pack_header)+4;
    if (!filename && pack_header) filename=reinterpret_cast<const char*>(pack_header)+0x20;
    if (!pack_name) pack_name="<null>";
    if (!filename) filename="<null>";
    Name=bAllocateSharedString(pack_name);Filename=bAllocateSharedString(filename);
    pPackHeader=pack_header;NameHash=bStringHash(Name);NumTextures=num_textures;TextureDataSize=0;
    bNode* tail=TexturePackList.HeadNode.Prev;
    tail->Next=this;TexturePackList.HeadNode.Prev=this;Prev=tail;Next=&TexturePackList.HeadNode;
}

// PC 00502D10..00502D34. PS2 _$_11TexturePack.
TexturePack::~TexturePack()
{
    bNode::Remove();
    bFreeSharedString(Name);bFreeSharedString(Filename);
}

// PC 004FCFC0..004FCFEC. PS2 GetTextureIndexEntry__11TexturePackUi.
TextureIndexEntry* TexturePack::GetTextureIndexEntry(unsigned int name_hash)
{
    if (!pPackHeader || !pPackHeader->TextureIndexEntryTable) return 0;
    return static_cast<TextureIndexEntry*>(ScanHashTableKey32(name_hash,pPackHeader->TextureIndexEntryTable,NumTextures,0,8));
}

// PC 004FCFF0..004FD023. PS2 GetTexture__11TexturePackUi.
TextureInfo* TexturePack::GetTexture(unsigned int name_hash)
{
    if (!pPackHeader || !pPackHeader->TextureIndexEntryTable) return 0;
    TextureIndexEntry* entry=static_cast<TextureIndexEntry*>(ScanHashTableKey32(name_hash,pPackHeader->TextureIndexEntryTable,NumTextures,0,8));
    return entry?entry->pTextureInfo:0;
}

// PC 004FD030..004FD04B. PS2 GetNthTexture__11TexturePacki.
TextureInfo* TexturePack::GetNthTexture(int count)
{
    return count<NumTextures?pPackHeader->TextureIndexEntryTable[count].pTextureInfo:0;
}

// PC 004FD050..004FD06E. PS2 PrintNameHashes__11TexturePackPUiiPCc.
void TexturePack::PrintNameHashes(unsigned int*,int number,const char*)
{
    int column=1;
    for (int i=0;i<number;++i) if (--column==0) column=1;
}

// PC 00502E80..00502EDC. PS2 GetLoadedTexture__11TexturePackUi.
TextureInfo* TexturePack::GetLoadedTexture(unsigned int name_hash)
{
    if (!TextureLoadedTable.Counts[name_hash&0x1FFF] || !pPackHeader || !pPackHeader->TextureIndexEntryTable) return 0;
    TextureIndexEntry* entry=static_cast<TextureIndexEntry*>(ScanHashTableKey32(name_hash,pPackHeader->TextureIndexEntryTable,NumTextures,0,8));
    TextureInfo* info=entry?entry->pTextureInfo:0;
    return info && info->ImageData && (!info->PaletteSize || info->PaletteData)?info:0;
}

// PC 00502D40..00502E0E. PS2 AttachTextureInfo__11TexturePackP11TextureInfoP19TextureInfoPlatInfoP17TextureIndexEntry.
void TexturePack::AttachTextureInfo(TextureInfo* texture_info,TextureInfoPlatInfo* plat_info,TextureIndexEntry* index_entry)
{
    if (!index_entry && pPackHeader && pPackHeader->TextureIndexEntryTable)
        index_entry=static_cast<TextureIndexEntry*>(ScanHashTableKey32(texture_info->NameHash,pPackHeader->TextureIndexEntryTable,NumTextures,0,8));
    if (index_entry)
    {
        index_entry->pTextureInfo=texture_info;
        unsigned int hash=texture_info->NameHash;
        ++TextureLoadedTable.NumLoaded;
        unsigned char* p=&TextureLoadedTable.Counts[hash&0x1FFF];
        ++*p;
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
    if (texture_info->NameHash==0x66994F4A) {
        eDirtyTextures=1;
        DefaultTextureInfo=texture_info;
    } else eDirtyTextures=1;
}

// PC 00502E10..00502E7D. PS2 UnattachTextureInfo__11TexturePackP11TextureInfoP19TextureInfoPlatInfoP17TextureIndexEntry.
void TexturePack::UnattachTextureInfo(TextureInfo* info,TextureInfoPlatInfo*,TextureIndexEntry* entry)
{
    if (!entry && pPackHeader && pPackHeader->TextureIndexEntryTable)
        entry=static_cast<TextureIndexEntry*>(ScanHashTableKey32(info->NameHash,pPackHeader->TextureIndexEntryTable,NumTextures,0,8));
    if (entry)
    {
        entry->pTextureInfo=0;
        unsigned int hash=info->NameHash;
        --TextureLoadedTable.NumLoaded;
        unsigned char* p=&TextureLoadedTable.Counts[hash&0x1FFF];
        --*p;
    }
    if (info==DefaultTextureInfo) DefaultTextureInfo=0;
}

// PC 00506090..005060D9. PS2 AttachTextureTable__11TexturePackP11TextureInfoP19TextureInfoPlatInfoi.
void TexturePack::AttachTextureTable(TextureInfo* info,TextureInfoPlatInfo* plat,int number)
{
    for (int i=0;i<number;++i)
        AttachTextureInfo(info+i,reinterpret_cast<TextureInfoPlatInfo*>(
            reinterpret_cast<unsigned char*>(plat)+i*32),pPackHeader->TextureIndexEntryTable+i);
}

// PC 005060E0..0050616F. PS2 UnattachTextureTable__11TexturePackP11TextureInfoP19TextureInfoPlatInfoi.
void TexturePack::UnattachTextureTable(TextureInfo* info,TextureInfoPlatInfo*,int number)
{
    for (int i=0;i<number;++i)
    {
        TextureIndexEntry* entry=pPackHeader->TextureIndexEntryTable+i;
        if (!entry && pPackHeader && pPackHeader->TextureIndexEntryTable)
            entry=static_cast<TextureIndexEntry*>(ScanHashTableKey32(info[i].NameHash,pPackHeader->TextureIndexEntryTable,NumTextures,0,8));
        if (entry)
        {
            entry->pTextureInfo=0;
            unsigned int hash=info[i].NameHash;
            --TextureLoadedTable.NumLoaded;
            unsigned char* p=&TextureLoadedTable.Counts[hash&0x1FFF];
            --*p;
        }
        if (info+i==DefaultTextureInfo) DefaultTextureInfo=0;
    }
}

// PC 004FCDB0..004FCE93. PS2 AssignTextureData__11TexturePackPcii.
void TexturePack::AssignTextureData(char* data,int offset,int size)
{
    int changed=0;TextureInfo* single=0;
    const int end=static_cast<int>(static_cast<unsigned int>(offset)+static_cast<unsigned int>(size));
    for (int i=0;i<NumTextures;++i)
    {
        TextureInfo* info=pPackHeader->TextureIndexEntryTable[i].pTextureInfo;
        if (!info) continue;
        bool assigned=false;
        if (info->ImageSize && info->ImagePlacement>=offset && info->ImagePlacement<end)
        {
            info->ImageData=data+info->ImagePlacement-offset;assigned=true;
        }
        if (info->PaletteSize && info->PalettePlacement>=offset && info->PalettePlacement<end)
        {
            info->PaletteData=data+info->PalettePlacement-offset;assigned=true;
        }
        if (assigned && info->ImageData) { info->Init();++changed;single=info; }
    }
    eSolidNotifyTextureLoading(this,changed==1?single:0,true);
    FEngFontNotifyTextureLoading(this,true);eDirtyTextures=1;
}

// PC 004FCEA0..004FCFB9. PS2 UnAssignTextureData__11TexturePackii.
void TexturePack::UnAssignTextureData(int offset,int size)
{
    int changed=0;TextureInfo* single=0;
    const int end=static_cast<int>(static_cast<unsigned int>(offset)+static_cast<unsigned int>(size));
    for (int i=0;i<NumTextures;++i)
    {
        TextureInfo* info=pPackHeader->TextureIndexEntryTable[i].pTextureInfo;
        if (!info) continue;
        bool removed=false;
        if (info->ImageSize && info->ImagePlacement>=offset && info->ImagePlacement<end)
        {
            info->ImageData=0;removed=true;
        }
        if (info->PaletteSize && info->PalettePlacement>=offset && info->PalettePlacement<end)
        {
            info->PaletteData=0;removed=true;
        }
        if (removed && !info->ImageData)
        {
            info->Close();TextureInfoCache[info->NameHash&255]=0;
            if (info->NameHash>=0x530B82B0 && info->NameHash<=0x530B82B3) FlushFromSkinCompositeCache(info->NameHash);
            ++changed;single=info;
        }
    }
    eSolidNotifyTextureLoading(this,changed==1?single:0,false);
    FEngFontNotifyTextureLoading(this,false);eDirtyTextures=1;
}

// PC 00503240..005032A3. PS2 TextureLoadedStreamingEntryCallback__FP6bChunkP15eStreamingEntryP14eStreamingPack.
void TextureLoadedStreamingEntryCallback(bChunk* chunk,eStreamingEntry* streaming_entry,eStreamingPack* streaming_pack)
{
    char* end=reinterpret_cast<char*>(chunk)+streaming_entry->UncompressedSize;
    TextureInfo* info=reinterpret_cast<TextureInfo*>(end-0x9C);
    TexturePack* texturePack=streaming_pack->pTexturePackHeader->pTexturePack;
    texturePack->AttachTextureInfo(info,reinterpret_cast<TextureInfoPlatInfo*>(end-0x20),0);
    int bytes=info->PalettePlacement==-1?info->ImageSize:info->PalettePlacement+info->PaletteSize-info->ImagePlacement;
    texturePack->AssignTextureData(reinterpret_cast<char*>(chunk),info->ImagePlacement,bytes);
}

// PC 005032B0..00503356. PS2 TextureUnloadedStreamingEntryCallback__FP6bChunkP15eStreamingEntryP14eStreamingPack.
void TextureUnloadedStreamingEntryCallback(bChunk* chunk,eStreamingEntry* streaming_entry,eStreamingPack* streaming_pack)
{
    TextureInfo* info=reinterpret_cast<TextureInfo*>(reinterpret_cast<char*>(chunk)+streaming_entry->UncompressedSize-0x9C);
    TexturePack* texturePack=streaming_pack->pTexturePackHeader->pTexturePack;
    int offset=info->ImagePlacement;
    int bytes=info->PalettePlacement==-1?info->ImageSize:info->PalettePlacement+info->PaletteSize-offset;
    eFixupReplacementTexturesAfterUnloading(info);texturePack->UnAssignTextureData(offset,bytes);
    TextureIndexEntry* index=0;
    if (texturePack->pPackHeader && texturePack->pPackHeader->TextureIndexEntryTable)
        index=static_cast<TextureIndexEntry*>(ScanHashTableKey32(info->NameHash,texturePack->pPackHeader->TextureIndexEntryTable,texturePack->NumTextures,0,8));
    if (index)
    {
        index->pTextureInfo=0;--TextureLoadedTable.NumLoaded;--TextureLoadedTable.Counts[info->NameHash&0x1FFF];
    }
    if (info==DefaultTextureInfo) DefaultTextureInfo=0;
}

// PC 00503400..0050352F. PS2 GetTextureInfo__FUiii.
#pragma optimize("s", on)
TextureInfo* GetTextureInfo(unsigned int hash,int defaultIfMissing,int allowUnloaded)
{
    if (hash)
    {
        TextureInfo* cached=TextureInfoCache[hash&255];
        if (cached && cached->NameHash==hash) return cached;
        for (bNode* node=TexturePackList.HeadNode.Next;node!=&TexturePackList.HeadNode;node=node->Next)
        {
            if (!TextureLoadedTable.Counts[hash&0x1FFF]) break;
            TexturePack* pack=static_cast<TexturePack*>(node);
            TextureInfo* info=0;
            if (allowUnloaded)
            {
                if (pack->pPackHeader && pack->pPackHeader->TextureIndexEntryTable)
                {
                    TextureIndexEntry* entry=static_cast<TextureIndexEntry*>(ScanHashTableKey32(hash,pack->pPackHeader->TextureIndexEntryTable,pack->NumTextures,0,8));
                    if (entry) info=entry->pTextureInfo;
                }
            }
            else info=pack->GetLoadedTexture(hash);
            if (info)
            {
                node->Prev->Next=node->Next;node->Next->Prev=node->Prev;
                node->Next=TexturePackList.HeadNode.Next;TexturePackList.HeadNode.Next=node;
                node->Next->Prev=node;node->Prev=&TexturePackList.HeadNode;
                info->UsedFlag=1;TextureInfoCache[info->NameHash&255]=info;TextureInfoCacheSafety[info->NameHash&255]=info->NameHash;
                return info;
            }
        }
        TextureInfo* info=eGetRenderTargetTextureInfo(static_cast<int>(hash));
        if (info) return info;
        for (unsigned int i=0;i<numOtherTex;++i)
            if (OtherEcstacyTextures_name_hash[i]==hash) { info=OtherEcstacyTextures[i];break; }
        if (info) return info;
    }
    if (defaultIfMissing)
    {
        if (DefaultTextureInfo) return DefaultTextureInfo;
        bBreak();
    }
    return 0;
}
#pragma optimize("", on)

// PC 00503530..0050359E. PS2 FixupTextureInfo__FP11TextureInfoUiP11TexturePackb.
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

// PC 005035A0..005035F9. PS2 FixupTextureInfoNull__FP11TextureInfoUiP11TexturePackb.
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

// PC 00508B10..00508B34. PS2 eLoadStreamingTexture__FPUiiPFUi_vUii.
void eLoadStreamingTexture(unsigned int* hashes,int number,void (*callback)(unsigned int),unsigned int parameter,int pool)
{
    StreamingTexturePackLoader.LoadStreamingEntry(hashes,number,callback,parameter,pool);
}

// PC 00503360..00503375. PS2 eUnloadStreamingTexture__FPUii.
void eUnloadStreamingTexture(unsigned int* hashes,int number) { StreamingTexturePackLoader.UnloadStreamingEntry(hashes,number); }

// PC 00503380..005033B4. PS2 eWaitForStreamingTexturePackLoading__FPCc.
void eWaitForStreamingTexturePackLoading(const char* filename)
{
    while (StreamingTexturePackLoader.IsLoading(filename)) { bThreadYield(8);ServiceResourceLoading(); }
}

// PC 005033C0..005033D0. PS2 eUnloadAllStreamingTextures__FPCc.
void eUnloadAllStreamingTextures(const char* filename) { StreamingTexturePackLoader.UnloadAllStreamingEntries(filename); }

// PC 005033D0..005033E0. PS2 eIsStreamingTexturePackLoading__FPCc.
int eIsStreamingTexturePackLoading(const char* filename) { return StreamingTexturePackLoader.IsLoading(filename); }

// PC 005033E0..005033F6. PS2 eIsStreamingTexturePackLoaded__FPCc.
int eIsStreamingTexturePackLoaded(const char* filename) { return StreamingTexturePackLoader.GetLoadedStreamingPack(filename)!=0; }

// PC 00507DC0..00507DE5. PS2 eLoadStreamingTexturePack__FPCcPFUi_vUii.
int eLoadStreamingTexturePack(const char* filename,void (*callback)(unsigned int),unsigned int parameter,int pool)
{
    return StreamingTexturePackLoader.CreateStreamingPack(filename,callback,parameter,pool)!=0;
}

// PC 00507E40..00507E50. The PC calls pass only the pack name.
int eUnloadStreamingTexturePack(const char* filename)
{
    return StreamingTexturePackLoader.DeleteStreamingPack(filename);
}

// PC 004FD280..004FD2BB. PS2 TextureLoadingStreamingPackPhase1__FP37eStreamingPackHeaderLoadingInfoPhase1.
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

// PC 00507DF0..00507E38. PS2 TextureLoadingStreamingPackPhase2__FP37eStreamingPackHeaderLoadingInfoPhase2.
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

// PC 00507E50..00507E60. PS2 TextureUnloadingStreamingPack__FP14eStreamingPack.
void TextureUnloadingStreamingPack(eStreamingPack* pack) { InternalUnloadTexturePackHeaderChunks(pack->HeaderChunks); }

// Native0091A098; original initializer886300 and destructor registration
//88E3D0 use this complete56-byte loader and these exact callbacks.
#pragma bss_seg(push, ".bss$A27")
eStreamPackLoader StreamingTexturePackLoader(128,TextureLoadedStreamingEntryCallback,
    TextureUnloadedStreamingEntryCallback,TextureLoadingStreamingPackPhase1,
    TextureLoadingStreamingPackPhase2,TextureUnloadingStreamingPack);
#pragma bss_seg(pop)

// PC 004FCD00..004FCD1C. PS2 eInitTextures__Fv.
void eInitTextures() { TexturePackSlotPool=bNewSlotPool(32,128,"TexturePackSlotPool",0); }

// PC 004FCD20..004FCD39. PS2 eCloseTextures__Fv.
void eCloseTextures() { bDeleteSlotPool(TexturePackSlotPool);TexturePackSlotPool=0; }

// PC 004FCDA0..004FCDAA. PS2 SetDuplicateTextureWarning__Fi.
void SetDuplicateTextureWarning(int enabled) { DuplicateTextureWarningEnabled=enabled; }

// PC 00502BE0..00502C04. PS2 FindTexturePack__FUi.
TexturePack* FindTexturePack(unsigned int filename_hash)
{
    for (bNode* node=TexturePackList.HeadNode.Next;node!=&TexturePackList.HeadNode;node=node->Next)
    {
        TexturePack* pack=static_cast<TexturePack*>(node);
        if (pack->pPackHeader->FilenameHash==filename_hash) return pack;
    }
    return 0;
}

// PC 00502C10..00502C31. PS2 FindVRAMData__FUi.
TextureVRAMDataHeader* FindVRAMData(unsigned int filename_hash)
{
    for (bNode* node=TextureVRAMDataHeaderList.HeadNode.Next;node!=&TextureVRAMDataHeaderList.HeadNode;node=node->Next)
    {
        TextureVRAMDataHeader* header=static_cast<TextureVRAMDataHeader*>(node);
        if (header->FilenameHash==filename_hash) return header;
    }
    return 0;
}

// PC 00502C40..00502C7E. PS2 InternalLoadVRAMDataChunks__FP6bChunk.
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

// PC 005078E0..00507A7B. PS2 InternalLoadTexturePackHeaderChunks__FP6bChunk.
TexturePackHeader* InternalLoadTexturePackHeaderChunks(bChunk* chunks)
{
    bChunk* end=reinterpret_cast<bChunk*>(reinterpret_cast<char*>(chunks+1)+chunks->Size);
    TexturePackHeader* header=0;TextureInfo* info=0;TextureInfoPlatInfo* plat=0;
    unsigned int numIndices=0,numInfo=0,numPlat=0;
    for (bChunk* chunk=chunks+1;chunk!=end;chunk=reinterpret_cast<bChunk*>(reinterpret_cast<char*>(chunk+1)+chunk->Size))
    {
        switch (chunk->ID)
        {
        case 0x33310001: header=reinterpret_cast<TexturePackHeader*>(chunk+1);break;
        case 0x33310002:
            header->TextureIndexEntryTable=reinterpret_cast<TextureIndexEntry*>(chunk+1);numIndices=chunk->Size/8;break;
        case 0x33310003: header->TextureStreamEntryTable=reinterpret_cast<eStreamingEntry*>(chunk+1);break;
        case 0x33310004: info=reinterpret_cast<TextureInfo*>(chunk+1);numInfo=chunk->Size/0x7C;break;
        case 0x33310005: plat=reinterpret_cast<TextureInfoPlatInfo*>(chunk+1);numPlat=chunk->Size/0x20;break;
        }
    }
    header->EndianSwapped=1;
    if (numInfo!=numPlat) return 0;
    TexturePack* pack=static_cast<TexturePack*>(bMalloc(TexturePackSlotPool));
    if (pack)
    {
        // The original constructor is already inlined at PC 005079E1..00507A3D.
        const char* name=reinterpret_cast<const char*>(header)+4;
        const char* filename=reinterpret_cast<const char*>(header)+0x20;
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

// PC 00507A80..00507B49. PS2 InternalUnloadTexturePackHeaderChunks__FP6bChunk.
#pragma optimize("y", off)
void InternalUnloadTexturePackHeaderChunks(bChunk* chunks)
{
    bChunk* end=reinterpret_cast<bChunk*>(reinterpret_cast<char*>(chunks+1)+chunks->Size);
    TexturePackHeader* header=0;TextureInfo* info=0;TextureInfoPlatInfo* plat=0;unsigned int number=0;
    for (bChunk* chunk=chunks+1;chunk!=end;chunk=reinterpret_cast<bChunk*>(reinterpret_cast<char*>(chunk+1)+chunk->Size))
    {
        switch (chunk->ID)
        {
        case 0x33310001: header=reinterpret_cast<TexturePackHeader*>(chunk+1);break;
        case 0x33310004: info=reinterpret_cast<TextureInfo*>(chunk+1);number=chunk->Size/0x7C;break;
        case 0x33310005: plat=reinterpret_cast<TextureInfoPlatInfo*>(chunk+1);break;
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

// PC 00502F10..00502F71. PS2 __15TextureAnimPackP11TexturePackP11TextureAnimP16TextureAnimEntryii.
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

// PC 00502F80..00502FE8. PS2 _$_15TextureAnimPack.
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

// PC 00502FF0..005030C4. PS2 InitAnims__15TextureAnimPack.
#pragma optimize("s", on)
void TextureAnimPack::InitAnims()
{
    for (int i=0;i<NumTextureAnims;++i)
    {
        TextureAnim* anim=TextureAnimTable+i;int valid=1;
        for (int j=0;j<anim->NumFrames;++j)
        {
            TextureAnimEntry* entry=anim->TextureAnimTable+j;
            TextureInfo* info=0;
            if (TextureLoadedTable.Counts[entry->NameHash&0x1FFF] && ParentTexturePack->pPackHeader && ParentTexturePack->pPackHeader->TextureIndexEntryTable)
            {
                TextureIndexEntry* index=static_cast<TextureIndexEntry*>(ScanHashTableKey32(entry->NameHash,ParentTexturePack->pPackHeader->TextureIndexEntryTable,ParentTexturePack->NumTextures,0,8));
                if (index && index->pTextureInfo && index->pTextureInfo->ImageData && (!index->pTextureInfo->PaletteSize || index->pTextureInfo->PaletteData)) info=index->pTextureInfo;
            }
            entry->pTextureInfo=info;
            if (info) entry->pPlatAnimData=info->CreateAnimData();
            else { entry->pPlatAnimData=0;valid=0; }
        }
        anim->Valid=valid;anim->CurrentFrame=0;
    }
}
#pragma optimize("", on)

// PC 00503200..0050323C. PS2 GetTextureAnim__FUi.
TextureAnim* GetTextureAnim(unsigned int name_hash)
{
    for (bNode* node=TextureAnimPackList.HeadNode.Next;node!=&TextureAnimPackList.HeadNode;node=node->Next)
    {
        TextureAnimPack* pack=static_cast<TextureAnimPack*>(node);
        for (int i=0;i<pack->NumTextureAnims;++i) if (pack->TextureAnimTable[i].NameHash==name_hash) return pack->TextureAnimTable+i;
    }
    return 0;
}

// PC 00507B50..00507D06. PS2 LoaderTexturePack__FP6bChunk.
#pragma optimize("y", off)
int LoaderTexturePack(bChunk* chunks)
{
    if (chunks->ID==0xB3300000)
    {
        bChunk* end=reinterpret_cast<bChunk*>(reinterpret_cast<char*>(chunks+1)+chunks->Size);
        TexturePackHeader* header=0;
        for (bChunk* chunk=chunks+1;chunk!=end;chunk=reinterpret_cast<bChunk*>(reinterpret_cast<char*>(chunk+1)+chunk->Size))
        {
            if (chunk->ID==0xB3310000)
            {
                header=InternalLoadTexturePackHeaderChunks(chunk);PrevLoadedTexturePack=header->pTexturePack;
            }
            else if (chunk->ID==0xB3320000)
            {
                // InternalLoadVRAMDataChunks is already inlined in this branch.
                bChunk* first=chunk+1;
                bChunk* second=reinterpret_cast<bChunk*>(reinterpret_cast<char*>(first+1)+first->Size);
                TextureVRAMDataHeader* vram=reinterpret_cast<TextureVRAMDataHeader*>(first+1);
                if (!vram->EndianSwapped) vram->EndianSwapped=1;
                vram->VRAMDataChunk=reinterpret_cast<bChunk*>(reinterpret_cast<char*>(second+1)+second->Size);
                bNode* tail=TextureVRAMDataHeaderList.HeadNode.Prev;
                tail->Next=vram;TextureVRAMDataHeaderList.HeadNode.Prev=vram;vram->Prev=tail;vram->Next=&TextureVRAMDataHeaderList.HeadNode;
            }
        }
        for (bNode* node=TextureVRAMDataHeaderList.HeadNode.Next;node!=&TextureVRAMDataHeaderList.HeadNode;node=node->Next)
        {
            TextureVRAMDataHeader* vram=static_cast<TextureVRAMDataHeader*>(node);
            if (vram->FilenameHash==header->FilenameHash)
            {
                TexturePack* pack=header->pTexturePack;bChunk* dataChunk=vram->VRAMDataChunk;
                char* data=reinterpret_cast<char*>((reinterpret_cast<uintptr_t>(dataChunk)+0x87)&~static_cast<uintptr_t>(0x7F));
                int size=static_cast<int>(reinterpret_cast<char*>(dataChunk+1)+dataChunk->Size-data);
                pack->AssignTextureData(data,0,size);pack->TextureDataSize=size;
                vram->Prev->Next=vram->Next;vram->Next->Prev=vram->Prev;break;
            }
        }
        return 1;
    }
    if (chunks->ID==0xB3320000) { InternalLoadVRAMDataChunks(chunks);return 1; }
    if (chunks->ID==0xB0300100)
    {
        bChunk* first=chunks+1;
        bChunk* second=reinterpret_cast<bChunk*>(reinterpret_cast<char*>(first+1)+first->Size);
        bChunk* third=reinterpret_cast<bChunk*>(reinterpret_cast<char*>(second+1)+second->Size);
        TextureAnimPackHeader* header=reinterpret_cast<TextureAnimPackHeader*>(first+1);
        if (header->Version==1)
        {
            void* memory=bMalloc(TexturePackSlotPool);
            TextureAnimPack* pack=memory?::new (memory) TextureAnimPack(PrevLoadedTexturePack,reinterpret_cast<TextureAnim*>(second+1),reinterpret_cast<TextureAnimEntry*>(third+1),static_cast<int>(second->Size/0x34),static_cast<int>(third->Size/0x10)):0;
            header->pTextureAnimPack=pack;pack->InitAnims();header->EndianSwapped=1;
        }
        else { header->pTextureAnimPack=0;header->EndianSwapped=1; }
        return 1;
    }
    return 0;
}
#pragma optimize("", on)

// PC 00507D10..00507D9C. PS2 UnloaderTexturePack__FP6bChunk.
int UnloaderTexturePack(bChunk* chunks)
{
    if (chunks->ID==0xB3300000)
    {
        bChunk* chunk=chunks+1;
        bChunk* end=reinterpret_cast<bChunk*>(reinterpret_cast<char*>(chunks+1)+chunks->Size);
        for (;chunk!=end;chunk=reinterpret_cast<bChunk*>(reinterpret_cast<char*>(chunk+1)+chunk->Size))
            if (chunk->ID==0xB3310000) { InternalUnloadTexturePackHeaderChunks(chunk);PrevLoadedTexturePack=0; }
        return 1;
    }
    if (chunks->ID==0xB3320000) return 1;
    if (chunks->ID==0xB0300100)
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

// PC 004FD070..004FD1DA. PS2 Setup__11TextureInfoPCcPviiiT2iiii.
#pragma optimize("s", on)
#pragma inline_depth(1)
void TextureInfo::Setup(const char* name,void* image,int width,int height,int compression,void* palette,int paletteEntries,int alphaUsage,int alphaBlend,int)
{
    unsigned int shiftWidth=0,shiftHeight=0;
    if (width>1) do { ++shiftWidth; } while (static_cast<int>(1u<<(shiftWidth&31))<width);
    if (height>1) do { ++shiftHeight; } while (static_cast<int>(1u<<(shiftHeight&31))<height);
    unsigned int size=0;
    switch (compression)
    {
    case 4:case 33:case 34:case 36: size=(static_cast<unsigned int>(width)-1)&1;size*=height;break;
    case 8:case 128:case 129: size=static_cast<unsigned int>(width)*height;break;
    case 16:case 17:case 18:case 19: size=static_cast<unsigned int>(width)*height*2;break;
    case 24: size=static_cast<unsigned int>(width)*height*3;break;
    case 32: size=static_cast<unsigned int>(width)*height*4;break;
    }
    std::memcpy(DebugName,name,sizeof(DebugName));
    DebugName[23]=0;NameHash=bStringHash(name);
    ImageCompressionType=static_cast<unsigned char>(compression);Width=static_cast<unsigned short>(width);Height=static_cast<unsigned short>(height);
    NumPaletteEntries=static_cast<unsigned short>(paletteEntries);ShiftWidth=static_cast<unsigned char>(shiftWidth);ShiftHeight=static_cast<unsigned char>(shiftHeight);
    BaseImageSize=ImageSize=static_cast<int>(size);ImagePlacement=0;PalettePlacement=0;PaletteSize=0;PaletteCompressionType=0;
    ApplyAlphaSorting=0;RenderingOrder=0;TilableUV=0;Flags=0;ScrollType=0;OffsetS=0;OffsetT=0;ScaleS=256;ScaleT=256;
    AlphaUsageType=static_cast<unsigned char>(alphaUsage);AlphaBlendType=static_cast<unsigned char>(alphaBlend);NumMipMapLevels=1;
    pTexturePack=0;pImageParent=this;ImageData=image;PaletteData=palette;ReferenceCount=1;
}
#pragma inline_depth()
#pragma optimize("", on)

// PC 004FD2C0..004FD301. PS2 GetScroll__11TextureInfoffif.
float TextureInfo::GetScroll(float time,float speed,int scroll_type,float time_step)
{
    if (!scroll_type) return 0.0f;
    if (scroll_type==2) time=static_cast<float>(static_cast<int>(time/time_step));
    const float value=time*speed;
    return value-static_cast<int>(value);
}

// PC 004FD310..004FD311. PS2 Print__11TextureInfo.
void TextureInfo::Print() {}

// PC 004FD320..004FD321. PS2 MaybePrintUnusedTextures__Fv.
void MaybePrintUnusedTextures() {}

// PC 00507DA0..00507DBF; PS2 eDestroyTextureInfo__FP11TextureInfo.
void eDestroyTextureInfo(TextureInfo* texture_info)
{
    if (texture_info->PlatInfo) ::operator delete(texture_info->PlatInfo);
    ::operator delete(texture_info);
}

#include "../misc/GameFlow.hpp"
#include "../misc/Timer.hpp"

// PC 005030D0..005031FC; PS2 UpdateTextureAnimations__Fv.
void UpdateTextureAnimations()
{
    if (!TheGameFlowManager.IsInFrontend() && WorldTimeElapsed == 0.0f) return;
    float world_time=WorldTimeFrames*(1.0f/60.0f);
    float real_time=RealTimeFrames*(1.0f/60.0f);
    for (bNode* node=TextureAnimPackList.HeadNode.Next;node!=&TextureAnimPackList.HeadNode;node=node->Next)
    {
        TextureAnimPack* pack=static_cast<TextureAnimPack*>(node);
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

// PC00503600..00503635; PS2 GetNthTextureInfo__Fi.
TextureInfo* GetNthTextureInfo(int index)
{
    bNode* head=&TexturePackList.HeadNode;
    for (bNode* node=head->Next;node!=head;node=node->Next)
    {
        TexturePack* pack=static_cast<TexturePack*>(node);
        if (index<pack->NumTextures) return pack->GetNthTexture(index);
        index-=pack->NumTextures;
    }
    return 0;
}

// PC00503640..0050369A; PS2 ChangeTextureName__FUiPCc.
int ChangeTextureName(unsigned int name_hash,const char* new_name)
{
    TextureInfo* texture_info=GetTextureInfo(name_hash,0,1);
    if (!texture_info) return 0;
    std::memcpy(texture_info->DebugName, new_name, 24);
    texture_info->NameHash=bStringHash(texture_info->DebugName);
    return 1;
}

// PC005036A0..00503786; PS2 SwapTextureName__FUiUi.
int SwapTextureName(unsigned int first_hash,unsigned int second_hash)
{
    TextureInfo* first=GetTextureInfo(first_hash,0,1);
    TextureInfo* second=GetTextureInfo(second_hash,0,1);
    if (!first || !second) return 0;
    char saved[24];
    for (int i=0;i<24;++i) saved[i]=first->DebugName[i];
    for (int i=0;i<24;++i) first->DebugName[i]=second->DebugName[i];
    first->NameHash=bStringHash(first->DebugName);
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
    TextureInfo* info = TextureInfoCache[hash & 255u];
    if (info && info->NameHash == hash) return info;
    return 0;
}

// R26: complete PC fixed-point reads and scroll calls; original fields retain
// their signed 16-bit representation and their original private access.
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

bChunkLoader bChunkLoaderTexturePackList(0xB3300000u, LoaderTexturePack, UnloaderTexturePack);
bChunkLoader bChunkLoaderVramDataChunks(0xB3320000u, LoaderTexturePack, UnloaderTexturePack);
bChunkLoader bChunkLoaderTextureAnimPack(0xB0300100u, LoaderTexturePack, UnloaderTexturePack);
