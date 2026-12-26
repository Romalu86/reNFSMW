#include "../Identifiers/InterfaceValues.hpp"
#include "../Identifiers/FrontEndFlags.hpp"
#include "../Identifiers/MenuFlags.hpp"
#include "../Identifiers/MenuObjects.hpp"
#include "FEngRender.hpp"
#include "../ecstasy/Texture.hpp"
#include "ferenderobject.hpp"
#include "FEPackageManager.hpp"
#include "FEngFont.hpp"
#include "../feng/FEImage.h"
#include "../feng/FEColoredImage.h"
#include "../feng/FEMultiImage.h"
#include "../feng/FEMovie.h"
#include "../feng/FEString.h"
#include "../feng/FEGroup.h"
#include <cstring>
#include "movieplayer/MoviePlayer.hpp"
enum eLanguages;
extern eLanguages CurrentLanguage;
bool GetLocalizedWideString(short* wide_string, int wide_string_buffer_size, unsigned int string_label);
#pragma bss_seg(".bss$240")
cFEngRender* cFEngRender::mInstance;
#pragma bss_seg()
extern void FinishedRenderingFEngLayer();
float ObjectSortLastZ=-999999.0f;
#pragma bss_seg(".bss$241")
FEPackage* ObjectSortRenderingPackage;
#pragma bss_seg()

unsigned int FEngColorToEpolyColor(FEColor c)
{
    return (((static_cast<unsigned int>(c.a)<<8)|static_cast<unsigned int>(c.b/2))<<8|static_cast<unsigned int>(c.g/2))<<8|static_cast<unsigned int>(c.r/2);
}

unsigned int next_power_of_2(unsigned int number)
{
    if (number)
    {
        unsigned int shift = 2;
        --number;
        while ((number >>= 1) != 0)
            shift <<= 1;
        return shift;
    }
    return 0;
}

FERenderObject* cFEngRender::FindCachedRender(FEObject* object)
{ return object->Cached; }

FERenderObject* cFEngRender::CreateCachedRender(FEObject* object,TextureInfo* texture_info)
{ object->Cached=new FERenderObject(object,texture_info);return object->Cached; }

cFEngRender::cFEngRender() : Highwater(0)
{ FERenderObject::Initialize();std::memset(RContexts,0,sizeof(RContexts)); }

RenderContext* cFEngRender::GetRenderContext(unsigned short RenderContext)
{ return &RContexts[RenderContext]; }

void cFEngRender::PrepForPackage(FEPackage* pPackage)
{ ObjectSortLastZ=-999999.0f;ObjectSortRenderingPackage=pPackage; }

void cFEngRender::PackageFinished(FEPackage* pPackage) {}

void cFEngRender::RemoveCachedRender(FEObject* object,FEPackageRenderInfo* sp)
{
    FERenderObject* render=object->Cached;
    if(render)
    {
        object->Cached=0;
        render->Clear(sp);
        delete render;
    }
}

void cFEngRender::AddToRenderList(FEObject* pObject)
{
    long double z=pObject->GetObjData()->Pos.z;
    if(pObject->RenderContext)z+=RContexts[pObject->RenderContext].matrix.v3.z;
    if(!(pObject->Flags&1))
    {
        if(z!=ObjectSortLastZ)
        {
            ObjectSortLastZ=static_cast<float>(z);
            FinishedRenderingFEngLayer();
        }
        RenderObject(pObject,HACK_FEPkgMgr_GetPackageRenderInfo(ObjectSortRenderingPackage));
    }
}

void cFEngRender::RenderObject(FEObject* object,FEPackageRenderInfo* pkg_render_info)
{
    if(object->Flags&FE_EXCLUDE_ON_PC_INT)return;
    FEObjType type=object->Type;
    if(type==FE_Movie)object->Flags|=FF_DIRTY;
    FERenderObject* cached=object->Cached;
    if(cached&&cached->IsReadyToRender()&&!(object->Flags&FF_DIRTY))
    { cached->Render();return; }
    switch(type)
    {
    case FE_Image:RenderImage(static_cast<FEImage*>(object),cached,pkg_render_info);break;
    case FE_String:RenderString(static_cast<FEString*>(object),cached,pkg_render_info);break;
    case FE_Movie:RenderMovie(static_cast<FEMovie*>(object),cached,pkg_render_info);break;
    case FE_ColoredImage:RenderCBVImage(static_cast<FEColoredImage*>(object),cached,pkg_render_info);break;
    case FE_MultiImage:RenderMultiImage(static_cast<FEMultiImage*>(object),cached,pkg_render_info);break;
    default:break;
    }
}

FEClipInfo* cFEngRender::MakeRenderMatrix(FEObjData* pData,bMatrix4* trans,FEColor& color,int GroupIndex,float extra_scale)
{
    bool do_pivot=pData->Pivot.x!=0.0f||pData->Pivot.y!=0.0f||pData->Pivot.z!=0.0f;
    bool do_scale=pData->Size.x!=1.0f||pData->Size.y!=1.0f||pData->Size.z!=1.0f||extra_scale!=1.0f;
    bool do_rotate=pData->Rot.x!=0.0f||pData->Rot.y!=0.0f||pData->Rot.z!=0.0f||pData->Rot.w!=1.0f;
    bMatrix4 feng_to_epoly={{1,0,0,0},{0,1,0,0},{0,0,1,0},{pData->Pos.x,pData->Pos.y,pData->Pos.z,1}};
    bMatrix4 pivot,pivotm1,scale,rotate;
    if(do_pivot)
    {
        { const bMatrix4 initial = {{1,0,0,0},{0,1,0,0},{0,0,1,0},{pData->Pivot.x,pData->Pivot.y,pData->Pivot.z,1}}; pivot = initial; }
        { const bMatrix4 initial = {{1,0,0,0},{0,1,0,0},{0,0,1,0},{-pData->Pivot.x,-pData->Pivot.y,-pData->Pivot.z,1}}; pivotm1 = initial; }
    }
    if(do_scale)
        { const bMatrix4 initial = {{pData->Size.x*extra_scale,0,0,0},{0,pData->Size.y*extra_scale,0,0},{0,0,pData->Size.z*extra_scale,0},{0,0,0,1}}; scale = initial; }
    if(do_rotate)
    {
        { const bMatrix4 initial = {{1,0,0,0},{0,1,0,0},{0,0,1,0},{0,0,0,1}}; rotate = initial; }
        bQuaternion quat={pData->Rot.x,pData->Rot.y,pData->Rot.z,pData->Rot.w};
        quat.GetMatrix(&rotate);
    }
    const bMatrix4 identity={{1,0,0,0},{0,1,0,0},{0,0,1,0},{0,0,0,1}};
    *trans=identity;
    bMulMatrix(trans,trans,&feng_to_epoly);
    if(do_pivot)bMulMatrix(trans,trans,&pivot);
    if(do_rotate)bMulMatrix(trans,trans,&rotate);
    if(do_pivot)bMulMatrix(trans,trans,&pivotm1);
    if(do_scale)bMulMatrix(trans,trans,&scale);
    if(GroupIndex)
    {
        RenderContext& Con=RContexts[GroupIndex];
        color.r=static_cast<int>(static_cast<unsigned int>(Con.r)*static_cast<unsigned int>(pData->Col.r)+128u)>>8;
        color.g=static_cast<int>(static_cast<unsigned int>(Con.g)*static_cast<unsigned int>(pData->Col.g)+128u)>>8;
        color.b=static_cast<int>(static_cast<unsigned int>(Con.b)*static_cast<unsigned int>(pData->Col.b)+128u)>>8;
        color.a=static_cast<int>(static_cast<unsigned int>(Con.a)*static_cast<unsigned int>(pData->Col.a)+128u)>>8;
        bMulMatrix(trans,&Con.matrix,trans);
        if(Con.clipObject)return &Con.clipInfo;
    }
    else color=pData->Col;
    return 0;
}

void cFEngRender::GenerateRenderContext(unsigned short GroupContext,FEObject* pObject)
{
    if(Highwater<GroupContext)Highwater=GroupContext;
    RenderContext* context=&RContexts[GroupContext];
    FEColor color;
    MakeRenderMatrix(pObject->GetObjData(),&context->matrix,color,pObject->RenderContext,1.0f);
    context->b=static_cast<unsigned char>(color.b<=0?0:(color.b>255?255:color.b));
    context->g=static_cast<unsigned char>(color.g<=0?0:(color.g>255?255:color.g));
    context->r=static_cast<unsigned char>(color.r<=0?0:(color.r>255?255:color.r));
    context->a=static_cast<unsigned char>(color.a<=0?0:(color.a>255?255:color.a));
    if(context->group!=pObject)
    {
        context->group=static_cast<FEGroup*>(pObject);
        context->clipObject=0;
        FEObject* child=context->group->GetFirstChild();
        while(child)child=child->GetNext();
    }
}

static void rotate_uvs(bVector2* uvs,float angle_radians,float px,float py)
{
    float half_width=(uvs[2].x-uvs[0].x)*0.5f;
    float half_height=(uvs[2].y-uvs[0].y)*0.5f;
    for(int i=0;i<4;++i)
    {
        uvs[i].x=static_cast<float>(static_cast<float>(uvs[i].x)-half_width-px);
        uvs[i].y=static_cast<float>(static_cast<float>(uvs[i].y)-half_height-py);
    }
    unsigned short angle=static_cast<unsigned short>(static_cast<long long>(static_cast<float>(angle_radians)*10430.3779296875f));
    float sine=bSin(angle);
    float cosine=bCos(angle);
    float y0=cosine*uvs[0].y-static_cast<float>(sine)*uvs[0].x;
    float y1=cosine*uvs[1].y-static_cast<float>(sine)*uvs[1].x;
    float y2=static_cast<float>(cosine*uvs[2].y-static_cast<float>(sine)*uvs[2].x);
    float y3=static_cast<float>(cosine*uvs[3].y-static_cast<float>(sine)*uvs[3].x);
    uvs[0].x=static_cast<float>(static_cast<float>(sine)*uvs[0].y+cosine*uvs[0].x+half_width+px);
    uvs[0].y=static_cast<float>(y0+half_height+py);
    uvs[1].x=static_cast<float>(cosine*uvs[1].x+static_cast<float>(sine)*uvs[1].y+half_width+px);
    uvs[1].y=static_cast<float>(y1+half_height+py);
    uvs[2].x=static_cast<float>(cosine*uvs[2].x+static_cast<float>(sine)*uvs[2].y+half_width+px);
    uvs[2].y=static_cast<float>(static_cast<float>(y2)+half_height+py);
    uvs[3].x=static_cast<float>(cosine*uvs[3].x+static_cast<float>(sine)*uvs[3].y+half_width+px);
    uvs[3].y=static_cast<float>(static_cast<float>(y3)+half_height+py);
}

void cFEngRender::RenderImage(FEImage* image,FERenderObject* cached,FEPackageRenderInfo* pkg_render_info)
{
    FEImageData* data=static_cast<FEImageData*>(image->GetObjData());
    FEColor color;
    bMatrix4 trans;
    bMatrix4 offset={{1,0,0,0},{0,1,0,0},{0,0,1,0},{320,240,0,1}};
    FEClipInfo* clip_info=MakeRenderMatrix(data,&trans,color,image->RenderContext,1.0f);
    bMulMatrix(&trans,&offset,&trans);
    TextureInfo* texture=GetTextureInfo(image->Handle,1,0);
    if(!cached)cached=CreateCachedRender(image,texture);
    else cached->Clear(pkg_render_info);
    unsigned int width=static_cast<unsigned int>(static_cast<int>(texture->Width));
    unsigned int height=static_cast<unsigned int>(static_cast<int>(texture->Height));
    float width_float=width;
    float height_float=static_cast<float>(height);
    unsigned int width_pow=next_power_of_2(width);
    unsigned int height_pow=next_power_of_2(height);
    float u_scale=width_float/static_cast<float>(width_pow);
    float v_scale=static_cast<float>(height_float)/height_pow;
    unsigned int converted=FEngColorToEpolyColor(color);
    unsigned int colors[4]={converted,converted,converted,converted};
    float s0=static_cast<float>(u_scale*data->UpperLeft.x);
    float s1=static_cast<float>(u_scale*data->LowerRight.x);
    float t0=static_cast<float>(v_scale*data->UpperLeft.y);
    float t1=static_cast<float>(v_scale*data->LowerRight.y);
    cached->SetTransform(&trans);
    cached->AddPoly(-0.5f,-0.5f,0.5f,0.5f,1.0f,s0,t0,s1,t1,colors,clip_info,pkg_render_info);
    cached->SetTexture(texture);
    cached->Render();
}

void cFEngRender::RenderString(FEString* string, FERenderObject* cached, FEPackageRenderInfo* pkg_render_info)
{
    FEngFont* font = FindFont(string->Handle);
    if (font == 0 || font->GetTextureInfo() == 0) return;
    if (cached == 0) cached = CreateCachedRender(string, font->GetTextureInfo());
    else cached->Clear(pkg_render_info);
    float extraScale = 1.0f;
    if ((static_cast<int>(CurrentLanguage) == 8 || static_cast<int>(CurrentLanguage) == 9) &&
        string->Handle == FE_KEY_PRIMARY_REPLACEMENT_FONT_NATIVE)
        extraScale = 2.0f;
    short localized[1024];
    const short* text;
    if ((string->Flags & 2) == 0 && GetLocalizedWideString(localized, 2048, string->GetLabelHash()))
        text = localized;
    else
        text = string->GetString();
    FEColor color;
    bMatrix4 transform;
    bMatrix4 screen = {{1,0,0,0},{0,1,0,0},{0,0,1,0},{320,240,0,1}};
    MakeRenderMatrix(string->GetObjData(), &transform, color, string->RenderContext, extraScale);
    bMulMatrix(&transform, &screen, &transform);
    float maxWidth = static_cast<float>(string->MaxWidth);
    if (maxWidth == 0.0f) maxWidth = 3.4028234663852885981170418348451692544e38f;
    float width = font->GetLineWidth(text, 0, 0, false);
    if (string->MaxWidth != 0 && width > maxWidth && (string->Format & FESTRING_FORMAT_WORDWRAP) == 0)
    {
        bMatrix4 scale = {{1,0,0,0},{0,1,0,0},{0,0,1,0},{0,0,0,1}};
        scale.v0.x = maxWidth / width;
        bMulMatrix(&transform, &transform, &scale);
    }
    font->RenderString(color, text, string, &transform, cached, pkg_render_info);
}

void cFEngRender::RenderCBVImage(FEColoredImage* image,FERenderObject* cached,FEPackageRenderInfo* pkg_render_info)
{
    FEColoredImageData* data=static_cast<FEColoredImageData*>(image->GetObjData());
    FEColor color;
    bMatrix4 trans;
    bMatrix4 offset={{1,0,0,0},{0,1,0,0},{0,0,1,0},{320,240,0,1}};
    FEClipInfo* clip_info=MakeRenderMatrix(data,&trans,color,image->RenderContext,1.0f);
    bMulMatrix(&trans,&offset,&trans);
    TextureInfo* texture=GetTextureInfo(image->Handle,1,0);
    if(!cached)cached=CreateCachedRender(image,texture);
    else cached->Clear(pkg_render_info);
    unsigned int width=static_cast<unsigned int>(static_cast<int>(texture->Width));
    unsigned int height=static_cast<unsigned int>(static_cast<int>(texture->Height));
    float width_float=width;
    float height_float=static_cast<float>(height);
    unsigned int width_pow=next_power_of_2(width);
    unsigned int height_pow=next_power_of_2(height);
    float u_scale=width_float/static_cast<float>(width_pow);
    float v_scale=static_cast<float>(height_float)/height_pow;
    unsigned int colors[4];
    colors[0]=FEngColorToEpolyColor(data->VertexColors[0]);
    colors[1]=FEngColorToEpolyColor(data->VertexColors[1]);
    colors[2]=FEngColorToEpolyColor(data->VertexColors[2]);
    colors[3]=FEngColorToEpolyColor(data->VertexColors[3]);
    float s0=static_cast<float>(u_scale*data->UpperLeft.x);
    float s1=static_cast<float>(u_scale*data->LowerRight.x);
    float t0=static_cast<float>(v_scale*data->UpperLeft.y);
    float t1=static_cast<float>(v_scale*data->LowerRight.y);
    cached->SetTransform(&trans);
    cached->AddPoly(-0.5f,-0.5f,0.5f,0.5f,1.0f,s0,t0,s1,t1,colors,clip_info,pkg_render_info);
    cached->SetTexture(texture);
    cached->Render();
}

void cFEngRender::RenderMovie(FEMovie* movie,FERenderObject* cached,FEPackageRenderInfo* pkg_render_info)
{
    if(!gMoviePlayer||gMoviePlayer->GetStatus()!=5)return;
    TextureInfo* texture=gMoviePlayer->GetTexture();
    FEColor color;
    bMatrix4 trans;
    bMatrix4 screen={{1,0,0,0},{0,1,0,0},{0,0,1,0},{320,240,0,1}};
    FEClipInfo* clip_info=MakeRenderMatrix(movie->GetObjData(),&trans,color,movie->RenderContext,1.0f);
    bMulMatrix(&trans,&screen,&trans);
    if(!cached)cached=CreateCachedRender(movie,texture);
    else cached->Clear(pkg_render_info);
    unsigned int converted=FEngColorToEpolyColor(color);
    unsigned int colors[4]={converted,converted,converted,converted};
    unsigned int width=static_cast<unsigned int>(static_cast<int>(texture->Width));
    unsigned int height=static_cast<unsigned int>(static_cast<int>(texture->Height));
    unsigned int width_pow=next_power_of_2(width);
    unsigned int height_pow=next_power_of_2(height);
    float v_scale=static_cast<float>(static_cast<float>(height)/height_pow);
    float u_scale=static_cast<float>(static_cast<float>(width)/width_pow);
    float t0,t1;
    if(gMoviePlayer->GetSettings().type==0){t0=v_scale;t1=0.0f;}
    else {t0=0.0f;t1=v_scale;}
    cached->SetTransform(&trans);
    cached->AddPoly(-0.5f,-0.5f,0.5f,0.5f,1.0f,0.0f,t0,u_scale,t1,colors,clip_info,pkg_render_info);
    cached->SetTexture(texture);
    cached->Render();
}

void cFEngRender::RenderMultiImage(FEMultiImage* image,FERenderObject* cached,FEPackageRenderInfo* pkg_render_info)
{
    FEMultiImageData* image_data=image->GetMultiImageData();
    bMatrix4 screen={{1,0,0,0},{0,1,0,0},{0,0,1,0},{320,240,0,1}};
    bMatrix4 trans;
    FEColor fe_color;
    MakeRenderMatrix(image_data,&trans,fe_color,image->RenderContext,1.0f);
    bMulMatrix(&trans,&screen,&trans);
    TextureInfo* texture_info=GetTextureInfo(image->Handle,1,0);
    TextureInfo* texture_info_mask=GetTextureInfo(image->GetTexture(0),1,0);
    if(!cached)cached=CreateCachedRender(image,texture_info);
    else cached->Clear(pkg_render_info);
    unsigned int tw=static_cast<unsigned int>(static_cast<int>(texture_info->Width));
    unsigned int th=static_cast<unsigned int>(static_cast<int>(texture_info->Height));
    float ftw=tw;
    float fth=static_cast<float>(th);
    unsigned int t2w=next_power_of_2(tw),t2h=next_power_of_2(th);
    float convertu=ftw/static_cast<float>(t2w);
    float convertv=static_cast<float>(fth)/t2h;
    unsigned int color=FEngColorToEpolyColor(fe_color);
    unsigned int Colours[4]={color,color,color,color};
    float s0=static_cast<float>(convertu*image_data->UpperLeft.x);
    float s1=static_cast<float>(convertu*image_data->LowerRight.x);
    float t0=static_cast<float>(convertv*image_data->UpperLeft.y);
    float t1=static_cast<float>(convertv*image_data->LowerRight.y);
    float ftw_m=static_cast<float>(tw),fth_m=static_cast<float>(th);
    unsigned int t2w_m=next_power_of_2(tw),t2h_m=next_power_of_2(th);
    float convertu_m=static_cast<float>(tw)/t2w_m;
    float convertv_m=static_cast<float>(fth_m)/t2h_m;
    float ss2=static_cast<float>(convertu_m*image_data->TopLeftUV[0].x);
    float ss3=static_cast<float>(convertu_m*image_data->BottomRightUV[0].x);
    float sst2=static_cast<float>(convertv_m*image_data->TopLeftUV[0].y);
    float sst3=static_cast<float>(convertv_m*image_data->BottomRightUV[0].y);
    bVector2 uvs[4];
    uvs[0].x=ftw_m*ss2;uvs[0].y=fth_m*sst2;
    uvs[1].x=ftw_m*ss3;uvs[1].y=fth_m*sst2;
    uvs[2].x=ftw_m*ss3;uvs[2].y=fth_m*sst3;
    uvs[3].x=ftw_m*ss2;uvs[3].y=fth_m*sst3;
    float py=static_cast<float>(static_cast<float>(fth_m)*image_data->PivotRot.y-static_cast<float>(fth_m)*0.5f);
    float px=static_cast<float>(static_cast<float>(ftw_m)*image_data->PivotRot.x-static_cast<float>(ftw_m)*0.5f);
    float angle_radians=image_data->PivotRot.z*0.01745329238474369f;
    rotate_uvs(uvs,angle_radians,px,py);
    float inv_width=1.0f/ftw_m;
    float inv_height=1.0f/fth_m;
    uvs[0].x=static_cast<float>(uvs[0].x*inv_width);uvs[0].y=static_cast<float>(uvs[0].y*inv_height);
    uvs[1].x=static_cast<float>(uvs[1].x*inv_width);uvs[1].y=static_cast<float>(uvs[1].y*inv_height);
    uvs[2].x=static_cast<float>(uvs[2].x*inv_width);uvs[2].y=static_cast<float>(uvs[2].y*inv_height);
    uvs[3].x=static_cast<float>(uvs[3].x*inv_width);uvs[3].y=static_cast<float>(uvs[3].y*inv_height);
    cached->SetTransform(&trans);
    cached->AddPolyWithRotatedMask(-0.5f,-0.5f,0.5f,0.5f,1.0f,s0,t0,s1,t1,uvs[0].x,uvs[0].y,uvs[1].x,uvs[1].y,uvs[2].x,uvs[2].y,uvs[3].x,uvs[3].y,Colours,texture_info,texture_info_mask);
    cached->SetTexture(texture_info);
    cached->Render();
}

#include "../misc/GameFlow.hpp"
#include "../misc/Timer.hpp"

extern bool gWorldMapCursorDisabled;
void DrawScreenPolygon(ePoly* polygon, TextureInfo* texture, int mode);

static int cursorLastX, cursorLastY;
static bool cursorMoved;
static Timer cursorLastMoveTime;

void PcRenderFrontendCursor(int x, int y)
{
    if (gWorldMapCursorDisabled)
        return;

    cursorMoved = x != cursorLastX || y != cursorLastY;
    if (cursorMoved)
        cursorLastMoveTime = RealTimer;

    const int ticks = static_cast<int>(static_cast<unsigned int>(RealTimer.GetPackedTime()) -
        static_cast<unsigned int>(cursorLastMoveTime.GetPackedTime()));
    if (static_cast<long double>(ticks) * 0.00025f > 2.0f &&
        TheGameFlowManager.GetState() != GAMEFLOW_STATE_IN_FRONTEND)
        return;

    cursorLastX = x;
    cursorLastY = y;
    TextureInfo* texture = GetTextureInfo(FE_KEY_PC_CURSOR, 1, 0);
    const float left = static_cast<float>(x);
    const float top = static_cast<float>(y);

    __declspec(align(16)) bMatrix4 transform, position, pivot, rotation, inversePivot, scale, origin;
    PcIdentityMatrix4(&origin);
    origin.v3.x = 320.0f;
    origin.v3.y = 240.0f;
    PcIdentityMatrix4(&position);
    position.v3.x = left;
    position.v3.y = top;
    PcIdentityMatrix4(&pivot);
    PcIdentityMatrix4(&rotation);
    PcIdentityMatrix4(&inversePivot);
    PcIdentityMatrix4(&scale);
    scale.v0.x = static_cast<float>(texture->Width);
    scale.v1.y = static_cast<float>(texture->Height);
    scale.v2.z = 0.0f;
    PcIdentityMatrix4(&transform);
    bMulMatrix(&transform, &transform, &position);
    bMulMatrix(&transform, &transform, &pivot);
    bMulMatrix(&transform, &transform, &rotation);
    bMulMatrix(&transform, &transform, &inversePivot);
    bMulMatrix(&transform, &transform, &scale);
    bMulMatrix(&transform, &origin, &transform);
    next_power_of_2(texture->Width);
    next_power_of_2(texture->Height);

    ePoly cursor;
    const float right = static_cast<float>(x + texture->Width);
    const float bottom = static_cast<float>(y + texture->Height);
    cursor.Vertices[0].x = left;
    cursor.Vertices[0].y = top;
    cursor.Vertices[1].x = right;
    cursor.Vertices[1].y = top;
    cursor.Vertices[2].x = right;
    cursor.Vertices[2].y = bottom;
    cursor.Vertices[3].x = left;
    cursor.Vertices[3].y = bottom;
    cursor.UVs[0][0] = 0.0f;
    cursor.UVs[0][1] = 0.0f;
    cursor.UVs[1][0] = 1.0f;
    cursor.UVs[1][1] = 0.0f;
    cursor.UVs[2][0] = 1.0f;
    cursor.UVs[2][1] = 1.0f;
    cursor.UVs[3][0] = 0.0f;
    cursor.UVs[3][1] = 1.0f;
    cursor.UVsMask[0][0] = 1.0f;
    std::memset(cursor.Colours, FE_CURSOR_COLOR_CHANNEL, sizeof(cursor.Colours));
    DrawScreenPolygon(&cursor, texture, 0);
}
