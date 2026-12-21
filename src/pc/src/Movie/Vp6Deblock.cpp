#include "Vp6Decoder.hpp"
#include <cstring>
#include <cstdlib>

namespace {
typedef unsigned char Pixel;
const unsigned int DeblockLimitValuesV1[64]={
    30,25,20,20,15,15,14,14,13,13,12,12,11,11,10,10,
    9,9,8,8,7,7,7,7,6,6,6,6,5,5,5,5,
    4,4,4,4,3,3,3,3,2,2,2,2,2,2,2,2,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
};

int* SetupDeblockValueArray_Generic(POSTPROC_INSTANCE* ppi,int limit)
{
    std::memset(ppi->DeblockBoundingValue,0,512*sizeof(int));
    int* values=ppi->DeblockBoundingValue+256;
    for(int i=0;i<limit;++i)
    {
        values[-limit-i]=i-limit;
        values[-i]=-i;
        values[i]=i;
        values[limit+i]=limit-i;
    }
    return values;
}

Pixel ClampSample(int value)
{
    return LimitVal_VP31[256+value];
}

void SimpleFilter(Pixel* p,int step,const int* values)
{
    int a=p[-2*step],b=p[-step],c=p[0],d=p[step];
    const int left=static_cast<signed char>(a-b);
    const int right=static_cast<signed char>(c-d);
    const bool highVariance=std::abs(left)>1 || std::abs(right)>1;
    int correction=values[(3*(c-b)+(highVariance ? a-d : 0)+4)>>3];
    p[-step]=ClampSample(b+correction);
    p[0]=ClampSample(c-correction);
    if(!highVariance)
    {
        p[-2*step]=ClampSample(a+(correction>>1));
        p[step]=ClampSample(d-(correction>>1));
    }
}

struct Plane
{
    unsigned int offset,start,width,height;
    int stride;
    const unsigned int* scale;
};

Plane GetPlane(POSTPROC_INSTANCE* ppi,int channel)
{
    const unsigned int* scale=ppi->Vp3VersionNo<2 ? DCQuantScaleV1 : channel ? DCQuantScaleUV : DCQuantScaleV2;
    if(channel==0)
        { const Plane value={ppi->ReconYDataOffset,0,ppi->HFragments,ppi->VFragments,ppi->YStride,scale}; return value; }
    const unsigned int start=ppi->YPlaneFragments+(channel==2 ? ppi->UVPlaneFragments : 0);
    { const Plane value={channel==1 ? ppi->ReconUDataOffset : ppi->ReconVDataOffset,
            start,ppi->HFragments/2,ppi->VFragments/2,ppi->UVStride,scale}; return value; }
}

int Variance(const int* samples)
{
    int sum=0,squares=0;
    for(int i=0;i<4;++i)
    {
        sum+=samples[i];
        squares+=samples[i]*samples[i];
    }
    return squares-(sum/2)*((sum+1)/2);
}

int EdgeActivity(const int* samples)
{
    int sum=0;
    for(int i=0;i<4;++i) sum+=std::abs(samples[i]-samples[i+1]);
    return sum;
}

void DeblockEdge(POSTPROC_INSTANCE* ppi,const Pixel* src,Pixel* dest,int step,
                 int first,int second,const unsigned int* scale,bool last)
{
    const bool modern=ppi->Vp3VersionNo>=5;
    const int q=scale[modern ? ppi->FrameQIndex : ppi->FragQIndex[second]];
    const int limit=modern && !last ? (3*q)>>2 : (3*q*q)>>5;
    int samples[10];
    for(int i=0;i<10;++i) samples[i]=src[(i-5)*step];
    const int left=modern ? EdgeActivity(samples) : Variance(samples+1);
    const int right=modern ? EdgeActivity(samples+5) : Variance(samples+5);
    if(!(modern && last))
    {
        ppi->FragmentVariances[first]+=modern && left>255 ? 255 : left;
        ppi->FragmentVariances[second]+=modern && right>255 ? 255 : right;
    }
    if(left<limit && right<limit && std::abs(samples[4]-samples[5])<q)
    {
        if(!modern)
        {
            if(std::abs(samples[0]-samples[1])>=q) samples[0]=samples[1];
            if(std::abs(samples[9]-samples[8])>=q) samples[9]=samples[8];
        }
        const int kernel[9]={1,1,2,2,4,2,2,1,1};
        const int radius=modern ? 3 : 4;
        for(int i=1;i<=8;++i)
        {
            int sum=modern ? 4 : 8;
            for(int j=-radius;j<=radius;++j)
            {
                int index=i+j;
                if(index<0) index=0;
                if(index>9) index=9;
                sum+=samples[index]*(modern ? 1+(j==0) : kernel[j+4]);
            }
            dest[(i-5)*step]=static_cast<Pixel>(sum>>(modern ? 3 : 4));
        }
    }
    else
    {
        if(src!=dest && !last)
            for(int i=1;i<=8;++i) dest[(i-5)*step]=static_cast<Pixel>(samples[i]);
        if(ppi->Vp3VersionNo>=2)
        {
            const int correction=ppi->DeblockValuePtr[(samples[3]+3*(samples[5]-samples[4])-samples[6]+4)>>3];
            dest[-step]=ClampSample(samples[4]+correction);
            dest[0]=ClampSample(samples[5]-correction);
        }
    }
}

void DeblockPlane(POSTPROC_INSTANCE* ppi,Pixel* source,Pixel* output,Plane plane)
{
    const int pitch=plane.stride;
    const unsigned int width=plane.width;
    Pixel* src=source+plane.offset;
    Pixel* dst=output+plane.offset;
    unsigned int start=plane.start;
    if(src!=dst) std::memcpy(dst,src,pitch*4);
    for(unsigned int y=1;y<plane.height;++y)
    {
        src+=8*pitch;
        dst+=8*pitch;
        for(unsigned int x=0;x<width;++x)
        {
            int index=start+x;
            for(int k=0;k<8;++k)
            {
                int offset=8*x+k;
                DeblockEdge(ppi,src+offset,dst+offset,pitch,index,index+width,plane.scale,false);
            }
            if(x)
                for(int k=0;k<8;++k)
                {
                    Pixel* edge=dst+(k-8)*pitch+8*x;
                    DeblockEdge(ppi,edge,edge,1,index-1,index,plane.scale,false);
                }
        }
        start+=width;
    }
    if(src!=dst) std::memcpy(dst+4*pitch,src+4*pitch,pitch*4);
    for(unsigned int x=1;x<width;++x)
        for(int k=0;k<8;++k)
        {
            const int pos=8*x+k*pitch;
            DeblockEdge(ppi,src+pos,dst+pos,1,start+x-1,start+x,plane.scale,true);
        }
}
}

void SimpleDeblockFrame(POSTPROC_INSTANCE* ppi,unsigned char* source,unsigned char* output)
{
    const unsigned int* limits=ppi->Vp3VersionNo<2 ? DeblockLimitValuesV1 : DeblockLimitValues;
    int* values=SetupDeblockValueArray_Generic(ppi,limits[ppi->FrameQIndex]);
    for(int channel=0;channel<3;++channel)
    {
        Plane plane=GetPlane(ppi,channel);
        int stride=plane.stride;
        for(unsigned int y=0;y<plane.height;++y)
        {
            const unsigned int offset=plane.offset+8*y*stride;
            Pixel* dst=output+offset;
            if(source!=output) std::memcpy(dst,source+offset,8*stride);
            for(unsigned int x=0;x<plane.width;++x)
            {
                if(x)
                    for(int k=0;k<8;++k) SimpleFilter(dst+8*x+k*stride,1,values);
                if(y)
                    for(int k=0;k<8;++k) SimpleFilter(dst+8*x+k,stride,values);
            }
        }
    }
}

void DeblockFrame(POSTPROC_INSTANCE* ppi,unsigned char* source,unsigned char* output)
{
    std::memset(ppi->FragmentVariances,0,ppi->UnitFragments*sizeof(int));
    if(ppi->Vp3VersionNo>=2)
        ppi->DeblockValuePtr=SetupDeblockValueArray_Generic(ppi,DeblockLimitValues[ppi->FrameQIndex]);
    for(int channel=0;channel<3;++channel)
    {
        Plane plane=GetPlane(ppi,channel);
        if(ppi->Vp3VersionNo>=5) plane.start=0;
        DeblockPlane(ppi,source,output,plane);
    }
}

void DeblockFrameInterlaced(POSTPROC_INSTANCE* ppi,unsigned char* source,unsigned char* output)
{
    ppi->DeblockValuePtr=SetupDeblockValueArray_Generic(ppi,DeblockLimitValues[ppi->FrameQIndex]);
    int* original=ppi->FragmentVariances;
    std::memset(original,0,ppi->UnitFragments*sizeof(int));
    Plane luma=GetPlane(ppi,0);
    luma.stride*=2;
    luma.height/=2;
    DeblockPlane(ppi,source,output,luma);
    ppi->FragmentVariances+=(ppi->HFragments*ppi->VFragments)/2;
    luma.offset+=ppi->YStride;
    DeblockPlane(ppi,source,output,luma);
    ppi->FragmentVariances=original;
    DeblockPlane(ppi,source,output,GetPlane(ppi,1));
    DeblockPlane(ppi,source,output,GetPlane(ppi,2));
}
