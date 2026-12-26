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
    int Version;
    int NumSolids;
    char Filename[56];
    char GroupName[32];
    unsigned int PermChunkByteOffset;
    unsigned int PermChunkByteSize;
    short MaxSolidChunkByteAlignment;
    short EndianSwapped;
    eSolidIndexEntry* SolidIndexEntryTable;
    eStreamingEntry* SolidStreamEntryTable;
    short NumTexturePacks, NumDefaultTextures;
    bPList<TexturePack> TexturePackList;
    bPList<eTextureEntry> DefaultTextureList;
};
struct eReplacementTextureTable
{
    unsigned int hOldNameHash, hNewNameHash;
    TextureInfo* pTextureInfo;

    eReplacementTextureTable()
        : hOldNameHash(0),hNewNameHash(0),pTextureInfo(reinterpret_cast<TextureInfo*>(~uintptr_t(0))) {}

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

    eModel() : NameHash(0),Solid(0) {}
    eModel(unsigned int hash) : NameHash(0), Solid(0) { Init(hash); }
    static void* operator new(unsigned int size) { return bOMalloc(eModelSlotPool); }

    ~eModel();

    static void operator delete(void* memory) { bFree(eModelSlotPool,memory); }
    void Init(unsigned int name_hash);
    void UnInit();
    void ReconnectSolid(eSolidListHeader* solid_list_header);
    void ConnectSolid(eSolid* new_solid);
    void DisconnectSolid();
    void AttachReplacementTextureTable(eReplacementTextureTable* replacement_texture_table, int num_textures, int instance_index);
    int RenameTexture(unsigned int old_name_hash, unsigned int new_name_hash);
    void RestoreReplacementTextureTable(TextureInfo*** replaced_textures);
    void ApplyReplacementTextureTable(TextureInfo*** replaced_textures);
    void ApplyDamage(eDamageInfo* damage_info);
    const char* GetName();
    eSolid* GetSolid() { return Solid; }
    int GetBoundingBox(bVector3* minimum, bVector3* maximum);
    int GetBoundingBox(bVector4* minimum, bVector4* maximum);
    void GetPivotPosition(bVector4* position);
    bVector4* GetPivotPosition();
    void GetPivotMatrix(bMatrix4* pMatrix);
    bMatrix4* GetPivotMatrix();
    void ReplaceLightMaterial(unsigned int old_name_hash, eLightMaterial* new_light_material);
    void ReplaceLightMaterial(unsigned int old_name_hash, unsigned int new_name_hash);
    int IsLit();
    int GetNumVerts();
    ePositionMarker* GetPostionMarker(ePositionMarker* prev_marker);
    ePositionMarker* GetPostionMarker(unsigned int namehash);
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
void eNotifyTextureLoading(TexturePack* texture_pack,TextureInfo* texture_info,bool loading);
void eFixUpTables();
void eAllocateFrameMallocBuffers(unsigned int total_size);
void eFreeFrameMallocBuffers();
void eSwapFrameMallocBuffers();
int eGetSizeofFrameMallocBuffers(int* pamount_used);
void* AllocateFrameMemory(unsigned int size);
void eSwapDynamicFrameMemory();
void eAddOtherEcstacyTexture(unsigned int name_hash,TextureInfo* tex);
TextureInfo* eGetOtherEcstacyTexture(unsigned int name_hash);
void eRemoveOtherEcstacyTexture(unsigned int name_hash);
bool eIsWidescreen();
void AddPolyCount(polyCountEnum type,eModel* model);
void ClearPolyCounts();
int GetPolyCount(polyCountEnum type);
int GetModelCount(polyCountEnum type);
char* GetPCType(polyCountEnum type);
void AddReplacementTextureTableFixup(eReplacementTextureTable* table,int count);
void RemoveReplacementTextureTableFixup(eReplacementTextureTable* r);
void NotifySolidLoader(eSolidListHeader* solid_list_header);
void NotifySolidUnloader(eSolid* solid);
void eInitModels();
void eCloseModels();
int eSmoothNormals(eModel** model_table,int num_models);
int eSmoothNormals(eSolid** solid_table,int num_solids);
void EmptySolidTextureFixupInfo(eSolidListHeader* list_header);
eSolidIndexEntry* GetSolidIndexEntry(eSolidListHeader* list_header,unsigned int name_hash);
void eInitSolids();
void eCloseSolids();
void PrintSolidListHeaders();
eLightMaterial* elGetLightMaterial(unsigned int name_hash);
extern eStreamPackLoader StreamingSolidPackLoader;
eSolidListHeader* InternalLoaderSolidHeaderChunks(bChunk* chunk);
eSolidListHeader* InternalUnloaderSolidHeaderChunks(bChunk* chunk);
eSolid* InternalLoaderSolidChunks(bChunk* chunk,eSolidListHeader* solid_list_header);
void InternalUnloaderSolidChunks(bChunk* chunk,eSolidListHeader* solid_list_header);
int LoaderSolidList(bChunk* chunk);
int UnloaderSolidList(bChunk* chunk);
int eLoadSolidListPlatChunks(bChunk* chunk);
int eUnloadSolidListPlatChunks(bChunk* chunk);
void RebuildSolidTextureFixupInfo(eSolidListHeader* list_header);
eSolid* eFindSolid(unsigned int name_hash,eSolidListHeader* solid_list_header);
eSolid* eFindSolid(unsigned int name_hash);
void SolidLoadedStreamingEntryCallback(bChunk* chunk,eStreamingEntry* streaming_entry,eStreamingPack* streaming_pack);
void SolidUnloadedStreamingEntryCallback(bChunk* chunk,eStreamingEntry* streaming_entry,eStreamingPack* streaming_pack);
void SolidLoadingStreamingPackPhase1(eStreamingPackHeaderLoadingInfoPhase1* loading_info);
void SolidLoadingStreamingPackPhase2(eStreamingPackHeaderLoadingInfoPhase2* loading_info);
void SolidUnloadingStreamingPack(eStreamingPack* streaming_pack);
void eLoadStreamingSolid(unsigned int* name_hash_table,int num_hashes,void (*callback)(unsigned int),unsigned int parameter,int memory_pool_num);
void eUnloadStreamingSolid(unsigned int* name_hash_table,int num_hashes);
void eWaitForStreamingSolidPackLoading(const char* filename);
int eIsStreamingSolidPackLoading(const char* filename);
int eLoadStreamingSolidPack(const char* filename,void (*callback_function)(unsigned int),unsigned int callback_param,int memory_pool_num);
int eUnloadStreamingSolidPack(const char* filename,void (*callback_func)(unsigned int),unsigned int callback_param);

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

struct __declspec(align(16)) ePoly
{
    bVector3 Vertices[4];
    float UVs[4][2],UVsMask[4][2];
    unsigned char Colours[4][4];
    unsigned char Flags,Flailer;
    ePoly();
    void SetFlags(unsigned char flags) { Flags = flags; }
    void SetFlailer(unsigned char flailer) { Flailer = flailer; }
    unsigned char GetFlags() { return Flags; }
    unsigned char GetFlailer();
};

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
        bNode* listNode = CameraMoverList.HeadNode.Next;
        if (listNode == &CameraMoverList.HeadNode) return 0;
        return static_cast<CameraMover*>(listNode);
    }
    void AttachCameraMover(CameraMover* camera_mover);
    void UnattachCameraMover(CameraMover* camera_mover);
    void SetupWorldLightContext();
    eVisibleState GetVisibleState(const bVector3* aabb_min,const bVector3* aabb_max,bMatrix4* local_world);
    eVisibleState GetVisibleState(eModel* model,bMatrix4* local_world);
    int GetPixelSize(float radius,float distance);
    int GetPixelSize(const bVector3* position,float radius);
    int GetPixelSize(const bVector3* bbox_min,const bVector3* bbox_max);
    int GetPlayerNumFromViewID();
    void BiasMatrixForZSorting(bMatrix4* pL2W,float zBias);
};

extern eView eViews[24];

enum EVIEWMODE { EVIEWMODE_NONE,EVIEWMODE_ONE,EVIEWMODE_ONE_RVM,EVIEWMODE_TWOH,EVIEWMODE_TWOV };
EVIEWMODE eGetCurrentViewMode();
void eUpdateViewMode();
int eGetScreenWidth();
int eGetScreenHeight();

inline eView* eGetView(int view_id,bool viewOption) { return &eViews[view_id]; }

extern unsigned int eFrameCounter;

struct ePointSprite3D
{
    float X,Y,Z,Radius,S1,T1,S0,T0;
    unsigned int Colour,pad0;
    float Cos,Sin;
};
