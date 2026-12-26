#include "../../../indep/src/Identifiers/GraphicsValues.hpp"
#include "../../../indep/src/Identifiers/MediaLimits.hpp"
#include "../../../indep/src/Identifiers/RenderingFlags.hpp"
#include "../../../indep/src/Identifiers/Graphics.hpp"
#include "GraphicsSubmission.hpp"
#include "GraphicsEffect.hpp"
#include <cstring>
#include "../../../indep/bware/inc/bSlotPool.hpp"
#include <functional>
#include "../../../indep/src/ecstasy/EcstasyData.hpp"
#include "../../../indep/src/ecstasy/Texture.hpp"
#include "../../../indep/src/ecstasy/eMath.hpp"
#include "../../../indep/bware/inc/bware.hpp"
#include "../../../indep/src/camera/Camera.hpp"
#include "../../../indep/src/world/Rain.hpp"
#include "../../../indep/src/misc/GameFlow.hpp"
#include "../../../dependencies/DirectX9/D3DX26Math.hpp"
#include "GraphicsTimeOfDay.hpp"
#include "../../../indep/src/ecstasy/EmitterSystem.h"

GraphicsQuadStream graphicsQuadStream;
SunOcclusionQueries sunOcclusionQueries;

unsigned char ParticleSubmissionActive=0;

bool BeginEmitterParticleBatch(eView* view,TextureInfo* texture,unsigned int quads)
{
    graphicsDevice->SetRenderState(D3DRS_ZWRITEENABLE,0);
    ParticleSubmissionActive=1;
    SetGraphicsWorldTransform(&eMathIdentityMatrix,view->ID);
    BindGraphicsSingleTexture(texture,0);
    graphicsQuadStream.Lock(&quads);
    currentGraphicsEffect->Effect->BeginPass(0);
    return true;
}

void EndEmitterParticleBatch()
{
    ParticleSubmissionActive=0;
    if(graphicsQuadStream.Locked && graphicsQuadStream.VertexBuffer) {
        graphicsQuadStream.VertexBuffer->Unlock();
        graphicsQuadStream.Locked=false;
    }
    graphicsQuadStream.Flush();
    currentGraphicsEffect->Effect->EndPass();
    graphicsDevice->SetRenderState(D3DRS_ZWRITEENABLE,1);
}

void AppendEmitterParticleQuad(const EmitterParticle& particle,const bVector3& first,
    const bVector3& second,unsigned int flags,const bVector4* constraintX,const bVector4* constraintY)
{
    if (!graphicsQuadStream.Current || graphicsQuadStream.Current>=graphicsQuadStream.End) return;
    bVector4 corners[4];
    if (constraintX && constraintY)
    {
        bVector4 position={particle.mPosX,particle.mPosY,particle.mPosZ,1.0f};
        bVector4 x=*constraintX,y=*constraintY;
        AdjustConstrainedParticle(position,x,y,corners[0],corners[1],corners[3],corners[2]);
    }
    else
    {
        { const bVector4 newValue={particle.mPosX+first.x-second.x,particle.mPosY+first.y-second.y,particle.mPosZ+first.z-second.z,1.0f}; corners[0]=newValue; }
        { const bVector4 newValue={particle.mPosX+first.x+second.x,particle.mPosY+first.y+second.y,particle.mPosZ+first.z+second.z,1.0f}; corners[1]=newValue; }
        { const bVector4 newValue={particle.mPosX-first.x+second.x,particle.mPosY-first.y+second.y,particle.mPosZ-first.z+second.z,1.0f}; corners[2]=newValue; }
        { const bVector4 newValue={particle.mPosX-first.x-second.x,particle.mPosY-first.y-second.y,particle.mPosZ-first.z-second.z,1.0f}; corners[3]=newValue; }
    }
    const float startU=(particle.mUVStart>>16)*(1.0f/65535.0f);
    const float startV=(particle.mUVStart&65535u)*(1.0f/65535.0f);
    const float endU=(particle.mUVEnd>>16)*(1.0f/65535.0f);
    const float endV=(particle.mUVEnd&65535u)*(1.0f/65535.0f);
    struct ParticleVertex { float x,y,z;unsigned int colour;float u,v; };

    const ParticleVertex vertices[4]={
        {corners[0].x,corners[0].y,corners[0].z,particle.mColour,endU,startV},
        {corners[1].x,corners[1].y,corners[1].z,particle.mColour,endU,endV},
        {corners[2].x,corners[2].y,corners[2].z,particle.mColour,startU,endV},
        {corners[3].x,corners[3].y,corners[3].z,particle.mColour,startU,startV}
    };
    std::memcpy(graphicsQuadStream.Current,vertices,sizeof(vertices));
    graphicsQuadStream.Current+=sizeof(vertices);
    graphicsQuadStream.AlphaBlend=(flags&1u)!=0;
}

void SunOcclusionQueries::BuildSunLayerPolygon(ePoly* polygon,const SunLayer* layer,
    float radius,float x,float y,float cloudAmount)
{
    const float intensity=static_cast<float>((1.0L-cloudAmount)*layer->IntensityScale);
    if (layer->Texture==SUNTEX_CENTER && layer->Size>radius) radius=layer->Size;
    const long double turns=((static_cast<long double>(radius)+x)/
        (static_cast<float>(radius)*2.0f+640.0f))*layer->SweepAngleAmount*(-65536.0f);
    const unsigned short angle=static_cast<unsigned short>(
        static_cast<unsigned short>(layer->Angle)-static_cast<unsigned short>(static_cast<long long>(turns)));
    const float halfSize=static_cast<float>(static_cast<float>(layer->Size)*0.5f);
    const float sine=bSin(angle);
    const long double cosine=static_cast<long double>(bCos(angle))*halfSize;
    const long double projected=static_cast<long double>(sine)*halfSize;
    const float sum=static_cast<float>(cosine+projected);
    const long double difference=cosine-projected;
    const long double centreX=static_cast<long double>(x)+layer->OffsetX;
    const float centreY=static_cast<float>(static_cast<long double>(y)+layer->OffsetY);
    const unsigned int depthBits=0x3F7FBE77u;
    for (int index=0;index<4;++index)
        std::memcpy(&polygon->Vertices[index].z,&depthBits,4);
    const long double alpha=layer->IntensityScale<0.0f?
        static_cast<float>(intensity)*(-256.0f):
        static_cast<float>(intensity)*Visibility*256.0f;
    const unsigned char colour=static_cast<unsigned char>(static_cast<long long>(alpha));
    polygon->Vertices[0].x=static_cast<float>(centreX-sum);
    polygon->Vertices[0].y=static_cast<float>(static_cast<long double>(centreY)-difference);
    polygon->Vertices[1].x=static_cast<float>(centreX+difference);
    polygon->Vertices[1].y=static_cast<float>(static_cast<long double>(centreY)-sum);
    polygon->Vertices[2].x=static_cast<float>(centreX+sum);
    polygon->Vertices[2].y=static_cast<float>(static_cast<long double>(centreY)+difference);
    polygon->Vertices[3].x=static_cast<float>(centreX-difference);
    polygon->Vertices[3].y=static_cast<float>(static_cast<long double>(centreY)+sum);
    for (int index=0;index<4;++index)
    {
        polygon->Colours[index][0]=layer->Colour[0];
        polygon->Colours[index][1]=layer->Colour[1];
        polygon->Colours[index][2]=layer->Colour[2];
        polygon->Colours[index][3]=colour;
    }
}

void SunOcclusionQueries::UpdateOcclusion(eView* view,float x,float y)
{
    ePoly polygon;
    polygon.Flags|=2;
    QueryLayer.Texture=SUNTEX_CENTER;
    QueryLayer.Angle=0;
    QueryLayer.Size=32.0f;
    QueryLayer.IntensityScale=1.0f;
    QueryLayer.SweepAngleAmount=0.0f;
    QueryLayer.OffsetX=0.0f;
    QueryLayer.OffsetY=0.0f;
    BuildSunLayerPolygon(&polygon,&QueryLayer,32.0f,x,y,1.0f);
    TextureInfo* texture=GetTextureInfo(bStringHash("WHITE16X16_NOALPHA"),1,0);
    if (HasCompletedCycle)
    {
        const int previous=(QueryIndex+3)%4;
        unsigned int samples=0;
        Queries[previous]->GetData(&samples,4,0);
        float ratio=static_cast<float>(samples)/
            (static_cast<float>(QueryLayer.Size)*QueryLayer.Size);
        if (ratio>1.0f) ratio=1.0f;
        Visibility=static_cast<float>((1.0f-Smoothing)*Visibility+ratio*Smoothing);
    }
    else
        Visibility=0.0f;
    if (Enabled && Queries[QueryIndex])
    {
        Queries[QueryIndex]->Issue(D3DISSUE_BEGIN);
        graphicsEffects[9]->Effect->SetInt(graphicsEffects[9]->Parameters[28].Handle,0);
        graphicsDevice->SetRenderState(D3DRS_ZENABLE,1);
        DrawScreenPolygon(&polygon,texture,0);
        Queries[QueryIndex]->Issue(D3DISSUE_END);
        ++QueryIndex;
        if (QueryIndex==4)
        {
            QueryIndex=0;
            HasCompletedCycle=true;
        }
    }
}

extern void SetCurrentSunInfo(unsigned int hash);

void SunOcclusionQueries::Render(eView* view)
{
    SunChunkInfo* sun=SunInfo;
    SetCurrentSunInfo(bStringHash("E3DEMO"));
    if (TheGameFlowManager.GetState()!=GAMEFLOW_STATE_RACING) return;
    D3DXVECTOR4 cameraPosition;
    std::memcpy(&cameraPosition,pcTimeOfDayState+TIME_OF_DAY_OFFSET_SUN_STATE,sizeof(cameraPosition));
    bVector3 screenPosition;
    view->GetScreenPosition(&screenPosition,reinterpret_cast<const bVector3*>(&cameraPosition));
    D3DXVECTOR4 transformedPosition;
    D3DXVec4Transform(&transformedPosition,&cameraPosition,
        reinterpret_cast<const D3DXMATRIX*>(view->GetCamera()->GetCameraMatrix()));
    float x=static_cast<float>(static_cast<long double>(screenPosition.x)/ScreenWidth*640.0f);
    float y=static_cast<float>(static_cast<long double>(screenPosition.y)/ScreenHeight*480.0f);
    if (HorizontalOffset!=0.0f || VerticalOffset!=0.0f)
    {
        x=HorizontalOffset;
        y=VerticalOffset;
    }
    const bMatrix4 identity={{1,0,0,0},{0,1,0,0},{0,0,1,0},{0,0,0,1}};
    GraphicsEffect* effect=graphicsEffects[9];
    currentGraphicsEffect=effect;
    effect->Setup();
    graphicsDevice->SetVertexDeclaration(effect->VertexDeclaration);
    unsigned int passes;
    effect->Effect->Begin(&passes,0);
    SetGraphicsWorldTransform(&identity,0);
    UpdateOcclusion(&eViews[0],x,y);
    graphicsDevice->SetRenderState(D3DRS_ZENABLE,0);
    float maximumCentreSize=0.0f;
    for (int index=0;index<4;++index)
    {
        SunLayer* layer=&sun->SunLayers[index];
        if (layer->IntensityScale>0.0f && layer->Texture==SUNTEX_CENTER && layer->Size>maximumCentreSize)
            maximumCentreSize=layer->Size;
    }
    graphicsEffects[9]->Effect->SetInt(graphicsEffects[9]->Parameters[28].Handle,15);
    for (int index=0;index<4;++index)
    {
        SunLayer* layer=&sun->SunLayers[index];
        TextureInfo* texture=SunTextures[layer->Texture];
        if (texture)
        {
            ePoly polygon;
            BuildSunLayerPolygon(&polygon,layer,maximumCentreSize,x,y,
                view->Precipitation->GetCloudIntensity());
            DrawScreenPolygon(&polygon,texture,0);
        }
    }
    effect=graphicsEffects[9];
    effect->Cleanup();
    effect->Effect->End();
    currentGraphicsEffect=0;
    graphicsDevice->SetRenderState(D3DRS_ZENABLE,1);
}

void SunOcclusionQueries::Initialize()
{
    Mode = 0;
    Enabled = 1;
    Smoothing = 0.5f;
    const unsigned int depthBits = 0x3F7FF972u;
    std::memcpy(&Depth, &depthBits, sizeof(Depth));
    HasCompletedCycle = false;
    QueryIndex = 0;
    Visibility = 1.0f;
    HorizontalOffset = 0.0f;
    VerticalOffset = 0.0f;
    for (int i = 0; i < 4; ++i)
        if (graphicsDevice->CreateQuery(D3DQUERYTYPE_OCCLUSION, &Queries[i]) != 0)
            Queries[i] = 0;
}

void GraphicsQuadStream::Allocate(const unsigned int* vertexFormat, const unsigned int* quads)
{
    IDirect3DDevice9* device = graphicsDevice;
    QuadCapacity = *quads;
    VertexBuffer = 0;
    WriteVertex = 0;
    Discard = true;
    Locked = false;
    AlphaBlend = false;
    VertexCapacity = *quads * 4u;
    VertexStride = 24;
    FirstVertex = 0;
    Current = 0;
    End = 0;
    device->CreateVertexBuffer((VertexCapacity + 10u) * 24u,
        D3DUSAGE_DYNAMIC | D3DUSAGE_WRITEONLY, *vertexFormat,
        D3DPOOL_DEFAULT, &VertexBuffer, 0);
    device->CreateIndexBuffer(*quads * 12u, 0, D3DFMT_INDEX16,
        D3DPOOL_MANAGED, &IndexBuffer, 0);
    unsigned short* indices = 0;
    IndexBuffer->Lock(0, 0, reinterpret_cast<void**>(&indices), 0);
    unsigned int vertex;
    unsigned int i=0;
    if (*quads>0) {
        vertex=1;
        do {
            indices[0] = static_cast<unsigned short>(vertex + 2);
            indices[1] = static_cast<unsigned short>(vertex - 1);
            indices[2] = static_cast<unsigned short>(vertex);
            indices[3] = static_cast<unsigned short>(vertex);
            indices[4] = static_cast<unsigned short>(vertex + 1);
            indices[5] = static_cast<unsigned short>(vertex + 2);
            indices += 6;
            vertex += 4;
        } while (++i < *quads);
    }
    IndexBuffer->Unlock();
}

void* GraphicsQuadStream::Lock(const unsigned int* quads)
{
    Discard = true;
    unsigned int vertices = *quads * 4u;
    if (vertices > VertexCapacity)
    {
        if (WriteVertex > 0)
            Discard = true;
        vertices = VertexCapacity;
    }
    IDirect3DVertexBuffer9* buffer = VertexBuffer;
    FreshLock = true;
    PendingVertices = vertices;
    FirstVertex = 0;
    void* memory = 0;
    if (buffer)
    {
        Discard = false;
        WriteVertex = 0;
        HRESULT result = buffer->Lock(0, VertexStride * vertices, &memory, GRAPHICS_LOCK_DISCARD_NO_SYSTEM_LOCK);
        if (result == 0)
        {
            FirstVertex = WriteVertex;
            WriteVertex += vertices;
            Locked = true;
            Current = static_cast<unsigned char*>(memory);
            Start = static_cast<unsigned char*>(memory);
            End = static_cast<unsigned char*>(memory) + vertices * 24u;
        }
    }
    return memory;
}

void GraphicsQuadStream::Flush()
{
    IDirect3DDevice9* device = graphicsDevice;
    device->SetStreamSource(0, VertexBuffer, 0, 24);
    device->SetIndices(IndexBuffer);
    device->SetRenderState(D3DRS_ALPHABLENDENABLE, 1);
    if (AlphaBlend)
        SetGraphicsBlendState(1, 5, 2);
    graphicsDevice->SetRenderState(D3DRS_COLORWRITEENABLE, 7);
    const unsigned int firstIndex = (FirstVertex >> 2) * 6u;
    const int triangles = static_cast<int>(PendingVertices >> 1);
    if (triangles > 0)
    {
        currentGraphicsEffect->Effect->BeginPass(0);
        currentGraphicsEffect->Effect->CommitChanges();
        device->DrawIndexedPrimitive(D3DPT_TRIANGLELIST, 0,
            FirstVertex, PendingVertices, firstIndex, triangles);
        currentGraphicsEffect->Effect->EndPass();
    }
    PendingVertices = 0;
}

void SetGraphicsBlendState(unsigned int enabled, unsigned int source, unsigned int destination)
{
    if (!currentGraphicsEffect)
    {
        graphicsDevice->SetRenderState(D3DRS_ALPHABLENDENABLE, enabled);
        graphicsDevice->SetRenderState(D3DRS_SRCBLEND, source);
        graphicsDevice->SetRenderState(D3DRS_DESTBLEND, destination);
    }
    else
    {
        effectBlendState[2] = enabled;
        effectBlendState[3] = source;
        effectBlendState[4] = destination;
    }
}

void ReleaseQuadStreamResources()
{
    if (graphicsQuadStream.Locked && graphicsQuadStream.VertexBuffer)
    {
        graphicsQuadStream.VertexBuffer->Unlock();
        graphicsQuadStream.Locked = false;
    }
    graphicsQuadStream.Flush();
    if (graphicsQuadStream.VertexBuffer)
        graphicsQuadStream.VertexBuffer->Release();
}

#pragma bss_seg(push, ".bss$808")
SlotPool* eAnimTextureSlotPool;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$826")
SlotPool* meshRenderSlotPool;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$836")
UTL::Std::NativeVector<std::uint64_t, UTL::Std::StlAllocator<std::uint64_t> > graphicsSubmissionOrder;
#pragma bss_seg(pop)
int graphicsSubmissionCount;
int graphicsSubmissionBatchCount;
unsigned int graphicsSubmissionVertexCount;
int previousGraphicsSubmissionType = -1;

void InitializeGraphicsSubmissionPools()
{
    eAnimTextureSlotPool = bNewSlotPool(4,256,"eAnimTextureSlotPool",0);
    eAnimTextureSlotPool->Flags &= ~2u;
    meshRenderSlotPool = bNewSlotPool(GRAPHICS_MESH_RENDER_SLOT_BYTES,4096,"eMeshRender",0);
    meshRenderSlotPool->Flags &= ~2u;
    graphicsSubmissionOrder.reserve(4096);
}

#pragma optimize("s", on)
void FlushGraphicsSubmission()
{
    if (!graphicsSubmissionCount)
    {
        graphicsSubmissionBatchCount = 0;
        return;
    }
    std::uint64_t* first = graphicsSubmissionOrder.data();
    std::uint64_t* last = first + graphicsSubmissionCount;
    UTL::Std::NativeSort(first,last,static_cast<int>(last-first),std::less<std::uint64_t>());
    RenderSortedGraphicsSubmissions();
    previousGraphicsSubmissionType = -1;
}
#pragma optimize("", on)

GraphicsSubmission graphicsSubmissions[4096];
#pragma bss_seg(push, ".bss$V07")
IDirect3DVertexBuffer9* currentGeometryVertexBuffer;
#pragma bss_seg(pop)
IDirect3DIndexBuffer9* currentGeometryIndexBuffer;
bool limitDepthEffectPasses;
bool allowMultipleMainViewPasses;
float shadowShaderBias;
extern unsigned int graphicsFrameStatistics[23];
extern unsigned int graphicsFrameState;
extern SlotPool* StripSlotPool;

void RenderSortedGraphicsSubmissions()
{
    if (!graphicsSubmissionCount)
        return;
    GraphicsEffect* previous = 0;
    int previousShadowTechnique = 0;
    std::uint64_t* order = graphicsSubmissionOrder.data();
    for (int item = 0; item < graphicsSubmissionCount; ++item, ++order)
    {
        GraphicsSubmission* submission = &graphicsSubmissions[static_cast<unsigned int>(*order)];
        if (previous != submission->Effect)
        {
            if (previous)
            {
                previous->Effect->EndPass();
                previous->Cleanup();
                previous->Effect->End();
                currentGraphicsEffect = 0;
            }
            GraphicsEffect* effect = submission->Effect;
            if (currentRenderTarget->ViewID == 1)
            {
                switch (effect->ShaderIndex)
                {
                case 0: case 1: case 3: case 4: case 5: case 18:
                    {
                        D3DXHANDLE technique = effect->Effect->GetTechnique(
                            effect->ShadowTechniqueIndices[submission->ShadowTechnique]);
                        submission->Effect->Effect->SetTechnique(technique);
                    }
                    break;
                }
            }
            else if (effect->ShaderIndex == 4)
            {
                D3DXHANDLE technique = effect->Effect->GetTechnique(effect->ShadowTechniqueIndices[0]);
                submission->Effect->Effect->SetTechnique(technique);
            }
            effect = submission->Effect;
            currentGraphicsEffect = effect;
            effect->Setup();
            graphicsDevice->SetVertexDeclaration(effect->VertexDeclaration);
            unsigned int passes;
            effect->Effect->Begin(&passes, 0);
            submission->Effect->Effect->BeginPass(0);
            ++graphicsFrameStatistics[11];
            previous = submission->Effect;
        }
        else
        {
            switch (submission->Effect->ShaderIndex)
            {
            case 0: case 1: case 3: case 4: case 5: case 18:
                if (submission->ShadowTechnique != previousShadowTechnique)
                {
                    if (previous)
                    {
                        previous->Effect->EndPass();
                        previous->Cleanup();
                        previous->Effect->End();
                        currentGraphicsEffect = 0;
                    }
                    GraphicsEffect* effect = submission->Effect;
                    D3DXHANDLE technique = effect->Effect->GetTechnique(
                        effect->ShadowTechniqueIndices[submission->ShadowTechnique]);
                    submission->Effect->Effect->SetTechnique(technique);
                    effect = submission->Effect;
                    currentGraphicsEffect = effect;
                    effect->Setup();
                    graphicsDevice->SetVertexDeclaration(effect->VertexDeclaration);
                    unsigned int passes;
                    effect->Effect->Begin(&passes, 0);
                    submission->Effect->Effect->BeginPass(0);
                    ++graphicsFrameStatistics[11];
                    previous = submission->Effect;
                }
                break;
            }
        }
        previousShadowTechnique = submission->ShadowTechnique;
        BindGraphicsTextures(submission->Textures, submission->Flags);
        SetGraphicsWorldTransform(submission->LocalWorld, currentRenderTarget->ViewID);
        eSolidPlatInfo* platform = 0;
        if (submission->Type == 0)
        {
            platform = submission->Solid->PlatInfo;
            switch (currentGraphicsEffect->ShaderIndex)
            {
            case 0: case 1: case 3: case 4: case 5: case 18:
                if (static_cast<int>(pcVideoSettingsWords[32]) > 0)
                {
                    const float value = static_cast<float>(
                        (1.0L - shadowColourScale) + shadowShaderBias);
                    currentGraphicsEffect->Effect->SetFloat(
                        currentGraphicsEffect->Parameters[53].Handle, value);
                }
                break;
            }
        }
        if (submission->LightContext)
            SetGraphicsLightContext(submission->LightContext, submission->LocalWorld);
        if (submission->LightMaterial)
            SetGraphicsLightMaterial(submission->LightMaterial, submission->Flags);
        if (submission->Type == 0)
        {
            GeometryMesh& mesh=*static_cast<GeometryMesh*>(submission->Geometry);
            if (submission->BoneMatrices)
                SetGraphicsBoneMatrices(submission->BoneMatrices,&mesh);
            GeometryVertexData& vertices=mesh.Vertices();
            GeometryIndexData& indices=GetGeometryIndexData(platform);
            if (!vertices.Buffer && mesh.IndexCount>0)
            {
                if (static_cast<int>(graphicsFrameState)>=3 || !indices.Buffer)
                    continue;
                UploadGeometryVertexBuffers(platform);
                ++graphicsFrameState;
            }
            if (vertices.Buffer!=currentGeometryVertexBuffer)
            {
                graphicsDevice->SetStreamSource(0,vertices.Buffer,0,currentGraphicsEffect->VertexStride);
                currentGeometryVertexBuffer=vertices.Buffer;
                ++graphicsFrameStatistics[4];
            }
            if (indices.Buffer!=currentGeometryIndexBuffer)
            {
                graphicsDevice->SetIndices(indices.Buffer);
                currentGeometryIndexBuffer=indices.Buffer;
                ++graphicsFrameStatistics[5];
            }
            if (!indices.IndexCount || mesh.IndexCount>=GRAPHICS_INDEX_COUNT_LIMIT)
                continue;
            int passes = static_cast<int>(submission->Effect->NumPasses);
            int shader = currentGraphicsEffect->ShaderIndex;
            if ((shader == 19 && limitDepthEffectPasses) ||
                (!(allowMultipleMainViewPasses && currentRenderTarget->ID == 0) &&
                 currentGraphicsEffect->UsesPixelShader && (shader == 0 || shader == 4 || shader == 2)))
                passes = 1;
            for (int pass = 0; pass < passes; ++pass)
            {
                if (pass > 0)
                {
                    submission->Effect->Effect->EndPass();
                    submission->Effect->Effect->BeginPass(pass);
                }
                submission->Effect->Effect->CommitChanges();
                graphicsDevice->DrawIndexedPrimitive(D3DPT_TRIANGLELIST,0,0,vertices.VertexCount,
                    mesh.FirstIndex,mesh.TriangleCount);
                ++graphicsFrameStatistics[2];
            }
            graphicsFrameStatistics[6]+=mesh.IndexCount/3u;
        }
        else
        {
            unsigned char* strip = static_cast<unsigned char*>(submission->Geometry);
            graphicsDevice->SetRenderState(D3DRS_ZWRITEENABLE, 0);
            currentGeometryVertexBuffer = 0;
            GraphicsEffect* effect = submission->Effect;
            int passes = static_cast<int>(effect->NumPasses);
            effect->Effect->CommitChanges();
            for (int pass = 0; pass < passes; ++pass)
            {
                unsigned int count;
                std::memcpy(&count, strip, 4);
                graphicsDevice->DrawPrimitiveUP(D3DPT_TRIANGLESTRIP, count - 2u, strip + 4, 24);
            }
            graphicsDevice->SetRenderState(D3DRS_ZWRITEENABLE, 1);
            ++graphicsFrameStatistics[3];
            StripSlotPool->Free(strip);
        }
    }
    if (previous)
    {
        previous->Effect->EndPass();
        previous->Cleanup();
        previous->Effect->End();
        currentGraphicsEffect = 0;
    }
    currentGeometryIndexBuffer = 0;
    graphicsSubmissionVertexCount = 0;
    graphicsSubmissionCount = 0;
}

void SetGraphicsBoneMatrices(const bMatrix4* matrices,const void* geometry)
{
    __declspec(align(16)) bMatrix4 selected[16];
    const unsigned char* indices = static_cast<const GeometryMesh*>(geometry)->BoneIndices;
    for (unsigned int i = 0; i < 16; ++i)
        std::memcpy(&selected[i], &matrices[indices[i]], 64);
    currentGraphicsEffect->Effect->SetMatrixArray(currentGraphicsEffect->Parameters[8].Handle,
        reinterpret_cast<const D3DXMATRIX*>(selected), 16);
}

GeometryMeshTable& GetGeometryMeshTable(eSolidPlatInfo* platform)
{
    return *reinterpret_cast<GeometryMeshTable*>(reinterpret_cast<unsigned char*>(platform)+MESH_PLATFORM_OFFSET_MESH_TABLE);
}

GeometryIndexData& GetGeometryIndexData(eSolidPlatInfo* platform)
{
    return *reinterpret_cast<GeometryIndexData*>(reinterpret_cast<unsigned char*>(platform)+MESH_PLATFORM_OFFSET_INDEX_DATA);
}

GeometryMesh& GeometryMeshTable::Mesh(int index) const
{
    return *reinterpret_cast<GeometryMesh*>(reinterpret_cast<unsigned char*>(Records)+index*104);
}

GeometryVertexData& GeometryMesh::Vertices()
{
    return *reinterpret_cast<GeometryVertexData*>(reinterpret_cast<unsigned char*>(this)+MESH_RECORD_OFFSET_VERTEX_DATA);
}

void GeometryVertexData::Upload(GraphicsEffect* effect)
{
    graphicsDevice->CreateVertexBuffer(ByteCount,D3DUSAGE_WRITEONLY,0,D3DPOOL_MANAGED,&Buffer,0);
    VertexCount=ByteCount/static_cast<unsigned int>(effect->VertexStride);
    void* destination;
    Buffer->Lock(0,0,&destination,0);
    std::memcpy(destination,Source,ByteCount);
    Buffer->Unlock();
}

int __fastcall UploadGeometryVertexBuffers(eSolidPlatInfo* platform)
{
    GeometryMeshTable& table=GetGeometryMeshTable(platform);
    unsigned int previousShader=GRAPHICS_NO_PREVIOUS_SHADER;
    unsigned int previousVertices=0;
    IDirect3DVertexBuffer9* previousBuffer=0;
    int allocated=0;
    for (int i=0;i<table.Count;++i)
    {
        GeometryMesh& mesh=table.Mesh(i);
        GeometryVertexData& vertices=mesh.Vertices();
        if (mesh.ShaderIndex!=previousShader)
        {
            vertices.Upload(mesh.Effect);
            previousVertices=vertices.VertexCount;
            previousBuffer=vertices.Buffer;
            ++allocated;
        }
        else
        {
            vertices.Buffer=previousBuffer;
            vertices.VertexCount=previousVertices;
        }
        previousShader=mesh.ShaderIndex;
    }
    GetGeometryIndexData(platform).UploadState=2;
    return allocated;
}

float shadowSelectionMinimumOpacity = 0.10000000149011612f;
float shadowNearDistance = 100.0f;
float shadowMiddleDistance = 200.0f;
float shadowFarDistance = 400.0f;
void TransformBound(bMatrix4* mat,bVector3* minimum,bVector3* maximum);

unsigned int ComputeTransparentSubmissionKey(int type,const void* geometry,bMatrix4* localWorld)
{
    if (type != 0)
        return 0;
    eView* view = &eViews[currentRenderTarget->ViewID];
    __declspec(align(16)) bVector3 minimum, maximum;
    std::memcpy(&minimum, geometry, 12);
    std::memcpy(&maximum, static_cast<const unsigned char*>(geometry) + 12, 12);
    TransformBound(localWorld, &minimum, &maximum);
    __declspec(align(16)) bVector3 centre, projected;
    centre.x = static_cast<float>((static_cast<float>(maximum.x) + minimum.x) * 0.5f);
    centre.y = static_cast<float>((static_cast<float>(maximum.y) + minimum.y) * 0.5f);
    centre.z = static_cast<float>((static_cast<float>(maximum.z) + minimum.z) * 0.5f);
    bMulMatrix(&projected, &view->PlatInfo->WorldScreenMatrix, &centre);
    return static_cast<unsigned int>(static_cast<long long>(
        static_cast<float>(view->pCamera->GetFarZ()) - projected.z));
}

void QueueGeometrySubmission(void* geometry,eSolid* solid,unsigned int flags,GraphicsEffect* effect,
    bMatrix4* localWorld,eLightContext* lightContext,eLightMaterial* lightMaterial,
    const bMatrix4* boneMatrices,TextureInfo* const* textures,signed char sortOrder)
{
    if (graphicsSubmissionCount >= 4096)
        return;
    GraphicsSubmission* submission = &graphicsSubmissions[graphicsSubmissionCount];
    submission->Solid = solid;
    submission->Geometry = geometry;
    submission->Flags = flags;
    submission->LightMaterial = lightMaterial;
    submission->LightContext = lightContext;
    submission->LocalWorld = localWorld;
    submission->Effect = effect;
    submission->BoneMatrices = boneMatrices;
    submission->ShadowDistance = -1.0f;
    submission->Type = 0;
    submission->ShadowTechnique = 0;
    for (int i = 0; i < 5; ++i)
        submission->Textures[i] = textures[i];
    if (textures[0]->ApplyAlphaSorting == 2)
    {
        submission->SortKey = ComputeTransparentSubmissionKey(submission->Type,
            submission->Geometry, localWorld) | GRAPHICS_SORT_ORDER_OVERRIDE;
    }
    else if (sortOrder)
        submission->SortKey = static_cast<unsigned int>(static_cast<int>(sortOrder)) | GRAPHICS_SORT_ORDER_OVERRIDE;
    else
    {
        submission->SortKey = 0;
        if (submission->Textures[0])
            submission->SortKey = submission->Textures[0]->NameHash;
        for (int i = 1; i < 5; ++i)
            if (submission->Textures[i])
                submission->SortKey = (submission->SortKey << 1) ^ submission->Textures[i]->NameHash;
        submission->SortKey = (submission->SortKey ^ submission->Flags) & GRAPHICS_SORT_TEXTURE_MASK;
        unsigned int shader = static_cast<unsigned int>(effect->ShaderIndex);
        if (currentRenderTarget->ViewID == 1)
        {
            switch (shader)
            {
            case 0: case 1: case 3: case 4: case 5: case 18:
                if (static_cast<int>(pcVideoSettingsWords[32]) > 0)
                {
                    __declspec(align(16)) bVector3 minimum, maximum, centre, projected;
                    std::memcpy(&minimum, geometry, 12);
                    std::memcpy(&maximum, static_cast<unsigned char*>(geometry) + 12, 12);
                    TransformBound(localWorld, &minimum, &maximum);
                    centre.x = static_cast<float>((static_cast<float>(maximum.x) + minimum.x) * 0.5f);
                    centre.y = static_cast<float>((static_cast<float>(maximum.y) + minimum.y) * 0.5f);
                    centre.z = static_cast<float>((static_cast<float>(maximum.z) + minimum.z) * 0.5f);
                    bMulMatrix(&projected, &eViews[1].PlatInfo->WorldScreenMatrix, &centre);
                    if (!(shadowColourScale <= shadowSelectionMinimumOpacity) && !(projected.z > shadowFarDistance))
                    {
                        if (projected.z > shadowNearDistance)
                        {
                            if (projected.z < shadowMiddleDistance)
                            {
                                int level = static_cast<int>(static_cast<unsigned int>(selectedShadowLevel) - 1u);
                                if (effect->MaximumShadowLevel < level)
                                    level = effect->MaximumShadowLevel;
                                submission->ShadowTechnique = level > 1 ? level : 1;
                            }
                            else
                            {
                                int level = static_cast<int>(static_cast<unsigned int>(selectedShadowLevel) - 2u);
                                if (effect->MaximumShadowLevel < level)
                                    level = effect->MaximumShadowLevel;
                                submission->ShadowTechnique = level > 1 ? level : 1;
                                if (submission->Effect->ShaderIndex != 4)
                                    submission->ShadowDistance = projected.z;
                            }
                        }
                        else if (projected.z <= shadowNearDistance)
                            submission->ShadowTechnique = selectedShadowLevel < effect->MaximumShadowLevel ?
                                selectedShadowLevel : effect->MaximumShadowLevel;
                    }
                    else
                        submission->ShadowTechnique = 0;
                }
                else
                    submission->ShadowTechnique = 0;
                shader += static_cast<unsigned int>(submission->ShadowTechnique) * 31u;
                break;
            }
        }
        submission->SortKey |= shader << 24;
    }
    const unsigned int key = submission->SortKey;
    std::memcpy(reinterpret_cast<unsigned char*>(graphicsSubmissionOrder.data()) + graphicsSubmissionCount * 8,
        &graphicsSubmissionCount, 4);
    std::memcpy(reinterpret_cast<unsigned char*>(graphicsSubmissionOrder.data()) + graphicsSubmissionCount * 8 + 4,
        &key, 4);
    if (previousGraphicsSubmissionType == -1)
    {
        previousGraphicsSubmissionType = 0;
        graphicsSubmissionBatchCount = 1;
    }
    else
        ++graphicsSubmissionBatchCount;
    graphicsSubmissionVertexCount+=static_cast<GeometryMesh*>(geometry)->Vertices().SubmittedVertexCount;
    ++graphicsSubmissionCount;
}

void QueueStripSubmission(void* geometry,unsigned int flags,GraphicsEffect* effect,
    bMatrix4* localWorld,eLightContext* lightContext,eLightMaterial* lightMaterial,
    TextureInfo* const* textures,signed char sortOrder)
{
    if (graphicsSubmissionCount >= 4096)
        return;
    GraphicsSubmission* submission = &graphicsSubmissions[graphicsSubmissionCount];
    submission->Flags = flags;
    submission->LightContext = lightContext;
    submission->LightMaterial = lightMaterial;
    submission->Geometry = geometry;
    submission->Type = 1;
    submission->LocalWorld = localWorld;
    submission->Effect = effect;
    submission->ShadowDistance = -1.0f;
    submission->Solid = 0;
    submission->BoneMatrices = 0;
    submission->ShadowTechnique = 0;
    for (int i = 0; i < 5; ++i)
        submission->Textures[i] = textures[i];
    if (textures[0]->ApplyAlphaSorting == 2)
        submission->SortKey = ComputeTransparentSubmissionKey(submission->Type,
            submission->Geometry, localWorld) | GRAPHICS_SORT_ORDER_OVERRIDE;
    else if (sortOrder)
        submission->SortKey = static_cast<unsigned int>(static_cast<int>(sortOrder)) | GRAPHICS_SORT_ORDER_OVERRIDE;
    else
    {
        submission->SortKey = 0;
        if (submission->Textures[0])
            submission->SortKey = submission->Textures[0]->NameHash;
        for (int i = 1; i < 5; ++i)
            if (submission->Textures[i])
                submission->SortKey = (submission->SortKey << 1) ^ submission->Textures[i]->NameHash;
        submission->SortKey = (submission->SortKey ^ submission->Flags) & GRAPHICS_SORT_TEXTURE_MASK;
        unsigned int shader = static_cast<unsigned int>(effect->ShaderIndex);
        if (currentRenderTarget->ViewID == 1)
        {
            switch (shader)
            {
            case 0: case 1: case 3: case 4: case 5: case 18:
                if (static_cast<int>(pcVideoSettingsWords[32]) > 0)
                {
                    __declspec(align(16)) bVector3 minimum, maximum, centre, projected;
                    std::memcpy(&minimum, geometry, 12);
                    std::memcpy(&maximum, static_cast<unsigned char*>(geometry) + 12, 12);
                    TransformBound(localWorld, &minimum, &maximum);
                    centre.x = static_cast<float>((static_cast<float>(maximum.x) + minimum.x) * 0.5f);
                    centre.y = static_cast<float>((static_cast<float>(maximum.y) + minimum.y) * 0.5f);
                    centre.z = static_cast<float>((static_cast<float>(maximum.z) + minimum.z) * 0.5f);
                    bMulMatrix(&projected, &eViews[1].PlatInfo->WorldScreenMatrix, &centre);
                    if (!(shadowColourScale <= shadowSelectionMinimumOpacity) && !(projected.z > shadowFarDistance))
                    {
                        if (projected.z > shadowNearDistance)
                        {
                            if (projected.z < shadowMiddleDistance)
                            {
                                int level = static_cast<int>(static_cast<unsigned int>(selectedShadowLevel) - 1u);
                                if (effect->MaximumShadowLevel < level)
                                    level = effect->MaximumShadowLevel;
                                submission->ShadowTechnique = level > 1 ? level : 1;
                            }
                            else
                            {
                                int level = static_cast<int>(static_cast<unsigned int>(selectedShadowLevel) - 2u);
                                if (effect->MaximumShadowLevel < level)
                                    level = effect->MaximumShadowLevel;
                                submission->ShadowTechnique = level > 1 ? level : 1;
                                if (submission->Effect->ShaderIndex != 4)
                                    submission->ShadowDistance = projected.z;
                            }
                        }
                        else if (projected.z <= shadowNearDistance)
                            submission->ShadowTechnique = selectedShadowLevel < effect->MaximumShadowLevel ?
                                selectedShadowLevel : effect->MaximumShadowLevel;
                    }
                    else
                        submission->ShadowTechnique = 0;
                }
                else
                    submission->ShadowTechnique = 0;
                shader += static_cast<unsigned int>(submission->ShadowTechnique) * 31u;
                break;
            }
        }
        submission->SortKey |= shader << 24;
    }
    const unsigned int key = submission->SortKey;
    std::memcpy(reinterpret_cast<unsigned char*>(graphicsSubmissionOrder.data()) + graphicsSubmissionCount * 8,
        &graphicsSubmissionCount, 4);
    std::memcpy(reinterpret_cast<unsigned char*>(graphicsSubmissionOrder.data()) + graphicsSubmissionCount * 8 + 4,
        &key, 4);
    unsigned int count;
    std::memcpy(&count, geometry, 4);
    graphicsSubmissionVertexCount += count;
    ++graphicsSubmissionCount;
}

void QueueSingleTextureStripSubmission(void* geometry,unsigned int flags,GraphicsEffect* effect,
    TextureInfo* texture,bMatrix4* localWorld,eLightContext* lightContext,eLightMaterial* lightMaterial)
{
    signed char sortOrder=0;
    if(texture->ApplyAlphaSorting)
        sortOrder=static_cast<signed char>(texture->RenderingOrder);
    TextureInfo* textures[5]={texture,texture,texture,texture,texture};
    QueueStripSubmission(geometry,flags,effect,localWorld,lightContext,lightMaterial,textures,sortOrder);
}

#include "GraphicsDevice.hpp"
#include "../GraphicsEncodedIntegers.h"
#include "../../../indep/src/frontend/FEManager.hpp"

TextureInfo* screenMaskTexture;
IDirect3DBaseTexture9* screenOverlayTexture;
bool drawScreenPolygons=true;
unsigned int encodedFrontendFrameState=GRAPHICS_KEY_INITIAL_FRONTEND_FRAME;

struct ScreenPolygonVertex
{
    float X,Y,Z;
    unsigned int Colour;
    float UV[2],MaskUV[2];
};

void CountScreenPolygon()
{
    ++graphicsFrameStatistics[12];
}

#pragma inline_depth(0)
void DrawScreenPolygon(ePoly* polygon,TextureInfo* texture,int mode)
{
    bool useStencil=false;
    bool useStencilBlend=false;
    if (forceDiscardSwapEffect)
    {
        if (texture && (texture->NameHash==TEXTURE_KEY_MINIMAP_MASK || texture->NameHash==GRAPHICS_KEY_ALTERNATIVE_STENCIL_MASK))
            useStencil=true;
        if (polygon->Flailer==SCREEN_POLYGON_STENCIL_SOURCE || polygon->Flailer==SCREEN_POLYGON_STENCIL_OVERLAY)
            useStencilBlend=true;
    }
    ScreenPolygonVertex vertices[4];
    const bool positionDepth=(polygon->Flags&2)!=0;
    for (int i=0;i<4;++i)
    {
        vertices[i].X=static_cast<float>(static_cast<float>(polygon->Vertices[i].x)
            *0.0031250000465661287f-1.0f);
        vertices[i].Y=static_cast<float>(-(static_cast<float>(polygon->Vertices[i].y)
            *0.004166666883975267f-1.0f));
        vertices[i].Z=positionDepth?polygon->Vertices[i].z:1.0f;
        vertices[i].Colour=(static_cast<unsigned int>(polygon->Colours[i][3])<<24)
            |(static_cast<unsigned int>(polygon->Colours[i][0])<<16)
            |(static_cast<unsigned int>(polygon->Colours[i][1])<<8)
            |polygon->Colours[i][2];
        vertices[i].UV[0]=polygon->UVs[i][0];
        vertices[i].UV[1]=polygon->UVs[i][1];
        vertices[i].MaskUV[0]=polygon->UVsMask[i][0];
        vertices[i].MaskUV[1]=polygon->UVsMask[i][1];
    }
    if (texture)
    {
        if (mode!=SCREEN_POLYGON_SCREEN_MODE)
        {
            const float halfWidth=0.5f/static_cast<float>(texture->Width);
            const float halfHeight=0.5f/static_cast<float>(texture->Height);
            vertices[0].UV[0]=static_cast<float>(vertices[0].UV[0]+halfWidth);
            vertices[0].UV[1]=static_cast<float>(vertices[0].UV[1]+halfHeight);
            vertices[1].UV[0]=static_cast<float>(vertices[1].UV[0]-halfWidth);
            vertices[1].UV[1]=static_cast<float>(vertices[1].UV[1]+halfHeight);
            vertices[2].UV[0]=static_cast<float>(vertices[2].UV[0]-halfWidth);
            vertices[2].UV[1]=static_cast<float>(vertices[2].UV[1]-halfHeight);
            vertices[3].UV[0]=static_cast<float>(vertices[3].UV[0]+halfWidth);
            vertices[3].UV[1]=static_cast<float>(vertices[3].UV[1]-halfHeight);
            TextureInfo* mask=screenMaskTexture;
            if (mask)
            {
                vertices[0].MaskUV[0]=static_cast<float>(vertices[0].MaskUV[0]
                    +0.5f/static_cast<float>(mask->Width));
                vertices[0].MaskUV[1]=static_cast<float>(vertices[0].MaskUV[1]
                    +0.5f/static_cast<float>(mask->Height));
                vertices[1].MaskUV[0]=static_cast<float>(vertices[1].MaskUV[0]
                    -0.5f/static_cast<float>(mask->Width));
                vertices[1].MaskUV[1]=static_cast<float>(vertices[1].MaskUV[1]
                    +0.5f/static_cast<float>(mask->Height));
                vertices[2].MaskUV[0]=static_cast<float>(vertices[2].MaskUV[0]
                    -0.5f/static_cast<float>(mask->Width));
                vertices[2].MaskUV[1]=static_cast<float>(vertices[2].MaskUV[1]
                    -0.5f/static_cast<float>(mask->Height));
                vertices[3].MaskUV[0]=static_cast<float>(vertices[3].MaskUV[0]
                    +0.5f/static_cast<float>(mask->Width));
                vertices[3].MaskUV[1]=static_cast<float>(vertices[3].MaskUV[1]
                    -0.5f/static_cast<float>(mask->Height));
            }
        }
        BindGraphicsSingleTexture(texture,0);
    }
    if (screenOverlayTexture)
        currentGraphicsEffect->Effect->SetTexture(
            currentGraphicsEffect->Parameters[16].Handle,screenOverlayTexture);
    if (mode==SCREEN_POLYGON_SCREEN_MODE)
    {
        if (!currentGraphicsEffect->UsesPixelShader)
        {
            graphicsDevice->SetTextureStageState(0,D3DTSS_TEXTURETRANSFORMFLAGS,SCREEN_POLYGON_PROJECTED_THREE_COORDINATES);
            graphicsDevice->SetFVF(SCREEN_POLYGON_FIXED_FUNCTION_VERTEX_FORMAT);
        }
        else
        {
            graphicsDevice->SetTextureStageState(0,D3DTSS_TEXTURETRANSFORMFLAGS,SCREEN_POLYGON_PROJECTED_COORDINATES);
            graphicsDevice->SetFVF(SCREEN_POLYGON_PIXEL_SHADER_VERTEX_FORMAT);
        }
        bMatrix4 identity;
        { const bVector4 newValue={1.0f,0.0f,0.0f,0.0f}; identity.v0=newValue; }
        { const bVector4 newValue={0.0f,1.0f,0.0f,0.0f}; identity.v1=newValue; }
        { const bVector4 newValue={0.0f,0.0f,1.0f,0.0f}; identity.v2=newValue; }
        { const bVector4 newValue={0.0f,0.0f,0.0f,1.0f}; identity.v3=newValue; }
        graphicsDevice->SetTransform(D3DTS_TEXTURE0,reinterpret_cast<const D3DMATRIX*>(&identity));
    }
    currentGeometryVertexBuffer=0;
    if (useStencil)
    {
        graphicsDevice->SetRenderState(D3DRS_STENCILENABLE,1);
        graphicsDevice->SetRenderState(D3DRS_STENCILFUNC,8);
        graphicsDevice->SetRenderState(D3DRS_STENCILPASS,7);
        SetGraphicsAlphaTest(1,95);
        ApplyGraphicsBlendParameters();
    }
    if (useStencilBlend)
    {
        graphicsDevice->SetRenderState(D3DRS_STENCILENABLE,1);
        graphicsDevice->SetRenderState(D3DRS_STENCILFUNC,2);
        SetGraphicsAlphaTest(0,95);
        if (polygon->Flailer==SCREEN_POLYGON_STENCIL_SOURCE)
        {
            if (graphicsCapabilities.SrcBlendCaps&GRAPHICS_BLEND_CAPABILITY_BLEND_FACTOR)
            {
                graphicsDevice->SetRenderState(D3DRS_BLENDFACTOR,SCREEN_POLYGON_STENCIL_BLEND_FACTOR);
                SetGraphicsBlendState(1,14,15);
            }
            else
                SetGraphicsBlendState(1,2,1);
        }
        else
            SetGraphicsBlendState(1,5,2);
        ApplyGraphicsBlendParameters();
    }
    if (drawScreenPolygons)
    {
        currentGraphicsEffect->Effect->CommitChanges();
        currentGraphicsEffect->Effect->BeginPass(0);
        graphicsDevice->DrawPrimitiveUP(D3DPT_TRIANGLEFAN,2,vertices,32);
        currentGraphicsEffect->Effect->EndPass();
    }
    if (useStencil || useStencilBlend)
        graphicsDevice->SetRenderState(D3DRS_STENCILENABLE,0);
    CountScreenPolygon();
    if (mode==SCREEN_POLYGON_SCREEN_MODE)
        graphicsDevice->SetTextureStageState(0,D3DTSS_TEXTURETRANSFORMFLAGS,2);
}
#pragma inline_depth()

void DrawMaskedScreenPolygon(ePoly* polygon,TextureInfo* texture,TextureInfo* mask,int mode)
{
    GraphicsEffect* saved=currentGraphicsEffect;
    screenMaskTexture=mask;
    if(saved) {
        saved->Cleanup();
        saved->Effect->End();
    }
    GraphicsEffect* effect=graphicsEffects[10];
    currentGraphicsEffect=effect;
    effect->Setup();
    graphicsDevice->SetVertexDeclaration(effect->VertexDeclaration);
    UINT passes;
    effect->Effect->Begin(&passes,0);

    effect=currentGraphicsEffect;
    IDirect3DTexture9* resource=GetGraphicsTexture(screenMaskTexture);
    effect->Effect->SetTexture(effect->Parameters[29].Handle,resource);
    texture->AlphaBlendType=1;
    DrawScreenPolygon(polygon,texture,mode);
    effect=graphicsEffects[10];
    effect->Cleanup();
    effect->Effect->End();
    currentGraphicsEffect=0;
    if(saved) {
        currentGraphicsEffect=saved;
        saved->Setup();
        graphicsDevice->SetVertexDeclaration(saved->VertexDeclaration);
        saved->Effect->Begin(&passes,0);
    }
    screenMaskTexture=0;
}

#pragma inline_depth(0)
void RenderFrontendFrameLayer(int beforeWorld)
{
    InitializeGraphicsRenderStates();
    FlushGraphicsSubmission();
    graphicsDevice->SetRenderTarget(0,RenderTargets[0].ColourSurface);
    graphicsDevice->SetDepthStencilSurface(RenderTargets[0].DepthSurface);
    D3DVIEWPORT9 viewport={0,0,RenderTargets[0].FrameWidth,RenderTargets[0].FrameHeight,0.0f,1.0f};
    graphicsDevice->SetViewport(&viewport);
    GraphicsEffect* frontend=graphicsEffects[9];
    currentRenderTarget=&RenderTargets[0];
    currentGraphicsEffect=0;
    frontend->Effect->SetInt(frontend->Parameters[28].Handle,15);
    currentGraphicsEffect=frontend;
    frontend->Setup();
    graphicsDevice->SetVertexDeclaration(frontend->VertexDeclaration);
    UINT passes;
    frontend->Effect->Begin(&passes,0);
    bMatrix4 identity;
    { const bVector4 newValue={1.0f,0.0f,0.0f,0.0f}; identity.v0=newValue; }
    { const bVector4 newValue={0.0f,1.0f,0.0f,0.0f}; identity.v1=newValue; }
    { const bVector4 newValue={0.0f,0.0f,1.0f,0.0f}; identity.v2=newValue; }
    { const bVector4 newValue={0.0f,0.0f,0.0f,1.0f}; identity.v3=newValue; }
    PcCopyMatrix4(&eViews[0].PlatInfo->WorldViewMatrix,&identity);
    D3DXMatrixMultiply(reinterpret_cast<D3DXMATRIX*>(&eViews[0].PlatInfo->WorldScreenMatrix),
        reinterpret_cast<const D3DXMATRIX*>(&eViews[0].PlatInfo->WorldViewMatrix),
        reinterpret_cast<const D3DXMATRIX*>(&eViews[0].PlatInfo->ViewScreenMatrix));
    PcCopyMatrix4(&eViews[0].PlatInfo->ViewScreenMatrix,&identity);
    D3DXMatrixMultiply(reinterpret_cast<D3DXMATRIX*>(&eViews[0].PlatInfo->WorldScreenMatrix),
        reinterpret_cast<const D3DXMATRIX*>(&eViews[0].PlatInfo->WorldViewMatrix),
        reinterpret_cast<const D3DXMATRIX*>(&eViews[0].PlatInfo->ViewScreenMatrix));
    SetGraphicsWorldTransform(&identity,0);
    frontend->Cleanup();
    frontend->Effect->End();
    GraphicsEffect* filter=graphicsEffects[10];
    currentGraphicsEffect=filter;
    filter->Setup();
    graphicsDevice->SetVertexDeclaration(filter->VertexDeclaration);
    filter->Effect->Begin(&passes,0);
    SetGraphicsWorldTransform(&identity,0);
    filter->Cleanup();
    filter->Effect->End();
    currentGraphicsEffect=frontend;
    frontend->Setup();
    graphicsDevice->SetVertexDeclaration(frontend->VertexDeclaration);
    frontend->Effect->Begin(&passes,0);
    graphicsDevice->SetRenderState(D3DRS_ZWRITEENABLE,0);
    graphicsDevice->SetRenderState(D3DRS_ZENABLE,0);
    if (!beforeWorld && static_cast<unsigned short>(DecodeGraphicsShort(
            encodedFrontendFrameState,encodedFrontendFrameState))==GRAPHICS_FRAME_REAR_VIEW_MIRROR)
    {
        if (eViews[3].Active)
        {
            ePoly polygon;
            polygon.Vertices[0].x=450.0f;polygon.Vertices[0].y=19.0f;
            polygon.Vertices[1].x=190.0f;polygon.Vertices[1].y=19.0f;
            polygon.Vertices[2].x=190.0f;polygon.Vertices[2].y=89.0f;
            polygon.Vertices[3].x=450.0f;polygon.Vertices[3].y=89.0f;
            for (int i=0;i<4;++i)
                for (int state=0;state<4;++state)
                    polygon.Colours[state][i]=255;
            frontend->Effect->SetTexture(frontend->Parameters[13].Handle,rearViewTexture);
            graphicsDevice->SetSamplerState(0,D3DSAMP_ADDRESSU,3);
            graphicsDevice->SetSamplerState(0,D3DSAMP_ADDRESSV,3);
            SetGraphicsAlphaTest(0,1);
            SetGraphicsBlendState(1,5,6);
            ApplyGraphicsBlendParameters();
            DrawScreenPolygon(&polygon,0,0);
            graphicsDevice->SetSamplerState(0,D3DSAMP_ADDRESSU,1);
            graphicsDevice->SetSamplerState(0,D3DSAMP_ADDRESSV,1);
        }
        FEManager::Get()->Render();
    }
    frontend->Cleanup();
    frontend->Effect->End();
    currentGraphicsEffect=0;
    graphicsDevice->SetRenderState(D3DRS_ZENABLE,1);
    graphicsDevice->SetRenderState(D3DRS_ZWRITEENABLE,1);
}
#pragma inline_depth()

void QueueModelGeometrySubmission(void* geometry,eSolid* solid,unsigned int flags,
    GraphicsEffect* effect,TextureInfo* const* textures,bMatrix4* localWorld,
    eLightContext* lightContext,eLightMaterial* lightMaterial,const bMatrix4* boneMatrices)
{
    const signed char sortOrder=static_cast<signed char>(textures[0]->RenderingOrder);
    if (graphicsSubmissionCount >= 4096)
        return;
    GraphicsSubmission* submission = &graphicsSubmissions[graphicsSubmissionCount];
    submission->Geometry = geometry;
    submission->Solid = solid;
    submission->Flags = flags;
    submission->LightContext = lightContext;
    submission->LightMaterial = lightMaterial;
    submission->Type = 0;
    submission->LocalWorld = localWorld;
    submission->Effect = effect;
    submission->BoneMatrices = boneMatrices;
    submission->ShadowTechnique = 0;
    submission->ShadowDistance = -1.0f;
    for (int i = 0; i < 5; ++i)
        submission->Textures[i] = textures[i];
    if (textures[0]->ApplyAlphaSorting == 2)
    {
        submission->SortKey = ComputeTransparentSubmissionKey(submission->Type,
            submission->Geometry, localWorld) | GRAPHICS_SORT_ORDER_OVERRIDE;
    }
    else if (sortOrder)
        submission->SortKey = static_cast<unsigned int>(static_cast<int>(sortOrder)) | GRAPHICS_SORT_ORDER_OVERRIDE;
    else
    {
        submission->SortKey = 0;
        if (submission->Textures[0])
            submission->SortKey = submission->Textures[0]->NameHash;
        for (int i = 1; i < 5; ++i)
            if (submission->Textures[i])
                submission->SortKey = (submission->SortKey << 1) ^ submission->Textures[i]->NameHash;
        submission->SortKey = (submission->SortKey ^ submission->Flags) & GRAPHICS_SORT_TEXTURE_MASK;
        unsigned int shader = static_cast<unsigned int>(effect->ShaderIndex);
        if (currentRenderTarget->ViewID == 1)
        {
            switch (shader)
            {
            case 0: case 1: case 3: case 4: case 5: case 18:
                if (static_cast<int>(pcVideoSettingsWords[32]) > 0)
                {
                    __declspec(align(16)) bVector3 minimum, maximum, centre, projected;
                    std::memcpy(&minimum, geometry, 12);
                    std::memcpy(&maximum, static_cast<unsigned char*>(geometry) + 12, 12);
                    TransformBound(localWorld, &minimum, &maximum);
                    centre.x = static_cast<float>((static_cast<float>(maximum.x) + minimum.x) * 0.5f);
                    centre.y = static_cast<float>((static_cast<float>(maximum.y) + minimum.y) * 0.5f);
                    centre.z = static_cast<float>((static_cast<float>(maximum.z) + minimum.z) * 0.5f);
                    bMulMatrix(&projected, &eViews[1].PlatInfo->WorldScreenMatrix, &centre);
                    if (!(shadowColourScale <= shadowSelectionMinimumOpacity) && !(projected.z > shadowFarDistance))
                    {
                        if (projected.z > shadowNearDistance)
                        {
                            if (projected.z < shadowMiddleDistance)
                            {
                                int level = static_cast<int>(static_cast<unsigned int>(selectedShadowLevel) - 1u);
                                if (effect->MaximumShadowLevel < level)
                                    level = effect->MaximumShadowLevel;
                                submission->ShadowTechnique = level > 1 ? level : 1;
                            }
                            else
                            {
                                int level = static_cast<int>(static_cast<unsigned int>(selectedShadowLevel) - 2u);
                                if (effect->MaximumShadowLevel < level)
                                    level = effect->MaximumShadowLevel;
                                submission->ShadowTechnique = level > 1 ? level : 1;
                                if (submission->Effect->ShaderIndex != 4)
                                    submission->ShadowDistance = projected.z;
                            }
                        }
                        else if (projected.z <= shadowNearDistance)
                            submission->ShadowTechnique = selectedShadowLevel < effect->MaximumShadowLevel ?
                                selectedShadowLevel : effect->MaximumShadowLevel;
                    }
                    else
                        submission->ShadowTechnique = 0;
                }
                else
                    submission->ShadowTechnique = 0;
                shader += static_cast<unsigned int>(submission->ShadowTechnique) * 31u;
                break;
            }
        }
        submission->SortKey |= shader << 24;
    }
    const unsigned int key = submission->SortKey;
    std::memcpy(reinterpret_cast<unsigned char*>(graphicsSubmissionOrder.data()) + graphicsSubmissionCount * 8,
        &graphicsSubmissionCount, 4);
    std::memcpy(reinterpret_cast<unsigned char*>(graphicsSubmissionOrder.data()) + graphicsSubmissionCount * 8 + 4,
        &key, 4);
    if (previousGraphicsSubmissionType == -1)
    {
        previousGraphicsSubmissionType = 0;
        graphicsSubmissionBatchCount = 1;
    }
    else
        ++graphicsSubmissionBatchCount;
    graphicsSubmissionVertexCount+=static_cast<GeometryMesh*>(geometry)->Vertices().SubmittedVertexCount;
    ++graphicsSubmissionCount;
}

void DrawTransformedPolygon(ePoly* polygon,TextureInfo* texture,bMatrix4* localWorld,int mode)
{
    (void)mode;
    if (!localWorld) localWorld=&eMathIdentityMatrix;
    ScreenPolygonVertex vertices[4];
    for (int i=0;i<4;++i)
    {
        vertices[i].X=polygon->Vertices[i].x;
        vertices[i].Y=polygon->Vertices[i].y;
        vertices[i].Z=polygon->Vertices[i].z;
        vertices[i].Colour=(static_cast<unsigned int>(polygon->Colours[i][3])<<24)
            |(static_cast<unsigned int>(polygon->Colours[i][0])<<16)
            |(static_cast<unsigned int>(polygon->Colours[i][1])<<8)|polygon->Colours[i][2];
        vertices[i].UV[0]=polygon->UVs[i][0];
        vertices[i].UV[1]=polygon->UVs[i][1];
    }
    if (texture) BindGraphicsSingleTexture(texture,0);
    SetGraphicsWorldTransform(localWorld,currentRenderTarget->ViewID);
    if (screenOverlayTexture)
    {
        GraphicsEffect* effect=currentGraphicsEffect;
        effect->Effect->SetTexture(effect->Parameters[16].Handle,screenOverlayTexture);
    }
    if (drawScreenPolygons)
    {
        currentGraphicsEffect->Effect->CommitChanges();
        currentGeometryVertexBuffer=0;
        currentGraphicsEffect->Effect->BeginPass(0);
        graphicsDevice->DrawPrimitiveUP(D3DPT_TRIANGLEFAN,2,vertices,32);
        currentGraphicsEffect->Effect->EndPass();
    }
    CountScreenPolygon();
}

RainQuad::RainQuad()
    : colour(ECSTASY_DEFAULT_VERTEX_COLOUR),u0(0),v0(0),u1(1),v1(1)
{
    position.x=position.y=position.z=0;
    across.x=1;
    across.y=across.z=0;
    down.x=down.y=0;
    down.z=1;
}

bool BeginRainBatch(eView* view,TextureInfo* texture,bMatrix4* matrix,unsigned int quads)
{
    ParticleSubmissionActive=1;
    SetGraphicsWorldTransform(matrix,view->ID);
    BindGraphicsSingleTexture(texture,0);
    graphicsQuadStream.Lock(&quads);
    return true;
}

void AppendRainQuad(const RainQuad& quad)
{
    if (!ParticleSubmissionActive || !graphicsQuadStream.Current ||
        graphicsQuadStream.Current>=graphicsQuadStream.End) return;
    struct RainVertex { float x,y,z; unsigned int colour; float u,v; };
    const bVector3 a=quad.down+quad.across;
    const bVector3 b=quad.across-quad.down;
    const bVector3& quadPosition=quad.position;
    const RainVertex vertices[]={
        {quadPosition.x-a.x,quadPosition.y-a.y,quadPosition.z-a.z,quad.colour,quad.u0,quad.v0},
        {quadPosition.x+b.x,quadPosition.y+b.y,quadPosition.z+b.z,quad.colour,quad.u1,quad.v0},
        {quadPosition.x+a.x,quadPosition.y+a.y,quadPosition.z+a.z,quad.colour,quad.u1,quad.v1},
        {quadPosition.x-b.x,quadPosition.y-b.y,quadPosition.z-b.z,quad.colour,quad.u0,quad.v1}
    };
    std::memcpy(graphicsQuadStream.Current,vertices,sizeof(vertices));
    graphicsQuadStream.Current+=sizeof(vertices);
}

void EndRainBatch()
{
    ParticleSubmissionActive=0;
    if (graphicsQuadStream.Locked && graphicsQuadStream.VertexBuffer)
    {
        graphicsQuadStream.VertexBuffer->Unlock();
        graphicsQuadStream.Locked=false;
    }
    graphicsQuadStream.Flush();
}
