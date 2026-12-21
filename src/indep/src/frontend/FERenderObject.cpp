#include "ferenderobject.hpp"
#include "FEngRender.hpp"
#include <cstring>
SlotPool* mpobFERenderObjectSlotPool;
#pragma bss_seg(push, ".bss$741")
SlotPool* FERenderEPolySlotPool;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$742")
SlotPool* FERenderEPolySlotPoolOverflow;
#pragma bss_seg(pop)


void FERenderObject::Initialize()
{
    mpobFERenderObjectSlotPool=bNewSlotPool(sizeof(FERenderObject),384,"FERenderObjectSlotPool",0);
    FERenderEPolySlotPool=bNewSlotPool(sizeof(FERenderEPoly),840,"FERenderEPolySlotPool",0);
}


void FERenderObject::Terminate()
{
    bDeleteSlotPool(mpobFERenderObjectSlotPool);
    mpobFERenderObjectSlotPool=0;
    bDeleteSlotPool(FERenderEPolySlotPool);
}


FERenderObject::FERenderObject(FEObject* pOwner,TextureInfo* pTexture)
    : mpobOwner(pOwner),mulFlags(0),mulNumTimesRendered(0),mpobTexture(pTexture),mobPolyList(),mPolyCount(0)
{
    mstTransform.v0.x=1.0f;mstTransform.v0.y=0.0f;mstTransform.v0.z=0.0f;mstTransform.v0.w=0.0f;
    mstTransform.v1.x=0.0f;mstTransform.v1.y=1.0f;mstTransform.v1.z=0.0f;mstTransform.v1.w=0.0f;
    mstTransform.v2.x=0.0f;mstTransform.v2.y=0.0f;mstTransform.v2.z=1.0f;mstTransform.v2.w=0.0f;
    mstTransform.v3.x=0.0f;mstTransform.v3.y=0.0f;mstTransform.v3.z=0.0f;mstTransform.v3.w=1.0f;
}


FERenderObject::~FERenderObject() {}



void* FERenderEPoly::operator new(std::size_t)
{
    if(FERenderEPolySlotPool->NumAllocatedSlots!=FERenderEPolySlotPool->TotalNumSlots)
        return FERenderEPolySlotPool->FastMalloc();
    if(FERenderEPolySlotPoolOverflow==0)
    {
        FERenderEPolySlotPoolOverflow=bNewSlotPool(sizeof(FERenderEPoly),512,"FERenderEPolySlotPoolOverflow",0);
        FERenderEPolySlotPoolOverflow->Flags&=~4u;
    }
    return FERenderEPolySlotPoolOverflow->Malloc();
}


void FERenderEPoly::operator delete(void* ptr)
{
    if(FERenderEPolySlotPool->IsInPool(ptr))
        FERenderEPolySlotPool->Free(ptr);
    else
    {
        FERenderEPolySlotPoolOverflow->Free(ptr);
        if(FERenderEPolySlotPoolOverflow->NumAllocatedSlots==0)
        {
            bDeleteSlotPool(FERenderEPolySlotPoolOverflow);
            FERenderEPolySlotPoolOverflow=0;
        }
    }
}


#pragma optimize("s", on)
bVector4 V4Mult(const bVector4& v,float d)
{ bVector4 result={v.x*d,v.y*d,v.z*d,v.w*d};return result; }
#pragma optimize("", on)


void FERenderObject::Render()
{
    eView* view=eGetView(0,false);
    view->FEBeginBatchRender(mPolyCount);
    for(FERenderEPoly* render=mobPolyList.GetHead();render!=mobPolyList.EndOfList();render=render->GetNext())
    {
        TextureInfo* texture=mpobTexture;
        if(render->pTexture)texture=render->pTexture;
        if(render->EPoly.GetFlags()&4)
            view->FERender(&render->EPoly,texture,render->pTextureMask,0);
        else view->FERender(&render->EPoly,texture,0);
    }
    view->FEEndBatchRender();
    ++mulNumTimesRendered;
    ReadyToRender();
}


void FERenderObject::Clear(FEPackageRenderInfo*)
{
    while(!mobPolyList.IsEmpty())
    {
        FERenderEPoly* render=mobPolyList.GetHead();
        render->Remove();
        delete render;
    }
    mPolyCount=0;
    mulNumTimesRendered=0;
    mulFlags&=~2u;
}


#pragma auto_inline(off)
FERenderEPoly* FERenderObject::AddPoly(float x0,float y0,float x1,float y1,float z,float s0,float t0,float s1,float t1,unsigned int* colors,FEPackageRenderInfo* pkg_render_info )
{
    FERenderEPoly* render=new FERenderEPoly;
    if(render)render->pTextureMask=0;
    render->pTexture=0;
    mobPolyList.AddTail(render);
    ++mPolyCount;
    ePoly* pPoly=&render->EPoly;
    pPoly->Vertices[0].x=x0;pPoly->Vertices[0].y=y0;pPoly->Vertices[0].z=z;
    pPoly->Vertices[1].x=x1;pPoly->Vertices[1].y=y0;pPoly->Vertices[1].z=z;
    pPoly->Vertices[2].x=x1;pPoly->Vertices[2].y=y1;pPoly->Vertices[2].z=z;
    pPoly->Vertices[3].x=x0;pPoly->Vertices[3].y=y1;pPoly->Vertices[3].z=z;
    bMulMatrix(&pPoly->Vertices[0],&mstTransform,&pPoly->Vertices[0]);
    bMulMatrix(&pPoly->Vertices[1],&mstTransform,&pPoly->Vertices[1]);
    bMulMatrix(&pPoly->Vertices[2],&mstTransform,&pPoly->Vertices[2]);
    bMulMatrix(&pPoly->Vertices[3],&mstTransform,&pPoly->Vertices[3]);
    pPoly->Vertices[0].z=z;pPoly->Vertices[1].z=z;pPoly->Vertices[2].z=z;pPoly->Vertices[3].z=z;
    pPoly->UVs[0][0]=s0;pPoly->UVs[0][1]=t0;
    pPoly->UVs[1][0]=s1;pPoly->UVs[1][1]=t0;
    pPoly->UVs[2][0]=s1;pPoly->UVs[2][1]=t1;
    pPoly->UVs[3][0]=s0;pPoly->UVs[3][1]=t1;
    std::memcpy(&pPoly->Colours[0],&colors[0],4);
    std::memcpy(&pPoly->Colours[1],&colors[1],4);
    std::memcpy(&pPoly->Colours[2],&colors[2],4);
    std::memcpy(&pPoly->Colours[3],&colors[3],4);
    pPoly->SetFlailer(1);
    pPoly->SetFlags(1);
    return render;
}
#pragma auto_inline(on)


void FERenderObject::AddPolyWithRotatedMask(float x0,float y0,float x1,float y1,float z,float s0,float t0,float s1,float t1,float s2,float t2,float s3,float t3,float s4,float t4,float s5,float t5,unsigned int* colors,TextureInfo* texture,TextureInfo* textureMask)
{
    FERenderEPoly* render=new FERenderEPoly;
    if(render)render->pTextureMask=0;
    render->pTexture=texture;render->pTextureMask=textureMask;
    mobPolyList.AddTail(render);
    ++mPolyCount;
    ePoly* pPoly=&render->EPoly;
    pPoly->Vertices[0].x=x0;pPoly->Vertices[0].y=y0;pPoly->Vertices[0].z=z;
    pPoly->Vertices[1].x=x1;pPoly->Vertices[1].y=y0;pPoly->Vertices[1].z=z;
    pPoly->Vertices[2].x=x1;pPoly->Vertices[2].y=y1;pPoly->Vertices[2].z=z;
    pPoly->Vertices[3].x=x0;pPoly->Vertices[3].y=y1;pPoly->Vertices[3].z=z;
    bMulMatrix(&pPoly->Vertices[0],&mstTransform,&pPoly->Vertices[0]);
    bMulMatrix(&pPoly->Vertices[1],&mstTransform,&pPoly->Vertices[1]);
    bMulMatrix(&pPoly->Vertices[2],&mstTransform,&pPoly->Vertices[2]);
    bMulMatrix(&pPoly->Vertices[3],&mstTransform,&pPoly->Vertices[3]);
    pPoly->Vertices[0].z=z;pPoly->Vertices[1].z=z;pPoly->Vertices[2].z=z;pPoly->Vertices[3].z=z;
    pPoly->UVs[0][0]=s0;pPoly->UVs[0][1]=t0;
    pPoly->UVs[1][0]=s1;pPoly->UVs[1][1]=t0;
    pPoly->UVs[2][0]=s1;pPoly->UVs[2][1]=t1;
    pPoly->UVs[3][0]=s0;pPoly->UVs[3][1]=t1;
    pPoly->SetFlags(5);
    pPoly->UVsMask[0][0]=s2;pPoly->UVsMask[0][1]=t2;
    pPoly->UVsMask[1][0]=s3;pPoly->UVsMask[1][1]=t3;
    pPoly->UVsMask[2][0]=s4;pPoly->UVsMask[2][1]=t4;
    pPoly->UVsMask[3][0]=s5;pPoly->UVsMask[3][1]=t5;
    std::memcpy(&pPoly->Colours[0],&colors[0],4);
    std::memcpy(&pPoly->Colours[1],&colors[1],4);
    std::memcpy(&pPoly->Colours[2],&colors[2],4);
    std::memcpy(&pPoly->Colours[3],&colors[3],4);
    pPoly->SetFlailer(1);
}


void FERenderObject::AddPolyWithMask(float x0,float y0,float x1,float y1,float z,float s0,float t0,float s1,float t1,float s2,float t2,float s3,float t3,unsigned int* colors,TextureInfo* texture,TextureInfo* textureMask)
{
    FERenderEPoly* render=new FERenderEPoly;
    if(render)render->pTextureMask=0;
    render->pTexture=texture;render->pTextureMask=textureMask;
    mobPolyList.AddTail(render);
    ++mPolyCount;
    ePoly* pPoly=&render->EPoly;
    pPoly->Vertices[0].x=x0;pPoly->Vertices[0].y=y0;pPoly->Vertices[0].z=z;
    pPoly->Vertices[1].x=x1;pPoly->Vertices[1].y=y0;pPoly->Vertices[1].z=z;
    pPoly->Vertices[2].x=x1;pPoly->Vertices[2].y=y1;pPoly->Vertices[2].z=z;
    pPoly->Vertices[3].x=x0;pPoly->Vertices[3].y=y1;pPoly->Vertices[3].z=z;
    bMulMatrix(&pPoly->Vertices[0],&mstTransform,&pPoly->Vertices[0]);
    bMulMatrix(&pPoly->Vertices[1],&mstTransform,&pPoly->Vertices[1]);
    bMulMatrix(&pPoly->Vertices[2],&mstTransform,&pPoly->Vertices[2]);
    bMulMatrix(&pPoly->Vertices[3],&mstTransform,&pPoly->Vertices[3]);
    pPoly->Vertices[0].z=z;pPoly->Vertices[1].z=z;pPoly->Vertices[2].z=z;pPoly->Vertices[3].z=z;
    pPoly->UVs[0][0]=s0;pPoly->UVs[0][1]=t0;
    pPoly->UVs[1][0]=s1;pPoly->UVs[1][1]=t0;
    pPoly->UVs[2][0]=s1;pPoly->UVs[2][1]=t1;
    pPoly->UVs[3][0]=s0;pPoly->UVs[3][1]=t1;
    pPoly->SetFlags(5);
    pPoly->UVsMask[0][0]=s2;pPoly->UVsMask[0][1]=t2;
    pPoly->UVsMask[1][0]=s3;pPoly->UVsMask[1][1]=t2;
    pPoly->UVsMask[2][0]=s3;pPoly->UVsMask[2][1]=t3;
    pPoly->UVsMask[3][0]=s2;pPoly->UVsMask[3][1]=t3;
    std::memcpy(&pPoly->Colours[0],&colors[0],4);
    std::memcpy(&pPoly->Colours[1],&colors[1],4);
    std::memcpy(&pPoly->Colours[2],&colors[2],4);
    std::memcpy(&pPoly->Colours[3],&colors[3],4);
    pPoly->SetFlailer(1);
}


void FERenderObject::AddPoly(float x0,float y0,float x1,float y1,float z,float s0,float t0,float s1,float t1,unsigned int* colors,TextureInfo* texture,FEPackageRenderInfo* pkg_render_info)
{
    FERenderEPoly* render=AddPoly(x0,y0,x1,y1,z,s0,t0,s1,t1,colors,pkg_render_info);
    if(render)render->pTexture=texture;
}


unsigned int ClipLeft(bVector3* pDst,bVector2* pDstUVs,bVector4* pDstColors,bVector3* pSrc,bVector2* pSrcUVs,bVector4* pSrcColors,unsigned int num_verts,float value)
{
    unsigned int new_num_verts=0;
    unsigned int last_vert=num_verts-1;
    bool bFlag=pSrc[last_vert].x>=value;
    if(bFlag)
    {
        pDst[0].x=pSrc[last_vert].x;pDst[0].y=pSrc[last_vert].y;pDst[0].z=pSrc[last_vert].z;
        pDstUVs[0]=pSrcUVs[last_vert];pDstColors[0]=pSrcColors[last_vert];
        new_num_verts=1;
    }
    for(unsigned int k=0;k<num_verts;++k)
    {
        bool inside=pSrc[k].x>=value;
        if(inside!=bFlag)
        {
            pDst[new_num_verts].x=pSrc[k].x-pSrc[last_vert].x;
            pDst[new_num_verts].y=pSrc[k].y-pSrc[last_vert].y;
            pDst[new_num_verts].z=pSrc[k].z-pSrc[last_vert].z;
            long double t=(static_cast<long double>(value)-pSrc[last_vert].x)/pDst[new_num_verts].x;
            pDst[new_num_verts].x=static_cast<float>(t*pDst[new_num_verts].x);
            pDst[new_num_verts].y=static_cast<float>(t*pDst[new_num_verts].y);
            pDst[new_num_verts].z=static_cast<float>(t*pDst[new_num_verts].z);
            pDst[new_num_verts].x+=pSrc[last_vert].x;
            pDst[new_num_verts].y+=pSrc[last_vert].y;
            pDst[new_num_verts].z+=pSrc[last_vert].z;
            float du=static_cast<float>((static_cast<long double>(pSrcUVs[k].x)-pSrcUVs[last_vert].x)*t);
            float dv=static_cast<float>((static_cast<long double>(pSrcUVs[k].y)-pSrcUVs[last_vert].y)*t);
            pDstUVs[new_num_verts].x=pSrcUVs[last_vert].x+du;
            pDstUVs[new_num_verts].y=pSrcUVs[last_vert].y+dv;
            long double color_dx=static_cast<long double>(pSrcColors[k].x)-pSrcColors[last_vert].x;
            long double color_dy=static_cast<long double>(pSrcColors[k].y)-pSrcColors[last_vert].y;
            float color_dz=pSrcColors[k].z-pSrcColors[last_vert].z;
            float color_dw=pSrcColors[k].w-pSrcColors[last_vert].w;
            float color_x=static_cast<float>(color_dx*t);
            float color_y=static_cast<float>(color_dy*t);
            float color_z=static_cast<float>(color_dz*t);
            long double color_w=color_dw*t;
            pDstColors[new_num_verts].x=color_x+pSrcColors[last_vert].x;
            pDstColors[new_num_verts].y=color_y+pSrcColors[last_vert].y;
            pDstColors[new_num_verts].z=color_z+pSrcColors[last_vert].z;
            pDstColors[new_num_verts].w=static_cast<float>(color_w+pSrcColors[last_vert].w);
            ++new_num_verts;
            bFlag=inside;
        }
        if(inside)
        {
            pDst[new_num_verts].x=pSrc[k].x;pDst[new_num_verts].y=pSrc[k].y;pDst[new_num_verts].z=pSrc[k].z;
            pDstUVs[new_num_verts]=pSrcUVs[k];pDstColors[new_num_verts]=pSrcColors[k];
            ++new_num_verts;
        }
        last_vert=k;
    }
    return new_num_verts;
}


unsigned int ClipTop(bVector3* pDst,bVector2* pDstUVs,bVector4* pDstColors,bVector3* pSrc,bVector2* pSrcUVs,bVector4* pSrcColors,unsigned int num_verts,float value)
{
    unsigned int new_num_verts=0;
    unsigned int last_vert=num_verts-1;
    bool bFlag=pSrc[last_vert].y>=value;
    if(bFlag)
    {
        pDst[0].x=pSrc[last_vert].x;pDst[0].y=pSrc[last_vert].y;pDst[0].z=pSrc[last_vert].z;
        pDstUVs[0]=pSrcUVs[last_vert];pDstColors[0]=pSrcColors[last_vert];
        new_num_verts=1;
    }
    for(unsigned int k=0;k<num_verts;++k)
    {
        bool inside=pSrc[k].y>=value;
        if(inside!=bFlag)
        {
            pDst[new_num_verts].x=pSrc[k].x-pSrc[last_vert].x;
            pDst[new_num_verts].y=pSrc[k].y-pSrc[last_vert].y;
            pDst[new_num_verts].z=pSrc[k].z-pSrc[last_vert].z;
            long double t=(static_cast<long double>(value)-pSrc[last_vert].y)/pDst[new_num_verts].y;
            pDst[new_num_verts].x=static_cast<float>(t*pDst[new_num_verts].x);
            pDst[new_num_verts].y=static_cast<float>(t*pDst[new_num_verts].y);
            pDst[new_num_verts].z=static_cast<float>(t*pDst[new_num_verts].z);
            pDst[new_num_verts].x+=pSrc[last_vert].x;
            pDst[new_num_verts].y+=pSrc[last_vert].y;
            pDst[new_num_verts].z+=pSrc[last_vert].z;
            float du=static_cast<float>((static_cast<long double>(pSrcUVs[k].x)-pSrcUVs[last_vert].x)*t);
            float dv=static_cast<float>((static_cast<long double>(pSrcUVs[k].y)-pSrcUVs[last_vert].y)*t);
            pDstUVs[new_num_verts].x=pSrcUVs[last_vert].x+du;
            pDstUVs[new_num_verts].y=pSrcUVs[last_vert].y+dv;
            long double color_dx=static_cast<long double>(pSrcColors[k].x)-pSrcColors[last_vert].x;
            long double color_dy=static_cast<long double>(pSrcColors[k].y)-pSrcColors[last_vert].y;
            float color_dz=pSrcColors[k].z-pSrcColors[last_vert].z;
            float color_dw=pSrcColors[k].w-pSrcColors[last_vert].w;
            float color_x=static_cast<float>(color_dx*t);
            float color_y=static_cast<float>(color_dy*t);
            float color_z=static_cast<float>(color_dz*t);
            long double color_w=color_dw*t;
            pDstColors[new_num_verts].x=color_x+pSrcColors[last_vert].x;
            pDstColors[new_num_verts].y=color_y+pSrcColors[last_vert].y;
            pDstColors[new_num_verts].z=color_z+pSrcColors[last_vert].z;
            pDstColors[new_num_verts].w=static_cast<float>(color_w+pSrcColors[last_vert].w);
            ++new_num_verts;
            bFlag=inside;
        }
        if(inside)
        {
            pDst[new_num_verts].x=pSrc[k].x;pDst[new_num_verts].y=pSrc[k].y;pDst[new_num_verts].z=pSrc[k].z;
            pDstUVs[new_num_verts]=pSrcUVs[k];pDstColors[new_num_verts]=pSrcColors[k];
            ++new_num_verts;
        }
        last_vert=k;
    }
    return new_num_verts;
}


unsigned int ClipRight(bVector3* pDst,bVector2* pDstUVs,bVector4* pDstColors,bVector3* pSrc,bVector2* pSrcUVs,bVector4* pSrcColors,unsigned int num_verts,float value)
{
    unsigned int new_num_verts=0;
    unsigned int last_vert=num_verts-1;
    bool bFlag=pSrc[last_vert].x<=value;
    if(bFlag)
    {
        pDst[0].x=pSrc[last_vert].x;pDst[0].y=pSrc[last_vert].y;pDst[0].z=pSrc[last_vert].z;
        pDstUVs[0]=pSrcUVs[last_vert];pDstColors[0]=pSrcColors[last_vert];
        new_num_verts=1;
    }
    for(unsigned int k=0;k<num_verts;++k)
    {
        bool inside=pSrc[k].x<=value;
        if(inside!=bFlag)
        {
            pDst[new_num_verts].x=pSrc[k].x-pSrc[last_vert].x;
            pDst[new_num_verts].y=pSrc[k].y-pSrc[last_vert].y;
            pDst[new_num_verts].z=pSrc[k].z-pSrc[last_vert].z;
            long double t=(static_cast<long double>(value)-pSrc[last_vert].x)/pDst[new_num_verts].x;
            pDst[new_num_verts].x=static_cast<float>(t*pDst[new_num_verts].x);
            pDst[new_num_verts].y=static_cast<float>(t*pDst[new_num_verts].y);
            pDst[new_num_verts].z=static_cast<float>(t*pDst[new_num_verts].z);
            pDst[new_num_verts].x+=pSrc[last_vert].x;
            pDst[new_num_verts].y+=pSrc[last_vert].y;
            pDst[new_num_verts].z+=pSrc[last_vert].z;
            float du=static_cast<float>((static_cast<long double>(pSrcUVs[k].x)-pSrcUVs[last_vert].x)*t);
            float dv=static_cast<float>((static_cast<long double>(pSrcUVs[k].y)-pSrcUVs[last_vert].y)*t);
            pDstUVs[new_num_verts].x=pSrcUVs[last_vert].x+du;
            pDstUVs[new_num_verts].y=pSrcUVs[last_vert].y+dv;
            long double color_dx=static_cast<long double>(pSrcColors[k].x)-pSrcColors[last_vert].x;
            long double color_dy=static_cast<long double>(pSrcColors[k].y)-pSrcColors[last_vert].y;
            float color_dz=pSrcColors[k].z-pSrcColors[last_vert].z;
            float color_dw=pSrcColors[k].w-pSrcColors[last_vert].w;
            float color_x=static_cast<float>(color_dx*t);
            float color_y=static_cast<float>(color_dy*t);
            float color_z=static_cast<float>(color_dz*t);
            long double color_w=color_dw*t;
            pDstColors[new_num_verts].x=color_x+pSrcColors[last_vert].x;
            pDstColors[new_num_verts].y=color_y+pSrcColors[last_vert].y;
            pDstColors[new_num_verts].z=color_z+pSrcColors[last_vert].z;
            pDstColors[new_num_verts].w=static_cast<float>(color_w+pSrcColors[last_vert].w);
            ++new_num_verts;
            bFlag=inside;
        }
        if(inside)
        {
            pDst[new_num_verts].x=pSrc[k].x;pDst[new_num_verts].y=pSrc[k].y;pDst[new_num_verts].z=pSrc[k].z;
            pDstUVs[new_num_verts]=pSrcUVs[k];pDstColors[new_num_verts]=pSrcColors[k];
            ++new_num_verts;
        }
        last_vert=k;
    }
    return new_num_verts;
}


unsigned int ClipBottom(bVector3* pDst,bVector2* pDstUVs,bVector4* pDstColors,bVector3* pSrc,bVector2* pSrcUVs,bVector4* pSrcColors,unsigned int num_verts,float value)
{
    unsigned int new_num_verts=0;
    unsigned int last_vert=num_verts-1;
    bool bFlag=pSrc[last_vert].y<=value;
    if(bFlag)
    {
        pDst[0].x=pSrc[last_vert].x;pDst[0].y=pSrc[last_vert].y;pDst[0].z=pSrc[last_vert].z;
        pDstUVs[0]=pSrcUVs[last_vert];pDstColors[0]=pSrcColors[last_vert];
        new_num_verts=1;
    }
    for(unsigned int k=0;k<num_verts;++k)
    {
        bool inside=pSrc[k].y<=value;
        if(inside!=bFlag)
        {
            pDst[new_num_verts].x=pSrc[k].x-pSrc[last_vert].x;
            pDst[new_num_verts].y=pSrc[k].y-pSrc[last_vert].y;
            pDst[new_num_verts].z=pSrc[k].z-pSrc[last_vert].z;
            long double t=(static_cast<long double>(value)-pSrc[last_vert].y)/pDst[new_num_verts].y;
            pDst[new_num_verts].x=static_cast<float>(t*pDst[new_num_verts].x);
            pDst[new_num_verts].y=static_cast<float>(t*pDst[new_num_verts].y);
            pDst[new_num_verts].z=static_cast<float>(t*pDst[new_num_verts].z);
            pDst[new_num_verts].x+=pSrc[last_vert].x;
            pDst[new_num_verts].y+=pSrc[last_vert].y;
            pDst[new_num_verts].z+=pSrc[last_vert].z;
            float du=static_cast<float>((static_cast<long double>(pSrcUVs[k].x)-pSrcUVs[last_vert].x)*t);
            float dv=static_cast<float>((static_cast<long double>(pSrcUVs[k].y)-pSrcUVs[last_vert].y)*t);
            pDstUVs[new_num_verts].x=pSrcUVs[last_vert].x+du;
            pDstUVs[new_num_verts].y=pSrcUVs[last_vert].y+dv;
            long double color_dx=static_cast<long double>(pSrcColors[k].x)-pSrcColors[last_vert].x;
            long double color_dy=static_cast<long double>(pSrcColors[k].y)-pSrcColors[last_vert].y;
            float color_dz=pSrcColors[k].z-pSrcColors[last_vert].z;
            float color_dw=pSrcColors[k].w-pSrcColors[last_vert].w;
            float color_x=static_cast<float>(color_dx*t);
            float color_y=static_cast<float>(color_dy*t);
            float color_z=static_cast<float>(color_dz*t);
            long double color_w=color_dw*t;
            pDstColors[new_num_verts].x=color_x+pSrcColors[last_vert].x;
            pDstColors[new_num_verts].y=color_y+pSrcColors[last_vert].y;
            pDstColors[new_num_verts].z=color_z+pSrcColors[last_vert].z;
            pDstColors[new_num_verts].w=static_cast<float>(color_w+pSrcColors[last_vert].w);
            ++new_num_verts;
            bFlag=inside;
        }
        if(inside)
        {
            pDst[new_num_verts].x=pSrc[k].x;pDst[new_num_verts].y=pSrc[k].y;pDst[new_num_verts].z=pSrc[k].z;
            pDstUVs[new_num_verts]=pSrcUVs[k];pDstColors[new_num_verts]=pSrcColors[k];
            ++new_num_verts;
        }
        last_vert=k;
    }
    return new_num_verts;
}


unsigned int FERenderObject::ClipAligned(FEClipInfo* pClipInfo,bVector3* v,bVector2* uv,bVector4* colors,bVector3* nv,bVector2* nuv,bVector4* ncolors)
{
    unsigned int num_verts=ClipLeft(nv,nuv,ncolors,v,uv,colors,4,pClipInfo->constants[3]);
    if(!num_verts)return 0;
    num_verts=ClipTop(v,uv,colors,nv,nuv,ncolors,num_verts,pClipInfo->constants[0]);
    if(!num_verts)return 0;
    num_verts=ClipRight(nv,nuv,ncolors,v,uv,colors,num_verts,pClipInfo->constants[1]);
    if (!num_verts) {
        return 0;
    } else {
        return ClipBottom(v,uv,colors,nv,nuv,ncolors,num_verts,pClipInfo->constants[2]);
    }
}


unsigned int FERenderObject::ClipGeneral(FEClipInfo* pClipInfo,bVector3* v,bVector2* uv,bVector4* colors,bVector3* nv,bVector2* nuv,bVector4* ncolors)
{
    bVector3* pDst=nv; bVector3* pSrc=v;
    bVector2* pDstUVs=nuv; bVector2* pSrcUVs=uv;
    bVector4* pDstColors=ncolors; bVector4* pSrcColors=colors;
    unsigned int num_verts=4;
    for(int i=0;i<4;++i)
    {
        if(!num_verts)return 0;
        bVector3 normal;
        normal.x=pClipInfo->normals[i].x;normal.y=pClipInfo->normals[i].y;normal.z=pClipInfo->normals[i].z;
        float constant=pClipInfo->constants[i];
        unsigned int new_num_verts=0;
        unsigned int last_vert=num_verts-1;
        long double distance=static_cast<long double>(normal.z)*pSrc[last_vert].z+static_cast<long double>(normal.y)*pSrc[last_vert].y;
        distance+=static_cast<long double>(normal.x)*pSrc[last_vert].x;
        distance+=constant;
        bool bFlag=distance>-0.5f;
        if(bFlag)
        {
        pDst[0].x=pSrc[last_vert].x;pDst[0].y=pSrc[last_vert].y;pDst[0].z=pSrc[last_vert].z;
        pDstUVs[0]=pSrcUVs[last_vert];pDstColors[0]=pSrcColors[last_vert];
            new_num_verts=1;
        }
        for(unsigned int k=0;k<num_verts;++k)
        {
            distance=static_cast<long double>(normal.y)*pSrc[k].y+static_cast<long double>(normal.z)*pSrc[k].z;
            distance+=static_cast<long double>(normal.x)*pSrc[k].x;
            distance+=constant;
            bool inside=distance>-0.5f;
            if(inside!=bFlag)
            {
            pDst[new_num_verts].x=pSrc[k].x-pSrc[last_vert].x;
            pDst[new_num_verts].y=pSrc[k].y-pSrc[last_vert].y;
            pDst[new_num_verts].z=pSrc[k].z-pSrc[last_vert].z;
            long double numerator=static_cast<long double>(normal.z)*pSrc[last_vert].z+static_cast<long double>(normal.y)*pSrc[last_vert].y;
            numerator+=static_cast<long double>(normal.x)*pSrc[last_vert].x;
            numerator+=constant;
            long double denominator=static_cast<long double>(normal.z)*pDst[new_num_verts].z+static_cast<long double>(normal.y)*pDst[new_num_verts].y;
            denominator+=static_cast<long double>(normal.x)*pDst[new_num_verts].x;
            long double t=-(numerator/denominator);
            pDst[new_num_verts].x=static_cast<float>(t*pDst[new_num_verts].x);
            pDst[new_num_verts].y=static_cast<float>(t*pDst[new_num_verts].y);
            pDst[new_num_verts].z=static_cast<float>(t*pDst[new_num_verts].z);
            pDst[new_num_verts].x+=pSrc[last_vert].x;
            pDst[new_num_verts].y+=pSrc[last_vert].y;
            pDst[new_num_verts].z+=pSrc[last_vert].z;
            float du=static_cast<float>((static_cast<long double>(pSrcUVs[k].x)-pSrcUVs[last_vert].x)*t);
            float dv=static_cast<float>((static_cast<long double>(pSrcUVs[k].y)-pSrcUVs[last_vert].y)*t);
            pDstUVs[new_num_verts].x=pSrcUVs[last_vert].x+du;
            pDstUVs[new_num_verts].y=pSrcUVs[last_vert].y+dv;
            long double color_dx=static_cast<long double>(pSrcColors[k].x)-pSrcColors[last_vert].x;
            long double color_dy=static_cast<long double>(pSrcColors[k].y)-pSrcColors[last_vert].y;
            float color_dz=pSrcColors[k].z-pSrcColors[last_vert].z;
            float color_dw=pSrcColors[k].w-pSrcColors[last_vert].w;
            float color_x=static_cast<float>(color_dx*t);
            float color_y=static_cast<float>(color_dy*t);
            float color_z=static_cast<float>(color_dz*t);
            long double color_w=color_dw*t;
            pDstColors[new_num_verts].x=color_x+pSrcColors[last_vert].x;
            pDstColors[new_num_verts].y=color_y+pSrcColors[last_vert].y;
            pDstColors[new_num_verts].z=color_z+pSrcColors[last_vert].z;
            pDstColors[new_num_verts].w=static_cast<float>(color_w+pSrcColors[last_vert].w);
            ++new_num_verts;
            bFlag=inside;
            }
            if(inside)
            {
            pDst[new_num_verts].x=pSrc[k].x;pDst[new_num_verts].y=pSrc[k].y;pDst[new_num_verts].z=pSrc[k].z;
            pDstUVs[new_num_verts]=pSrcUVs[k];pDstColors[new_num_verts]=pSrcColors[k];
            ++new_num_verts;
            }
            last_vert=k;
        }
        bVector3* old_src=pSrc;pSrc=pDst;pDst=old_src;
        bVector2* old_uv=pSrcUVs;pSrcUVs=pDstUVs;pDstUVs=old_uv;
        bVector4* old_colors=pSrcColors;pSrcColors=pDstColors;pDstColors=old_colors;
        num_verts=new_num_verts;
    }
    return num_verts;
}


void FERenderObject::AddPoly(float x0,float y0,float x1,float y1,float z,float s0,float t0,float s1,float t1,unsigned int* in_colors,FEClipInfo* pClipInfo,FEPackageRenderInfo* pkg_render_info)
{
    if(!pClipInfo)
    { AddPoly(x0,y0,x1,y1,z,s0,t0,s1,t1,in_colors,pkg_render_info);return; }
    bVector3 v[8],nv[8];
    bVector2 uv[8],nuv[8];
    bVector4 colors[8],ncolors[8];
    v[0].x=x0;v[0].y=y0;v[0].z=z;
    v[1].x=x1;v[1].y=y0;v[1].z=z;
    v[2].x=x1;v[2].y=y1;v[2].z=z;
    v[3].x=x0;v[3].y=y1;v[3].z=z;
    uv[0].x=s0;uv[0].y=t0;uv[1].x=s1;uv[1].y=t0;
    uv[2].x=s1;uv[2].y=t1;uv[3].x=s0;uv[3].y=t1;
    unsigned char* pcColors=reinterpret_cast<unsigned char*>(in_colors);
    for(unsigned int i=0;i<4;++i)
    {
        colors[i].x=pcColors[i*4]*0.003921568859368563f;
        colors[i].y=pcColors[i*4+1]*0.003921568859368563f;
        colors[i].z=pcColors[i*4+2]*0.003921568859368563f;
        colors[i].w=pcColors[i*4+3]*0.003921568859368563f;
    }
    bMulMatrix(&v[0],&mstTransform,&v[0]);
    bMulMatrix(&v[1],&mstTransform,&v[1]);
    bMulMatrix(&v[2],&mstTransform,&v[2]);
    bMulMatrix(&v[3],&mstTransform,&v[3]);
    unsigned int num_verts=(pClipInfo->flags&1)?ClipAligned(pClipInfo,v,uv,colors,nv,nuv,ncolors):ClipGeneral(pClipInfo,v,uv,colors,nv,nuv,ncolors);
    if(!num_verts)return;
    unsigned int new_colors[8];
    pcColors=reinterpret_cast<unsigned char*>(new_colors);
    for(unsigned int i=0;i<num_verts;++i)
    {
        pcColors[i*4]=static_cast<unsigned char>(static_cast<long long>(static_cast<long double>(ncolors[i].x)*255.0f));
        pcColors[i*4+1]=static_cast<unsigned char>(static_cast<long long>(static_cast<long double>(ncolors[i].y)*255.0f));
        pcColors[i*4+2]=static_cast<unsigned char>(static_cast<long long>(static_cast<long double>(ncolors[i].z)*255.0f));
        pcColors[i*4+3]=static_cast<unsigned char>(static_cast<long long>(static_cast<long double>(ncolors[i].w)*255.0f));
    }
    for(unsigned int i=0;i<num_verts-2;++i)
    {
        FERenderEPoly* render=new FERenderEPoly;
        if(render)render->pTextureMask=0;
        render->pTexture=0;
        mobPolyList.AddTail(render);++mPolyCount;
        ePoly* pPoly=&render->EPoly;
        pPoly->Vertices[0].x=v[0].x;pPoly->Vertices[0].y=v[0].y;pPoly->Vertices[0].z=v[0].z;
        pPoly->UVs[0][0]=uv[0].x;pPoly->UVs[0][1]=uv[0].y;
        std::memcpy(&pPoly->Colours[0],&new_colors[0],4);
        pPoly->Vertices[1].x=v[i+1].x;pPoly->Vertices[1].y=v[i+1].y;pPoly->Vertices[1].z=v[i+1].z;
        pPoly->UVs[1][0]=uv[i+1].x;pPoly->UVs[1][1]=uv[i+1].y;
        std::memcpy(&pPoly->Colours[1],&new_colors[i+1],4);
        pPoly->Vertices[2].x=v[i+2].x;pPoly->Vertices[2].y=v[i+2].y;pPoly->Vertices[2].z=v[i+2].z;
        pPoly->UVs[2][0]=uv[i+2].x;pPoly->UVs[2][1]=uv[i+2].y;
        std::memcpy(&pPoly->Colours[2],&new_colors[i+2],4);
        pPoly->Vertices[3].x=pPoly->Vertices[2].x;pPoly->Vertices[3].y=pPoly->Vertices[2].y;pPoly->Vertices[3].z=pPoly->Vertices[2].z;
        pPoly->UVs[3][0]=pPoly->UVs[2][0];pPoly->UVs[3][1]=pPoly->UVs[2][1];
        pPoly->UVsMask[0][0]=pPoly->UVs[2][0];
        std::memcpy(&pPoly->Colours[3],&new_colors[i+2],4);
        pPoly->SetFlailer(1);pPoly->SetFlags(1);
    }
}
