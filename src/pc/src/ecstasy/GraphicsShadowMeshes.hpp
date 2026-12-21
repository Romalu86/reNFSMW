#pragma once
#include "GraphicsResources.hpp"
#include "../../../indep/bware/inc/bSlotPool.hpp"
#include "../../../indep/bware/inc/bMath.hpp"
#include <cstddef>

struct ScenerySectionHeader;
class eSolid;

// PC-only type spelling. The member alignment declarations express the
// observed+10 link and+20 colour boundaries; they are not original syntax.
// There are no stand-in members for the untouched alignment bytes.
class ShadowMapMesh
{
public:
    virtual ~ShadowMapMesh();
    __declspec(align(16)) bNode Links;          //10
    int SectionNumber;               //18
    __declspec(align(16)) bVector4 Colour;      //20
    unsigned int IndexCount;         //30
    IDirect3DIndexBuffer9* IndexBuffer;//34
    unsigned short* IndexWrite;      //38
    unsigned int IndexCapacity;      //3C
    unsigned int VertexCount;        //40
    float* VertexWrite;              //44
    IDirect3DVertexBuffer9* VertexBuffer;//48
    unsigned int VertexCapacity;     //4C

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
#if defined(_M_IX86) || defined(__i386__)
static_assert(sizeof(ShadowMapMesh)==80,"Native shadow mesh allocation");
static_assert(offsetof(ShadowMapMesh,Links)==0x10,"Native shadow mesh link boundary");
static_assert(offsetof(ShadowMapMesh,Colour)==0x20,"Native shadow mesh colour boundary");
static_assert(sizeof(ShadowMapMeshManager)==12,"Native shadow manager allocation");
#endif
extern ShadowMapMeshManager* shadowMapMeshManager;
void LoadSectionShadowMeshes(ScenerySectionHeader* section);
void UnloadSectionShadowMeshes(ScenerySectionHeader* section);
void InitializeShadowMapMeshManager();
