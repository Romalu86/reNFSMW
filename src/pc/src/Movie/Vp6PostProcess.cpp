#include "Vp6Decoder.hpp"
#include <cmath>
#include <cstdlib>
#include <cstring>

void DeblockFrame(POSTPROC_INSTANCE*,unsigned char*,unsigned char*);
void DeblockFrameInterlaced(POSTPROC_INSTANCE*,unsigned char*,unsigned char*);
void SimpleDeblockFrame(POSTPROC_INSTANCE*,unsigned char*,unsigned char*);

static_assert(offsetof(POSTPROC_INSTANCE,ReconYDataOffset)==120);
static_assert(offsetof(POSTPROC_INSTANCE,IntermediateBuffer)==188);

namespace
{
// The PC CPU classifier chooses either MMX or SSE2. Both paths commit
// eight dering results together and use a two-sided noise clamp.
#if defined(_M_IX86) || defined(_M_X64) || defined(__i386__) || defined(__x86_64__)
const bool packedFilters=true;
#else
const bool packedFilters=false;
#endif

const unsigned int DeringModifierV2[64]={
    9,9,8,8,7,7,7,7,6,6,6,6,6,6,6,6,
    6,6,6,6,6,6,6,6,5,5,5,5,5,5,5,5,
    5,5,5,5,5,5,5,5,4,4,4,4,4,4,4,4,
    4,4,4,4,4,4,4,4,3,3,3,3,2,2,2,2,
};

const unsigned int DeringModifierV3[64]={
    9,9,9,9,8,8,8,8,7,7,7,7,7,7,7,7,
    6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,
    6,6,6,6,6,6,6,6,6,6,5,5,5,5,5,5,
    4,4,4,4,3,3,3,3,2,2,2,0,0,0,0,0,
};

const int SharpenModifier[64]={
    -12,-11,-10,-10,-9,-9,-9,-9,-6,-6,-6,-6,-6,-6,-6,-6,
    -4,-4,-4,-4,-4,-4,-4,-4,-2,-2,-2,-2,-2,-2,-2,-2,
    -2,-2,-2,-2,-2,-2,-2,-2,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
};

void UpdateFragQIndex(POSTPROC_INSTANCE* ppi)
{
    const int ThisFrameQIndex=ppi->FrameQIndex;
    for (unsigned int i=0;i<ppi->UnitFragments;++i)
    {
        if (ppi->FragInfo[i*ppi->FragInfoElementSize]&ppi->FragInfoCodedMask)
            ppi->FragQIndex[i]=ThisFrameQIndex;
    }
}

double gaussian(double sigma,double mu,double x)
{
    const double delta=x-mu;
    return std::exp(-(delta*delta)/(2.0*sigma*sigma))/(std::sqrt(6.2831853)*sigma);
}

void PlaneAddNoise(unsigned char* Start,unsigned int Width,unsigned int Height,int Pitch,int q)
{
    signed char CharDist[300],Rand[2048];
    const double sigma=(63-q)*0.012698412698412698+1.0;
    int next=0;
    for (double i=-32.0;i<32.0;i+=1.0)
    {
        const int count=static_cast<int>(gaussian(sigma,0.0,i)*256.0+0.5);
        for (int k=0;k<count;++k) CharDist[next++]=static_cast<signed char>(i);
    }
    while (next<256) CharDist[next++]=0;
    for (unsigned int index=0;index<sizeof(Rand)/sizeof(Rand[0]);++index) Rand[index]=CharDist[std::rand()&255];
    const int blackclamp=-CharDist[0];
    const int whiteclamp=packedFilters?255-blackclamp:255+blackclamp;
    const unsigned int group=packedFilters?(HasSse2Transform()?16u:8u):1u;
    const unsigned int span=(Width+group-1)&~(group-1);
    for (unsigned int y=0;y<Height;++y)
    {
        const signed char* Ref=Rand+(std::rand()&255);
        for (unsigned int x=0;x<span;++x)
        {
            if (Start[x]<blackclamp) Start[x]=static_cast<unsigned char>(blackclamp);
            if (Start[x]>whiteclamp) Start[x]=static_cast<unsigned char>(whiteclamp);
            Start[x]=static_cast<unsigned char>(Start[x]+Ref[x]);
        }
        Start+=Pitch;
    }
}

void CFastDeInterlace(unsigned char* SrcPtr,unsigned char* DstPtr,int Width,int Height,int Stride)
{
    std::memcpy(DstPtr,SrcPtr,Width);
    for (int y=1;y<Height-1;++y)
    {
        SrcPtr+=Stride;
        DstPtr+=Stride;
        const unsigned char* PrevSrcPtr=SrcPtr-Stride;
        const unsigned char* NextSrcPtr=SrcPtr+Stride;
        for (int x=0;x<Width;++x)
            DstPtr[x]=static_cast<unsigned char>((PrevSrcPtr[x]+2*SrcPtr[x]+NextSrcPtr[x]+2)>>2);
    }
    std::memcpy(DstPtr+Stride,SrcPtr+Stride,Width);
}

void CopyBlock_C(unsigned char* SrcPtr,unsigned char* DstPtr,int Pitch)
{
    for (int row=0;row<8;++row)
    {
        for (int col=0;col<8;++col) DstPtr[col]=SrcPtr[col];
        SrcPtr+=Pitch;
        DstPtr+=Pitch;
    }
}

template<bool strong>
void DeringBlockPixels(unsigned char* SrcPtr,unsigned char* DstPtr,int Pitch,
    unsigned int FragQIndex,const unsigned int* QuantScale)
{
    const int QValue=QuantScale[FragQIndex];
    const int Sharpen=SharpenModifier[FragQIndex];
    const int limit=strong?32:24;
    const int High=3*QValue>limit?limit:3*QValue;
    short UDMod[9][8],LRMod[8][9];
    struct Modifier { static short Get(int QValue,int Sharpen,int High,bool strongFilter,int p,int neighbour)
    {
        const int TmpMod=QValue+32-(strongFilter?1:2)*std::abs(p-neighbour);
        if (TmpMod<-64) return static_cast<short>(Sharpen);
        if (TmpMod<0) return 0;
        return static_cast<short>(TmpMod>High?High:TmpMod);
    } };
    for (int row=0;row<9;++row)
    {
        const unsigned char* Src=SrcPtr+row*Pitch;
        for (int col=0;col<8;++col)
            UDMod[row][col]=Modifier::Get(QValue,Sharpen,High,strong,Src[col],Src[col-Pitch]);
    }
    for (int row=0;row<8;++row)
    {
        const unsigned char* Src=SrcPtr+row*Pitch;
        for (int col=0;col<9;++col)
            LRMod[row][col]=Modifier::Get(QValue,Sharpen,High,strong,Src[col],Src[col-1]);
    }
    for (int row=0;row<8;++row)
    {
        // Only the scalar weak filter observes the previous output pixel
        // in this row. All other paths compute the row before writing it.
        unsigned char newPixel[8];
        for (int col=0;col<8;++col)
        {
            const int al=LRMod[row][col],ar=LRMod[row][col+1];
            const int au=UDMod[row][col],ad=UDMod[row+1][col];
            const int atot=128-al-ar-au-ad;
            const int newVal=(atot*SrcPtr[col]+al*SrcPtr[col-1]+ar*SrcPtr[col+1]+
                au*SrcPtr[col-Pitch]+ad*SrcPtr[col+Pitch]+64)>>7;
            const unsigned char value=static_cast<unsigned char>(newVal<0?0:newVal>255?255:newVal);
            if (strong || packedFilters) newPixel[col]=value;
            else DstPtr[col]=value;
        }
        if (strong || packedFilters) std::memcpy(DstPtr,newPixel,8);
        SrcPtr+=Pitch;
        DstPtr+=Pitch;
    }
}

void DeringBlockStrong(POSTPROC_INSTANCE*,unsigned char* SrcPtr,unsigned char* DstPtr,
    int Pitch,unsigned int FragQIndex,const unsigned int* QuantScale)
{
    DeringBlockPixels<true>(SrcPtr,DstPtr,Pitch,FragQIndex,QuantScale);
}

void DeringBlockWeak(POSTPROC_INSTANCE*,unsigned char* SrcPtr,unsigned char* DstPtr,
    int Pitch,unsigned int FragQIndex,const unsigned int* QuantScale)
{
    DeringBlockPixels<false>(SrcPtr,DstPtr,Pitch,FragQIndex,QuantScale);
}

void DeringPlanes(POSTPROC_INSTANCE* ppi,unsigned char* Src,unsigned char* Dst,bool interlaced)
{
    const bool modern=ppi->Vp3VersionNo>=5;
    const int Thresh1=modern?384:2048;
    const int Thresh2=modern?2304:30720;
    const int Thresh3=modern?2880:92160;
    const int Thresh4=modern?5760:122880;
    const unsigned int* QuantScale=modern?DeringModifierV3:
        ppi->Vp3VersionNo>=2?DeringModifierV2:DeringModifierV1;
    unsigned int Block=0;
    int Quality=ppi->FrameQIndex;
    struct Plane { static void Process(POSTPROC_INSTANCE* ppi,unsigned char* Src,unsigned char* Dst,
        bool interlaced,bool modern,int Thresh1,int Thresh2,int Thresh3,int Thresh4,
        const unsigned int* QuantScale,unsigned int& Block,int& Quality,unsigned int offset,unsigned int BlocksAcross,unsigned int BlocksDown,
        int Pitch,bool chroma)
    {
        unsigned char* SrcPtr=Src+offset;
        unsigned char* DestPtr=Dst+offset;
        for (unsigned int row=0;row<BlocksDown;++row)
        {
            for (unsigned int col=0;col<BlocksAcross;++col,++Block)
            {
                const int Variance=ppi->FragmentVariances[Block];
                if (chroma && !interlaced && !modern) Quality=ppi->FragQIndex[Block];
                unsigned char* src=SrcPtr+col*8;
                unsigned char* dst=DestPtr+col*8;
                if (ppi->PostProcessingLevel>5 && Variance>(chroma?Thresh4:Thresh3))
                {
                    DeringBlockStrong(ppi,src,dst,Pitch,Quality,QuantScale);
                    const int* variances=ppi->FragmentVariances;
                    if (chroma ||
                        (col>0 && variances[Block-1]>Thresh4) ||
                        (col+1<BlocksAcross && variances[Block+1]>Thresh4) ||
                        (row+1<BlocksDown && variances[Block+BlocksAcross]>Thresh4) ||
                        (row>0 && variances[Block-BlocksAcross]>Thresh4))
                    {
                        DeringBlockStrong(ppi,src,dst,Pitch,Quality,QuantScale);
                        DeringBlockStrong(ppi,src,dst,Pitch,Quality,QuantScale);
                    }
                }
                else if (Variance>Thresh2) DeringBlockStrong(ppi,src,dst,Pitch,Quality,QuantScale);
                else if (Variance>Thresh1) DeringBlockWeak(ppi,src,dst,Pitch,Quality,QuantScale);
                else CopyBlock_C(src,dst,Pitch);
            }
            SrcPtr+=Pitch*8;
            DestPtr+=Pitch*8;
        }
    } };
    if (interlaced)
    {
        Plane::Process(ppi,Src,Dst,interlaced,modern,Thresh1,Thresh2,Thresh3,Thresh4,QuantScale,Block,Quality,ppi->ReconYDataOffset,ppi->HFragments,ppi->VFragments/2,ppi->YStride*2,false);
        Plane::Process(ppi,Src,Dst,interlaced,modern,Thresh1,Thresh2,Thresh3,Thresh4,QuantScale,Block,Quality,ppi->ReconYDataOffset+ppi->YStride,ppi->HFragments,ppi->VFragments/2,ppi->YStride*2,false);
    }
    else Plane::Process(ppi,Src,Dst,interlaced,modern,Thresh1,Thresh2,Thresh3,Thresh4,QuantScale,Block,Quality,ppi->ReconYDataOffset,ppi->HFragments,ppi->VFragments,ppi->YStride,false);
    Plane::Process(ppi,Src,Dst,interlaced,modern,Thresh1,Thresh2,Thresh3,Thresh4,QuantScale,Block,Quality,ppi->ReconUDataOffset,ppi->HFragments/2,ppi->VFragments/2,ppi->YStride/2,true);
    Plane::Process(ppi,Src,Dst,interlaced,modern,Thresh1,Thresh2,Thresh3,Thresh4,QuantScale,Block,Quality,ppi->ReconVDataOffset,ppi->HFragments/2,ppi->VFragments/2,ppi->YStride/2,true);
}

void DeringFrame(POSTPROC_INSTANCE* ppi,unsigned char* Src,unsigned char* Dst)
{
    DeringPlanes(ppi,Src,Dst,false);
}

void DeringFrameInterlaced(POSTPROC_INSTANCE* ppi,unsigned char* Src,unsigned char* Dst)
{
    DeringPlanes(ppi,Src,Dst,true);
}

void DeinterlaceFrame(POSTPROC_INSTANCE* ppi,unsigned char* src)
{
    const unsigned int ReconUVPlaneSize=2*ppi->VFragments*ppi->YStride;
    unsigned char* dst=ppi->PostProcessBuffer;
    std::memcpy(dst+ppi->ReconUDataOffset,src+ppi->ReconUDataOffset,ReconUVPlaneSize);
    std::memcpy(dst+ppi->ReconVDataOffset,src+ppi->ReconVDataOffset,ReconUVPlaneSize);
    CFastDeInterlace(src+ppi->ReconYDataOffset,dst+ppi->ReconYDataOffset,
        ppi->HFragments*8,ppi->VFragments*8,ppi->YStride);
}
}

void PostProcess(POSTPROC_INSTANCE* ppi,int Vp3VersionNo,int FrameType,int PostProcessingLevel,
    int FrameQIndex,unsigned char* LastFrameRecon,unsigned char* PostProcessBuffer,
    unsigned char* FragInfo,unsigned int FragInfoElementSize,unsigned int FragInfoCodedMask)
{
    ppi->FrameQIndex=FrameQIndex;
    ppi->FragInfo=FragInfo;
    ppi->FragInfoElementSize=FragInfoElementSize;
    ppi->FrameType=FrameType;
    ppi->FragInfoCodedMask=FragInfoCodedMask;
    ppi->Vp3VersionNo=Vp3VersionNo;
    ppi->PostProcessingLevel=PostProcessingLevel;
    ppi->LastFrameRecon=LastFrameRecon;
    ppi->PostProcessBuffer=PostProcessBuffer;
    const bool interlaced=ppi->Configuration.Interlaced!=0;
    const bool deinterlace=interlaced && ppi->DeInterlaceMode;
    switch (PostProcessingLevel)
    {
    case 0:
        if (deinterlace) DeinterlaceFrame(ppi,LastFrameRecon);
        return;
    case 1:
        UpdateFragQIndex(ppi);
        return;
    case 8:
        UpdateFragQIndex(ppi);
        if (ppi->Vp3VersionNo<2)
            DeblockFrame(ppi,ppi->LastFrameRecon,ppi->PostProcessBuffer);
        else if (deinterlace)
        {
            SimpleDeblockFrame(ppi,ppi->LastFrameRecon,ppi->IntermediateBuffer);
            DeinterlaceFrame(ppi,ppi->IntermediateBuffer);
        }
        else SimpleDeblockFrame(ppi,ppi->LastFrameRecon,ppi->PostProcessBuffer);
        return;
    case 4:
    case 7:
        if (Vp3VersionNo>=5 && interlaced)
        {
            if (deinterlace)
            {
                DeblockFrameInterlaced(ppi,LastFrameRecon,ppi->IntermediateBuffer);
                DeinterlaceFrame(ppi,ppi->IntermediateBuffer);
            }
            else DeblockFrameInterlaced(ppi,LastFrameRecon,PostProcessBuffer);
            return;
        }
        if (Vp3VersionNo<5) UpdateFragQIndex(ppi);
        DeblockFrame(ppi,ppi->LastFrameRecon,ppi->PostProcessBuffer);
        if (PostProcessingLevel==4) return;
        break;
    case 5:
    case 6:
        if (Vp3VersionNo>=5 && interlaced)
        {
            unsigned char* dest=deinterlace?ppi->IntermediateBuffer:PostProcessBuffer;
            DeblockFrameInterlaced(ppi,LastFrameRecon,dest);
            UpdateUMVBorder(ppi,dest);
            DeringFrameInterlaced(ppi,dest,dest);
            if (deinterlace) DeinterlaceFrame(ppi,ppi->IntermediateBuffer);
            return;
        }
        if (Vp3VersionNo<5) UpdateFragQIndex(ppi);
        DeblockFrame(ppi,ppi->LastFrameRecon,ppi->PostProcessBuffer);
        break;
    default:
        DeblockFrame(ppi,LastFrameRecon,PostProcessBuffer);
        break;
    }
    UpdateUMVBorder(ppi,ppi->PostProcessBuffer);
    DeringFrame(ppi,ppi->PostProcessBuffer,ppi->PostProcessBuffer);
    if ((PostProcessingLevel==5 || PostProcessingLevel==6) && ppi->AddNoiseMode)
        PlaneAddNoise(ppi->PostProcessBuffer+ppi->ReconYDataOffset,
            ppi->HFragments*8,ppi->VFragments*8,ppi->YStride,FrameQIndex);
}
