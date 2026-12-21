#include "../../../indep/src/ecstasy/Ecstasy.hpp"

// Original source owner is the PS2 debug path; these are the PC x86 behaviors.
// PC 006BE430..006BE436. PS2 FixPlatInfo__19eSolidPlatInterface.
int eSolidPlatInterface::FixPlatInfo() { return 1; }

// Whole native006BE580..006BE583: RET4, with no writes or callee effects.
void eSolidPlatInterface::ApplyDamagePlat(eDamageInfo*) {}

// PC 006BE570..006BE573. PS2 SetSmoothVertex__19eSolidPlatInterfaceUifff.
void eSolidPlatInterface::SetSmoothVertex(unsigned int,float,float,float) {}

// PC 006BE460..006BE483. PS2 eLoadSolidListPlatChunks__FP6bChunk.
int eLoadSolidListPlatChunks(bChunk* chunk)
{
    const unsigned int size=chunk->Size;
    bChunk* child=chunk+1;
    unsigned char* end=reinterpret_cast<unsigned char*>(chunk)+size+sizeof(bChunk);
    while (reinterpret_cast<unsigned char*>(child)<end)
        child=reinterpret_cast<bChunk*>(reinterpret_cast<unsigned char*>(child+1)+child->Size);
    return 1;
}

// PC 006BE490..006BE4B3. PS2 eUnloadSolidListPlatChunks__FP6bChunk.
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
static_assert(sizeof(GeometryMaterialValue)==24 && sizeof(GeometryMaterialMap)==12,
              "Solid material cache records");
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
        case 0x134900:
            platform=reinterpret_cast<eSolidPlatInfo*>(part->GetAlignedData(16));
            GetGeometryIndexData(platform).UploadState=0;
            PlatInfo=platform;
            geometryPlatformResources.AddTail(reinterpret_cast<bNode*>(platform));
            break;
        case 0x134B02:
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
        case 0x134B03:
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
        case 0x134B01:
        {
            platform=PlatInfo;
            const unsigned int bytes=part->GetAlignedSize(128);
            if (!bytes) break;
            GeometryMeshTable& table=GetGeometryMeshTable(platform);
            GeometryMesh& first=table.Mesh(vertexMesh);
            GeometryVertexData& owner=first.Vertices();
            owner.Source=part->GetAlignedData(128);
            owner.ByteCount=bytes;
            const bool deferred=geometryBufferSharingEnabled && !(table.Flags&0x80);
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
        case 0x134C02:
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

int eSolidPlatInterface::UnloaderPlatChunks(bChunk*)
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
