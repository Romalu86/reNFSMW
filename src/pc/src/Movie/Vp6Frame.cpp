#include "Vp6Decoder.hpp"
#include <cstring>

void ConvertBoolTrees(PB_INSTANCE* pbi);
void VP6_DecodeBlock(PB_INSTANCE* pbi,int block);
void VP6_decodeModeAndMotionVector(PB_INSTANCE* pbi,unsigned int MBrow,unsigned int MBcol);

namespace {
const unsigned char VP6_BaselineXmittedProbs[80] = {
    42,2,7,42,22,3,2,5,1,0,69,1,1,44,6,1,0,1,0,0,
    8,1,8,0,0,2,1,0,1,0,229,1,0,0,0,1,0,0,1,0,
    35,1,6,34,0,2,1,1,1,0,122,1,1,46,0,1,0,0,1,0,
    64,0,64,64,64,0,0,0,0,0,64,0,64,64,64,0,0,0,0,0,
};
const unsigned char DefaultIsShortProbs[2] = {
    162,164,
};
const unsigned char DefaultMvShortProbs[14] = {
    225,146,172,147,214,39,156,204,170,119,235,140,230,228,
};
const unsigned char DefaultSignProbs[2] = {
    128,128,
};
const unsigned char DefaultMvLongProbs[16] = {
    247,210,135,68,138,220,239,246,244,184,201,44,173,221,239,253,
};
const unsigned char DefaultNonInterlacedScanBands[64] = {
    0,0,1,1,1,2,2,2,2,2,2,3,3,4,4,4,
    5,5,5,5,6,6,7,7,7,7,7,8,8,9,9,9,
    9,9,9,10,10,11,11,11,11,11,11,12,12,12,12,12,
    12,13,13,13,13,13,14,14,14,14,15,15,15,15,15,15,
};
const unsigned char DefaultInterlacedScanBands[64] = {
    0,1,0,1,1,2,5,3,2,2,2,2,4,7,8,10,
    9,7,5,4,2,3,5,6,8,9,11,12,13,12,11,10,
    9,7,5,4,6,7,9,11,12,12,13,13,14,12,11,9,
    7,9,11,12,14,14,14,15,13,11,13,15,15,15,15,15,
};
const unsigned char VP6_DcUpdateProbs[22] = {
    146,255,181,207,232,243,238,251,244,250,249,
    179,255,214,240,250,255,244,255,255,255,255,
};
const unsigned char ScanBandUpdateProbs[64] = {
    255,132,132,159,153,151,161,170,164,162,136,110,103,114,129,118,
    124,125,132,136,114,110,142,135,134,123,143,126,153,183,166,161,
    171,180,179,164,203,218,225,217,215,206,203,217,229,241,248,243,
    253,255,253,255,255,255,255,255,255,255,255,255,255,255,255,255,
};
const unsigned char ZrlUpdateProbs[28] = {
    219,246,238,249,232,239,249,255,248,253,239,244,241,248,
    198,232,251,253,219,241,253,255,248,249,244,238,251,255,
};
const unsigned char DefaultZeroRunProbs[28] = {
    198,197,196,146,198,204,169,142,130,136,149,149,191,249,
    135,201,181,154,98,117,132,126,146,169,184,240,246,254,
};
const unsigned char VP6_AcUpdateProbs[396] = {
    227,246,230,247,244,255,255,255,255,255,255,
    255,255,209,231,231,249,249,253,255,255,255,
    255,255,225,242,241,251,253,255,255,255,255,
    255,255,241,253,252,255,255,255,255,255,255,
    255,255,248,255,255,255,255,255,255,255,255,
    255,255,255,255,255,255,255,255,255,255,255,
    240,255,248,255,255,255,255,255,255,255,255,
    255,255,240,253,255,255,255,255,255,255,255,
    255,255,255,255,255,255,255,255,255,255,255,
    255,255,255,255,255,255,255,255,255,255,255,
    255,255,255,255,255,255,255,255,255,255,255,
    255,255,255,255,255,255,255,255,255,255,255,
    206,203,227,239,247,255,253,255,255,255,255,
    207,199,220,236,243,252,252,255,255,255,255,
    212,219,230,243,244,253,252,255,255,255,255,
    236,237,247,252,253,255,255,255,255,255,255,
    240,240,248,255,255,255,255,255,255,255,255,
    255,255,255,255,255,255,255,255,255,255,255,
    230,233,249,255,255,255,255,255,255,255,255,
    238,238,250,255,255,255,255,255,255,255,255,
    248,251,255,255,255,255,255,255,255,255,255,
    255,255,255,255,255,255,255,255,255,255,255,
    255,255,255,255,255,255,255,255,255,255,255,
    255,255,255,255,255,255,255,255,255,255,255,
    225,239,227,231,244,253,243,255,255,253,255,
    232,234,224,228,242,249,242,252,251,251,255,
    235,249,238,240,251,255,249,255,253,253,255,
    249,253,251,250,255,255,255,255,255,255,255,
    251,250,249,255,255,255,255,255,255,255,255,
    255,255,255,255,255,255,255,255,255,255,255,
    243,244,250,250,255,255,255,255,255,255,255,
    249,248,250,253,255,255,255,255,255,255,255,
    253,255,255,255,255,255,255,255,255,255,255,
    255,255,255,255,255,255,255,255,255,255,255,
    255,255,255,255,255,255,255,255,255,255,255,
    255,255,255,255,255,255,255,255,255,255,255,
};
const int VP6_DcNodeEqs[30] = {
    122,133,133,51,142,-16,0,1,0,1,0,1,78,171,169,71,
    221,-30,139,117,214,44,246,-3,168,79,210,38,203,17,
};
const unsigned char VP6_MvUpdateProbs[34] = {
    237,246,253,253,254,254,254,254,254,254,254,254,254,254,250,250,
    252,231,243,245,253,254,254,254,254,254,254,254,254,254,254,251,
    251,254,
};
const unsigned char VP6_ModeVq[960] = {
    9,15,32,25,7,19,9,21,1,12,14,12,3,18,14,23,3,10,0,4,
    48,39,1,2,11,27,29,44,7,27,1,4,0,3,1,6,1,2,0,0,
    21,32,1,2,4,10,32,43,6,23,2,3,1,19,1,6,12,21,0,7,
    69,83,0,0,0,2,10,29,3,12,0,1,0,3,0,3,2,2,0,0,
    11,20,1,4,18,36,43,48,13,35,0,2,0,5,3,12,1,2,0,0,
    70,44,0,1,2,10,37,46,8,26,0,2,0,2,0,2,0,1,0,0,
    8,15,0,1,8,21,74,53,22,42,0,1,0,2,0,3,1,2,0,0,
    141,42,0,0,1,4,11,24,1,11,0,1,0,1,0,2,0,0,0,0,
    8,19,4,10,24,45,21,37,9,29,0,3,1,7,11,25,0,2,0,1,
    46,42,0,1,2,10,54,51,10,30,0,2,0,2,0,1,0,1,0,0,
    28,32,0,0,3,10,75,51,14,33,0,1,0,2,0,1,1,2,0,0,
    100,46,0,1,3,9,21,37,5,20,0,1,0,2,1,2,0,1,0,0,
    27,29,0,1,9,25,53,51,12,34,0,1,0,3,1,5,0,2,0,0,
    80,38,0,0,1,4,69,33,5,16,0,1,0,1,0,0,0,1,0,0,
    16,20,0,0,2,8,104,49,15,33,0,1,0,1,0,1,1,1,0,0,
    194,16,0,0,1,1,1,9,1,3,0,0,0,1,0,1,0,0,0,0,
    41,22,1,0,1,31,0,0,0,0,0,1,1,7,0,1,98,25,4,10,
    123,37,6,4,1,27,0,0,0,0,5,8,1,7,0,1,12,10,0,2,
    26,14,14,12,0,24,0,0,0,0,55,17,1,9,0,36,5,7,1,3,
    209,5,0,0,0,27,0,0,0,0,0,1,0,1,0,1,0,0,0,0,
    2,5,4,5,0,121,0,0,0,0,0,3,2,4,1,4,2,2,0,1,
    175,5,0,1,0,48,0,0,0,0,0,2,0,1,0,2,0,1,0,0,
    83,5,2,3,0,102,0,0,0,0,1,3,0,2,0,1,0,0,0,0,
    233,6,0,0,0,8,0,0,0,0,0,1,0,1,0,0,0,1,0,0,
    34,16,112,21,1,28,0,0,0,0,6,8,1,7,0,3,2,5,0,2,
    159,35,2,2,0,25,0,0,0,0,3,6,0,5,0,1,4,4,0,1,
    75,39,5,7,2,48,0,0,0,0,3,11,2,16,1,4,7,10,0,2,
    212,21,0,1,0,9,0,0,0,0,1,2,0,2,0,0,2,2,0,0,
    4,2,0,0,0,172,0,0,0,0,0,1,0,2,0,0,2,0,0,0,
    187,22,1,1,0,17,0,0,0,0,3,6,0,4,0,1,4,4,0,1,
    133,6,1,2,1,70,0,0,0,0,0,2,0,4,0,3,1,1,0,0,
    251,1,0,0,0,2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    2,3,2,3,0,2,0,2,0,0,11,4,1,4,0,2,3,2,0,4,
    49,46,3,4,7,31,42,41,0,0,2,6,1,7,1,4,2,4,0,1,
    26,25,1,1,2,10,67,39,0,0,1,1,0,14,0,2,31,26,1,6,
    103,46,1,2,2,10,33,42,0,0,1,4,0,3,0,1,1,3,0,0,
    14,31,9,13,14,54,22,29,0,0,2,6,4,18,6,13,1,5,0,1,
    85,39,0,0,1,9,69,40,0,0,0,1,0,3,0,1,2,3,0,0,
    31,28,0,0,3,14,130,34,0,0,0,1,0,3,0,1,3,3,0,1,
    171,25,0,0,1,5,25,21,0,0,0,1,0,1,0,0,0,0,0,0,
    17,21,68,29,6,15,13,22,0,0,6,12,3,14,4,10,1,7,0,3,
    51,39,0,1,2,12,91,44,0,0,0,2,0,3,0,1,2,3,0,1,
    81,25,0,0,2,9,106,26,0,0,0,1,0,1,0,1,1,1,0,0,
    140,37,0,1,1,8,24,33,0,0,1,2,0,2,0,1,1,2,0,0,
    14,23,1,3,11,53,90,31,0,0,0,3,1,5,2,6,1,2,0,0,
    123,29,0,0,1,7,57,30,0,0,0,1,0,1,0,1,0,1,0,0,
    13,14,0,0,4,20,175,20,0,0,0,1,0,1,0,1,1,1,0,0,
    202,23,0,0,1,3,2,9,0,0,0,1,0,1,0,1,0,0,0,0,
};

unsigned char ClampedProbability(int value,int minimum)
{
    return static_cast<unsigned char>(value<minimum ? minimum : value>255 ? 255 : value);
}

void BuildScanOrder(PB_INSTANCE* pbi,const unsigned char* ScanBands)
{
    pbi->ModifiedScanOrder[0]=0;
    int next=1;
    for(int band=0;band<16;++band)
        for(unsigned char index=1;index<64;++index)
            if(ScanBands[index]==band)
                pbi->ModifiedScanOrder[next++]=index;
    unsigned char maxOffset=0;
    for(int i=0;i<64;++i)
    {
        if(pbi->ModifiedScanOrder[i]>maxOffset)
            maxOffset=pbi->ModifiedScanOrder[i];
        pbi->EobOffsetTable[i]=static_cast<unsigned char>(maxOffset+(pbi->Vp3VersionNo>6));
    }
}

void VP6_ConfigureContexts(PB_INSTANCE* pbi)
{
    for(int plane=0;plane<2;++plane)
        for(int context=0;context<3;++context)
            for(int node=0;node<5;++node)
            {
                const int* eq=VP6_DcNodeEqs+2*(node*3+context);
                int probability=((eq[0]*pbi->DcProbs[plane*11+node]+128)>>8)+eq[1];
                pbi->DcNodeContexts[plane][context][node]=ClampedProbability(probability,1);
            }
}

unsigned char ReadProbability(BOOL_CODER* coder)
{
    unsigned int value=VP6_bitread(coder,7)*2;
    return static_cast<unsigned char>(value ? value : 1);
}

void VP6_ConfigureEntropyDecoder(PB_INSTANCE* pbi,unsigned char frameType)
{
    BOOL_CODER* coder=&pbi->br;
    unsigned char lastProb[11];
    std::memset(lastProb,128,sizeof lastProb);
    struct Updatetree { static void Apply(BOOL_CODER* coder,unsigned char frameType,unsigned char* lastProb,unsigned char* probs,const unsigned char* updates) {
        for(int i=0;i<11;++i)
        {
            if(VP6_DecodeBool(coder,updates[i]))
                probs[i]=lastProb[i]=ReadProbability(coder);
            else if(!frameType)
                probs[i]=lastProb[i];
        }
    } };
    for(int plane=0;plane<2;++plane)
        Updatetree::Apply(coder,frameType,lastProb,pbi->DcProbs+11*plane,VP6_DcUpdateProbs+11*plane);
    if(!frameType)
        std::memcpy(pbi->ZeroRunProbs,DefaultZeroRunProbs,sizeof pbi->ZeroRunProbs);
    if(VP6_DecodeBool(coder,128))
    {
        for(int i=1;i<64;++i)
            if(VP6_DecodeBool(coder,ScanBandUpdateProbs[i]))
                pbi->ScanBands[i]=static_cast<unsigned char>(VP6_bitread(coder,4));
        BuildScanOrder(pbi,pbi->ScanBands);
    }
    for(int band=0;band<2;++band)
        for(int i=0;i<14;++i)
            if(VP6_DecodeBool(coder,ZrlUpdateProbs[band*14+i]))
                pbi->ZeroRunProbs[band][i]=ReadProbability(coder);
    const unsigned char* updates=VP6_AcUpdateProbs;
    for(int precision=0;precision<3;++precision)
        for(int plane=0;plane<2;++plane)
            for(int band=0;band<6;++band)
            {
                Updatetree::Apply(coder,frameType,lastProb,pbi->AcProbs+11*(plane*18+precision*6+band),updates);
                updates+=11;
            }
    VP6_ConfigureContexts(pbi);
}

void VP6_ConfigureMvEntropyDecoder(PB_INSTANCE* pbi,unsigned char FrameType)
{
    struct Update { static void Apply(PB_INSTANCE* pbi,unsigned char& prob,int axis,int node) {
        if(VP6_DecodeBool(&pbi->br,VP6_MvUpdateProbs[axis*17+node]))
            prob=ReadProbability(&pbi->br);
    } };
    for(int axis=0;axis<2;++axis)
    {
        Update::Apply(pbi,pbi->IsMvShortProb[axis],axis,0);
        Update::Apply(pbi,pbi->MvSignProbs[axis],axis,1);
    }
    for(int axis=0;axis<2;++axis)
        for(int i=0;i<7;++i)
            Update::Apply(pbi,pbi->MvShortProbs[axis][i],axis,i+2);
    for(int axis=0;axis<2;++axis)
        for(int i=0;i<8;++i)
            Update::Apply(pbi,pbi->MvSizeProbs[axis][i],axis,i+9);
}

void VP6_BuildModeTree(PB_INSTANCE* pbi)
{
    struct Branch { static unsigned char Apply(unsigned int left,unsigned int total) {
        return static_cast<unsigned char>(1+255*left/(total+1));
    } };
    for(int previous=0;previous<10;++previous)
        for(int context=0;context<3;++context)
        {
            const unsigned char (*freq)[10]=pbi->probXmitted[context];
            unsigned int weight[10],total=0;
            for(int i=0;i<10;++i)
            {
                weight[i]=i==previous ? 0 : 100*freq[0][i];
                total+=weight[i];
            }
            pbi->probModeSame[context][previous]=static_cast<unsigned char>(
                255-255*freq[1][previous]/(freq[0][previous]+freq[1][previous]+1));
            unsigned char* probs=pbi->probMode[context][previous];
            const unsigned int inter=weight[0]+weight[2],near=weight[3]+weight[4];
            const unsigned int intra=weight[1]+weight[7],gold=weight[5]+weight[6];
            const unsigned int goldNear=weight[8]+weight[9];
            probs[0]=Branch::Apply(inter+near,total);
            probs[1]=Branch::Apply(inter,inter+near);
            probs[2]=Branch::Apply(intra,intra+gold+goldNear);
            probs[3]=Branch::Apply(weight[0],inter);
            probs[4]=Branch::Apply(weight[3],near);
            probs[5]=Branch::Apply(weight[1],intra);
            probs[6]=Branch::Apply(gold,gold+goldNear);
            probs[7]=Branch::Apply(weight[5],gold);
            probs[8]=Branch::Apply(weight[8],goldNear);
        }
}

int VP6_decodeModeDiff(PB_INSTANCE* pbi)
{
    BOOL_CODER* coder=&pbi->br;
    if(!VP6_DecodeBool(coder,205))
        return 0;
    int sign=1-2*VP6_DecodeBool128(coder);
    if(!VP6_DecodeBool(coder,171))
        return sign*(VP6_DecodeBool(coder,83) ? 4 : 8);
    if(VP6_DecodeBool(coder,199))
        return sign*4*static_cast<int>(VP6_bitread(coder,7));
    if(VP6_DecodeBool(coder,140)) return sign*12;
    if(VP6_DecodeBool(coder,125)) return sign*16;
    return sign*(VP6_DecodeBool(coder,104) ? 20 : 24);
}

void VP6_DecodeModeProbs(PB_INSTANCE* pbi)
{
    for(int context=0;context<3;++context)
    {
        unsigned char (*freq)[10]=pbi->probXmitted[context];
        if(VP6_DecodeBool(&pbi->br,174))
        {
            const unsigned int index=context*16+VP6_bitread(&pbi->br,4);
            for(int i=0;i<10;++i)
            {
                freq[1][i]=VP6_ModeVq[index*20+2*i];
                freq[0][i]=VP6_ModeVq[index*20+2*i+1];
            }
        }
        if(VP6_DecodeBool(&pbi->br,254))
            for(int i=0;i<10;++i)
                for(int plane=1;plane>=0;--plane)
                    freq[plane][i]=ClampedProbability(freq[plane][i]+VP6_decodeModeDiff(pbi),0);
    }
    VP6_BuildModeTree(pbi);
}

void VP6_ResetLeftContext(PB_INSTANCE* pbi)
{
    struct Reset { static void Apply(BLOCK_CONTEXT& ctx) {
        std::memset(&ctx,0,sizeof ctx);
        ctx.Mode=static_cast<CODING_MODE>(-1);
        ctx.Frame=4;
    } };
    Reset::Apply(pbi->fc.LeftY[0]);
    Reset::Apply(pbi->fc.LeftY[1]);
    Reset::Apply(pbi->fc.LeftU);
    Reset::Apply(pbi->fc.LeftV);
}

void VP6_ResetAboveContext(PB_INSTANCE* pbi)
{
    struct Reset { static void Apply(BLOCK_CONTEXT& ctx) {
        ctx.Mode=static_cast<CODING_MODE>(-1);
        ctx.Frame=4;
        ctx.Token=0;
        ctx.Dc=0;
    } };
    FRAME_CONTEXT& fc=pbi->fc;
    for(unsigned int i=0;i<pbi->HFragments+8;++i)
        Reset::Apply(fc.AboveY[i]);
    for(unsigned int i=0;i<pbi->HFragments/2+8;++i)
    {
        Reset::Apply(fc.AboveU[i]);
        Reset::Apply(fc.AboveV[i]);
    }
    if(pbi->Vp3VersionNo<6)
    {
        fc.AboveU[1].Mode=fc.AboveV[1].Mode=CODE_INTER_NO_MV;
        fc.AboveU[1].Frame=fc.AboveV[1].Frame=0;
    }
    fc.LastDcY[0]=0;
    fc.LastDcU[0]=fc.LastDcV[0]=128;
    for(int i=1;i<=2;++i)
        fc.LastDcY[i]=fc.LastDcU[i]=fc.LastDcV[i]=0;
}

void VP6_DecodeMacroBlock(PB_INSTANCE* pbi,unsigned int row,unsigned int col)
{
    MACROBLOCK_INFO& mb=pbi->mbi;
    FRAME_CONTEXT& fc=pbi->fc;
    const CONFIG_TYPE& cfg=pbi->Configuration;
    if(cfg.Interlaced)
    {
        int probability=static_cast<unsigned char>(pbi->probInterlaced);
        if(col>3)
            probability+=mb.Interlaced ? -(probability/2) : (256-probability)/2;
        mb.Interlaced=VP6_DecodeBool(&pbi->br,probability);
    }
    else mb.Interlaced=0;
    if(!pbi->FrameType)
        mb.Mode=CODE_INTRA;
    else
        VP6_decodeModeAndMotionVector(pbi,row,col);

    const unsigned int rowStep=mb.Interlaced ? 1 : 8;
    mb.CurrentReconStride=mb.Interlaced ? 2*cfg.YStride : cfg.YStride;
    mb.FrameReconStride=cfg.YStride;
    mb.LastDc=fc.LastDcY;
    mb.MvShift=2;
    mb.MvModMask=3;
    mb.Plane=0;
    const unsigned int yStart=pbi->ReconYDataOffset+16*(row*cfg.YStride+col);
    for(int block=0;block<4;++block)
    {
        const unsigned int dy=(block/2)*rowStep;
        const unsigned int dx=(block%2)*8;
        mb.SourceY=row*16+dy;
        mb.SourceX=col*16+dx;
        mb.Recon=yStart+dy*cfg.YStride+dx;
        mb.Above=&fc.AboveY[2*col+block%2];
        mb.Left=&fc.LeftY[block/2];
        VP6_DecodeBlock(pbi,block);
    }
    mb.CurrentReconStride=mb.FrameReconStride=cfg.UVStride;
    mb.SourceY=row*8;
    mb.SourceX=col*8;
    mb.MvShift=3;
    mb.MvModMask=7;
    mb.Above=&fc.AboveU[col];
    mb.Left=&fc.LeftU;
    mb.LastDc=fc.LastDcU;
    mb.Plane=1;
    mb.Recon=pbi->ReconUDataOffset+mb.SourceY*cfg.UVStride+mb.SourceX;
    VP6_DecodeBlock(pbi,U_BLOCK);
    mb.Above=&fc.AboveV[col];
    mb.Left=&fc.LeftV;
    mb.LastDc=fc.LastDcV;
    mb.Plane=2;
    mb.Recon=pbi->ReconVDataOffset+mb.SourceY*mb.CurrentReconStride+mb.SourceX;
    VP6_DecodeBlock(pbi,V_BLOCK);
}
}

void VP6_DecodeFrameMbs(PB_INSTANCE* pbi)
{
    const unsigned int rows=pbi->MBRows,cols=pbi->MBCols;
    if(pbi->FrameType)
    {
        VP6_DecodeModeProbs(pbi);
        VP6_ConfigureMvEntropyDecoder(pbi,pbi->FrameType);
        pbi->LastMode=CODE_INTER_NO_MV;
    }
    else
    {
        std::memcpy(pbi->probXmitted,VP6_BaselineXmittedProbs,sizeof pbi->probXmitted);
        std::memcpy(pbi->IsMvShortProb,DefaultIsShortProbs,sizeof pbi->IsMvShortProb);
        std::memcpy(pbi->MvShortProbs,DefaultMvShortProbs,sizeof pbi->MvShortProbs);
        std::memcpy(pbi->MvSignProbs,DefaultSignProbs,sizeof pbi->MvSignProbs);
        std::memcpy(pbi->MvSizeProbs,DefaultMvLongProbs,sizeof pbi->MvSizeProbs);
        std::memset(pbi->MBModeProb,128,sizeof pbi->MBModeProb);
        std::memset(pbi->BModeProb,128,sizeof pbi->BModeProb);
        std::memset(pbi->predictionMode,CODE_INTRA,pbi->MacroBlocks);
        std::memcpy(pbi->ScanBands,pbi->Configuration.Interlaced==1 ?
            DefaultInterlacedScanBands : DefaultNonInterlacedScanBands,sizeof pbi->ScanBands);
        BuildScanOrder(pbi,pbi->ScanBands);
    }
    VP6_ConfigureEntropyDecoder(pbi,pbi->FrameType);
    for(int i=0;i<64;++i)
        pbi->MergedScanOrder[i]=static_cast<unsigned char>(pbi->quantizer->transIndex[pbi->ModifiedScanOrder[i]]);
    if(pbi->UseHuffman)
        ConvertBoolTrees(pbi);
    if(pbi->Configuration.Interlaced==1)
        pbi->probInterlaced=VP6_bitread(&pbi->br,8);
    VP6_ResetAboveContext(pbi);
    std::memset(pbi->mbi.Coeffs,0,6*sizeof *pbi->mbi.Coeffs);
    pbi->CurrentDcRunLen[0]=pbi->CurrentDcRunLen[1]=0;
    pbi->CurrentAc1RunLen[0]=pbi->CurrentAc1RunLen[1]=0;
    for(unsigned int row=3;row<rows-3;++row)
    {
        VP6_ResetLeftContext(pbi);
        for(unsigned int col=3;col<cols-3;++col)
            VP6_DecodeMacroBlock(pbi,row,col);
    }
}

extern const int VP6_Mode2Frame[16];

namespace {
const int ModeUsesMC[10]={0,0,1,1,1,0,1,1,1,1};

void VP6_PredictFilteredBlock(PB_INSTANCE* pbi,short* output,int block)
{
    const MACROBLOCK_INFO& mb=pbi->mbi;
    const MOTION_VECTOR mv=mb.Mv[block];
    unsigned char* ref=VP6_Mode2Frame[mb.Mode]==2 ? pbi->GoldenFrame : pbi->LastFrameRecon;
    unsigned char* first;
    int stride;
    if(pbi->VpProfile && pbi->UseLoopFilter)
    {
        GetLoopFilteredBlock(pbi,ref+mb.Recon,mv.x,mv.y);
        first=pbi->LoopFilteredBlock+2*16+2;
        stride=16;
    }
    else
    {
        const int units=1<<mb.MvShift;
        first=ref+mb.Recon+(mv.y/units)*mb.FrameReconStride+mv.x/units;
        stride=mb.CurrentReconStride;
    }
    int x=mv.x&mb.MvModMask,y=mv.y&mb.MvModMask;
    unsigned char* second=first;
    if(x) second+=mv.x>0 ? 1 : -1;
    if(y) second+=mv.y>0 ? stride : -stride;
    if(first==second)
    {
        UnpackBlock_C(first,output,stride);
        return;
    }
    int useBicubic=0;
    if(block<U_BLOCK)
    {
        x*=2;
        y*=2;
        if(pbi->VpProfile && pbi->PredictionFilterMode==2)
        {
            unsigned int exponent=pbi->PredictionFilterMvSizeThresh;
            int limit=exponent ? 4<<(exponent-1) : 128;
            if(!exponent || (mv.x>=-limit && mv.x<=limit && mv.y>=-limit && mv.y<=limit))
                useBicubic=!pbi->PredictionFilterVarThresh ||
                    GetBlockVariance(first,stride)>=pbi->PredictionFilterVarThresh;
        }
        else useBicubic=pbi->VpProfile && pbi->PredictionFilterMode==1;
    }
    FilterBlock_C(first,second,output,stride,x,y,useBicubic);
}

unsigned char SaturatePixel(int value)
{
    return static_cast<unsigned char>(value<0 ? 0 : value>255 ? 255 : value);
}
}

void VP6_ReconstructBlock(PB_INSTANCE* pbi,int block)
{
    const MACROBLOCK_INFO& mb=pbi->mbi;
    unsigned char* dest=pbi->ThisFrameRecon+mb.Recon;
    const short* residual=pbi->ReconDataBuffer;
    if(ModeUsesMC[mb.Mode])
    {
        VP6_PredictFilteredBlock(pbi,pbi->TmpDataBuffer,block);
        for(int row=0;row<8;++row)
            for(int x=0;x<8;++x)
            {
                const int index=8*row+x;
                const short sum=static_cast<short>(pbi->TmpDataBuffer[index]+residual[index]);
                dest[row*mb.CurrentReconStride+x]=SaturatePixel(sum);
            }
    }
    else if(mb.Mode==CODE_INTER_NO_MV || mb.Mode==CODE_USING_GOLDEN)
    {
        const unsigned char* ref=(mb.Mode==CODE_USING_GOLDEN ? pbi->GoldenFrame : pbi->LastFrameRecon)+mb.Recon;
        for(int row=0;row<8;++row)
            for(int x=0;x<8;++x)
            {
                const int pos=row*mb.CurrentReconStride+x;
                dest[pos]=SaturatePixel(ref[pos]+residual[8*row+x]);
            }
    }
    else
        for(int row=0;row<8;++row)
            for(int x=0;x<8;++x)
                dest[row*mb.CurrentReconStride+x]=SaturatePixel(128+residual[8*row+x]);
}
