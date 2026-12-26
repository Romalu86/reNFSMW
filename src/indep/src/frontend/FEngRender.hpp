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
    RenderContext* GetRenderContext(unsigned short contextId);
    void RenderObject(FEObject* object,FEPackageRenderInfo* pkg_render_info);
    void RemoveCachedRender(FEObject* object,FEPackageRenderInfo* sp);
    void GenerateRenderContext(unsigned short GroupContext,FEObject* pObject);
    void PrepForPackage(FEPackage* pPackage);
    void PackageFinished(FEPackage* pPackage);
    void AddToRenderList(FEObject* pObject);
    static cFEngRender* mInstance;
private:
    FEClipInfo* MakeRenderMatrix(FEObjData* pData,bMatrix4* trans,FEColor& color,int GroupIndex,float extra_scale);
    void RenderCBVImage(FEColoredImage* image,FERenderObject* cached,FEPackageRenderInfo* pkg_render_info);
    void RenderImage(FEImage* image,FERenderObject* cached,FEPackageRenderInfo* pkg_render_info);
    void RenderString(FEString* text,FERenderObject* cached,FEPackageRenderInfo* pkg_render_info);
    void RenderModel(FEModel* model,FERenderObject* cached);
    void RenderMovie(FEMovie* movie,FERenderObject* cached,FEPackageRenderInfo* pkg_render_info);
    void RenderMultiImage(FEMultiImage* image,FERenderObject* cached,FEPackageRenderInfo* pkg_render_info);
    void GenerateClipInfo(RenderContext* context);
    FERenderObject* FindCachedRender(FEObject* object);
    FERenderObject* CreateCachedRender(FEObject* object,TextureInfo* texture_info);
    unsigned int Highwater;
    RenderContext RContexts[180];
};
unsigned int FEngColorToEpolyColor(FEColor c);
