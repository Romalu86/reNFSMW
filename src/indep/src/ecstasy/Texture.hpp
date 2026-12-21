#pragma once
#include "eStreamingPack.hpp"
#include "Ecstasy.hpp"
class TexturePack;
struct TextureInfo;
extern SlotPool* TexturePackSlotPool;
enum TextureLockType { TEXLOCK_READ, TEXLOCK_WRITE, TEXLOCK_READWRITE };
// The PC serialized record stride is32. Its complete field declaration is
// unresolved; consumers use only separately proved native slots. An opaque
// declaration does not turn the unknown platform fields into padding.
struct TextureInfoPlatInfo;
class TextureInfoPlatInterface
{
public:
    TextureInfoPlatInfo* PlatInfo;
    void SetPlatInfo(TextureInfoPlatInfo*);
    void Init();
    void Close();
    void* CreateAnimData();
    void ReleaseAnimData(void*);
    void SetAnimData(void*);
    void* LockImage(TextureLockType);
    void UnlockImage(void*);
    void* LockPalette(TextureLockType);
    void UnlockPalette(void*);
};
struct TextureInfo : public TextureInfoPlatInterface, public bTNode<TextureInfo>
{
    char DebugName[24];
    unsigned int NameHash;
    unsigned int ClassNameHash; // Original FDR25 0158FA8C, native +28.
    unsigned int ImageParentHash;
    int ImagePlacement;
    int PalettePlacement;
    int ImageSize;
    int PaletteSize;
    int BaseImageSize;
    short Width,Height; // PC platform accesses use MOVSX word at +44/+46.
    unsigned char ShiftWidth,ShiftHeight;
    unsigned char ImageCompressionType,PaletteCompressionType;
    unsigned short NumPaletteEntries;
    signed char NumMipMapLevels; // PC platform loop uses MOVSX byte at +4E.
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
    // Native x87 multiplication followed by compiler __ftol2 and low-word store.
    void SetOffsetS(float value) { OffsetS=static_cast<short>(static_cast<long long>(value*1024.0f)); }
    void SetOffsetT(float value) { OffsetT=static_cast<short>(static_cast<long long>(value*1024.0f)); }
    void SetScaleS(float value) { ScaleS=static_cast<short>(static_cast<long long>(value*256.0f)); }
    void SetScaleT(float value) { ScaleT=static_cast<short>(static_cast<long long>(value*256.0f)); }
    void Setup(const char*,void*,int,int,int,void*,int,int,int,int);
    float GetScroll(float,float,int,float);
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
    unsigned char padding_0000[0x60];
    unsigned int FilenameHash;
    unsigned char padding_0064[8];
    int EndianSwapped;
    TexturePack* pTexturePack;
    TextureIndexEntry* TextureIndexEntryTable;
    eStreamingEntry* TextureStreamEntryTable;
};
struct TextureVRAMDataHeader : public bTNode<TextureVRAMDataHeader>
{
    unsigned char padding_0008[4];
    unsigned int FilenameHash;
    int EndianSwapped;
    bChunk* VRAMDataChunk;
};
struct TextureAnimEntry
{
    unsigned int NameHash;
    TextureInfo* pTextureInfo;
    void* pPlatAnimData;
    unsigned char padding_000C[4];
};
struct TextureAnim
{
    unsigned char padding_0000[24];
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
    static void* operator new(unsigned int) { return bMalloc(TexturePackSlotPool); }
    static void operator delete(void* memory) { bFree(TexturePackSlotPool,memory); }
    TextureAnimPack(TexturePack*,TextureAnim*,TextureAnimEntry*,int,int);
    ~TextureAnimPack();
    void InitAnims();
};
struct TextureAnimPackHeader
{
    int Version;
    TextureAnimPack* pTextureAnimPack;
    int EndianSwapped;
    unsigned char padding_000C[4];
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
    static void* operator new(unsigned int) { return bMalloc(TexturePackSlotPool); }
    static void operator delete(void* memory) { bFree(TexturePackSlotPool,memory); }
    int GetNumTextures() { return NumTextures; }
    void SetTextureDataSize(int size) { TextureDataSize=size; }
    int GetTextureDataSize() { return TextureDataSize; }
    TexturePackHeader* GetTexturePackHeader() { return pPackHeader; }
    TexturePack(TexturePackHeader*,int,const char*,const char*);
    ~TexturePack();
    void AttachTextureTable(TextureInfo*,TextureInfoPlatInfo*,int);
    void UnattachTextureTable(TextureInfo*,TextureInfoPlatInfo*,int);
    void AttachTextureInfo(TextureInfo*,TextureInfoPlatInfo*,TextureIndexEntry*);
    void UnattachTextureInfo(TextureInfo*,TextureInfoPlatInfo*,TextureIndexEntry*);
    void AssignTextureData(char*,int,int);
    void UnAssignTextureData(int,int);
    TextureIndexEntry* GetTextureIndexEntry(unsigned int);
    TextureInfo* GetLoadedTexture(unsigned int);
    TextureInfo* GetTexture(unsigned int);
    TextureInfo* GetNthTexture(int);
    void PrintNameHashes(unsigned int*,int,const char*);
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
void eSolidNotifyTextureLoading(TexturePack*,TextureInfo*,bool);
void FEngFontNotifyTextureLoading(TexturePack*,bool);
void FlushFromSkinCompositeCache(unsigned int);
void eFixupReplacementTexturesAfterUnloading(TextureInfo*);
TextureInfo* eGetRenderTargetTextureInfo(int);
TextureInfo* GetTextureInfo(unsigned int,int,int);
TextureInfo* FixupTextureInfo(TextureInfo*,unsigned int,TexturePack*,bool);
TextureInfo* FixupTextureInfoNull(TextureInfo*,unsigned int,TexturePack*,bool);
void eInitTextures();
void eCloseTextures();
void SetDuplicateTextureWarning(int);
TexturePack* FindTexturePack(unsigned int);
TextureVRAMDataHeader* FindVRAMData(unsigned int);
void InternalLoadVRAMDataChunks(bChunk*);
int LoaderTexturePack(bChunk*);
int UnloaderTexturePack(bChunk*);
TextureAnim* GetTextureAnim(unsigned int);
void TextureLoadedStreamingEntryCallback(bChunk*,eStreamingEntry*,eStreamingPack*);
void TextureUnloadedStreamingEntryCallback(bChunk*,eStreamingEntry*,eStreamingPack*);
TexturePackHeader* InternalLoadTexturePackHeaderChunks(bChunk*);
void InternalUnloadTexturePackHeaderChunks(bChunk*);
void TextureLoadingStreamingPackPhase1(eStreamingPackHeaderLoadingInfoPhase1*);
void TextureLoadingStreamingPackPhase2(eStreamingPackHeaderLoadingInfoPhase2*);
void TextureUnloadingStreamingPack(eStreamingPack*);
void eLoadStreamingTexture(unsigned int*,int,void (*)(unsigned int),unsigned int,int);
void eUnloadStreamingTexture(unsigned int*,int);
void eWaitForStreamingTexturePackLoading(const char*);
void eUnloadAllStreamingTextures(const char*);
int eIsStreamingTexturePackLoading(const char*);
int eIsStreamingTexturePackLoaded(const char*);
int eLoadStreamingTexturePack(const char*,void (*)(unsigned int),unsigned int,int);
int eUnloadStreamingTexturePack(const char*);

void eLoadStreamingTexture(unsigned int,void (*)(unsigned int),unsigned int,int);
void eUnloadStreamingTexture(unsigned int);

void PcCacheTextureInfo(TextureInfo* info);
void PcClearTextureInfoCacheEntry(unsigned int hash);
TextureInfo* PcGetTextureInfoCacheEntry(unsigned int hash);
