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
// Original fields, native ePoly aligned at10, textureB0/maskB4; sizeC0.
class FERenderEPoly : public bTNode<FERenderEPoly>
{
public:
    ePoly EPoly;
    TextureInfo* pTexture;
    TextureInfo* pTextureMask;
    static void* operator new(std::size_t);
    static void operator delete(void*);
};
// Native matrix starts30 and object ends70. Alignment is a C++ layout property.
class FERenderObject : public bTNode<FERenderObject>
{
public:
    FEObject* mpobOwner;
    unsigned int mulFlags,mulNumTimesRendered;
    TextureInfo* mpobTexture;
    bTList<FERenderEPoly> mobPolyList;
    unsigned int mPolyCount;
    __declspec(align(16)) bMatrix4 mstTransform;
    FERenderObject(FEObject*,TextureInfo*);
    ~FERenderObject();
    static void* operator new(std::size_t);
    static void operator delete(void*);
    static void Initialize();
    static void Terminate();
    void SetTransform(bMatrix4*);
    FERenderEPoly* AddPoly(float,float,float,float,float,float,float,float,float,unsigned int*,FEPackageRenderInfo*);
    void AddPoly(float,float,float,float,float,float,float,float,float,unsigned int*,TextureInfo*,FEPackageRenderInfo*);
    void AddPoly(float,float,float,float,float,float,float,float,float,unsigned int*,FEClipInfo*,FEPackageRenderInfo*);
    void AddPolyWithMask(float,float,float,float,float,float,float,float,float,float,float,float,float,unsigned int*,TextureInfo*,TextureInfo*);
    void AddPolyWithRotatedMask(float,float,float,float,float,float,float,float,float,float,float,float,float,float,float,float,float,unsigned int*,TextureInfo*,TextureInfo*);
    unsigned int CountPolys();
    FEObject* GetObject() const;
    void SetTexture(TextureInfo*);
    void ReadyToRender();
    bool IsReadyToRender();
    void DeleteMeAfterRendering();
    bool ShouldIBeDeletedAfterRendering();
    void Render();
    void Clear(FEPackageRenderInfo*);
private:
    unsigned int ClipGeneral(FEClipInfo*,bVector3*,bVector2*,bVector4*,bVector3*,bVector2*,bVector4*);
    unsigned int ClipAligned(FEClipInfo*,bVector3*,bVector2*,bVector4*,bVector3*,bVector2*,bVector4*);
};


inline void* FERenderObject::operator new(std::size_t) { return bOMalloc(mpobFERenderObjectSlotPool); }


inline void FERenderObject::operator delete(void* ptr) { bFree(mpobFERenderObjectSlotPool,ptr); }


inline void FERenderObject::ReadyToRender() { mulFlags|=2; }


inline bool FERenderObject::IsReadyToRender() { return (mulFlags&2)!=0; }


inline void FERenderObject::SetTexture(TextureInfo* texture) { mpobTexture=texture; }


inline void FERenderObject::SetTransform(bMatrix4* pMatrix)
{ std::memcpy(&mstTransform,pMatrix,sizeof(mstTransform)); }
