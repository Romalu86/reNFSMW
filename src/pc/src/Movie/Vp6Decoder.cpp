#include "Vp6Decoder.hpp"
#include "../../../indep/libs/allocator/1.5.0/include/allocator/iallocator.h"

#include <cmath>
#include <cstddef>
#include <cstdarg>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <new>
#if defined(_WIN32)
#define WIN32_LEAN_AND_MEAN
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#define MMNOMIXER
#include <mmsystem.h>
#undef MMNOMIXER
#include <CpuInstructions.h>
#else
#include <chrono>
#endif

namespace Vp6
{
    static EA::Allocator::IAllocator* gAllocator;

    void SetAllocator(EA::Allocator::IAllocator* allocator) { gAllocator=allocator; }
    EA::Allocator::IAllocator* GetAllocator() { return gAllocator; }
    void* Alloc(int size)
    {
        return gAllocator ? gAllocator->Alloc(size,EA::TagValuePair()) : std::malloc(size);
    }
    void Free(void* memory)
    {
        if (gAllocator) gAllocator->Free(memory,0);
        else std::free(memory);
    }
}

namespace Vp6
{
    static unsigned int CPUFrequency;
    static unsigned int CurrentFrame;
}
using Vp6::CPUFrequency;
using Vp6::CurrentFrame;

namespace
{
    template<typename T>
    bool AllocateAligned(T*& view,T*& allocation,unsigned int bytes)
    {
        allocation=static_cast<T*>(Vp6::Alloc(bytes));
        if (!allocation) return false;
        view=reinterpret_cast<T*>((reinterpret_cast<std::uintptr_t>(allocation)+31)&~std::uintptr_t(31));
        return true;
    }

    template<typename T>
    void FreeAligned(T*& view,T*& allocation)
    {
        if (allocation) Vp6::Free(allocation);
        view=allocation=0;
    }
}

void VP6_DeleteTmpBuffers(PB_INSTANCE* pbi)
{
    FreeAligned(pbi->ReconDataBuffer,pbi->ReconDataBufferAlloc);
    FreeAligned(pbi->LoopFilteredBlock,pbi->LoopFilteredBlockAlloc);
    FreeAligned(pbi->TmpDataBuffer,pbi->TmpDataBufferAlloc);
    FreeAligned(pbi->TmpReconBuffer,pbi->TmpReconBufferAlloc);
    FreeAligned(pbi->ScaleBuffer,pbi->ScaleBufferAlloc);
}

int VP6_AllocateTmpBuffers(PB_INSTANCE* pbi)
{
    VP6_DeleteTmpBuffers(pbi);
    if (AllocateAligned(pbi->ReconDataBuffer,pbi->ReconDataBufferAlloc,64*sizeof(short)+32) &&
        AllocateAligned(pbi->TmpDataBuffer,pbi->TmpDataBufferAlloc,64*sizeof(short)+32) &&
        AllocateAligned(pbi->LoopFilteredBlock,pbi->LoopFilteredBlockAlloc,256+32) &&
        AllocateAligned(pbi->TmpReconBuffer,pbi->TmpReconBufferAlloc,64*sizeof(short)+32)) return 1;
    VP6_DeleteTmpBuffers(pbi);
    return 0;
}

void VP6_DeleteFragmentInfo(PB_INSTANCE* pbi)
{
    FreeAligned(pbi->mbi.Coeffs,pbi->mbi.CoeffsAlloc);
    FreeAligned(pbi->FragInfo,pbi->FragInfoAlloc);
    FreeAligned(pbi->fc.AboveY,pbi->fc.AboveYAlloc);
    FreeAligned(pbi->fc.AboveU,pbi->fc.AboveUAlloc);
    FreeAligned(pbi->fc.AboveV,pbi->fc.AboveVAlloc);
    FreeAligned(pbi->MBInterlaced,pbi->MBInterlacedAlloc);
    FreeAligned(pbi->MBMotionVector,pbi->MBMotionVectorAlloc);
    FreeAligned(pbi->predictionMode,pbi->predictionModeAlloc);
}

int VP6_AllocateFragmentInfo(PB_INSTANCE* pbi)
{
    VP6_DeleteFragmentInfo(pbi);
    const unsigned int luma=(pbi->HFragments+10)*sizeof(BLOCK_CONTEXT);
    const unsigned int chroma=((pbi->HFragments>>1)+10)*sizeof(BLOCK_CONTEXT);
    if (AllocateAligned(pbi->mbi.Coeffs,pbi->mbi.CoeffsAlloc,6*64*sizeof(short)+32) &&
        AllocateAligned(pbi->fc.AboveY,pbi->fc.AboveYAlloc,luma) &&
        AllocateAligned(pbi->fc.AboveU,pbi->fc.AboveUAlloc,chroma) &&
        AllocateAligned(pbi->fc.AboveV,pbi->fc.AboveVAlloc,chroma) &&
        AllocateAligned(pbi->MBInterlaced,pbi->MBInterlacedAlloc,pbi->MacroBlocks+32) &&
        AllocateAligned(pbi->predictionMode,pbi->predictionModeAlloc,pbi->MacroBlocks+32) &&
        AllocateAligned(pbi->MBMotionVector,pbi->MBMotionVectorAlloc,pbi->MacroBlocks*sizeof(MOTION_VECTOR)+32) &&
        AllocateAligned(pbi->FragInfo,pbi->FragInfoAlloc,pbi->UnitFragments*sizeof(FRAG_INFO)+32)) return 1;
    VP6_DeleteFragmentInfo(pbi);
    return 0;
}

void VP6_DeleteFrameInfo(PB_INSTANCE* pbi)
{
    FreeAligned(pbi->ThisFrameRecon,pbi->ThisFrameReconAlloc);
    FreeAligned(pbi->GoldenFrame,pbi->GoldenFrameAlloc);
    FreeAligned(pbi->LastFrameRecon,pbi->LastFrameReconAlloc);
    if (pbi->PostProcessBufferAlloc) Vp6::Free(pbi->PostProcessBufferAlloc);
    pbi->PostProcessBufferAlloc=0;
}

int VP6_AllocateFrameInfo(PB_INSTANCE* pbi,unsigned int frameSize)
{
    VP6_DeleteFrameInfo(pbi);
    const unsigned int bytes=frameSize+pbi->Configuration.YStride+32;
    if (AllocateAligned(pbi->ThisFrameRecon,pbi->ThisFrameReconAlloc,bytes) &&
        AllocateAligned(pbi->GoldenFrame,pbi->GoldenFrameAlloc,bytes) &&
        AllocateAligned(pbi->LastFrameRecon,pbi->LastFrameReconAlloc,bytes)) return 1;
    VP6_DeleteFrameInfo(pbi);
    return 0;
}

void DeletePostProcBuffers(POSTPROC_INSTANCE* ppi)
{
    FreeAligned(ppi->IntermediateBuffer,ppi->IntermediateBufferAlloc);
    FreeAligned(ppi->FiltBoundingValue,ppi->FiltBoundingValueAlloc);
    FreeAligned(ppi->DeblockBoundingValue,ppi->DeblockBoundingValueAlloc);
    FreeAligned(ppi->FragQIndex,ppi->FragQIndexAlloc);
    FreeAligned(ppi->FragmentVariances,ppi->FragmentVariancesAlloc);
    FreeAligned(ppi->FragDeblockingFlag,ppi->FragDeblockingFlagAlloc);
}

int AllocatePostProcBuffers(POSTPROC_INSTANCE* ppi)
{
    DeletePostProcBuffers(ppi);
    const unsigned int pixels=(ppi->Configuration.VideoFrameHeight+2*ppi->MVBorder)*ppi->YStride;
    const unsigned int fragBytes=ppi->UnitFragments*sizeof(int)+32;
    if (AllocateAligned(ppi->IntermediateBuffer,ppi->IntermediateBufferAlloc,(pixels*3>>1)+32) &&
        AllocateAligned(ppi->FiltBoundingValue,ppi->FiltBoundingValueAlloc,512*sizeof(int)+32) &&
        AllocateAligned(ppi->DeblockBoundingValue,ppi->DeblockBoundingValueAlloc,512*sizeof(int)+32) &&
        AllocateAligned(ppi->FragQIndex,ppi->FragQIndexAlloc,fragBytes) &&
        AllocateAligned(ppi->FragmentVariances,ppi->FragmentVariancesAlloc,fragBytes) &&
        AllocateAligned(ppi->FragDeblockingFlag,ppi->FragDeblockingFlagAlloc,ppi->UnitFragments+32)) return 1;
    DeletePostProcBuffers(ppi);
    return 0;
}

void ChangePostProcConfiguration(POSTPROC_INSTANCE* ppi,const CONFIG_TYPE* cfg)
{
    ppi->Configuration=*cfg;
    ppi->HFragments=cfg->VideoFrameWidth>>3;
    ppi->VFragments=cfg->VideoFrameHeight>>3;
    ppi->YPlaneFragments=ppi->HFragments*ppi->VFragments;
    ppi->UVPlaneFragments=ppi->YPlaneFragments>>2;
    ppi->UnitFragments=ppi->YPlaneFragments+2*ppi->UVPlaneFragments;
    ppi->YStride=cfg->YStride;
    ppi->UVStride=cfg->UVStride;
    ppi->MVBorder=(ppi->YStride-8*ppi->HFragments)>>1;
    const unsigned int yPlane=(cfg->VideoFrameHeight+2*ppi->MVBorder)*ppi->YStride;
    const unsigned int uvPlane=((cfg->VideoFrameHeight>>1)+ppi->MVBorder)*ppi->UVStride;
    ppi->ReconYDataOffset=ppi->MVBorder*(ppi->YStride+1);
    ppi->ReconUDataOffset=yPlane+(ppi->MVBorder>>1)*(ppi->UVStride+1);
    ppi->ReconVDataOffset=ppi->ReconUDataOffset+uvPlane;
}

POSTPROC_INSTANCE* CreatePostProcInstance(const CONFIG_TYPE* config)
{
    void* memory=Vp6::Alloc(sizeof(POSTPROC_INSTANCE));
    if (!memory) return 0;
    POSTPROC_INSTANCE* ppi=new(memory) POSTPROC_INSTANCE;
    std::memset(ppi,0,sizeof(*ppi));
    ChangePostProcConfiguration(ppi,config);
    ppi->AddNoiseMode=1;
    return ppi;
}

void DeletePostProcInstance(POSTPROC_INSTANCE** instance)
{
    if (*instance)
    {
        DeletePostProcBuffers(*instance);
        Vp6::Free(*instance);
        *instance=0;
    }
}

void SetPPInterlacedMode(POSTPROC_INSTANCE* ppi,int mode) { ppi->Configuration.Interlaced=mode; }
void SetDeInterlaceMode(POSTPROC_INSTANCE* ppi,int mode) { ppi->DeInterlaceMode=mode; }
void SetAddNoiseMode(POSTPROC_INSTANCE* ppi,int mode) { ppi->AddNoiseMode=mode; }

void VP6_DeletePBInstance(PB_INSTANCE** pbi)
{
    if (*pbi)
    {
        VP6_DeleteTmpBuffers(*pbi);
        VP6_DeleteQuantizer(&(*pbi)->quantizer);
        DeletePostProcInstance(&(*pbi)->postproc);
    }
    Vp6::Free(*pbi);
    *pbi=0;
}

void VP6_InitialiseConfiguration(PB_INSTANCE* pbi)
{
    pbi->Configuration.HFragPixels=pbi->Configuration.VFragPixels=8;
}

PB_INSTANCE* VP6_CreatePBInstance()
{
    void* memory=Vp6::Alloc(sizeof(PB_INSTANCE));
    if (!memory) return 0;
    PB_INSTANCE* pbi=new(memory) PB_INSTANCE;
    std::memset(pbi,0,sizeof(*pbi));
    VP6_InitialiseConfiguration(pbi);
    if (!VP6_AllocateTmpBuffers(pbi))
    {
        Vp6::Free(pbi);
        return 0;
    }
    pbi->CPUFree=70;
    pbi->idct=VP6_idct;
    return pbi;
}

int VP6_InitFrameDetails(PB_INSTANCE* pbi)
{
    if (pbi->CPUFree) VP6_SetPbParam(pbi,PBC_SET_CPUFREE,pbi->CPUFree);
    CONFIG_TYPE& cfg=pbi->Configuration;
    const unsigned int width=cfg.VideoFrameWidth,height=cfg.VideoFrameHeight;
    pbi->YPlaneSize=width*height;
    pbi->UVPlaneSize=pbi->YPlaneSize>>2;
    pbi->HFragments=width/cfg.HFragPixels;
    pbi->VFragments=height/cfg.VFragPixels;
    pbi->YPlaneFragments=pbi->HFragments*pbi->VFragments;
    pbi->UVPlaneFragments=pbi->YPlaneFragments>>2;
    pbi->UnitFragments=pbi->YPlaneFragments*3>>1;
    cfg.YStride=width+96;
    cfg.UVStride=cfg.YStride/2;
    pbi->ReconYPlaneSize=(width+96)*(height+96);
    pbi->ReconUVPlaneSize=pbi->ReconYPlaneSize>>2;
    pbi->YDataOffset=pbi->ReconYDataOffset=0;
    pbi->UDataOffset=pbi->YPlaneSize;
    pbi->VDataOffset=pbi->YPlaneSize+pbi->UVPlaneSize;
    pbi->ReconUDataOffset=pbi->ReconYPlaneSize;
    pbi->ReconVDataOffset=pbi->ReconYPlaneSize+pbi->ReconUVPlaneSize;
    pbi->MBRows=(height>>4)+((height&15)!=0)+6;
    pbi->MBCols=(width>>4)+((width&15)!=0)+6;
    pbi->MacroBlocks=pbi->MBRows*pbi->MBCols;
    static const int NearMacroBlocks[][2]={
        {-1,0},{0,-1},{-1,-1},{-1,1},{-2,0},{0,-2},
        {-1,-2},{-2,-1},{-2,1},{-1,2},{-2,-2},{-2,2}
    };
    for (unsigned i=0;i<12;++i)
        pbi->mvNearOffset[i]=NearMacroBlocks[i][0]*pbi->MBCols+NearMacroBlocks[i][1];
    ChangePostProcConfiguration(pbi->postproc,&cfg);
    if (!VP6_AllocateFragmentInfo(pbi)) return 0;
    if (!VP6_AllocateFrameInfo(pbi,pbi->ReconYPlaneSize+2*pbi->ReconUVPlaneSize))
    {
        VP6_DeleteFragmentInfo(pbi);
        return 0;
    }
    if (!pbi->ScaleBuffer && pbi->OutputWidth && (width!=pbi->OutputWidth || height!=pbi->OutputHeight))
    {
        const unsigned pixels=(pbi->OutputWidth+32)*(pbi->OutputHeight+32);
        AllocateAligned(pbi->ScaleBuffer,pbi->ScaleBufferAlloc,(3*pixels>>1)+32);
    }
    return 1;
}

int VP6_StartDecoder(PB_INSTANCE** instance,unsigned int width,unsigned int height)
{
    PB_INSTANCE* pbi=*instance=VP6_CreatePBInstance();
    pbi->ScaleWidth=pbi->OutputWidth=pbi->Configuration.VideoFrameWidth=width;
    pbi->ScaleHeight=pbi->OutputHeight=pbi->Configuration.VideoFrameHeight=height;
    pbi->postproc=CreatePostProcInstance(&pbi->Configuration);
    pbi->quantizer=VP6_CreateQuantizer();
    pbi->ProcessorFrequency=CPUFrequency;
    if (!VP6_InitFrameDetails(pbi))
    {
        VP6_DeletePBInstance(instance);
        return 0;
    }
    pbi->quantizer->LastQuantizerValue=0;
    VP6_InitialiseConfiguration(pbi);
    return 1;
}

int VP6_StopDecoder(PB_INSTANCE** instance)
{
    if (PB_INSTANCE* pbi=*instance)
    {
        VP6_DeleteQuantizer(&pbi->quantizer);
        DeletePostProcInstance(&pbi->postproc);
        VP6_DeleteFragmentInfo(pbi);
        VP6_DeleteFrameInfo(pbi);
        VP6_DeletePBInstance(instance);
    }
    return 1;
}

namespace
{
    unsigned int ReadClock()
    {
#if defined(_WIN32)
        return CpuInstructions::ReadSerializedTimestampLow();
#else
        return static_cast<unsigned int>(__builtin_ia32_rdtsc());
#endif
    }
}

unsigned int VP6_GetProcessorFrequency()
{
    unsigned int measured=0;
#if defined(_WIN32)
    LARGE_INTEGER frequency,begin,end;
    if (QueryPerformanceFrequency(&frequency))
    {
        QueryPerformanceCounter(&begin);
        const unsigned start=ReadClock();
        const DWORD deadline=timeGetTime()+5;
        while (timeGetTime()<deadline) {}
        QueryPerformanceCounter(&end);
        const unsigned cycles=ReadClock()-start;
        measured=static_cast<unsigned>(double(cycles)*frequency.LowPart/(end.LowPart-begin.LowPart)*1e-6);
    }
#else
    typedef std::chrono::steady_clock Clock;
    const auto begin=Clock::now();
    const unsigned start=ReadClock();
    while (Clock::now()-begin<std::chrono::milliseconds(5)) {}
    const auto end=Clock::now();
    const unsigned cycles=ReadClock()-start;
    measured=static_cast<unsigned>(cycles/std::chrono::duration<double,std::micro>(end-begin).count());
#endif
    const unsigned third=((3*measured+100)/200)*200/3;
    const unsigned half=((measured+25)/50)*50;
    if (std::abs(int(half-measured))<std::abs(int(third-measured))) return half;
    return third==666 ? 667 : third;
}

namespace
{
    void ExtendPlane(unsigned char* plane,int width,int height,int stride,int border)
    {
        for (int y=0;y<height;++y)
        {
            unsigned char* line=plane+y*stride;
            std::memset(line-border,line[0],border);
            std::memset(line+width,line[width-1],border);
        }
        unsigned char* first=plane-border;
        unsigned char* last=first+(height-1)*stride;
        for (int row=0;row<border;++row)
        {
            std::memcpy(first+(row-border)*stride,first,stride);
            std::memcpy(last+(row+1)*stride,last,stride);
        }
    }

    void CopyPlane(unsigned char* dst,int outputStride,const unsigned char* source,int inputStride,int width,int height)
    {
        for (int y=0;y<height;++y)
            std::memcpy(dst+y*outputStride,source+y*inputStride,width);
    }
}

void UpdateUMVBorder(POSTPROC_INSTANCE* ppi,unsigned char* dest)
{
    ExtendPlane(dest+ppi->ReconYDataOffset,8*ppi->HFragments,8*ppi->VFragments,ppi->YStride,ppi->MVBorder);
    ExtendPlane(dest+ppi->ReconUDataOffset,4*ppi->HFragments,4*ppi->VFragments,ppi->UVStride,ppi->MVBorder>>1);
    ExtendPlane(dest+ppi->ReconVDataOffset,4*ppi->HFragments,4*ppi->VFragments,ppi->UVStride,ppi->MVBorder>>1);
}

void CopyFrame(POSTPROC_INSTANCE* ppi,const YUV_BUFFER_CONFIG* b,unsigned char* dest)
{
    CopyPlane(dest+ppi->ReconYDataOffset,ppi->YStride,b->YBuffer,b->YStride,b->YWidth,b->YHeight);
    CopyPlane(dest+ppi->ReconUDataOffset,ppi->UVStride,b->UBuffer,b->UVStride,b->UVWidth,b->UVHeight);
    CopyPlane(dest+ppi->ReconVDataOffset,ppi->UVStride,b->VBuffer,b->UVStride,b->UVWidth,b->UVHeight);
    UpdateUMVBorder(ppi,dest);
}

const char* VP60D_GetVersionNumber() { return "6.1.0.5"; }

void VP6_GetPbParam(PB_INSTANCE* pbi,PB_COMMAND_TYPE command,unsigned int* parameter)
{
    if (command==PBC_SET_POSTPROC) *parameter=pbi->PostProcessingLevel;
}

void VP6_SetPbParam(PB_INSTANCE* pbi,PB_COMMAND_TYPE command,unsigned int parameter)
{
    switch (command)
    {
    case PBC_SET_POSTPROC:
        if (parameter!=9)
        {
            pbi->CPUFree=0;
            pbi->PostProcessingLevel=parameter;
            break;
        }
        parameter=70;

    case PBC_SET_CPUFREE:
    {
        const CONFIG_TYPE& cfg=pbi->Configuration;
        const unsigned int budget=pbi->ProcessorFrequency*parameter/100;
        const double cost=std::sqrt(double(cfg.VideoFrameWidth*cfg.VideoFrameHeight))/budget*100.0;
        pbi->CPUFree=parameter;
        pbi->PostProcessingLevel=cost>150 ? 0 : cost>100 ? 8 : cost>90 ? 4 : cost>80 ? 5 : 6;
        break;
    }
    case PBC_SET_BLACKCLAMP: pbi->BlackClamp=parameter; break;
    case PBC_SET_WHITECLAMP: pbi->WhiteClamp=parameter; break;
    case PBC_SET_REFERENCEFRAME:
    {
        YUV_BUFFER_CONFIG* source=reinterpret_cast<YUV_BUFFER_CONFIG*>(parameter);
        CopyFrame(pbi->postproc,source,pbi->LastFrameRecon);
        CopyFrame(pbi->postproc,source,pbi->GoldenFrame);
        break;
    }
    case PBC_SET_DEINTERLACEMODE: pbi->DeInterlaceMode=parameter; break;
    case PBC_SET_ADDNOISE:
        pbi->AddNoiseMode=parameter;
        SetAddNoiseMode(pbi->postproc,parameter);
        break;
    default: break;
    }
}

int VP6_PickPostProcessingLevel(PB_INSTANCE* pbi)
{
    unsigned int* times=pbi->avgPPTime;
    const unsigned int current=pbi->thisDecodeTime+times[8]+pbi->avgBlitTime;
    const int total=current+times[pbi->PostProcessingLevel];
    const int avg=pbi->avgDecodeTime+pbi->avgBlitTime;
    if (!times[6]) times[6]=avg>>1;
    if (!times[5]) times[5]=avg>>1;
    if (!times[4]) times[4]=avg>>2;
    if (!times[8]) times[8]=avg>>3;
    if (!pbi->CPUFree) return pbi->PostProcessingLevel;

    unsigned int limit=31000*pbi->CPUFree/100;
    unsigned int decode=current;
    if (total>static_cast<int>(limit))
        pbi->avgDecodeTime=pbi->thisDecodeTime;
    else
    {
        limit=28000*pbi->CPUFree/100;
        if (total<int(30000*pbi->CPUFree/100) && total>int(limit)) return pbi->PostProcessingLevel;
        decode=avg;
    }
    if (times[6]+decode<limit) return 6;
    if (times[5]+decode<limit) return 5;
    if (times[4]+decode<limit) return 4;
    return times[8]+decode<limit ? 8 : 0;
}

int VP6_DecodeFrameToYUV(PB_INSTANCE* pbi,unsigned char* buffer,unsigned int bytes,int ImageWidth,int ImageHeight)
{
    const unsigned int start=ReadClock();
    pbi->CurrentFrameSize=bytes;
    InitHeaderBuffer(&pbi->Header,buffer);
    if (!VP6_LoadFrame(pbi)) return -1;
    if (pbi->MultiStream || !pbi->VpProfile)
    {
        unsigned char* partition=buffer+pbi->Buff2Offset;
        if (pbi->UseHuffman) { const BITREADER reader={0,0,partition}; pbi->br3=reader; }
        else VP6_StartDecode(&pbi->br2,partition);
    }
    VP6_DecodeFrameMbs(pbi);
    unsigned char* old=pbi->LastFrameRecon;
    pbi->LastFrameRecon=pbi->ThisFrameRecon;
    pbi->ThisFrameRecon=pbi->SpareFrame ? pbi->SpareFrame : old;
    pbi->SpareFrame=0;
    UpdateUMVBorder(pbi->postproc,pbi->LastFrameRecon);
    if (!pbi->FrameType || pbi->RefreshGoldenFrame)
    {
        pbi->SpareFrame=pbi->GoldenFrame;
        pbi->GoldenFrame=pbi->LastFrameRecon;
    }
    const unsigned int q=pbi->quantizer->FrameQIndex;
    pbi->AvgFrameQIndex=pbi->FrameType ? (3*pbi->AvgFrameQIndex+q+2)>>2 : q;
    const unsigned int time=(ReadClock()-start)/pbi->ProcessorFrequency;
    pbi->thisDecodeTime=time;
    pbi->avgDecodeTime=pbi->avgDecodeTime ? (7*pbi->avgDecodeTime+time)>>3 : time;
    if (pbi->br.pos>pbi->CurrentFrameSize)
    {
        std::FILE* log=std::fopen("badframes.stt","a");
        std::fprintf(log,"%8d %8d %8d \n",int(CurrentFrame),int(pbi->br.pos),int(pbi->CurrentFrameSize));
        std::fclose(log);
    }
    ++CurrentFrame;
    return 0;
}

unsigned char* VP6_GetPtrToYPlane(PB_INSTANCE* pbi) { return pbi->ThisFrameRecon; }
unsigned char* VP6_GetPtrToUPlane(PB_INSTANCE* pbi) { return pbi->ThisFrameRecon+pbi->ReconUDataOffset; }
unsigned char* VP6_GetPtrToVPlane(PB_INSTANCE* pbi) { return pbi->ThisFrameRecon+pbi->ReconVDataOffset; }

void ClampLevels_C(POSTPROC_INSTANCE* ppi,unsigned int black,unsigned int white,unsigned char* dest,unsigned char* src);
#if defined(_WIN32)
int DrawFrameText(PB_INSTANCE* pbi,int offset,const char* format,...);
#endif
int AnyRatioFrameScale(POSTPROC_INSTANCE* ppi,unsigned char* source,YUV_BUFFER_CONFIG* dest,int yOffset,int uvOffset);
void CenterImage(POSTPROC_INSTANCE* ppi,unsigned char* source,YUV_BUFFER_CONFIG* yuv);

void ScaleOrCenter(POSTPROC_INSTANCE* ppi,unsigned char* src,YUV_BUFFER_CONFIG* dest)
{
    if (ppi->PostProcessingLevel) UpdateUMVBorder(ppi,src);
    const CONFIG_TYPE& cfg=ppi->Configuration;
    if (cfg.ScalingMode<=1)
    {
        const int top=(dest->YHeight-cfg.ExpandedFrameHeight)>>1;
        const int left=(dest->YWidth-cfg.ExpandedFrameWidth)>>1;
        AnyRatioFrameScale(ppi,src,dest,top*dest->YWidth+left,(top>>1)*dest->UVWidth+(left>>1));
    }
    else if (cfg.ScalingMode==2)
        CenterImage(ppi,src,dest);
}

void VP6_GetYUVConfig(PB_INSTANCE* pbi,YUV_BUFFER_CONFIG* yuv)
{
    const unsigned int start=ReadClock();
    const CONFIG_TYPE& cfg=pbi->Configuration;
    const unsigned int level=pbi->PostProcessingLevel=VP6_PickPostProcessingLevel(pbi);
    const bool filter=level || (cfg.Interlaced && pbi->DeInterlaceMode);
    if (filter)
    {
        if (!pbi->PostProcessBuffer)
        {
            const unsigned int bytes=pbi->ReconYPlaneSize+2*pbi->ReconUVPlaneSize+cfg.YStride+32;
            AllocateAligned(pbi->PostProcessBuffer,pbi->PostProcessBufferAlloc,bytes);
            AllocatePostProcBuffers(pbi->postproc);
        }
        const unsigned int pass=level>200 ? level-200 : level>100 ? level-100 : level;
        PostProcess(pbi->postproc,pbi->Vp3VersionNo,pbi->FrameType,pass,pbi->AvgFrameQIndex,
                    pbi->LastFrameRecon,pbi->PostProcessBuffer,reinterpret_cast<unsigned char*>(pbi->FragInfo),
                    sizeof(FRAG_INFO),1);
    }
    const unsigned int end=ReadClock();
    if (filter)
    {
#if defined(_WIN32)
        if (level>200)
        {
            for (unsigned row=0;row<pbi->MBRows;++row)
                for (unsigned col=0;col<pbi->MBCols;++col)
                    DrawFrameText(pbi,(row*16+5)*cfg.YStride+col*16+5,"%d",
                                  static_cast<signed char>(pbi->predictionMode[row*pbi->MBCols+col]));
        }
        else if (level>100)
            DrawFrameText(pbi,48*(cfg.YStride+1),"F:%d G:%d Q:%d S:%d B: %d W:%d H:%d V:%d Decode:%8d, Blit:%8d, PP:%8d, P:%d",
                          pbi->FrameType,pbi->RefreshGoldenFrame,pbi->quantizer->FrameQIndex,pbi->CurrentFrameSize,
                          pbi->br.pos,pbi->HFragments,pbi->VFragments,pbi->Vp3VersionNo,pbi->avgDecodeTime,
                          pbi->avgBlitTime,pbi->avgPPTime[8],level);
#endif
        if (pbi->BlackClamp)
            ClampLevels_C(pbi->postproc,pbi->BlackClamp,pbi->WhiteClamp,pbi->PostProcessBuffer,pbi->PostProcessBuffer);
    }
    if (cfg.VideoFrameWidth>=pbi->OutputWidth && cfg.VideoFrameHeight>=pbi->OutputHeight)
    {
        yuv->YWidth=cfg.VideoFrameWidth;
        yuv->YHeight=cfg.VideoFrameHeight;
        yuv->YStride=cfg.YStride;
        yuv->UVWidth=cfg.VideoFrameWidth>>1;
        yuv->UVHeight=cfg.VideoFrameHeight>>1;
        yuv->UVStride=cfg.UVStride;
        unsigned char* base=filter ? pbi->PostProcessBuffer : pbi->LastFrameRecon;
        yuv->YBufferStart=base+pbi->ReconYDataOffset;
        yuv->YBuffer=yuv->YBufferStart+48*(cfg.YStride+1);
        yuv->UBuffer=base+pbi->ReconUDataOffset+24*(cfg.UVStride+1);
        yuv->VBuffer=base+pbi->ReconVDataOffset+24*(cfg.UVStride+1);
    }
    else
    {
        yuv->YWidth=yuv->YStride=pbi->OutputWidth+32;
        yuv->YHeight=pbi->OutputHeight+32;
        yuv->UVWidth=yuv->UVStride=yuv->YWidth/2;
        yuv->UVHeight=yuv->YHeight/2;
        yuv->YBufferStart=yuv->YBuffer=pbi->ScaleBuffer;
        yuv->UBuffer=yuv->YBuffer+yuv->YHeight*yuv->YStride;
        yuv->VBuffer=yuv->UBuffer+yuv->UVHeight*yuv->UVStride;
        ScaleOrCenter(pbi->postproc,level ? pbi->PostProcessBuffer : pbi->LastFrameRecon,yuv);
        yuv->YBuffer+=((yuv->YHeight-pbi->OutputHeight)>>1)*yuv->YStride+((yuv->YWidth-pbi->OutputWidth)>>1);
        yuv->YWidth=pbi->OutputWidth;
        yuv->YHeight=pbi->OutputHeight;
        const unsigned int uvOffset=((yuv->UVHeight-(pbi->OutputHeight>>1))>>1)*yuv->UVStride+
                                    ((yuv->UVWidth-(pbi->OutputWidth>>1))>>1);
        yuv->UBuffer+=uvOffset;
        yuv->VBuffer+=uvOffset;
        yuv->UVWidth=pbi->OutputWidth>>1;
        yuv->UVHeight=pbi->OutputHeight>>1;
    }
    unsigned int& average=pbi->avgPPTime[level%10];
    const unsigned int elapsed=(end-start)/pbi->ProcessorFrequency;
    average=average ? (7*average+elapsed)>>3 : elapsed;
}

static const unsigned int DeblockLimitValuesVp4[64]={
    30,25,20,20,15,15,14,14,13,13,12,12,11,11,10,10,
    9,9,8,8,7,7,7,7,6,6,6,6,5,5,5,5,
    4,4,4,4,3,3,3,3,2,2,2,2,2,2,2,2,
    2,2,2,2,2,2,2,2,1,1,1,1,1,1,1,1,
};
static const unsigned int DeblockLimitValuesVp5[64]={
    15,15,15,15,10,10,10,10,10,10,10,10,10,9,8,8,
    8,8,8,8,8,8,8,8,8,7,7,7,7,7,7,7,
    6,6,6,6,5,5,5,5,5,4,4,4,4,4,4,3,
    3,3,3,3,3,2,2,2,2,2,1,1,1,0,0,0,
};
static const unsigned int DeblockLimitValuesVp6[64]={
    15,15,15,15,10,10,10,10,10,10,10,10,10,9,8,8,
    8,8,8,8,8,8,8,8,8,7,7,7,7,7,7,7,
    6,6,6,6,5,5,5,5,5,4,4,4,4,4,4,3,
    3,3,3,3,3,2,2,2,2,2,1,1,1,0,0,0,
};
static const unsigned int LoopFilterLimitValuesVp4[64]={
    30,25,20,20,15,15,14,14,13,13,12,12,11,11,10,10,
    9,9,8,8,7,7,7,7,6,6,6,6,5,5,5,5,
    4,4,4,4,3,3,3,3,2,2,2,2,2,2,2,2,
    2,2,2,2,2,2,2,2,1,1,1,1,1,1,1,1,
};
static const unsigned int LoopFilterLimitValuesVp5[64]={
    14,14,13,13,12,12,10,10,10,10,8,8,8,8,8,8,
    8,8,8,8,8,8,8,8,8,8,8,8,8,8,8,8,
    8,8,8,8,7,7,7,7,7,7,6,6,6,6,6,6,
    5,5,5,5,4,4,4,4,4,4,4,3,3,3,3,2,
};
static const unsigned int LoopFilterLimitValuesVp6[64]={
    14,14,13,13,12,12,10,10,10,10,8,8,8,8,8,8,
    8,8,8,8,8,8,8,8,8,8,8,8,8,8,8,8,
    8,8,8,8,7,7,7,7,7,7,6,6,6,6,6,6,
    5,5,5,5,4,4,4,4,4,4,4,3,3,3,3,2,
};

unsigned char LimitVal_VP31[768];
unsigned int* DCQuantScaleV2;
unsigned int* DCQuantScaleUV;
unsigned int* DCQuantScaleV1;
static unsigned int VP6_DCQuantScaleP[64];
unsigned int DeringModifierV1[64];
const unsigned int* LoopFilterLimitValuesV2;
const unsigned int* DeblockLimitValues;

Vp6InverseTransform VP6_idct[65];

namespace
{
    void UtilMachineSpecificConfig()
    {
        const bool sse2=HasSse2Transform();
        for (int last=0;last<65;++last)
        {
            if (last<=1) VP6_idct[last]=sse2 ? IDct1_SSE2 : IDct1_MMX;
            else if (last<=10) VP6_idct[last]=sse2 ? IDct10_SSE2 : IDct10_MMX;
            else VP6_idct[last]=sse2 ? IDct64_SSE2 : IDct64_MMX;
        }
    }

    unsigned char ClampPixel(int n)
    {
        return static_cast<unsigned char>(n<0 ? 0 : n>255 ? 255 : n);
    }
}

void InitPostProcessing(unsigned int* luma,unsigned int* chroma,unsigned int* legacy,unsigned int version)
{
    for (int i=-256;i<512;++i) LimitVal_VP31[256+i]=ClampPixel(i);
    DCQuantScaleV2=luma;
    DCQuantScaleUV=chroma;
    DCQuantScaleV1=legacy;
    for (int index=0;index<64;++index) DeringModifierV1[index]=legacy[index];
    LoopFilterLimitValuesV2=version>=6 ? LoopFilterLimitValuesVp6 : version>=5 ? LoopFilterLimitValuesVp5 : LoopFilterLimitValuesVp4;
    DeblockLimitValues=version>=6 ? DeblockLimitValuesVp6 : version>=5 ? DeblockLimitValuesVp5 : DeblockLimitValuesVp4;
}

void VP6_VPInitLibrary()
{
    CPUFrequency=VP6_GetProcessorFrequency();
    VP6_DMachineSpecificConfig();
    for (int i=0;i<64;++i) VP6_DCQuantScaleP[i]=VP6_DcQuant[i]/2+2;
    InitPostProcessing(VP6_DCQuantScaleP,VP6_DCQuantScaleP,VP6_DCQuantScaleP,7);
    UtilMachineSpecificConfig();
}

void VP6_VPDeInitLibrary() {}

void UnpackBlock_C(unsigned char* source,short* output,unsigned int stride)
{
    for (int row=0;row<8;++row)
    {
        for (int col=0;col<8;++col) output[col]=source[col];
        source+=stride;
        output+=8;
    }
}

unsigned int GetBlockVariance(unsigned char* source,int stride)
{
    unsigned int sum=0,sumSquares=0;
    for (int y=0;y<8;y+=2)
        for (int x=0;x<8;x+=2)
        {
            unsigned int sample=source[y*stride+x];
            sum+=sample;
            sumSquares+=sample*sample;
        }
    return (16*sumSquares-sum*sum)>>8;
}

namespace
{
    int BoundFilter(int limit,int value)
    {
        const int absolute=std::abs(value);
        if (absolute>=limit*2) return 0;
        const int bounded=limit-std::abs(absolute-limit);
        return value<0 ? -bounded : bounded;
    }

    void FilterEdge(int limit,unsigned char* ptr,int step,int pitch)
    {
        for (int i=0;i<12;++i,ptr+=pitch)
        {
            int value=(ptr[-2*step]+3*(ptr[0]-ptr[-step])-ptr[step]+4)>>3;
            int bounded=BoundFilter(limit,value);
            ptr[-step]=LimitVal_VP31[256+ptr[-step]+bounded];
            ptr[0]=LimitVal_VP31[256+ptr[0]-bounded];
        }
    }
}

void FilteringHoriz_12_C(int q,unsigned char* ptr,int stride)
{
    FilterEdge(LoopFilterLimitValuesV2[q],ptr,1,stride);
}

void FilteringVert_12_C(int q,unsigned char* ptr,int stride)
{
    FilterEdge(LoopFilterLimitValuesV2[q],ptr,stride,1);
}

void Copy12x12_C(unsigned char* src,unsigned char* dst,int srcStride,int dstStride)
{
    for (int i=0;i<12;++i) std::memcpy(dst+i*dstStride,src+i*srcStride,12);
}

void GetLoopFilteredBlock(PB_INSTANCE* pbi,unsigned char* src,int x,int y)
{
    const MACROBLOCK_INFO& mbi=pbi->mbi;
    x/=1<<mbi.MvShift;
    y/=1<<mbi.MvShift;
    unsigned char* dest=pbi->LoopFilteredBlock;
    Copy12x12_C(src+y*mbi.FrameReconStride+x-2*mbi.CurrentReconStride-2,dest,mbi.CurrentReconStride,16);
    const int horizontal=(-x)&7,vertical=(-y)&7;
    if (horizontal) FilteringHoriz_12_C(pbi->quantizer->FrameQIndex,dest+horizontal+2,16);
    if (vertical) FilteringVert_12_C(pbi->quantizer->FrameQIndex,dest+16*(vertical+2),16);
}

namespace
{
    const int BicubicFilters[][4]={
        {0,128,0,0},{-4,118,16,-2},{-7,106,34,-5},{-8,90,53,-7},
        {-8,72,72,-8},{-7,53,90,-8},{-5,34,106,-7},{-2,16,118,-4}
    };
    const int BilinearFilters[][2]={
        {128,0},{112,16},{96,32},{80,48},{64,64},{48,80},{32,96},{16,112}
    };

    template<int taps> struct LineFilter;
    template<> struct LineFilter<2>
    {
        template<typename Input>
        static int Sample(const Input* src,int step,const int* kernel)
        {
            const int value=kernel[0]*src[0]+kernel[1]*src[step];
            return (value+64)>>7;
        }
    };
    template<> struct LineFilter<4>
    {
        template<typename Input>
        static int Sample(const Input* src,int step,const int* kernel)
        {
            const int value=kernel[0]*src[-step]+kernel[1]*src[0]+kernel[2]*src[step]+kernel[3]*src[2*step];
            return ClampPixel((value+64)>>7);
        }
    };

    template<int taps,typename Input,typename Output>
    void FilterLine(const Input* src,Output* dst,int srcStride,int step,int height,int width,const int* kernel)
    {
        for (int row=0;row<height;++row,src+=srcStride,dst+=width)
            for (int x=0;x<width;++x)
                dst[x]=static_cast<Output>(LineFilter<taps>::Sample(src+x,step,kernel));
    }

    template<int taps,typename Output>
    void InterpolateBlock(unsigned char* first,unsigned char* second,Output* output,int stride,int x,int y)
    {
        if (first>second)
        {
            unsigned char* saved=first;
            first=second;
            second=saved;
        }
        const std::ptrdiff_t distance=second-first;
        const int* horizontal=taps==4 ? BicubicFilters[x] : BilinearFilters[x];
        const int* vertical=taps==4 ? BicubicFilters[y] : BilinearFilters[y];
        if (distance==1) FilterLine<taps>(first,output,stride,1,8,8,horizontal);
        else if (distance==stride) FilterLine<taps>(first,output,stride,stride,8,8,vertical);
        else if (distance==stride-1 || distance==stride+1)
        {
            if (distance==stride-1) --first;
            const int rows=8+taps-1,offset=taps==4 ? 1 : 0;
            int horizontalSamples[rows*8];
            FilterLine<taps>(first-offset*stride,horizontalSamples,stride,1,rows,8,horizontal);
            FilterLine<taps>(horizontalSamples+offset*8,output,8,8,8,8,vertical);
        }
    }
}

void FilterBlock_C(unsigned char* first,unsigned char* second,short* dest,unsigned int stride,int x,int y,int bicubic)
{
    if (bicubic) InterpolateBlock<4>(first,second,dest,stride,x,y);
    else InterpolateBlock<2>(first,second,dest,stride,x,y);
}

void FilterBlockBil_8_C(unsigned char* first,unsigned char* second,unsigned char* dest,unsigned int stride,int x,int y)
{
    InterpolateBlock<2>(first,second,dest,stride,x,y);
}

void CenterImage(POSTPROC_INSTANCE* ppi,unsigned char* source,YUV_BUFFER_CONFIG* yuv)
{
    const CONFIG_TYPE& cfg=ppi->Configuration;
    const int top=(yuv->YHeight-cfg.VideoFrameHeight)>>1;
    const int left=(yuv->YWidth-cfg.VideoFrameWidth)>>1;
    const int luma=top*yuv->YWidth+left;
    const int chroma=(top/2)*yuv->UVWidth+left/2;
    CopyPlane(yuv->YBuffer+luma,yuv->YWidth,source+ppi->ReconYDataOffset,ppi->YStride,
              cfg.VideoFrameWidth,cfg.VideoFrameHeight);
    CopyPlane(yuv->UBuffer+chroma,yuv->UVWidth,source+ppi->ReconUDataOffset,ppi->UVStride,
              cfg.VideoFrameWidth>>1,cfg.VideoFrameHeight>>1);
    CopyPlane(yuv->VBuffer+chroma,yuv->UVWidth,source+ppi->ReconVDataOffset,ppi->UVStride,
              cfg.VideoFrameWidth>>1,cfg.VideoFrameHeight>>1);
}

namespace
{
    unsigned char BlendSample(int a,int b,int weight)
    {
        return static_cast<unsigned char>((weight*a+(256-weight)*b+128)>>8);
    }

    void ScaleBand(unsigned char* dest,int stride,int count,int next)
    {
        const int a=dest[0],b=dest[stride],c=dest[2*stride];
        if (count==4)
        {
            const int d=dest[3*stride];
            dest[stride]=BlendSample(a,b,51);
            dest[2*stride]=BlendSample(b,c,102);
            dest[3*stride]=BlendSample(c,d,154);
            dest[4*stride]=BlendSample(d,next,205);
        }
        else
        {
            dest[stride]=BlendSample(a,b,102);
            dest[2*stride]=BlendSample(b,c,205);
            dest[3*stride]=BlendSample(b,c,51);
            dest[4*stride]=BlendSample(c,next,154);
        }
    }

    void ScaleHorizontal(const unsigned char* src,int width,unsigned char* dest,int ratio)
    {
        if (ratio==10) std::memcpy(dest,src,width);
        else if (ratio==5)
        {
            for (int i=0;i<width-1;++i)
            {
                *dest++=src[i];
                *dest++=static_cast<unsigned char>((src[i]+src[i+1]+1)>>1);
            }
            dest[0]=dest[1]=src[width-1];
        }
        else
        {
            const int group=ratio==8 ? 4 : 3;
            for (int i=0;i<width;i+=group,dest+=5)
            {
                std::memcpy(dest,src+i,group);
                ScaleBand(dest,1,group,src[i+group-(i+group>=width)]);
            }
        }
    }

    void ScaleVertical(unsigned char* dest,int stride,int width,int ratio,bool last)
    {
        if (ratio==10) return;
        for (int i=0;i<width;++i,++dest)
        {
            if (ratio==5)
                dest[stride]=last ? dest[0] : static_cast<unsigned char>((dest[0]+dest[stride*2]+1)>>1);
            else
            {
                const int group=ratio==8 ? 4 : 3;
                ScaleBand(dest,stride,group,dest[(last ? group-1 : 5)*stride]);
            }
        }
    }

    bool SupportedRatio(int ratio)
    {
        return ratio==5 || ratio==6 || ratio==8 || ratio==10;
    }
}

int AnyRatio_2D_Scale(POSTPROC_INSTANCE* ppi,const unsigned char* source,int srcStride,int width,int sourceHeight,
                      unsigned char* dest,int stride,int outWidth,int outHeight)
{
    const CONFIG_TYPE& cfg=ppi->Configuration;
    const int horizontal=int(10*cfg.HRatio)/int(cfg.HScale);
    const int vertical=int(10*cfg.VRatio)/int(cfg.VScale);
    if (!SupportedRatio(horizontal) || !SupportedRatio(vertical)) return 0;
    const int sourceRows=vertical==5 ? 1 : vertical==6 ? 3 : 4;
    const int destRows=vertical==5 ? 2 : vertical==10 ? 4 : 5;
    const int bands=(outHeight+destRows-1)/destRows;
    ScaleHorizontal(source,width,dest,horizontal);
    for (int band=0;band<bands;++band)
    {
        for (int row=1;row<sourceRows;++row)
            ScaleHorizontal(source+row*srcStride,width,dest+row*stride,horizontal);
        const bool last=band+1==bands;
        if (!last) ScaleHorizontal(source+sourceRows*srcStride,width,dest+destRows*stride,horizontal);
        ScaleVertical(dest,stride,outWidth,vertical,last);
        source+=sourceRows*srcStride;
        dest+=destRows*stride;
    }
    return 1;
}

int AnyRatioFrameScale(POSTPROC_INSTANCE* ppi,unsigned char* source,YUV_BUFFER_CONFIG* dest,int yOffset,int uvOffset)
{
    const CONFIG_TYPE& cfg=ppi->Configuration;
    const int width=cfg.ExpandedFrameWidth,height=cfg.ExpandedFrameHeight;
    const int srcWidth=(width*cfg.HRatio+cfg.HScale-1)/cfg.HScale;
    const int srcHeight=(height*cfg.VRatio+cfg.VScale-1)/cfg.VScale;
    const int extWidth=cfg.HRatio==3 ? ((srcWidth+2)/3)*cfg.HScale : ((srcWidth+7)/8)*cfg.HScale*8/cfg.HRatio;
    const int extHeight=cfg.VRatio==3 ? ((srcHeight+2)/3)*cfg.VScale : ((srcHeight+7)/8)*cfg.VScale*8/cfg.VRatio;
    unsigned char* y=dest->YBuffer+yOffset;
    const int result=AnyRatio_2D_Scale(ppi,source+ppi->ReconYDataOffset,cfg.VideoFrameWidth+2*ppi->MVBorder,
                                       srcWidth,srcHeight,y,dest->YStride,width,height);
    for (int row=0;row<extHeight;++row)
        std::memset(y+row*dest->YStride+width,0,extWidth-width);
    for (int border=height;border<extHeight;++border)
        std::memset(y+border*dest->YStride,0,extWidth);
    if (!result) return 0;
    const int uvStride=(cfg.VideoFrameWidth>>1)+ppi->MVBorder;
    AnyRatio_2D_Scale(ppi,source+ppi->ReconUDataOffset,uvStride,(srcWidth+1)>>1,(srcHeight+1)>>1,
                      dest->UBuffer+uvOffset,dest->UVStride,(width+1)>>1,(height+1)>>1);
    AnyRatio_2D_Scale(ppi,source+ppi->ReconVDataOffset,uvStride,(srcWidth+1)>>1,(srcHeight+1)>>1,
                      dest->VBuffer+uvOffset,dest->UVStride,(width+1)>>1,(height+1)>>1);
    return result;
}

void ClampLevels_C(POSTPROC_INSTANCE* ppi,unsigned int black,unsigned int white,unsigned char* dest,unsigned char* src)
{
    unsigned char limits[256];
    for (int i=0;i<256;++i)
    {
        limits[i]=static_cast<unsigned char>(i<int(black) ? black : i);
        if (i>255-int(white)) limits[i]=static_cast<unsigned char>(255-white);
    }
    dest+=ppi->ReconYDataOffset;
    src+=ppi->ReconYDataOffset;
    for (unsigned int row=0;row<8*ppi->VFragments;++row)
    {
        for (unsigned int x=0;x<8*ppi->HFragments;++x) dest[x]=limits[src[x]];
        dest+=ppi->YStride;
        src+=ppi->YStride;
    }
}

#if defined(_WIN32)
int DrawFrameText(PB_INSTANCE* pbi,int offset,const char* format,...)
{
    char text[256]={};
    std::va_list args;
    va_start(args,format);
    _vsnprintf(text,sizeof(text),format,args);
    va_end(args);
    const int length=static_cast<int>(std::strlen(text));
    const RECT rect={0,0,length*8,8};
    unsigned char* output=pbi->PostProcessBuffer+offset;
    HDC dc=CreateCompatibleDC(0);
    if (!dc) return 0;
    HBITMAP bitmap=CreateBitmap(rect.right,rect.bottom,1,1,0);
    HFONT font=0;
    HGDIOBJ selection=0;
    int written=0;
    if (bitmap)
    {
        HGDIOBJ saved=SelectObject(dc,bitmap);
        if (saved)
        {
            font=CreateFontA(8,0,0,0,0,0,0,0,0,0,0,0,VARIABLE_PITCH|FF_SWISS,"");
            if (font && (selection=SelectObject(dc,bitmap)) != 0)
            {
                SelectObject(dc,font);
                SetTextColor(dc,1);
                SetBkColor(dc,0);
                SetBkMode(dc,TRANSPARENT);
                if (BitBlt(dc,0,0,rect.right,rect.bottom,dc,0,0,BLACKNESS) &&
                    ExtTextOutA(dc,0,0,ETO_CLIPPED,&rect,text,length,0))
                {
                    for (int row=0;row<rect.bottom;++row,output+=pbi->Configuration.YStride)
                        for (int x=0;x<rect.right;++x)
                            if (GetPixel(dc,x,rect.bottom-row-1)) output[x]=255;
                    written=length;
                }
            }
            SelectObject(dc,saved);
        }
        DeleteObject(bitmap);
    }
    if (font)
    {
        if (selection) SelectObject(dc,selection);
        DeleteObject(font);
    }
    DeleteDC(dc);
    return written;
}
#endif
