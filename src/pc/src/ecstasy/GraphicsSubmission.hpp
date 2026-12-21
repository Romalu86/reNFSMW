#pragma once
#include "GraphicsResources.hpp"
#include "../../../indep/libs/support/utility/UStandard.h"
#include <cstdint>
#include "../../../indep/src/world/SunTypes.hpp"

// Actual PC global at0093CAF4. The last member at+34 and the next independent
// object at0093CB2C establish56 bytes. All gaps are natural C++ alignment.
class GraphicsQuadStream
{
public:
    IDirect3DVertexBuffer9* VertexBuffer; //00
    IDirect3DIndexBuffer9* IndexBuffer;   //04
    unsigned int QuadCapacity;          //08
    unsigned int VertexCapacity;        //0C
    unsigned int WriteVertex;           //10
    unsigned int PendingVertices;       //14
    unsigned int FirstVertex;           //18
    bool AlphaBlend;                    //1C
    unsigned int VertexStride;          //20
    bool Locked;                        //24
    bool Discard;                       //25
    unsigned char* Current;             //28
    unsigned char* End;                 //2C
    unsigned char* Start;               //30
    bool FreshLock;                     //34

    void Allocate(const unsigned int* vertexFormat, const unsigned int* quads);
    void* Lock(const unsigned int* quads);
    void Flush();
};

// The four query pointers formerly exposed separately are the actual+24
// array of this object. Its+34 tail is the original36-byte SunLayer.
class SunOcclusionQueries
{
public:
    unsigned int Mode;                  //00, actual native control word
    unsigned int Enabled;               //04
    float Smoothing;                    //08
    float Depth;                        //0C
    bool HasCompletedCycle;             //10
    int QueryIndex;                     //14
    float Visibility;                   //18
    float HorizontalOffset;             //1C
    float VerticalOffset;               //20
    IDirect3DQuery9* Queries[4];         //24
    SunLayer QueryLayer;                //34

    void Initialize();
    void BuildSunLayerPolygon(ePoly* polygon,const SunLayer* layer,float radius,
        float x,float y,float cloudAmount);
    void UpdateOcclusion(eView* view,float x,float y);
    void Render(eView* view);
};
static_assert(sizeof(GraphicsQuadStream)==56,"Native quad stream geometry");
static_assert(sizeof(SunOcclusionQueries)==88,"Native sun query geometry");
extern GraphicsQuadStream graphicsQuadStream;
extern SunOcclusionQueries sunOcclusionQueries;
void SetGraphicsBlendState(unsigned int enabled, unsigned int source, unsigned int destination);
void ReleaseQuadStreamResources();
void DrawScreenPolygon(ePoly* polygon,TextureInfo* texture,int mode);
void RenderFrontendFrameLayer(int beforeWorld);

// Native std::vector<unsigned64-bit key> at009877B0. Low32 bits are the
// render index; high32 bits are the packed material/shadow ordering key.
extern UTL::Std::NativeVector<std::uint64_t, UTL::Std::StlAllocator<std::uint64_t> > graphicsSubmissionOrder;
extern int graphicsSubmissionCount, graphicsSubmissionBatchCount;
extern unsigned int graphicsSubmissionVertexCount;
extern int previousGraphicsSubmissionType;
void InitializeGraphicsSubmissionPools();
void RenderSortedGraphicsSubmissions(); //006E0200, actual next native boundary

struct TextureInfo;
struct eLightContext;
struct eLightMaterial;
struct eSolidPlatInfo;
class eSolid;
struct GraphicsSubmission
{
    void* Geometry;                 //00, serialized mesh record or strip data
    int Type;                       //04
    eSolid* Solid;                  //08
    unsigned int Flags;             //0C
    GraphicsEffect* Effect;         //10
    eLightContext* LightContext;    //14
    eLightMaterial* LightMaterial;  //18
    bMatrix4* LocalWorld;           //1C
    const bMatrix4* BoneMatrices;   //20
    TextureInfo* Textures[5];       //24
    unsigned int SortKey;           //38
    int ShadowTechnique;            //3C
    float ShadowDistance;           //40
};
static_assert(sizeof(GraphicsSubmission)==68,"Native submission record stride");
extern GraphicsSubmission graphicsSubmissions[4096];
extern IDirect3DVertexBuffer9* currentGeometryVertexBuffer;
extern IDirect3DIndexBuffer9* currentGeometryIndexBuffer;
extern bool limitDepthEffectPasses, allowMultipleMainViewPasses;
extern float shadowShaderBias;
void BindGraphicsTextures(TextureInfo* const* textures,unsigned int flags);
void SetGraphicsWorldTransform(const bMatrix4* localWorld,int viewID);
void SetGraphicsLightContext(eLightContext* context,const bMatrix4* localWorld);
void SetGraphicsLightMaterial(eLightMaterial* material,unsigned int flags);
void SetGraphicsBoneMatrices(const bMatrix4* matrices,const void* geometry);
// Original PC ECX receiver, no stack parameters. The serialized header stays
// opaque; this inferred free-function spelling does not fabricate a class.
int __fastcall UploadGeometryVertexBuffers(eSolidPlatInfo* platform);
unsigned int ComputeTransparentSubmissionKey(int type,const void* geometry,bMatrix4* localWorld);
void QueueGeometrySubmission(void* geometry,eSolid* solid,unsigned int flags,GraphicsEffect* effect,
    bMatrix4* localWorld,eLightContext* lightContext,eLightMaterial* lightMaterial,
    const bMatrix4* boneMatrices,TextureInfo* const* textures,signed char sortOrder);
void QueueStripSubmission(void* geometry,unsigned int flags,GraphicsEffect* effect,
    bMatrix4* localWorld,eLightContext* lightContext,eLightMaterial* lightMaterial,
    TextureInfo* const* textures,signed char sortOrder);
void QueueSingleTextureStripSubmission(void* geometry,unsigned int flags,GraphicsEffect* effect,
    TextureInfo* texture,bMatrix4* localWorld,eLightContext* lightContext,eLightMaterial* lightMaterial);
void QueueModelGeometrySubmission(void* geometry,eSolid* solid,unsigned int flags,
    GraphicsEffect* effect,TextureInfo* const* textures,bMatrix4* localWorld,
    eLightContext* lightContext,eLightMaterial* lightMaterial,const bMatrix4* boneMatrices);

class EmitterParticle;
bool BeginEmitterParticleBatch(eView*,TextureInfo*,unsigned int);
void EndEmitterParticleBatch();
void AppendEmitterParticleQuad(const EmitterParticle&,const bVector3&,const bVector3&,
    unsigned int,const bVector4*,const bVector4*);

namespace Attrib { namespace Gen { class lightmaterials; } }

struct GeometryVertexData
{
    const void* Source;
    unsigned int ByteCount;
    IDirect3DVertexBuffer9* Buffer;
    unsigned int VertexCount;
    unsigned int SubmittedVertexCount;
    const char* MaterialName;
    Attrib::Gen::lightmaterials* Material;
    void Upload(GraphicsEffect* effect);
};

// These describe the continuous, known portions of records in a solid chunk.
// They are views into the loaded file. Their sizeof is not the on-disk stride.
struct GeometryMesh
{
    float BoundsMin[3],BoundsMax[3];
    unsigned char TextureIndices[5],LightMaterialIndex,BoneIndices[16];
    unsigned int ShaderIndex;
    GraphicsEffect* Effect;
    unsigned char Flags;
    unsigned int IndexCount,TriangleCount,FirstIndex;

    GeometryVertexData& Vertices();
};

struct GeometryMeshTable
{
    unsigned char Flags;
    int Count;
    GeometryMesh* Records;
    GeometryMesh& Mesh(int index) const;
};

struct GeometryIndexData
{
    unsigned int UploadState;
    unsigned short* Indices;
    IDirect3DIndexBuffer9* Buffer;
    unsigned int IndexCount;
};

GeometryMeshTable& GetGeometryMeshTable(eSolidPlatInfo*);
GeometryIndexData& GetGeometryIndexData(eSolidPlatInfo*);
bool AreGeometryBuffersShared();
void SetGeometryBufferSharing(bool);

static_assert(offsetof(GeometryMesh,BoundsMax)==0x0c && offsetof(GeometryMesh,TextureIndices)==0x18 &&
              offsetof(GeometryMesh,LightMaterialIndex)==0x1d && offsetof(GeometryMesh,BoneIndices)==0x1e,
              "Solid bounds and texture indices");
static_assert(offsetof(GeometryMesh,ShaderIndex)==0x30 && offsetof(GeometryMesh,Effect)==0x34 &&
              offsetof(GeometryMesh,Flags)==0x38 && offsetof(GeometryMesh,IndexCount)==0x3c &&
              offsetof(GeometryMesh,TriangleCount)==0x40 && offsetof(GeometryMesh,FirstIndex)==0x44,
              "Solid draw fields");
static_assert(offsetof(GeometryVertexData,ByteCount)==4 && offsetof(GeometryVertexData,Buffer)==8 &&
              offsetof(GeometryVertexData,VertexCount)==12 && offsetof(GeometryVertexData,SubmittedVertexCount)==16 &&
              offsetof(GeometryVertexData,MaterialName)==20 && offsetof(GeometryVertexData,Material)==24 &&
              sizeof(GeometryVertexData)==28,"Solid vertex data");
static_assert(offsetof(GeometryMeshTable,Count)==4 && offsetof(GeometryMeshTable,Records)==8,
              "Solid mesh table");
static_assert(offsetof(GeometryIndexData,Indices)==4 && offsetof(GeometryIndexData,Buffer)==8 &&
              offsetof(GeometryIndexData,IndexCount)==12,"Solid index data");
