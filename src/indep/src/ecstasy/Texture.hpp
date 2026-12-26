#pragma once
#include "eStreamingPack.hpp"
#include "Ecstasy.hpp"
class TexturePack;
struct TextureInfo;
extern SlotPool* TexturePackSlotPool;
enum TextureLockType { TEXLOCK_READ, TEXLOCK_WRITE, TEXLOCK_READWRITE };

struct TextureInfoPlatInfo;
class TextureInfoPlatInterface
{
public:
    TextureInfoPlatInfo* PlatInfo;
    void SetPlatInfo(TextureInfoPlatInfo* info);
    void Init();
    void Close();
    void* CreateAnimData();
    void ReleaseAnimData(void* anim_data);
    void SetAnimData(void* anim_data);
    void* LockImage(TextureLockType lock_type);
    void UnlockImage(void* image_lock);
    void* LockPalette(TextureLockType lock_type);
    void UnlockPalette(void* palette_lock);
};
struct TextureInfo : public TextureInfoPlatInterface, public bTNode<TextureInfo>
{
    char DebugName[24];
    unsigned int NameHash;
    unsigned int ClassNameHash;
    unsigned int ImageParentHash;
    int ImagePlacement;
    int PalettePlacement;
    int ImageSize;
    int PaletteSize;
    int BaseImageSize;
    short Width,Height;
    unsigned char ShiftWidth,ShiftHeight;
    unsigned char ImageCompressionType,PaletteCompressionType;
    unsigned short NumPaletteEntries;
    signed char NumMipMapLevels;
    unsigned char TilableUV,BiasLevel,RenderingOrder;
    unsigned char ScrollType,UsedFlag,ApplyAlphaSorting,AlphaUsageType;
    unsigned char AlphaBlendType,Flags;
private:
    short ScrollTimeStep, ScrollSpeedS, ScrollSpeedT;
public:
    short OffsetS,OffsetT,ScaleS,ScaleT;
    TexturePack* pTexturePack;
    TextureInfo* pImageParent;
    void* ImageData;
    void* PaletteData;
    int ReferenceCount;
    char* GetName() { return DebugName; }
    int IsLoaded() { if (!ImageData) return 0; if (PaletteSize && !PaletteData) return 0; return 1; }

    void SetOffsetS(float value) { OffsetS=static_cast<short>(static_cast<long long>(value*1024.0f)); }
    void SetOffsetT(float value) { OffsetT=static_cast<short>(static_cast<long long>(value*1024.0f)); }
    void SetScaleS(float value) { ScaleS=static_cast<short>(static_cast<long long>(value*256.0f)); }
    void SetScaleT(float value) { ScaleT=static_cast<short>(static_cast<long long>(value*256.0f)); }
    void Setup(const char* name,void* image_data,int image_width,int image_height,int comp_type,void* palette_data,int num_palette_entries,int alpha_usage,int alpha_blend,int alpha_sort);
    float GetScroll(float timeValue,float speed,int scroll_type,float time_step);
    float GetScrollTimeStep();
    float GetScrollSpeedS();
    float GetScrollSpeedT();
    float GetOffsetS();
    float GetOffsetT();
    float GetScrollS(float time);
    float GetScrollT(float time);
    bool PcHasFlagBitOne();
    void Print();
};
struct TextureIndexEntry
{
    unsigned int NameHash;
    TextureInfo* pTextureInfo;
};
struct TexturePackHeader
{
    int Version;
    char Name[28];
    char Filename[64];
    unsigned int FilenameHash;
    unsigned int PermChunkByteOffset;
    unsigned int PermChunkByteSize;
    int EndianSwapped;
    TexturePack* pTexturePack;
    TextureIndexEntry* TextureIndexEntryTable;
    eStreamingEntry* TextureStreamEntryTable;
};
struct TextureVRAMDataHeader : public bTNode<TextureVRAMDataHeader>
{
    int Version;
    unsigned int FilenameHash;
    int EndianSwapped;
    bChunk* VRAMDataChunk;
};
struct TextureAnimEntry
{
    unsigned int NameHash;
    TextureInfo* pTextureInfo;
    void* pPlatAnimData;
    unsigned int pad;
};
struct TextureAnim
{
    char Name[24];
    unsigned int NameHash;
    int NumFrames;
    int FramesPerSecond;
    int TimeBase;
    TextureAnimEntry* TextureAnimTable;
    int Valid;
    int CurrentFrame;
};
class TextureAnimPack : public bTNode<TextureAnimPack>
{
public:
    TexturePack* ParentTexturePack;
    TextureAnim* TextureAnimTable;
    TextureAnimEntry* TextureAnimEntryTable;
    int NumTextureAnims;
    int NumTextureAnimEntries;
    static void* operator new(unsigned int size) { return bMalloc(TexturePackSlotPool); }
    static void operator delete(void* memory) { bFree(TexturePackSlotPool,memory); }
    TextureAnimPack(TexturePack* parent_texture_pack,TextureAnim* texture_anim_table,TextureAnimEntry* texture_anim_entry_table,int num_anims,int num_anim_entries);
    ~TextureAnimPack();
    void InitAnims();
};
struct TextureAnimPackHeader
{
    int Version;
    TextureAnimPack* pTextureAnimPack;
    int EndianSwapped;
    int pad;
};
class TexturePack : public bTNode<TexturePack>
{
public:
    const char* Name;
    const char* Filename;
    unsigned int NameHash;
    TexturePackHeader* pPackHeader;
    int NumTextures;
    int TextureDataSize;
    static void* operator new(unsigned int size) { return bMalloc(TexturePackSlotPool); }
    static void operator delete(void* memory) { bFree(TexturePackSlotPool,memory); }
    int GetNumTextures() { return NumTextures; }
    void SetTextureDataSize(int size) { TextureDataSize=size; }
    int GetTextureDataSize() { return TextureDataSize; }
    TexturePackHeader* GetTexturePackHeader() { return pPackHeader; }
    TexturePack(TexturePackHeader* pack_header,int num_textures,const char* pack_name,const char* filename);
    ~TexturePack();
    void AttachTextureTable(TextureInfo* texture_info_table,TextureInfoPlatInfo* plat_info_table,int num_texture_info);
    void UnattachTextureTable(TextureInfo* texture_info_table,TextureInfoPlatInfo* plat_info_table,int num_texture_info);
    void AttachTextureInfo(TextureInfo* texture_info,TextureInfoPlatInfo* plat_info,TextureIndexEntry* index_entry);
    void UnattachTextureInfo(TextureInfo* texture_info,TextureInfoPlatInfo* plat_info,TextureIndexEntry* index_entry);
    void AssignTextureData(char* texture_data,int begin_pos,int num_bytes);
    void UnAssignTextureData(int begin_pos,int num_bytes);
    TextureIndexEntry* GetTextureIndexEntry(unsigned int name_hash);
    TextureInfo* GetLoadedTexture(unsigned int name_hash);
    TextureInfo* GetTexture(unsigned int name_hash);
    TextureInfo* GetNthTexture(int count);
    void PrintNameHashes(unsigned int* name_hash_table,int num_hashes,const char* caption);
};
extern eStreamPackLoader StreamingTexturePackLoader;
extern bTList<TexturePack> TexturePackList;
extern bTList<TextureVRAMDataHeader> TextureVRAMDataHeaderList;
extern bTList<TextureAnimPack> TextureAnimPackList;
extern TexturePack* PrevLoadedTexturePack;
extern SlotPool* TexturePackSlotPool;
extern int DuplicateTextureWarningEnabled;
extern LoadedTable TextureLoadedTable;
extern TextureInfo* DefaultTextureInfo;
extern TextureInfo* TextureInfoCache[256];
extern unsigned int TextureInfoCacheSafety[256];
extern unsigned int OtherEcstacyTextures_name_hash[];
extern TextureInfo* OtherEcstacyTextures[];
extern unsigned int numOtherTex;
extern int eDirtyTextures;
void MaybePrintUnusedTextures();
void eSolidNotifyTextureLoading(TexturePack* texture_pack,TextureInfo* texture_info,bool loading);
void FEngFontNotifyTextureLoading(TexturePack* texture_pack,bool loading);
void FlushFromSkinCompositeCache(unsigned int texture_name_hash);
void eFixupReplacementTexturesAfterUnloading(TextureInfo* texture_info);
TextureInfo* eGetRenderTargetTextureInfo(int name_hash);
TextureInfo* GetTextureInfo(unsigned int name_hash,int return_default_texture_if_not_found,int include_unloaded_textures);
TextureInfo* FixupTextureInfo(TextureInfo* texture_info,unsigned int name_hash,TexturePack* texture_pack,bool loading);
TextureInfo* FixupTextureInfoNull(TextureInfo* texture_info,unsigned int name_hash,TexturePack* texture_pack,bool loading);
void eInitTextures();
void eCloseTextures();
void SetDuplicateTextureWarning(int enabled);
TexturePack* FindTexturePack(unsigned int filename_hash);
TextureVRAMDataHeader* FindVRAMData(unsigned int filename_hash);
void InternalLoadVRAMDataChunks(bChunk* chunk);
int LoaderTexturePack(bChunk* chunks);
int UnloaderTexturePack(bChunk* chunks);
TextureAnim* GetTextureAnim(unsigned int name_hash);
void TextureLoadedStreamingEntryCallback(bChunk* chunk,eStreamingEntry* streaming_entry,eStreamingPack* streaming_pack);
void TextureUnloadedStreamingEntryCallback(bChunk* chunk,eStreamingEntry* streaming_entry,eStreamingPack* streaming_pack);
TexturePackHeader* InternalLoadTexturePackHeaderChunks(bChunk* chunks);
void InternalUnloadTexturePackHeaderChunks(bChunk* chunks);
void TextureLoadingStreamingPackPhase1(eStreamingPackHeaderLoadingInfoPhase1* loading_info);
void TextureLoadingStreamingPackPhase2(eStreamingPackHeaderLoadingInfoPhase2* loading_info);
void TextureUnloadingStreamingPack(eStreamingPack* streaming_pack);
void eLoadStreamingTexture(unsigned int* name_hash_table,int num_hashes,void (*callback)(unsigned int),unsigned int parameter,int memory_pool_num);
void eUnloadStreamingTexture(unsigned int* name_hash_table,int num_hashes);
void eWaitForStreamingTexturePackLoading(const char* filename);
void eUnloadAllStreamingTextures(const char* filename);
int eIsStreamingTexturePackLoading(const char* filename);
int eIsStreamingTexturePackLoaded(const char* filename);
int eLoadStreamingTexturePack(const char* filename,void (*callback_function)(unsigned int),unsigned int callback_param,int memory_pool_num);
int eUnloadStreamingTexturePack(const char* filename);

void eLoadStreamingTexture(unsigned int name_hash,void (*callback)(unsigned int),unsigned int param0,int memory_pool_num);
void eUnloadStreamingTexture(unsigned int name_hash);

void PcCacheTextureInfo(TextureInfo* info);
void PcClearTextureInfoCacheEntry(unsigned int hash);
TextureInfo* PcGetTextureInfoCacheEntry(unsigned int hash);
