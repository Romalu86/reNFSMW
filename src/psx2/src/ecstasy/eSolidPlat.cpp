#include "../../../indep/src/Identifiers/RenderingFlags.hpp"
#include "../../../indep/src/Identifiers/Resources.hpp"
#include "../../../indep/src/ecstasy/Ecstasy.hpp"

int eSolidPlatInterface::FixPlatInfo() { return 1; }

void eSolidPlatInterface::ApplyDamagePlat(eDamageInfo* damageInfo) {}

void eSolidPlatInterface::SetSmoothVertex(unsigned int vertex_offset,float nx,float ny,float nz) {}

int eLoadSolidListPlatChunks(bChunk* chunk)
{
    const unsigned int size=chunk->Size;
    bChunk* child=chunk+1;
    unsigned char* end=reinterpret_cast<unsigned char*>(chunk)+size+sizeof(bChunk);
    while (reinterpret_cast<unsigned char*>(child)<end)
        child=reinterpret_cast<bChunk*>(reinterpret_cast<unsigned char*>(child+1)+child->Size);
    return 1;
}

int eUnloadSolidListPlatChunks(bChunk* chunk)
{
    const unsigned int size=chunk->Size;
    bChunk* child=chunk+1;
    unsigned char* end=reinterpret_cast<unsigned char*>(chunk)+size+sizeof(bChunk);
    while (reinterpret_cast<unsigned char*>(child)<end)
        child=reinterpret_cast<bChunk*>(reinterpret_cast<unsigned char*>(child+1)+child->Size);
    return 1;
}

#include "../../../pc/src/ecstasy/GraphicsSubmission.hpp"
#include "../../../pc/src/ecstasy/GraphicsEffect.hpp"
#include "../../../indep/src/generated/attribsys/classes/lightmaterials.h"
#include <cstring>

extern bList geometryPlatformResources;
extern bPList<IUnknown> deferredGraphicsReleases;

typedef std::pair<const unsigned int,Attrib::Gen::lightmaterials> GeometryMaterialValue;
typedef UTL::Std::NativeTree<unsigned int,GeometryMaterialValue,
    UTL::Std::PairTreeKey<unsigned int,Attrib::Gen::lightmaterials>,
    std::less<unsigned int>,UTL::Std::StlAllocator<GeometryMaterialValue> > GeometryMaterialMap;

static GeometryMaterialMap geometryMaterials;
static bool geometryBufferSharingEnabled;

bool AreGeometryBuffersShared()
{
    return geometryBufferSharingEnabled;
}

void SetGeometryBufferSharing(bool enabled)
{
    geometryBufferSharingEnabled=enabled;
}

static int FindGeometryEffect(const Attrib::StringKey& shader)
{
    for (int i=0;i<31;++i)
        if (Attrib::StringKey(graphicsEffectDefinitions[i].Name)==shader)
            return i;
    return -1;
}

int eSolidPlatInterface::LoaderPlatChunks(bChunk* chunk)
{
    eSolidPlatInfo* platform=0;
    int vertexMesh=0;
    int materialMesh=0;
    bChunk* end=chunk->GetLastChunk();
    for (bChunk* part=chunk->GetFirstChunk();part<end;part=part->GetNext())
    {
        switch (part->GetID())
        {
        case CHUNK_SOLID_PLATFORM_INFO:
            platform=reinterpret_cast<eSolidPlatInfo*>(part->GetAlignedData(16));
            GetGeometryIndexData(platform).UploadState=0;
            PlatInfo=platform;
            geometryPlatformResources.AddTail(reinterpret_cast<bNode*>(platform));
            break;
        case CHUNK_GEOMETRY_MESHES:
        {
            platform=PlatInfo;
            GeometryMeshTable& table=GetGeometryMeshTable(platform);
            table.Records=reinterpret_cast<GeometryMesh*>(part->GetAlignedData(16));
            for (int i=0;i<table.Count;++i)
            {
                GeometryMesh& mesh=table.Mesh(i);
                mesh.Effect=graphicsEffects[mesh.ShaderIndex];
            }
            break;
        }
        case CHUNK_GEOMETRY_INDICES:
        {
            platform=PlatInfo;
            GeometryIndexData& data=GetGeometryIndexData(platform);
            unsigned short* source=reinterpret_cast<unsigned short*>(part->GetAlignedData(16));
            data.Indices=source;
            if (data.IndexCount)
            {
                graphicsDevice->CreateIndexBuffer(data.IndexCount*sizeof(unsigned short),0,
                    D3DFMT_INDEX16,D3DPOOL_MANAGED,&data.Buffer,0);
                void* destination;
                data.Buffer->Lock(0,0,&destination,0);
                std::memcpy(destination,source,data.IndexCount*sizeof(unsigned short));
                data.Buffer->Unlock();
            }
            else
            {
                data.Buffer=0;
                data.Indices=0;
            }
            break;
        }
        case CHUNK_GEOMETRY_VERTICES:
        {
            platform=PlatInfo;
            const unsigned int bytes=part->GetAlignedSize(128);
            if (!bytes) break;
            GeometryMeshTable& table=GetGeometryMeshTable(platform);
            GeometryMesh& first=table.Mesh(vertexMesh);
            GeometryVertexData& owner=first.Vertices();
            owner.Source=part->GetAlignedData(128);
            owner.ByteCount=bytes;
            const bool deferred=geometryBufferSharingEnabled && !(table.Flags&MODEL_DISABLE_DEFERRED_VERTEX_BUFFER);
            if (deferred)
            {
                GeometryIndexData& data=GetGeometryIndexData(platform);
                if (data.UploadState==0) data.UploadState=1;
            }
            else owner.Upload(first.Effect);
            ++vertexMesh;
            while (vertexMesh<table.Count)
            {
                GeometryMesh& mesh=table.Mesh(vertexMesh);
                if (mesh.ShaderIndex!=table.Mesh(vertexMesh-1).ShaderIndex) break;
                GeometryVertexData& vertices=mesh.Vertices();
                vertices.Source=0;
                vertices.ByteCount=0;
                vertices.Buffer=deferred?0:owner.Buffer;
                vertices.VertexCount=owner.VertexCount;
                ++vertexMesh;
            }
            break;
        }
        case CHUNK_MATERIAL_NAME:
        {
            GeometryVertexData& vertices=GetGeometryMeshTable(platform).Mesh(materialMesh++).Vertices();
            vertices.MaterialName=part->GetData();
            const unsigned int key=Attrib::StringToKey(vertices.MaterialName);
            GeometryMaterialMap::iterator material=geometryMaterials.find(key);
            if (material==geometryMaterials.end())
            {
                const Attrib::Gen::lightmaterials value(key,0,0);
                material=geometryMaterials.insert(GeometryMaterialValue(key,value)).first;
            }
            vertices.Material=&material->second;
            if (vertices.Material->mCollection)
                FindGeometryEffect(vertices.Material->shader());
            break;
        }
        }
    }
    return 1;
}

int eSolidPlatInterface::UnloaderPlatChunks(bChunk* chunk)
{
    eSolidPlatInfo* platform=PlatInfo;
    GeometryIndexData& data=GetGeometryIndexData(platform);
    if (data.Buffer)
    {
        data.Buffer->Release();
        data.Buffer=0;
    }
    GeometryMeshTable& table=GetGeometryMeshTable(platform);
    for (int i=0;i<table.Count;++i)
    {
        GeometryVertexData& vertices=table.Mesh(i).Vertices();
        if (vertices.Buffer)
        {
            if (vertices.ByteCount>0) deferredGraphicsReleases.AddTail(vertices.Buffer);
            vertices.Buffer=0;
        }
    }
    reinterpret_cast<bNode*>(platform)->Remove();
    PlatInfo=0;
    return 1;
}
