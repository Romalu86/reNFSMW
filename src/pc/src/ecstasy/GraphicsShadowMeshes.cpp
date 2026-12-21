#include "GraphicsShadowMeshes.hpp"
#include "GraphicsEffect.hpp"
#include "GraphicsSubmission.hpp"
#include "../../../indep/src/world/Scenery.hpp"
#include "../../../indep/src/ecstasy/Texture.hpp"
#include "../../../indep/src/ecstasy/eMath.hpp"
#include <cstring>
#include <new>

ShadowMapMeshManager* shadowMapMeshManager; //00982D10
#pragma bss_seg(push, ".bss$844")
int shadowMeshColourSequence;              //0098856C
#pragma bss_seg(pop)
bool stopAfterFirstShadowMesh;             //00988570
// Existing original callback identities shared by scenery loading/unloading.
void (*SectionConnectionCallback)(ScenerySectionHeader*);    //009A3A40
void (*SectionDisconnectionCallback)(ScenerySectionHeader*); //009A3A44
namespace SimpleModelAnim { bool IsAnimatedModel(unsigned int hash); }

// PC006C9780..006C9791 and the inlined allocation in006D7E09..006D7E18.
void* ShadowMapMesh::operator new(std::size_t)
{
    return bOMalloc(shadowMapMeshManager->Pool);
}

// PC006C97A0..006C97B8. The deleting wrapper and constructor unwind use
// this same class-specific allocator pair; no separate heap is introduced.
void ShadowMapMesh::operator delete(void* memory)
{
    bFree(shadowMapMeshManager->Pool,memory);
}

// PC006D7B30..006D7C0F. Native does not initialize list links or lock cursors.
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

// PC006D7C10..006D7C35. Native leaves the released pointer fields unchanged.
ShadowMapMesh::~ShadowMapMesh()
{
    if (VertexBuffer)
        VertexBuffer->Release();
    if (IndexBuffer)
        IndexBuffer->Release();
}

// PC006C9810..006C985F.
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

// PC006C9AA0..006C9B11. Native binds the vertex buffer even when the
// index count is zero; the division of the count uses signed arithmetic.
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

// PC006D7F70..006D806A. One selected effect/pass is used for the entire
// list. The native debug byte may stop traversal after its first mesh.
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
    bNode* link=Meshes.GetHead();
    while (link!=Meshes.EndOfList())
    {
        ShadowMapMesh* mesh=link ? reinterpret_cast<ShadowMapMesh*>(
            reinterpret_cast<unsigned char*>(link)-offsetof(ShadowMapMesh,Links)) : 0;
        mesh->Draw();
        if (stopAfterFirstShadowMesh)
            break;
        link=mesh->Links.Next;
    }
    effect->Effect->EndPass();
    effect->Cleanup();
    effect->Effect->End();
    currentGraphicsEffect=0;
    graphicsDevice->SetRenderState(D3DRS_CULLMODE,D3DCULL_CW);
}

// PC006C9860..006C9A6B. The platform records remain opaque serialized104-
// byte data. The first pass rebases triangle indices, then the second pass
// copies each distinct shader group's positions through the actual matrix.
void ShadowMapMesh::Append(eSolid* solid, const bMatrix4* transform)
{
    if (!IndexWrite || !VertexWrite)
        return;
    unsigned char* platform = reinterpret_cast<unsigned char*>(solid->PlatInfo);
    int count;
    std::memcpy(&count,platform+0x10,sizeof(count));
    unsigned char* previous = 0;
    unsigned int vertexOffset = 0;
    for (int i=0; i<count; ++i)
    {
        unsigned char* records = 0;
        std::memcpy(&records,platform+0x14,sizeof(records));
        unsigned char* record = records + static_cast<unsigned int>(i)*104u;
        unsigned int bytes;
        std::memcpy(&bytes,record+0x50,sizeof(bytes));
        if (bytes > 0)
        {
            if (previous)
            {
                GraphicsEffect* effect;
                std::memcpy(&effect,previous+0x34,sizeof(effect));
                unsigned int previousBytes;
                std::memcpy(&previousBytes,previous+0x50,sizeof(previousBytes));
                vertexOffset += previousBytes/static_cast<unsigned int>(effect->VertexStride);
            }
            previous = record;
        }
        unsigned short* indices;
        std::memcpy(&indices,platform+0x24,sizeof(indices));
        unsigned int firstIndex, triangles;
        std::memcpy(&firstIndex,record+0x44,sizeof(firstIndex));
        std::memcpy(&triangles,record+0x40,sizeof(triangles));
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
            std::memcpy(&triangles,record+0x40,sizeof(triangles));
        }
        IndexCount += indicesAdded;
        std::memcpy(&count,platform+0x10,sizeof(count));
    }
    unsigned int previousShader = 0xFFFFFFFFu;
    std::memcpy(&count,platform+0x10,sizeof(count));
    for (int i=0; i<count; ++i)
    {
        unsigned char* records = 0;
        std::memcpy(&records,platform+0x14,sizeof(records));
        unsigned char* record = records + static_cast<unsigned int>(i)*104u;
        unsigned int shader;
        std::memcpy(&shader,record+0x30,sizeof(shader));
        if (shader != previousShader)
        {
            unsigned int bytes;
            std::memcpy(&bytes,record+0x50,sizeof(bytes));
            previousShader = shader;
            if (bytes)
            {
                const unsigned char* vertex;
                GraphicsEffect* effect;
                std::memcpy(&vertex,record+0x4C,sizeof(vertex));
                std::memcpy(&effect,record+0x34,sizeof(effect));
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
        std::memcpy(&count,platform+0x10,sizeof(count));
    }
}

// PC006DC430..006DC4A8. Existing non-null callbacks are preserved.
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

// PC006DC4B0..006DC507 plus the existing list-destruction emission006D9A00.
// Native deletes/nulls the pool before destroying any remaining list nodes.
#pragma inline_depth(0)
ShadowMapMeshManager::~ShadowMapMeshManager()
{
    bDeleteSlotPool(Pool);
    Pool = 0;
    while (!Meshes.IsEmpty())
    {
        bNode* link = Meshes.RemoveHead();
        ShadowMapMesh* mesh = reinterpret_cast<ShadowMapMesh*>(
            reinterpret_cast<unsigned char*>(link)-offsetof(ShadowMapMesh,Links));
        delete mesh;
    }
}
#pragma inline_depth()

// PC006D7C40..006D7F0E. All qualifying segments must have supported shaders
// and opaque textures. Native keeps two4096-entry stack arrays without an
// additional capacity guard, then creates one mesh for the section.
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
        if ((instance->ExcludeFlags & 0x40000000u)
            || !(instance->ExcludeFlags & 0x300000u))
            continue;
        eModel* model = info->pModel[0];
        if (!model || !model->Solid)
            continue;
        eSolid* solid = model->Solid;
        unsigned char* platform = reinterpret_cast<unsigned char*>(solid->PlatInfo);
        int count;
        std::memcpy(&count,platform+0x10,sizeof(count));
        unsigned int indices = 0, vertices = 0;
        bool collect = count > 0;
        unsigned char* records = 0;
        if (count > 0)
            std::memcpy(&records,platform+0x14,sizeof(records));
        for (int part=0; part<count; ++part)
        {
            const unsigned char* record = records + static_cast<unsigned int>(part)*104u;
            unsigned int segmentIndices, bytes, shader;
            std::memcpy(&segmentIndices,record+0x5C,sizeof(segmentIndices));
            indices += segmentIndices;
            std::memcpy(&bytes,record+0x50,sizeof(bytes));
            if (bytes > 0)
            {
                GraphicsEffect* effect;
                std::memcpy(&effect,record+0x34,sizeof(effect));
                vertices += bytes/static_cast<unsigned int>(effect->VertexStride);
            }
            std::memcpy(&shader,record+0x30,sizeof(shader));
            if (shader!=0 && shader!=3 && shader!=5 && shader!=1 && shader!=6)
            {
                collect = false;
                break;
            }
            const unsigned char textureIndex = record[0x18];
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
            instance->ExcludeFlags |= 0x10u;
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
        instance->ExcludeFlags |= 0x04000000u;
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

// PC006D7F10..006D7F63. Only the first matching section mesh is removed.
#pragma optimize("y", off)
#pragma inline_depth(0)
void ShadowMapMeshManager::UnloadSection(ScenerySectionHeader* section)
{
    bNode* link = Meshes.GetHead();
    while (link != Meshes.EndOfList())
    {
        ShadowMapMesh* mesh = link ? reinterpret_cast<ShadowMapMesh*>(
            reinterpret_cast<unsigned char*>(link)-offsetof(ShadowMapMesh,Links)) : 0;
        if (mesh->SectionNumber == section->SectionNumber)
        {
            mesh->Links.Remove();
            delete mesh;
            return;
        }
        link = mesh->Links.Next;
    }
}
#pragma inline_depth()
#pragma optimize("", on)

// PC006DC3F0..006DC401 and006DC410..006DC421, installed callback bodies.
void LoadSectionShadowMeshes(ScenerySectionHeader* section)
{
    shadowMapMeshManager->LoadSection(section);
}
void UnloadSectionShadowMeshes(ScenerySectionHeader* section)
{
    shadowMapMeshManager->UnloadSection(section);
}

// PC006DC510..006DC570 with its scalar-construction unwind boundary.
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
