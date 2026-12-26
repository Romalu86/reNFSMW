#include "../../../indep/src/Identifiers/RenderingFlags.hpp"
#include "GraphicsShadowMeshes.hpp"
#include "GraphicsEffect.hpp"
#include "GraphicsSubmission.hpp"
#include "../../../indep/src/world/Scenery.hpp"
#include "../../../indep/src/ecstasy/Texture.hpp"
#include "../../../indep/src/ecstasy/eMath.hpp"
#include <cstring>
#include <new>

ShadowMapMeshManager* shadowMapMeshManager;
#pragma bss_seg(push, ".bss$844")
int shadowMeshColourSequence;
#pragma bss_seg(pop)
bool stopAfterFirstShadowMesh;

void (*SectionConnectionCallback)(ScenerySectionHeader*);
void (*SectionDisconnectionCallback)(ScenerySectionHeader*);
namespace SimpleModelAnim { bool IsAnimatedModel(unsigned int hash); }

void* ShadowMapMesh::operator new(std::size_t size)
{
    return bOMalloc(shadowMapMeshManager->Pool);
}

void ShadowMapMesh::operator delete(void* memory)
{
    bFree(shadowMapMeshManager->Pool,memory);
}

ShadowMapMesh::ShadowMapMesh(int section, unsigned int indices, unsigned int vertices)
{
    SectionNumber = section;
    VertexCapacity = vertices;
    IndexCount = 0;
    graphicsDevice->CreateVertexBuffer(vertices*12u,D3DUSAGE_WRITEONLY,0,
        D3DPOOL_MANAGED,&VertexBuffer,0);
    IndexCapacity = indices;
    graphicsDevice->CreateIndexBuffer(indices*2u,D3DUSAGE_WRITEONLY,D3DFMT_INDEX16,
        D3DPOOL_MANAGED,&IndexBuffer,0);
    int colour = shadowMeshColourSequence;
    if (colour % 8 == 7)
        colour = static_cast<int>(static_cast<unsigned int>(colour)+1u);
    if (colour % 8 == 0)
        colour = static_cast<int>(static_cast<unsigned int>(colour)+1u);
    Colour.x = (colour & 1) ? 1.0f : 0.0f;
    Colour.y = (colour & 2) ? 1.0f : 0.0f;
    Colour.z = (colour & 4) ? 1.0f : 0.0f;
    shadowMeshColourSequence = static_cast<int>(static_cast<unsigned int>(colour)+1u);
    Colour.w = 1.0f;
}

ShadowMapMesh::~ShadowMapMesh()
{
    if (VertexBuffer)
        VertexBuffer->Release();
    if (IndexBuffer)
        IndexBuffer->Release();
}

void ShadowMapMesh::Lock()
{
    IndexCount = 0;
    IndexWrite = 0;
    VertexCount = 0;
    VertexWrite = 0;
    if (IndexBuffer)
        IndexBuffer->Lock(0,0,reinterpret_cast<void**>(&IndexWrite),0);
    if (VertexBuffer)
        VertexBuffer->Lock(0,0,reinterpret_cast<void**>(&VertexWrite),0);
}

void ShadowMapMesh::Draw()
{
    if (!VertexBuffer || !IndexBuffer)
        return;
    graphicsDevice->SetStreamSource(0,VertexBuffer,0,12);
    if (IndexCount)
    {
        graphicsDevice->SetIndices(IndexBuffer);
        graphicsDevice->DrawIndexedPrimitive(D3DPT_TRIANGLELIST,0,0,
            VertexCount,0,static_cast<unsigned int>(static_cast<int>(IndexCount)/3));
    }
}

void ShadowMapMeshManager::Render(eView* view)
{
    if (Meshes.IsEmpty())
        return;
    GraphicsEffect* effect=graphicsEffects[shadowDepthFormatMode ? 20 : 29];
    currentGraphicsEffect=effect;
    effect->Setup();
    graphicsDevice->SetVertexDeclaration(effect->VertexDeclaration);
    unsigned int passes;
    effect->Effect->Begin(&passes,0);
    effect->Effect->BeginPass(0);
    SetGraphicsWorldTransform(&eMathIdentityMatrix,view->ID);
    effect->Effect->CommitChanges();
    bNode* listNode=Meshes.GetHead();
    while (listNode!=Meshes.EndOfList())
    {
        ShadowMapMesh* mesh=listNode ? reinterpret_cast<ShadowMapMesh*>(
            reinterpret_cast<unsigned char*>(listNode)-offsetof(ShadowMapMesh,Links)) : 0;
        mesh->Draw();
        if (stopAfterFirstShadowMesh)
            break;
        listNode=mesh->Links.Next;
    }
    effect->Effect->EndPass();
    effect->Cleanup();
    effect->Effect->End();
    currentGraphicsEffect=0;
    graphicsDevice->SetRenderState(D3DRS_CULLMODE,D3DCULL_CW);
}

void ShadowMapMesh::Append(eSolid* solid, const bMatrix4* transform)
{
    if (!IndexWrite || !VertexWrite)
        return;
    unsigned char* platform = reinterpret_cast<unsigned char*>(solid->PlatInfo);
    int count;
    std::memcpy(&count,platform+MESH_PLATFORM_OFFSET_MESH_COUNT,sizeof(count));
    unsigned char* previous = 0;
    unsigned int vertexOffset = 0;
    for (int i=0; i<count; ++i)
    {
        unsigned char* records = 0;
        std::memcpy(&records,platform+MESH_PLATFORM_OFFSET_MESH_RECORDS,sizeof(records));
        unsigned char* record = records + static_cast<unsigned int>(i)*104u;
        unsigned int bytes;
        std::memcpy(&bytes,record+MESH_RECORD_OFFSET_VERTEX_BYTES,sizeof(bytes));
        if (bytes > 0)
        {
            if (previous)
            {
                GraphicsEffect* effect;
                std::memcpy(&effect,previous+MESH_RECORD_OFFSET_EFFECT,sizeof(effect));
                unsigned int previousBytes;
                std::memcpy(&previousBytes,previous+MESH_RECORD_OFFSET_VERTEX_BYTES,sizeof(previousBytes));
                vertexOffset += previousBytes/static_cast<unsigned int>(effect->VertexStride);
            }
            previous = record;
        }
        unsigned short* indices;
        std::memcpy(&indices,platform+MESH_PLATFORM_OFFSET_INDEX_BUFFER,sizeof(indices));
        unsigned int firstIndex, triangles;
        std::memcpy(&firstIndex,record+MESH_RECORD_OFFSET_FIRST_INDEX,sizeof(firstIndex));
        std::memcpy(&triangles,record+MESH_RECORD_OFFSET_TRIANGLES,sizeof(triangles));
        indices += firstIndex;
        const unsigned int indicesAdded = triangles*3u;
        for (unsigned int triangle=0; triangle<triangles; ++triangle)
        {
            *IndexWrite = static_cast<unsigned short>(*indices++ + vertexOffset + VertexCount);
            ++IndexWrite;
            *IndexWrite = static_cast<unsigned short>(*indices++ + vertexOffset + VertexCount);
            ++IndexWrite;
            *IndexWrite = static_cast<unsigned short>(*indices++ + vertexOffset + VertexCount);
            ++IndexWrite;
            std::memcpy(&triangles,record+MESH_RECORD_OFFSET_TRIANGLES,sizeof(triangles));
        }
        IndexCount += indicesAdded;
        std::memcpy(&count,platform+MESH_PLATFORM_OFFSET_MESH_COUNT,sizeof(count));
    }
    unsigned int previousShader = GRAPHICS_NO_PREVIOUS_SHADER;
    std::memcpy(&count,platform+MESH_PLATFORM_OFFSET_MESH_COUNT,sizeof(count));
    for (int i=0; i<count; ++i)
    {
        unsigned char* records = 0;
        std::memcpy(&records,platform+MESH_PLATFORM_OFFSET_MESH_RECORDS,sizeof(records));
        unsigned char* record = records + static_cast<unsigned int>(i)*104u;
        unsigned int shader;
        std::memcpy(&shader,record+MESH_RECORD_OFFSET_SHADER,sizeof(shader));
        if (shader != previousShader)
        {
            unsigned int bytes;
            std::memcpy(&bytes,record+MESH_RECORD_OFFSET_VERTEX_BYTES,sizeof(bytes));
            previousShader = shader;
            if (bytes)
            {
                const unsigned char* vertex;
                GraphicsEffect* effect;
                std::memcpy(&vertex,record+MESH_RECORD_OFFSET_VERTEX_DATA,sizeof(vertex));
                std::memcpy(&effect,record+MESH_RECORD_OFFSET_EFFECT,sizeof(effect));
                int vertices = static_cast<int>(bytes/static_cast<unsigned int>(effect->VertexStride));
                const int stride = graphicsEffects[shader]->VertexStride;
                for (; vertices>0; --vertices)
                {
                    bVector3 position;
                    bMulMatrix(&position,transform,reinterpret_cast<const bVector3*>(vertex));
                    *VertexWrite = position.x;
                    ++VertexWrite;
                    *VertexWrite = position.y;
                    ++VertexWrite;
                    *VertexWrite = position.z;
                    ++VertexWrite;
                    vertex += stride;
                    ++VertexCount;
                }
            }
        }
        std::memcpy(&count,platform+MESH_PLATFORM_OFFSET_MESH_COUNT,sizeof(count));
    }
}

#pragma inline_depth(0)
ShadowMapMeshManager::ShadowMapMeshManager()
{
    Pool = bNewSlotPool(80,40,"ShadowMapMeshSlotPool",0);
    if (!SectionConnectionCallback)
        SectionConnectionCallback = LoadSectionShadowMeshes;
    if (!SectionDisconnectionCallback)
        SectionDisconnectionCallback = UnloadSectionShadowMeshes;
}
#pragma inline_depth()

#pragma inline_depth(0)
ShadowMapMeshManager::~ShadowMapMeshManager()
{
    bDeleteSlotPool(Pool);
    Pool = 0;
    while (!Meshes.IsEmpty())
    {
        bNode* listNode = Meshes.RemoveHead();
        ShadowMapMesh* mesh = reinterpret_cast<ShadowMapMesh*>(
            reinterpret_cast<unsigned char*>(listNode)-offsetof(ShadowMapMesh,Links));
        delete mesh;
    }
}
#pragma inline_depth()

void ShadowMapMeshManager::LoadSection(ScenerySectionHeader* section)
{
    SceneryInstance* instances[4096];
    eSolid* solids[4096];
    int selectedCount = 0;
    unsigned int totalIndices = 0, totalVertices = 0;
    for (int i=0; i<section->NumSceneryInstances; ++i)
    {
        SceneryInstance* instance = &section->pSceneryInstance[i];
        SceneryInfo* info = &section->pSceneryInfo[instance->SceneryInfoNumber];
        if (SimpleModelAnim::IsAnimatedModel(info->NameHash[0]))
            continue;
        if ((instance->ExcludeFlags & SCENERY_SHADOW_EXCLUDED)
            || !(instance->ExcludeFlags & SCENERY_SHADOW_CASTER_FLAGS))
            continue;
        eModel* model = info->pModel[0];
        if (!model || !model->Solid)
            continue;
        eSolid* solid = model->Solid;
        unsigned char* platform = reinterpret_cast<unsigned char*>(solid->PlatInfo);
        int count;
        std::memcpy(&count,platform+MESH_PLATFORM_OFFSET_MESH_COUNT,sizeof(count));
        unsigned int indices = 0, vertices = 0;
        bool collect = count > 0;
        unsigned char* records = 0;
        if (count > 0)
            std::memcpy(&records,platform+MESH_PLATFORM_OFFSET_MESH_RECORDS,sizeof(records));
        for (int part=0; part<count; ++part)
        {
            const unsigned char* record = records + static_cast<unsigned int>(part)*104u;
            unsigned int segmentIndices, bytes, shader;
            std::memcpy(&segmentIndices,record+MESH_RECORD_OFFSET_SEGMENT_INDICES,sizeof(segmentIndices));
            indices += segmentIndices;
            std::memcpy(&bytes,record+MESH_RECORD_OFFSET_VERTEX_BYTES,sizeof(bytes));
            if (bytes > 0)
            {
                GraphicsEffect* effect;
                std::memcpy(&effect,record+MESH_RECORD_OFFSET_EFFECT,sizeof(effect));
                vertices += bytes/static_cast<unsigned int>(effect->VertexStride);
            }
            std::memcpy(&shader,record+MESH_RECORD_OFFSET_SHADER,sizeof(shader));
            if (shader!=0 && shader!=3 && shader!=5 && shader!=1 && shader!=6)
            {
                collect = false;
                break;
            }
            const unsigned char textureIndex = record[MESH_RECORD_OFFSET_TEXTURE_INDEX];
            TextureInfo* texture = solid->pTextureTable[textureIndex].pTextureInfo;
            if (!texture || texture->AlphaUsageType == 1)
            {
                collect = false;
                break;
            }
        }
        if (collect)
        {
            totalIndices += indices;
            totalVertices += vertices;
            instances[selectedCount] = instance;
            solids[selectedCount] = solid;
            ++selectedCount;
        }
        if (std::strncmp(solid->Name,"SHADOW",6)==0)
            instance->ExcludeFlags |= SCENERY_SHADOW_SHADOW_ONLY;
    }
    if (static_cast<int>(totalIndices)<=0 || static_cast<int>(totalVertices)<=0
        || static_cast<int>(pcVideoSettingsWords[32])<=0)
        return;
    void* allocation = ShadowMapMesh::operator new(sizeof(ShadowMapMesh));
    ShadowMapMesh* mesh;
    try
    {
        mesh = allocation ? ::new (allocation) ShadowMapMesh(
            section->SectionNumber,totalIndices,totalVertices) : 0;
    }
    catch (...)
    {
        ShadowMapMesh::operator delete(allocation);
        throw;
    }
    mesh->Lock();
    for (int i=0; i<selectedCount; ++i)
    {
        SceneryInstance* instance = instances[i];
        bMatrix4 transform;
        instance->GetRotation(&transform);
        transform.v3.x = instance->Position[0];
        transform.v3.y = instance->Position[1];
        transform.v3.z = instance->Position[2];
        transform.v3.w = 1.0f;
        mesh->Append(solids[i],&transform);
        instance->ExcludeFlags |= SCENERY_SHADOW_MESH_MERGED;
    }
    if (mesh->IndexBuffer)
        mesh->IndexBuffer->Unlock();
    IDirect3DVertexBuffer9* vertices = mesh->VertexBuffer;
    mesh->IndexWrite = 0;
    if (vertices)
        vertices->Unlock();
    mesh->VertexWrite = 0;
    Meshes.AddTail(&mesh->Links);
}

#pragma optimize("y", off)
#pragma inline_depth(0)
void ShadowMapMeshManager::UnloadSection(ScenerySectionHeader* section)
{
    bNode* listNode = Meshes.GetHead();
    while (listNode != Meshes.EndOfList())
    {
        ShadowMapMesh* mesh = listNode ? reinterpret_cast<ShadowMapMesh*>(
            reinterpret_cast<unsigned char*>(listNode)-offsetof(ShadowMapMesh,Links)) : 0;
        if (mesh->SectionNumber == section->SectionNumber)
        {
            mesh->Links.Remove();
            delete mesh;
            return;
        }
        listNode = mesh->Links.Next;
    }
}
#pragma inline_depth()
#pragma optimize("", on)

void LoadSectionShadowMeshes(ScenerySectionHeader* section)
{
    shadowMapMeshManager->LoadSection(section);
}
void UnloadSectionShadowMeshes(ScenerySectionHeader* section)
{
    shadowMapMeshManager->UnloadSection(section);
}

void InitializeShadowMapMeshManager()
{
    void* allocation = ::operator new(sizeof(ShadowMapMeshManager));
    try
    {
        shadowMapMeshManager = allocation
            ? ::new (allocation) ShadowMapMeshManager : 0;
    }
    catch (...)
    {
        ::operator delete(allocation);
        throw;
    }
}
