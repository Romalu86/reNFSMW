#include "Vp6Decoder.hpp"

static_assert(sizeof(MOTION_VECTOR)==4 && offsetof(MACROBLOCK_INFO,Mv)==36);
static_assert(offsetof(PB_INSTANCE,LastMode)==928 && offsetof(PB_INSTANCE,mvNearOffset)==1708);
static_assert(offsetof(PB_INSTANCE,MvSignProbs)==1800 && offsetof(PB_INSTANCE,MvSizeProbs)==1824);
static_assert(offsetof(PB_INSTANCE,probModeSame)==1920 && offsetof(PB_INSTANCE,probMode)==1960);

extern const int VP6_Mode2Frame[16]={1,0,1,1,1,2,2,1,2,2,0,0,0,0,0,0};

namespace
{
CODING_MODE VP6_DecodeBlockMode(PB_INSTANCE* pbi)
{
    int choice=VP6_DecodeBool128(&pbi->br)<<1;
    choice+=VP6_DecodeBool128(&pbi->br);
    switch (choice)
    {
    case 1: return CODE_INTER_PLUS_MV;
    case 2: return CODE_INTER_NEAREST_MV;
    case 3: return CODE_INTER_NEAR_MV;
    default: return CODE_INTER_NO_MV;
    }
}

CODING_MODE VP6_DecodeMode(PB_INSTANCE* pbi,CODING_MODE lastmode,int type)
{
    BOOL_CODER* br=&pbi->br;
    if (VP6_DecodeBool(br,pbi->probModeSame[type][lastmode])) return lastmode;
    const unsigned char* Stats=pbi->probMode[type][lastmode];
    if (VP6_DecodeBool(br,Stats[0]))
    {
        if (VP6_DecodeBool(br,Stats[2]))
        {
            if (VP6_DecodeBool(br,Stats[6]))
                return VP6_DecodeBool(br,Stats[8])?CODE_GOLD_NEAR_MV:CODE_GOLD_NEAREST_MV;
            return VP6_DecodeBool(br,Stats[7])?CODE_GOLDEN_MV:CODE_USING_GOLDEN;
        }
        return VP6_DecodeBool(br,Stats[5])?CODE_INTER_FOURMV:CODE_INTRA;
    }
    if (VP6_DecodeBool(br,Stats[1]))
        return VP6_DecodeBool(br,Stats[4])?CODE_INTER_NEAR_MV:CODE_INTER_NEAREST_MV;
    return VP6_DecodeBool(br,Stats[3])?CODE_INTER_PLUS_MV:CODE_INTER_NO_MV;
}

void VP6_decodeMotionVector(PB_INSTANCE* pbi,MOTION_VECTOR* mv,CODING_MODE Mode)
{
    MACROBLOCK_INFO& mbi=pbi->mbi;
    int MvOffsetX=0,MvOffsetY=0;
    if (Mode==CODE_INTER_PLUS_MV)
    {
        if (mbi.NearestMvIndex<2)
        {
            MvOffsetX=mbi.NearestInterMVect.x;
            MvOffsetY=mbi.NearestInterMVect.y;
        }
    }
    else if (mbi.NearestGMvIndex<2)
    {
        MvOffsetX=mbi.NearestGoldMVect.x;
        MvOffsetY=mbi.NearestGoldMVect.y;
    }

    BOOL_CODER* br=&pbi->br;
    for (int axis=0;axis<2;++axis)
    {
        int Vector;
        if (!VP6_DecodeBool(br,pbi->IsMvShortProb[axis]))
        {
            const unsigned char* prob=pbi->MvShortProbs[axis];
            if (VP6_DecodeBool(br,prob[0]))
            {
                if (VP6_DecodeBool(br,prob[4])) Vector=6+VP6_DecodeBool(br,prob[6]);
                else Vector=4+VP6_DecodeBool(br,prob[5]);
            }
            else if (VP6_DecodeBool(br,prob[1])) Vector=2+VP6_DecodeBool(br,prob[3]);
            else Vector=VP6_DecodeBool(br,prob[2]);
        }
        else
        {
            const unsigned char* prob=pbi->MvSizeProbs[axis];
            Vector=VP6_DecodeBool(br,prob[0]);
            Vector|=VP6_DecodeBool(br,prob[1])<<1;
            Vector|=VP6_DecodeBool(br,prob[2])<<2;
            for (int bit=7;bit>=4;--bit)
                Vector|=VP6_DecodeBool(br,prob[bit])<<bit;
            // The high nibble determines whether bit three is actually coded.
            if (Vector&0xF0) Vector|=VP6_DecodeBool(br,prob[3])<<3;
            else Vector|=8;
        }
        if (Vector && VP6_DecodeBool(br,pbi->MvSignProbs[axis])) Vector=-Vector;
        if (axis==0) mv->x=static_cast<short>(MvOffsetX+Vector);
        else mv->y=static_cast<short>(MvOffsetY+Vector);
    }
}

void VP6_FindNearestandNextNearest(PB_INSTANCE* pbi,unsigned int MBrow,unsigned int MBcol,
    unsigned char Frame,int* type)
{
    const unsigned int BaseMB=MBrow*pbi->MBCols+MBcol;
    MOTION_VECTOR Nearest={},NextNearest={};
    int nearestIndex=12;
    int typet=1;
    for (int k=0;k<12;++k)
    {
        const unsigned int OffsetMB=BaseMB+pbi->mvNearOffset[k];
        if (VP6_Mode2Frame[pbi->predictionMode[OffsetMB]]!=Frame) continue;
        const MOTION_VECTOR thisMv=pbi->MBMotionVector[OffsetMB];
        if (!thisMv.x && !thisMv.y) continue;
        if (typet==1)
        {
            Nearest=thisMv;
            nearestIndex=k;
            typet=2;
        }
        else if (thisMv.x!=Nearest.x || thisMv.y!=Nearest.y)
        {
            NextNearest=thisMv;
            typet=0;
            break;
        }
    }
    if (Frame==1)
    {
        *type=typet;
        pbi->mbi.NearestMvIndex=nearestIndex;
        pbi->mbi.NearestInterMVect=Nearest;
        pbi->mbi.NearInterMVect=NextNearest;
    }
    else
    {
        pbi->mbi.NearestGMvIndex=nearestIndex;
        pbi->mbi.NearestGoldMVect=Nearest;
        pbi->mbi.NearGoldMVect=NextNearest;
    }
}
}

void VP6_decodeModeAndMotionVector(PB_INSTANCE* pbi,unsigned int MBrow,unsigned int MBcol)
{
    int type;
    VP6_FindNearestandNextNearest(pbi,MBrow,MBcol,1,&type);
    const CODING_MODE mode=VP6_DecodeMode(pbi,pbi->LastMode,type);
    const unsigned int MBPointer=MBrow*pbi->MBCols+MBcol;
    MACROBLOCK_INFO& mbi=pbi->mbi;
    pbi->LastMode=mode;
    pbi->predictionMode[MBPointer]=static_cast<unsigned char>(mode);
    mbi.Mode=mode;
    if (mode==CODE_INTER_FOURMV)
    {
        for (int k=0;k<4;++k) mbi.BlockMode[k]=VP6_DecodeBlockMode(pbi);
        mbi.BlockMode[U_BLOCK]=mbi.BlockMode[V_BLOCK]=CODE_INTER_FOURMV;
        int x=0,y=0;
        for (int k=0;k<4;++k)
        {
            switch (mbi.BlockMode[k])
            {
            case CODE_INTER_NO_MV: { const MOTION_VECTOR zero={}; mbi.Mv[k]=zero; } break;
            case CODE_INTER_NEAREST_MV: mbi.Mv[k]=mbi.NearestInterMVect; break;
            case CODE_INTER_NEAR_MV: mbi.Mv[k]=mbi.NearInterMVect; break;
            case CODE_INTER_PLUS_MV: VP6_decodeMotionVector(pbi,&mbi.Mv[k],CODE_INTER_PLUS_MV); break;
            default: continue;
            }
            x+=mbi.Mv[k].x;
            y+=mbi.Mv[k].y;
        }
        pbi->MBMotionVector[MBPointer]=mbi.Mv[BOTTOM_RIGHT_Y_BLOCK];
        mbi.Mv[U_BLOCK].x=static_cast<short>((x+1+(x>=0))>>2);
        mbi.Mv[U_BLOCK].y=static_cast<short>((y+1+(y>=0))>>2);
        mbi.Mv[V_BLOCK]=mbi.Mv[U_BLOCK];
        return;
    }

    MOTION_VECTOR mv={};
    switch (mode)
    {
    case CODE_INTER_PLUS_MV:
        VP6_decodeMotionVector(pbi,&mv,mode);
        break;
    case CODE_INTER_NEAREST_MV:
        mv=mbi.NearestInterMVect;
        break;
    case CODE_INTER_NEAR_MV:
        mv=mbi.NearInterMVect;
        break;
    case CODE_GOLDEN_MV:
    case CODE_GOLD_NEAREST_MV:
    case CODE_GOLD_NEAR_MV:
        VP6_FindNearestandNextNearest(pbi,MBrow,MBcol,2,&type);
        if (mode==CODE_GOLDEN_MV) VP6_decodeMotionVector(pbi,&mv,mode);
        else mv=mode==CODE_GOLD_NEAREST_MV?mbi.NearestGoldMVect:mbi.NearGoldMVect;
        break;
    default: break;
    }
    pbi->MBMotionVector[MBPointer]=mv;
    for (int k=0;k<6;++k)
    {
        mbi.Mv[k]=mv;
        mbi.BlockMode[k]=mode;
    }
}
