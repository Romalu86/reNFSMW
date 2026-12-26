#pragma once
#include "GraphicsResources.hpp"
#include "../../../indep/libs/support/utility/UStandard.h"
#include <cstdint>
#include "../../../indep/src/world/SunTypes.hpp"

class GraphicsQuadStream
{
public:
    IDirect3DVertexBuffer9* VertexBuffer;
    IDirect3DIndexBuffer9* IndexBuffer;
    unsigned int QuadCapacity;
    unsigned int VertexCapacity;
    unsigned int WriteVertex;
    unsigned int PendingVertices;
    unsigned int FirstVertex;
    bool AlphaBlend;
    unsigned int VertexStride;
    bool Locked;
    bool Discard;
    unsigned char* Current;
    unsigned char* End;
    unsigned char* Start;
    bool FreshLock;

    void Allocate(const unsigned int* vertexFormat, const unsigned int* quads);
    void* Lock(const unsigned int* quads);
    void Flush();
};

class SunOcclusionQueries
{
public:
    unsigned int Mode;
    unsigned int Enabled;
    float Smoothing;
    float Depth;
    bool HasCompletedCycle;
    int QueryIndex;
    float Visibility;
    float HorizontalOffset;
    float VerticalOffset;
    IDirect3DQuery9* Queries[4];
    SunLayer QueryLayer;

    void Initialize();
    void BuildSunLayerPolygon(ePoly* polygon,const SunLayer* layer,float radius,
        float x,float y,float cloudAmount);
    void UpdateOcclusion(eView* view,float x,float y);
    void Render(eView* view);
};

extern GraphicsQuadStream graphicsQuadStream;
extern SunOcclusionQueries sunOcclusionQueries;
void SetGraphicsBlendState(unsigned int enabled, unsigned int source, unsigned int destination);
void ReleaseQuadStreamResources();
void DrawScreenPolygon(ePoly* polygon,TextureInfo* texture,int mode);
void RenderFrontendFrameLayer(int beforeWorld);

extern UTL::Std::NativeVector<std::uint64_t, UTL::Std::StlAllocator<std::uint64_t> > graphicsSubmissionOrder;
extern int graphicsSubmissionCount, graphicsSubmissionBatchCount;
extern unsigned int graphicsSubmissionVertexCount;
extern int previousGraphicsSubmissionType;
void InitializeGraphicsSubmissionPools();
void RenderSortedGraphicsSubmissions();

struct TextureInfo;
struct eLightContext;
struct eLightMaterial;
struct eSolidPlatInfo;
class eSolid;
struct GraphicsSubmission
{
    void* Geometry;
    int Type;
    eSolid* Solid;
    unsigned int Flags;
    GraphicsEffect* Effect;
    eLightContext* LightContext;
    eLightMaterial* LightMaterial;
    bMatrix4* LocalWorld;
    const bMatrix4* BoneMatrices;
    TextureInfo* Textures[5];
    unsigned int SortKey;
    int ShadowTechnique;
    float ShadowDistance;
};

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
bool BeginEmitterParticleBatch(eView* view,TextureInfo* texture,unsigned int quads);
void EndEmitterParticleBatch();
void AppendEmitterParticleQuad(const EmitterParticle& particle,const bVector3& first,const bVector3& second,
    unsigned int flags,const bVector4* constraintX,const bVector4* constraintY);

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

GeometryMeshTable& GetGeometryMeshTable(eSolidPlatInfo* platform);
GeometryIndexData& GetGeometryIndexData(eSolidPlatInfo* platform);
bool AreGeometryBuffersShared();
void SetGeometryBufferSharing(bool enabled);
