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
    int LoaderPlatChunks(bChunk*);
    int UnloaderPlatChunks(bChunk*);
    int FixPlatInfo();
    int UnFixPlatInfo();
    void SetSmoothVertex(unsigned int, float, float, float);
    void ApplyDamagePlat(eDamageInfo*);
};
// Used fields and signedness come from PC loads/stores; PS2 supplies names only.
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
    void GetBoundingBox(bVector3*, bVector3*);
    void GetBoundingBox(bVector4*, bVector4*);
    void ChangeName(const char*);
    void ReplaceLightMaterial(unsigned int, unsigned int);
    void ReplaceLightMaterial(unsigned int, eLightMaterial*);
    void FixTextureTable();
    void FixLightMaterialTable();
    bool NotifyTextureLoading(TexturePack*);
    bool NotifyTextureUnloading(TexturePack*);
    void NotifyTextureMoving(TexturePack*);
    void NotifyTextureMoving(TexturePack*, TextureInfo*);
    ePositionMarker* GetPostionMarker(ePositionMarker*);
    ePositionMarker* GetPostionMarker(unsigned int);
    void ApplyDamage(eDamageInfo*);
    void SmoothNormals(eSmoothVertex**, int);
};
struct eSolidIndexEntry { unsigned int NameHash; eSolid* Solid; };
struct eLoadedSolidStats
{
    unsigned int NumLoadedLists, NumLoadedSolids, TotalSolidsByteSize;
    unsigned int TotalNormalSmootherBytes, TotalDamageBytes;
};

// Original eView platform interface declarations (FDR11 type00C31070).
struct eViewPlatInfo;
struct ePoly;
class Camera;
class CameraMover;
enum eVisibleState { EVISIBLESTATE_NOT=0,EVISIBLESTATE_PARTIAL=1,EVISIBLESTATE_FULL=2 };
class eViewPlatInterface
{
public:
    eViewPlatInfo* PlatInfo;
    // Original named dependency, complete PC006BE940.
    void GetScreenPosition(bVector3*,const bVector3*);
    eVisibleState GetVisibleStateSB(const bVector3*,const bVector3*,bMatrix4*);
    eVisibleState GetVisibleStateSB(const bVector3*,bMatrix4*);
    int GetPixelWidth();
    int GetPixelHeight();
    void Render(eModel*,bMatrix4*,eLightContext*,unsigned int,bMatrix4*);
    void Render(ePoly*,TextureInfo*,int);
    void Render(ePoly*,TextureInfo*,TextureInfo*,int);
    // Original own PS2 procedure00CB32D0; native006BE750 passes four arguments
    // to the platform poly renderer and consumes the original trailing float.
    void Render(ePoly*,TextureInfo*,bMatrix4*,int,float);
    void FERender(ePoly*,TextureInfo*,int);
    void FERender(ePoly*,TextureInfo*,TextureInfo*,int);
    void FEBeginBatchRender(int);
    void FEEndBatchRender();
protected:
    // Original protected static dependency; PC table stride is0x1A0.
    static eViewPlatInfo* GimmeMyViewPlatInfo(int view_id);
};
