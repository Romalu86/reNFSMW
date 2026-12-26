#pragma once
#include <cstring>
#include "../../bware/inc/bList.hpp"
#include "../../bware/inc/bSlotPool.hpp"
#include "../ecstasy/Ecstasy.hpp"
#include "FEPackageData.hpp"
#include <cstddef>
class FEObject;
struct FEClipInfo;
extern SlotPool* mpobFERenderObjectSlotPool;
extern SlotPool* FERenderEPolySlotPool;
extern SlotPool* FERenderEPolySlotPoolOverflow;

class FERenderEPoly : public bTNode<FERenderEPoly>
{
public:
    ePoly EPoly;
    TextureInfo* pTexture;
    TextureInfo* pTextureMask;
    static void* operator new(std::size_t size);
    static void operator delete(void* ptr);
};

class FERenderObject : public bTNode<FERenderObject>
{
public:
    FEObject* mpobOwner;
    unsigned int mulFlags,mulNumTimesRendered;
    TextureInfo* mpobTexture;
    bTList<FERenderEPoly> mobPolyList;
    unsigned int mPolyCount;
    __declspec(align(16)) bMatrix4 mstTransform;
    FERenderObject(FEObject* pOwner,TextureInfo* pTexture);
    ~FERenderObject();
    static void* operator new(std::size_t size);
    static void operator delete(void* ptr);
    static void Initialize();
    static void Terminate();
    void SetTransform(bMatrix4* pMatrix);
    FERenderEPoly* AddPoly(float x0,float y0,float x1,float y1,float z,float s0,float t0,float s1,float t1,unsigned int* colors,FEPackageRenderInfo* pkg_render_info);
    void AddPoly(float x0,float y0,float x1,float y1,float z,float s0,float t0,float s1,float t1,unsigned int* colors,TextureInfo* texture,FEPackageRenderInfo* pkg_render_info);
    void AddPoly(float x0,float y0,float x1,float y1,float z,float s0,float t0,float s1,float t1,unsigned int* in_colors,FEClipInfo* pClipInfo,FEPackageRenderInfo* pkg_render_info);
    void AddPolyWithMask(float x0,float y0,float x1,float y1,float z,float s0,float t0,float s1,float t1,float s2,float t2,float s3,float t3,unsigned int* colors,TextureInfo* texture,TextureInfo* textureMask);
    void AddPolyWithRotatedMask(float x0,float y0,float x1,float y1,float z,float s0,float t0,float s1,float t1,float s2,float t2,float s3,float t3,float s4,float t4,float s5,float t5,unsigned int* colors,TextureInfo* texture,TextureInfo* textureMask);
    unsigned int CountPolys();
    FEObject* GetObject() const;
    void SetTexture(TextureInfo* texture);
    void ReadyToRender();
    bool IsReadyToRender();
    void DeleteMeAfterRendering();
    bool ShouldIBeDeletedAfterRendering();
    void Render();
    void Clear(FEPackageRenderInfo* pkg_render_info);
private:
    unsigned int ClipGeneral(FEClipInfo* pClipInfo,bVector3* v,bVector2* uv,bVector4* colors,bVector3* nv,bVector2* nuv,bVector4* ncolors);
    unsigned int ClipAligned(FEClipInfo* pClipInfo,bVector3* v,bVector2* uv,bVector4* colors,bVector3* nv,bVector2* nuv,bVector4* ncolors);
};

inline void* FERenderObject::operator new(std::size_t size) { return bOMalloc(mpobFERenderObjectSlotPool); }

inline void FERenderObject::operator delete(void* ptr) { bFree(mpobFERenderObjectSlotPool,ptr); }

inline void FERenderObject::ReadyToRender() { mulFlags|=2; }

inline bool FERenderObject::IsReadyToRender() { return (mulFlags&2)!=0; }

inline void FERenderObject::SetTexture(TextureInfo* texture) { mpobTexture=texture; }

inline void FERenderObject::SetTransform(bMatrix4* pMatrix)
{ std::memcpy(&mstTransform,pMatrix,sizeof(mstTransform)); }
