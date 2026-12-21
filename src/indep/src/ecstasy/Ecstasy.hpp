#pragma once
#include "eStreamingPack.hpp"
#include "EcstasyData.hpp"
#include <stdint.h>
#include "../camera/CameraMover.hpp"
class LoadedTable
{
public:
    int NumLoaded;
    unsigned char Counts[8192];
    LoadedTable() : NumLoaded(0) { std::memset(Counts,0,sizeof(Counts)); }
    int IsLoaded(unsigned int hash) { return Counts[hash&8191]; }
    void SetLoaded(unsigned int hash) { ++NumLoaded; ++Counts[hash&8191]; }
    void SetUnloaded(unsigned int hash) { --NumLoaded; --Counts[hash&8191]; }
    unsigned char* GetPtr(unsigned int hash) { return &Counts[hash&8191]; }
};
class eSolid;
struct eSolidIndexEntry;
struct eSolidListHeader : public bTNode<eSolidListHeader>
{
    unsigned char padding_0008[4]; // PC fields not yet used or established
    int NumSolids;               // PC +0C
    unsigned char padding_0010[0x58];
    unsigned int PermChunkByteOffset; // PC +68
    unsigned int PermChunkByteSize;   // PC +6C
    short MaxSolidChunkByteAlignment; // PC +70
    short EndianSwapped;              // PC +72
    eSolidIndexEntry* SolidIndexEntryTable; // PC +74
    eStreamingEntry* SolidStreamEntryTable; // PC +78
    short NumTexturePacks, NumDefaultTextures;
    bPList<TexturePack> TexturePackList;
    bPList<eTextureEntry> DefaultTextureList;
};
struct eReplacementTextureTable
{
    unsigned int hOldNameHash, hNewNameHash;
    TextureInfo* pTextureInfo;
    // PC0075F660..0075F668; original Ecstasy.hpp line486.
    eReplacementTextureTable()
        : hOldNameHash(0),hNewNameHash(0),pTextureInfo(reinterpret_cast<TextureInfo*>(~uintptr_t(0))) {}
    // PC replacement-entry consumers; original Ecstasy.hpp lines488,492-493,497-498.
    void InvalidateTexture() { pTextureInfo=reinterpret_cast<TextureInfo*>(~uintptr_t(0)); }
    void SetOldNameHash(unsigned int hash) { hOldNameHash=hash; }
    void SetNewNameHash(unsigned int hash)
    {
        if (hNewNameHash!=hash)
        {
            hNewNameHash=hash;
            pTextureInfo=reinterpret_cast<TextureInfo*>(~uintptr_t(0));
        }
    }
    TextureInfo* GetCurrentTexture() { return pTextureInfo; }
    void SetCurrentTexture(TextureInfo* info) { pTextureInfo=info; }
};
extern SlotPool* eModelSlotPool;
class eModel : public bTNode<eModel>
{
public:
    unsigned int NameHash;
    eSolid* Solid;
    eReplacementTextureTable* pReplacementTextureTable;
    int NumReplacementTextures;
    // Complete native00410D20..00410D2B: the remaining named fields are untouched.
    eModel() : NameHash(0),Solid(0) {}
    eModel(unsigned int hash) : NameHash(0), Solid(0) { Init(hash); }
    static void* operator new(unsigned int) { return bOMalloc(eModelSlotPool); }
    // PC 00410D30..00410D35. PS2 _$_6eModel. Original Ecstasy.hpp owner.
    ~eModel();
    // PC 00405F30..00405F45. PS2 __dl__6eModelPv.
    static void operator delete(void* memory) { bFree(eModelSlotPool,memory); }
    void Init(unsigned int);
    void UnInit();
    void ReconnectSolid(eSolidListHeader*);
    void ConnectSolid(eSolid*);
    void DisconnectSolid();
    void AttachReplacementTextureTable(eReplacementTextureTable*, int, int);
    int RenameTexture(unsigned int, unsigned int);
    void RestoreReplacementTextureTable(TextureInfo***);
    void ApplyReplacementTextureTable(TextureInfo***);
    void ApplyDamage(eDamageInfo*);
    const char* GetName();
    eSolid* GetSolid() { return Solid; }
    int GetBoundingBox(bVector3*, bVector3*);
    int GetBoundingBox(bVector4*, bVector4*);
    void GetPivotPosition(bVector4*);
    bVector4* GetPivotPosition();
    void GetPivotMatrix(bMatrix4*);
    bMatrix4* GetPivotMatrix();
    void ReplaceLightMaterial(unsigned int, eLightMaterial*);
    void ReplaceLightMaterial(unsigned int, unsigned int);
    int IsLit();
    int GetNumVerts();
    ePositionMarker* GetPostionMarker(ePositionMarker*);
    ePositionMarker* GetPostionMarker(unsigned int);
};
extern bTList<eModel> UnattachedModelList;
extern SlotPool* eModelSlotPool;
extern bTList<eSolidListHeader> SolidListHeaderList;
extern eLoadedSolidStats LoadedSolidStats;
extern LoadedTable SolidLoadedTable;
extern int ChunkMovementOffset;
enum polyCountEnum
{
    POLY_COUNT_MAIN_CAR=0,POLY_COUNT_REFLECTION_CAR=1,POLY_COUNT_RVM_CAR=2,
    POLY_COUNT_ENVMAP_SCENERY=3,POLY_COUNT_MAIN_SCENERY=4,POLY_COUNT_REFLECTION_SCENERY=5,
    POLY_COUNT_RVM_SCENERY=6,POLY_COUNT_MAIN_WORLDMODEL=7,POLY_COUNT_REFLECTION_WORLDMODEL=8,
    POLY_COUNT_RVM_WORLDMODEL=9,NUM_POLY_COUNT_TYPES=10
};
void eNotifyTextureLoading(TexturePack*,TextureInfo*,bool);
void eFixUpTables();
void eAllocateFrameMallocBuffers(unsigned int);
void eFreeFrameMallocBuffers();
void eSwapFrameMallocBuffers();
int eGetSizeofFrameMallocBuffers(int*);
void* AllocateFrameMemory(unsigned int size);
void eSwapDynamicFrameMemory();
void eAddOtherEcstacyTexture(unsigned int,TextureInfo*);
TextureInfo* eGetOtherEcstacyTexture(unsigned int);
void eRemoveOtherEcstacyTexture(unsigned int);
bool eIsWidescreen();
void AddPolyCount(polyCountEnum,eModel*);
void ClearPolyCounts();
int GetPolyCount(polyCountEnum);
int GetModelCount(polyCountEnum);
char* GetPCType(polyCountEnum);
void AddReplacementTextureTableFixup(eReplacementTextureTable*,int);
void RemoveReplacementTextureTableFixup(eReplacementTextureTable*);
void NotifySolidLoader(eSolidListHeader*);
void NotifySolidUnloader(eSolid*);
void eInitModels();
void eCloseModels();
int eSmoothNormals(eModel**,int);
int eSmoothNormals(eSolid**,int);
void EmptySolidTextureFixupInfo(eSolidListHeader*);
eSolidIndexEntry* GetSolidIndexEntry(eSolidListHeader*,unsigned int);
void eInitSolids();
void eCloseSolids();
void PrintSolidListHeaders();
eLightMaterial* elGetLightMaterial(unsigned int);
extern eStreamPackLoader StreamingSolidPackLoader;
eSolidListHeader* InternalLoaderSolidHeaderChunks(bChunk*);
eSolidListHeader* InternalUnloaderSolidHeaderChunks(bChunk*);
eSolid* InternalLoaderSolidChunks(bChunk*,eSolidListHeader*);
void InternalUnloaderSolidChunks(bChunk*,eSolidListHeader*);
int LoaderSolidList(bChunk*);
int UnloaderSolidList(bChunk*);
int eLoadSolidListPlatChunks(bChunk*);
int eUnloadSolidListPlatChunks(bChunk*);
void RebuildSolidTextureFixupInfo(eSolidListHeader*);
eSolid* eFindSolid(unsigned int,eSolidListHeader*);
eSolid* eFindSolid(unsigned int);
void SolidLoadedStreamingEntryCallback(bChunk*,eStreamingEntry*,eStreamingPack*);
void SolidUnloadedStreamingEntryCallback(bChunk*,eStreamingEntry*,eStreamingPack*);
void SolidLoadingStreamingPackPhase1(eStreamingPackHeaderLoadingInfoPhase1*);
void SolidLoadingStreamingPackPhase2(eStreamingPackHeaderLoadingInfoPhase2*);
void SolidUnloadingStreamingPack(eStreamingPack*);
void eLoadStreamingSolid(unsigned int*,int,void (*)(unsigned int),unsigned int,int);
void eUnloadStreamingSolid(unsigned int*,int);
void eWaitForStreamingSolidPackLoading(const char*);
int eIsStreamingSolidPackLoading(const char*);
int eLoadStreamingSolidPack(const char*,void (*)(unsigned int),unsigned int,int);
int eUnloadStreamingSolidPack(const char*,void (*)(unsigned int),unsigned int);

// Original enum values used by the PC player-view switch.
enum EVIEW_ID
{
    EVIEW_NONE=-1,EVIEW_FLAILER=0,EVIEW_PLAYER1=1,EVIEW_PLAYER2=2,
    EVIEW_PLAYER1_RVM=3,EVIEW_PLAYER1_REFLECTION=4,EVIEW_PLAYER2_REFLECTION=5,
    EVIEW_PLAYER1_GLOW=6,EVIEW_PLAYER2_GLOW=7,EVIEW_PLAYER1_SPECULAR=8,EVIEW_PLAYER2_SPECULAR=9
};
struct eRenderTarget;
class ScreenEffectDB;
class Rain;
class FacePixelation;
// Original ePoly declaration. PC UVsMask is float32 and Colours starts at80.
// Native flags/flailer bytes90/91 use provisional names recorded in R20 temporary_names.
// PC allocation is160 due to16-byte alignment; untouched alignment bytes are not fields.
struct __declspec(align(16)) ePoly
{
    bVector3 Vertices[4];
    float UVs[4][2],UVsMask[4][2];
    unsigned char Colours[4][4];
    unsigned char Flags,Flailer; // R20 provisional spelling, native90/91.
    ePoly();
    void SetFlags(unsigned char flags) { Flags = flags; }
    void SetFlailer(unsigned char flailer) { Flailer = flailer; }
    unsigned char GetFlags() { return Flags; }
    unsigned char GetFlailer();
};
// Original named eView members with proven PC-only counters+50/+54.
// Native pointer32 layout has112-byte array stride; lifecycle and all platform
// data layouts remain independent gates. No unknown field is replaced by padding.
class eView : public eViewPlatInterface
{
public:
    eView();
    ~eView();
    EVIEW_ID ID;
    signed char Active,LetterBox,pad0,pad1;
    float H,NearZ,FarZ,FovBias,FovDegrees;
    int BlackAndWhiteMode,PixelMinSize;
    __declspec(align(16)) bVector3 ViewDirection;
    Camera* pCamera;
    bTList<CameraMover> CameraMoverList;
    unsigned int NumCopsInView;
    // PC-only frame counters +50/+54; provisional names are recorded in R20.
    unsigned int NumCopsTotal,NumCopsCherry;
    TextureInfo* pBlendMask;
    eDynamicLightContext* WorldLightContext;
    eRenderTarget* RenderTargetTable[1];
    ScreenEffectDB* ScreenEffects;
    Rain* Precipitation;
    FacePixelation* facePixelation;
    Camera* GetCamera() { return pCamera; }
    int GetID() { return ID; }
    int IsActive() const { return Active; }
    CameraMover* GetCameraMover()
    {
        bNode* node = CameraMoverList.HeadNode.Next;
        if (node == &CameraMoverList.HeadNode) return 0;
        return static_cast<CameraMover*>(node);
    }
    void AttachCameraMover(CameraMover*);
    void UnattachCameraMover(CameraMover*);
    void SetupWorldLightContext();
    eVisibleState GetVisibleState(const bVector3*,const bVector3*,bMatrix4*);
    eVisibleState GetVisibleState(eModel*,bMatrix4*);
    int GetPixelSize(float,float);
    int GetPixelSize(const bVector3*,float);
    int GetPixelSize(const bVector3*,const bVector3*);
    int GetPlayerNumFromViewID();
    void BiasMatrixForZSorting(bMatrix4*,float);
};

// Native CRT00886210 constructs24 views of112 bytes. PS2 has26 views.
extern eView eViews[24];

// Original EVIEWMODE declaration, FDR11 C310AC.
enum EVIEWMODE { EVIEWMODE_NONE,EVIEWMODE_ONE,EVIEWMODE_ONE_RVM,EVIEWMODE_TWOH,EVIEWMODE_TWOV };
EVIEWMODE eGetCurrentViewMode();
void eUpdateViewMode();
int eGetScreenWidth();
int eGetScreenHeight();
// Current consumers use the literal false marker. Their native operation is
// direct indexing of the112-byte view array, including inactive views.
inline eView* eGetView(int view_id,bool) { return &eViews[view_id]; }
static_assert(sizeof(eView)==112,"Native indexed view stride");

extern unsigned int eFrameCounter;

// Original Ecstasy.hpp type, PS2 FDR30 017B622C; PC sprite layout.
struct ePointSprite3D
{
    float X,Y,Z,Radius,S1,T1,S0,T0;
    unsigned int Colour,pad0;
    float Cos,Sin;
};
