#pragma once
#include "bList.hpp"
#include "bMath.hpp"
#include "eLight.hpp"

struct TextureInfo;
class bChunk;
class TexturePack;
class eModel;
struct eLightMaterial;
struct eDamageInfo;
struct eSolidPlatInfo;
struct eDamageVertex;
struct eConnectivityData;
struct eTextureEntry { unsigned int NameHash; TextureInfo* pTextureInfo; };
struct eLightMaterialEntry { unsigned int NameHash; eLightMaterial* LightMaterial; };
struct ePositionMarker
{
    unsigned int NameHash;
    int iParam0;
    float fParam0, fParam1;
    bMatrix4 Matrix;
};
struct eSmoothVertex
{
    unsigned int VertexHash;
    unsigned char SmoothingGroupNumber;
    signed char NX, NY, NZ;
};
struct eSmoothVertexPlat
{
    unsigned int VertexHash, SmoothingGroup, VertexOffset;
};
struct eNormalSmoother
{
    eSmoothVertex* SmoothVertexTable;
    eSmoothVertexPlat* SmoothVertexPlatTable;
    short NumSmoothVertex, NumSmoothVertexPlat;
};
class eSolidPlatInterface
{
public:
    eSolidPlatInfo* PlatInfo;
    int LoaderPlatChunks(bChunk* chunk);
    int UnloaderPlatChunks(bChunk* chunk);
    int FixPlatInfo();
    int UnFixPlatInfo();
    void SetSmoothVertex(unsigned int vertex_offset, float nx, float ny, float nz);
    void ApplyDamagePlat(eDamageInfo* damageInfo);
};

class eSolid : public eSolidPlatInterface, public bTNode<eSolid>
{
public:
    unsigned char Version, EndianSwapped;
    unsigned short Flags;
    unsigned int NameHash;
    short NumPolys, NumVerts;
    signed char NumBones, NumTextureTableEntries, NumLightMaterials, NumPositionMarkerTableEntries;
    int ReferencedFrameCounter;
    float AABBMinX, AABBMinY, AABBMinZ;
    eTextureEntry* pTextureTable;
    float AABBMaxX, AABBMaxY, AABBMaxZ;
    eLightMaterialEntry* LightMaterialTable;
    bMatrix4 PivotMatrix;
    ePositionMarker* PositionMarkerTable;
    eNormalSmoother* NormalSmoother;
    bTList<eModel> ModelList;
    eDamageVertex* DamageVertexTable;
    eConnectivityData* ConnectivityData;
    float Volume, Density;
    char Name[64];
    void GetBoundingBox(bVector3* minimum, bVector3* maximum);
    void GetBoundingBox(bVector4* minimum, bVector4* maximum);
    void ChangeName(const char* new_name);
    void ReplaceLightMaterial(unsigned int old_name_hash, unsigned int new_name_hash);
    void ReplaceLightMaterial(unsigned int old_name_hash, eLightMaterial* new_light_material);
    void FixTextureTable();
    void FixLightMaterialTable();
    bool NotifyTextureLoading(TexturePack* texture_pack);
    bool NotifyTextureUnloading(TexturePack* texture_pack);
    void NotifyTextureMoving(TexturePack* texture_pack);
    void NotifyTextureMoving(TexturePack* texture_pack, TextureInfo* texture_info);
    ePositionMarker* GetPostionMarker(ePositionMarker* prev_marker);
    ePositionMarker* GetPostionMarker(unsigned int namehash);
    void ApplyDamage(eDamageInfo* damage_info);
    void SmoothNormals(eSmoothVertex** smooth_vertex_table, int num_smooth_verts);
};
struct eSolidIndexEntry { unsigned int NameHash; eSolid* Solid; };
struct eLoadedSolidStats
{
    unsigned int NumLoadedLists, NumLoadedSolids, TotalSolidsByteSize;
    unsigned int TotalNormalSmootherBytes, TotalDamageBytes;
};

struct eViewPlatInfo;
struct ePoly;
class Camera;
class CameraMover;
enum eVisibleState { EVISIBLESTATE_NOT=0,EVISIBLESTATE_PARTIAL=1,EVISIBLESTATE_FULL=2 };
class eViewPlatInterface
{
public:
    eViewPlatInfo* PlatInfo;

    void GetScreenPosition(bVector3* screen_position,const bVector3* world_position);
    eVisibleState GetVisibleStateSB(const bVector3* aabb_min,const bVector3* aabb_max,bMatrix4* local_world);
    eVisibleState GetVisibleStateSB(const bVector3* position,bMatrix4* local_world);
    int GetPixelWidth();
    int GetPixelHeight();
    void Render(eModel* model,bMatrix4* local_to_world,eLightContext* light_context,unsigned int flags,bMatrix4* blending_matricies);
    void Render(ePoly* poly,TextureInfo* texture_info,int use_previous_data);
    void Render(ePoly* poly,TextureInfo* texture_info,TextureInfo* texture_info_mask,int use_previous_data);

    void Render(ePoly* polygon,TextureInfo* texture,bMatrix4* matrix,int flags,float boundingRadius);
    void FERender(ePoly* poly,TextureInfo* texture_info,int use_previous_data);
    void FERender(ePoly* poly,TextureInfo* texture_info,TextureInfo* texture_info_mask,int use_previous_data);
    void FEBeginBatchRender(int numPolys);
    void FEEndBatchRender();
protected:

    static eViewPlatInfo* GimmeMyViewPlatInfo(int view_id);
};
