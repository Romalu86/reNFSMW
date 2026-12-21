#pragma once
#include "../../Misc/Table.hpp"

struct CubicPovData
{
    float fEyeDuration,fLookDuration,fFovDuration,fUpDuration;
    bVector3 vUpAccel,vUpAccelMin,vUpAccelMax;
    bVector3 vEyeAccel,vEyeAccelMin,vEyeAccelMax;
    bVector3 vLookAccel,vLookAccelMin,vLookAccelMax;
    bVector3 vForwardDuration;
};
static_assert(sizeof(CubicPovData)==176,"Camera tuning entry size");

static inline void blendVector(bVector3& result,const bVector3& first,const bVector3& second,
                           float blend_a,float blend_b)
{
    const bVector3 scaled(blend_a*first.x, blend_a*first.y, blend_a*first.z, 0.0f);
    PcScaleAddVector3(&result,&scaled,&second,blend_b);
}

template<> inline void tTable<CubicPovData>::Blend(CubicPovData* dest,CubicPovData* a,CubicPovData* b,float blend_a)
{
    const float blend_b=1.0f-blend_a;
    dest->fEyeDuration=blend_a*a->fEyeDuration+blend_b*b->fEyeDuration;
    dest->fLookDuration=blend_b*b->fLookDuration+blend_a*a->fLookDuration;
    dest->fFovDuration=blend_b*b->fFovDuration+blend_a*a->fFovDuration;
    dest->fUpDuration=blend_b*b->fUpDuration+blend_a*a->fUpDuration;
    blendVector(dest->vUpAccel,a->vUpAccel,b->vUpAccel,blend_a,blend_b);
    blendVector(dest->vUpAccelMin,a->vUpAccelMin,b->vUpAccelMin,blend_a,blend_b);
    blendVector(dest->vUpAccelMax,a->vUpAccelMax,b->vUpAccelMax,blend_a,blend_b);
    blendVector(dest->vEyeAccel,a->vEyeAccel,b->vEyeAccel,blend_a,blend_b);
    blendVector(dest->vEyeAccelMin,a->vEyeAccelMin,b->vEyeAccelMin,blend_a,blend_b);
    blendVector(dest->vEyeAccelMax,a->vEyeAccelMax,b->vEyeAccelMax,blend_a,blend_b);
    blendVector(dest->vLookAccel,a->vLookAccel,b->vLookAccel,blend_a,blend_b);
    blendVector(dest->vLookAccelMin,a->vLookAccelMin,b->vLookAccelMin,blend_a,blend_b);
    blendVector(dest->vLookAccelMax,a->vLookAccelMax,b->vLookAccelMax,blend_a,blend_b);
    blendVector(dest->vForwardDuration,a->vForwardDuration,b->vForwardDuration,blend_a,blend_b);
}

CubicPovData CubicBumper[2]={
    {
        0.0f,0.0f,1.0f,0.0f,
        bVector3(0.0f, 0.0f, 0.0f, 0.0f),
        bVector3(0.0f, 0.0f, 0.0f, 0.0f),
        bVector3(0.0f, 0.0f, 0.0f, 0.0f),
        bVector3(0.0f, 0.0f, 0.0f, 0.0f),
        bVector3(0.0f, 0.0f, 0.0f, 0.0f),
        bVector3(0.0f, 0.0f, 0.0f, 0.0f),
        bVector3(0.0f, 0.0f, 0.0f, 0.0f),
        bVector3(0.0f, 0.0f, 0.0f, 0.0f),
        bVector3(0.0f, 0.0f, 0.0f, 0.0f),
        bVector3(0.0f, 0.0f, 0.0f, 0.0f)
    },
    {
        0.0f,0.0f,0.5f,0.0f,
        bVector3(0.0f, 0.0f, 0.0f, 0.0f),
        bVector3(0.0f, 0.0f, 0.0f, 0.0f),
        bVector3(0.0f, 0.0f, 0.0f, 0.0f),
        bVector3(0.0f, 0.0f, 0.0f, 0.0f),
        bVector3(0.0f, 0.0f, 0.0f, 0.0f),
        bVector3(0.0f, 0.0f, 0.0f, 0.0f),
        bVector3(0.0f, 0.0f, 0.0f, 0.0f),
        bVector3(0.0f, 0.0f, 0.0f, 0.0f),
        bVector3(0.0f, 0.0f, 0.0f, 0.0f),
        bVector3(0.0f, 0.0f, 0.0f, 0.0f)
    }
};

CubicPovData CubicHood[2]={
    {
        0.699999988079071f,0.699999988079071f,1.0f,0.699999988079071f,
        bVector3(0.0f, 0.0f, 0.0f, 0.0f),
        bVector3(0.0f, 0.0f, 0.0f, 0.0f),
        bVector3(0.0f, 0.0f, 0.0f, 0.0f),
        bVector3(-0.009999999776482582f, -0.019999999552965164f, 0.10000000149011612f, 0.0f),
        bVector3(-0.10000000149011612f, -0.10000000149011612f, -0.10000000149011612f, 0.0f),
        bVector3(0.30000001192092896f, 0.10000000149011612f, 0.10000000149011612f, 0.0f),
        bVector3(-0.10000000149011612f, -0.019999999552965164f, 0.0f, 0.0f),
        bVector3(-0.05000000074505806f, -0.10000000149011612f, 0.0f, 0.0f),
        bVector3(0.20000000298023224f, 0.10000000149011612f, 0.0f, 0.0f),
        bVector3(0.4000000059604645f, 0.4000000059604645f, 0.4000000059604645f, 0.0f)
    },
    {
        0.5f,0.5f,0.5f,0.5f,
        bVector3(0.0f, 0.0f, 0.0f, 0.0f),
        bVector3(0.0f, 0.0f, 0.0f, 0.0f),
        bVector3(0.0f, 0.0f, 0.0f, 0.0f),
        bVector3(0.0f, 0.0f, 0.0f, 0.0f),
        bVector3(-0.10000000149011612f, -0.10000000149011612f, -0.10000000149011612f, 0.0f),
        bVector3(0.30000001192092896f, 0.10000000149011612f, 0.10000000149011612f, 0.0f),
        bVector3(0.0f, 0.0f, 0.0f, 0.0f),
        bVector3(-0.05000000074505806f, -0.10000000149011612f, 0.0f, 0.0f),
        bVector3(0.20000000298023224f, 0.10000000149011612f, 0.0f, 0.0f),
        bVector3(0.20000000298023224f, 0.20000000298023224f, 0.20000000298023224f, 0.0f)
    }
};

CubicPovData CubicOutsideNear[2]={
    {
        1.25f,0.4000000059604645f,1.0f,0.800000011920929f,
        bVector3(0.004000000189989805f, 0.004000000189989805f, 0.0f, 0.0f),
        bVector3(-1.0f, -1.0f, 1.0f, 0.0f),
        bVector3(1.0f, 1.0f, 1.0f, 0.0f),
        bVector3(-1.0f, 0.0f, 0.0f, 0.0f),
        bVector3(-1.25f, -1.0f, -1.0f, 0.0f),
        bVector3(1.5f, 1.0f, 1.0f, 0.0f),
        bVector3(-0.5f, 0.0f, 0.0f, 0.0f),
        bVector3(-2.0f, 0.0f, -1.0f, 0.0f),
        bVector3(2.0f, 0.0f, 1.0f, 0.0f),
        bVector3(0.4000000059604645f, 0.4000000059604645f, 0.4000000059604645f, 0.0f)
    },
    {
        0.75f,0.30000001192092896f,0.5f,0.4000000059604645f,
        bVector3(0.0020000000949949026f, 0.0020000000949949026f, 0.0f, 0.0f),
        bVector3(-1.0f, -1.0f, 1.0f, 0.0f),
        bVector3(1.0f, 1.0f, 1.0f, 0.0f),
        bVector3(-0.75f, 0.0f, 0.0f, 0.0f),
        bVector3(-1.0f, -1.0f, -1.0f, 0.0f),
        bVector3(1.0f, 1.0f, 1.0f, 0.0f),
        bVector3(-0.20000000298023224f, 0.0f, 0.0f, 0.0f),
        bVector3(-0.5f, 0.0f, -1.0f, 0.0f),
        bVector3(0.5f, 0.0f, 1.0f, 0.0f),
        bVector3(0.20000000298023224f, 0.20000000298023224f, 0.20000000298023224f, 0.0f)
    }
};

CubicPovData CubicOutsideFar[2]={
    {
        1.25f,0.4000000059604645f,1.0f,0.800000011920929f,
        bVector3(0.004999999888241291f, 0.004999999888241291f, 0.0f, 0.0f),
        bVector3(-1.0f, -1.0f, 1.0f, 0.0f),
        bVector3(1.0f, 1.0f, 1.0f, 0.0f),
        bVector3(-1.0f, 0.0f, 0.0f, 0.0f),
        bVector3(-1.0f, -1.0f, -1.0f, 0.0f),
        bVector3(2.0f, 1.0f, 1.0f, 0.0f),
        bVector3(-0.10000000149011612f, 0.0f, 0.0f, 0.0f),
        bVector3(-2.0f, 0.0f, -1.0f, 0.0f),
        bVector3(2.0f, 0.0f, 1.0f, 0.0f),
        bVector3(0.4000000059604645f, 0.4000000059604645f, 0.4000000059604645f, 0.0f)
    },
    {
        0.75f,0.30000001192092896f,0.5f,0.4000000059604645f,
        bVector3(0.003000000026077032f, 0.003000000026077032f, 0.0f, 0.0f),
        bVector3(-1.0f, -1.0f, 1.0f, 0.0f),
        bVector3(1.0f, 1.0f, 1.0f, 0.0f),
        bVector3(-0.5f, 0.0f, 0.0f, 0.0f),
        bVector3(-1.0f, -1.0f, -1.0f, 0.0f),
        bVector3(2.0f, 1.0f, 1.0f, 0.0f),
        bVector3(-0.05000000074505806f, 0.0f, 0.0f, 0.0f),
        bVector3(-0.5f, 0.0f, -1.0f, 0.0f),
        bVector3(0.5f, 0.0f, 1.0f, 0.0f),
        bVector3(0.20000000298023224f, 0.20000000298023224f, 0.20000000298023224f, 0.0f)
    }
};

#pragma data_seg(push, ".data$948")
static CubicPovData CubicExtendedViewData[3][2]={
    {
        {
            1.5f,0.5f,1.0f,1.0f,
            bVector3(0.006000000052154064f, 0.006000000052154064f, 0.0f, 0.0f),
            bVector3(-1.0f, -1.0f, 1.0f, 0.0f),
            bVector3(1.0f, 1.0f, 1.0f, 0.0f),
            bVector3(-0.25f, 0.0f, 0.0f, 0.0f),
            bVector3(-2.5f, -1.0f, -1.0f, 0.0f),
            bVector3(2.0f, 1.0f, 1.0f, 0.0f),
            bVector3(-0.10000000149011612f, 0.0f, 0.0f, 0.0f),
            bVector3(-2.0f, 0.0f, -1.0f, 0.0f),
            bVector3(2.0f, 0.0f, 1.0f, 0.0f),
            bVector3(0.5f, 0.5f, 0.5f, 0.0f)
        },
        {
            0.5f,0.20000000298023224f,0.5f,0.5f,
            bVector3(0.0020000000949949026f, 0.0020000000949949026f, 0.0f, 0.0f),
            bVector3(-1.0f, -1.0f, 1.0f, 0.0f),
            bVector3(1.0f, 1.0f, 1.0f, 0.0f),
            bVector3(-0.05000000074505806f, 0.0f, 0.0f, 0.0f),
            bVector3(-0.5f, -1.0f, -1.0f, 0.0f),
            bVector3(0.5f, 1.0f, 1.0f, 0.0f),
            bVector3(-0.019999999552965164f, 0.0f, 0.0f, 0.0f),
            bVector3(-0.5f, 0.0f, -1.0f, 0.0f),
            bVector3(0.5f, 0.0f, 1.0f, 0.0f),
            bVector3(0.10000000149011612f, 0.10000000149011612f, 0.10000000149011612f, 0.0f)
        }
    },
    {
        {
            1.5f,0.5f,1.0f,1.0f,
            bVector3(0.006000000052154064f, 0.006000000052154064f, 0.0f, 0.0f),
            bVector3(-1.0f, -1.0f, 1.0f, 0.0f),
            bVector3(1.0f, 1.0f, 1.0f, 0.0f),
            bVector3(-0.25f, 0.0f, 0.0f, 0.0f),
            bVector3(-2.5f, -1.0f, -1.0f, 0.0f),
            bVector3(2.0f, 1.0f, 1.0f, 0.0f),
            bVector3(-0.10000000149011612f, 0.0f, 0.0f, 0.0f),
            bVector3(-2.0f, 0.0f, -1.0f, 0.0f),
            bVector3(2.0f, 0.0f, 1.0f, 0.0f),
            bVector3(0.5f, 0.5f, 0.5f, 0.0f)
        },
        {
            0.5f,0.20000000298023224f,0.5f,0.5f,
            bVector3(0.0020000000949949026f, 0.0020000000949949026f, 0.0f, 0.0f),
            bVector3(-1.0f, -1.0f, 1.0f, 0.0f),
            bVector3(1.0f, 1.0f, 1.0f, 0.0f),
            bVector3(-0.05000000074505806f, 0.0f, 0.0f, 0.0f),
            bVector3(-0.5f, -1.0f, -1.0f, 0.0f),
            bVector3(0.5f, 1.0f, 1.0f, 0.0f),
            bVector3(-0.019999999552965164f, 0.0f, 0.0f, 0.0f),
            bVector3(-0.5f, 0.0f, -1.0f, 0.0f),
            bVector3(0.5f, 0.0f, 1.0f, 0.0f),
            bVector3(0.10000000149011612f, 0.10000000149011612f, 0.10000000149011612f, 0.0f)
        }
    },
    {
        {
            1.5f,0.5f,1.0f,1.0f,
            bVector3(0.006000000052154064f, 0.006000000052154064f, 0.0f, 0.0f),
            bVector3(-1.0f, -1.0f, 1.0f, 0.0f),
            bVector3(1.0f, 1.0f, 1.0f, 0.0f),
            bVector3(-0.25f, 0.0f, 0.0f, 0.0f),
            bVector3(-2.5f, -1.0f, -1.0f, 0.0f),
            bVector3(2.0f, 1.0f, 1.0f, 0.0f),
            bVector3(-0.10000000149011612f, 0.0f, 0.0f, 0.0f),
            bVector3(-2.0f, 0.0f, -1.0f, 0.0f),
            bVector3(2.0f, 0.0f, 1.0f, 0.0f),
            bVector3(0.5f, 0.5f, 0.5f, 0.0f)
        },
        {
            0.5f,0.20000000298023224f,0.5f,0.5f,
            bVector3(0.0020000000949949026f, 0.0020000000949949026f, 0.0f, 0.0f),
            bVector3(-1.0f, -1.0f, 1.0f, 0.0f),
            bVector3(1.0f, 1.0f, 1.0f, 0.0f),
            bVector3(-0.05000000074505806f, 0.0f, 0.0f, 0.0f),
            bVector3(-0.5f, -1.0f, -1.0f, 0.0f),
            bVector3(0.5f, 1.0f, 1.0f, 0.0f),
            bVector3(-0.019999999552965164f, 0.0f, 0.0f, 0.0f),
            bVector3(-0.5f, 0.0f, -1.0f, 0.0f),
            bVector3(0.5f, 0.0f, 1.0f, 0.0f),
            bVector3(0.10000000149011612f, 0.10000000149011612f, 0.10000000149011612f, 0.0f)
        }
    }
};
#pragma data_seg(pop)

tTable<CubicPovData> aCubicPovTables[7]={
    tTable<CubicPovData>(CubicBumper,2,0.0f,1.0f),
    tTable<CubicPovData>(CubicHood,2,0.0f,1.0f),
    tTable<CubicPovData>(CubicOutsideNear,2,0.0f,1.0f),
    tTable<CubicPovData>(CubicOutsideFar,2,0.0f,1.0f),
    tTable<CubicPovData>(CubicExtendedViewData[0],2,0.0f,1.0f),
    tTable<CubicPovData>(CubicExtendedViewData[1],2,0.0f,1.0f),
    tTable<CubicPovData>(CubicExtendedViewData[2],2,0.0f,1.0f)
};

