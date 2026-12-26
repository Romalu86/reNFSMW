#pragma once
#include "GraphicsResources.hpp"
#include "../../../indep/bware/inc/bSlotPool.hpp"
#include "../../../indep/bware/inc/bMath.hpp"
#include <cstddef>

struct ScenerySectionHeader;
class eSolid;

class ShadowMapMesh
{
public:
    virtual ~ShadowMapMesh();
    __declspec(align(16)) bNode Links;
    int SectionNumber;
    __declspec(align(16)) bVector4 Colour;
    unsigned int IndexCount;
    IDirect3DIndexBuffer9* IndexBuffer;
    unsigned short* IndexWrite;
    unsigned int IndexCapacity;
    unsigned int VertexCount;
    float* VertexWrite;
    IDirect3DVertexBuffer9* VertexBuffer;
    unsigned int VertexCapacity;

    ShadowMapMesh(int section, unsigned int indices, unsigned int vertices);
    static void* operator new(std::size_t size);
    static void operator delete(void* memory);
    void Lock();
    void Append(eSolid* solid, const bMatrix4* transform);
    void Draw();
};
class ShadowMapMeshManager
{
public:
    bList Meshes;
    SlotPool* Pool;
    ShadowMapMeshManager();
    ~ShadowMapMeshManager();
    void LoadSection(ScenerySectionHeader* section);
    void UnloadSection(ScenerySectionHeader* section);
    void Render(eView* view);
};

extern ShadowMapMeshManager* shadowMapMeshManager;
void LoadSectionShadowMeshes(ScenerySectionHeader* section);
void UnloadSectionShadowMeshes(ScenerySectionHeader* section);
void InitializeShadowMapMeshManager();
