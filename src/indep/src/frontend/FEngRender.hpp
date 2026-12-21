#pragma once
#include "../../bware/inc/bMath.hpp"
#include "../feng/FEObject.h"
#include "FEPackageData.hpp"
class FEGroup;
class FEImage;
class FEColoredImage;
class FEMultiImage;
class FEMovie;
class FEModel;
class FEString;
struct TextureInfo;
// Original type names and fields; native96-byte clip info and176-byte context.
struct __declspec(align(16)) FEClipInfo
{
    bVector3 normals[4];
    float constants[4];
    unsigned int flags;
};
struct __declspec(align(16)) RenderContext
{
    bMatrix4 matrix;
    FEClipInfo clipInfo;
    FEGroup* group;
    FEObject* clipObject;
    unsigned char a,r,g,b;
};
class cFEngRender
{
public:
    cFEngRender();
    ~cFEngRender();
    RenderContext* GetRenderContext(unsigned short);
    void RenderObject(FEObject*,FEPackageRenderInfo*);
    void RemoveCachedRender(FEObject*,FEPackageRenderInfo*);
    void GenerateRenderContext(unsigned short,FEObject*);
    void PrepForPackage(FEPackage*);
    void PackageFinished(FEPackage*);
    void AddToRenderList(FEObject*);
    static cFEngRender* mInstance;
private:
    FEClipInfo* MakeRenderMatrix(FEObjData*,bMatrix4*,FEColor&,int,float);
    void RenderCBVImage(FEColoredImage*,FERenderObject*,FEPackageRenderInfo*);
    void RenderImage(FEImage*,FERenderObject*,FEPackageRenderInfo*);
    void RenderString(FEString*,FERenderObject*,FEPackageRenderInfo*);
    void RenderModel(FEModel*,FERenderObject*);
    void RenderMovie(FEMovie*,FERenderObject*,FEPackageRenderInfo*);
    void RenderMultiImage(FEMultiImage*,FERenderObject*,FEPackageRenderInfo*);
    void GenerateClipInfo(RenderContext*);
    FERenderObject* FindCachedRender(FEObject*);
    FERenderObject* CreateCachedRender(FEObject*,TextureInfo*);
    unsigned int Highwater;
    RenderContext RContexts[180]; // Native clear1EF0 dwords; PS2 has160 entries.
};
unsigned int FEngColorToEpolyColor(FEColor);
