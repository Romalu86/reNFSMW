#include "Ecstasy.hpp"
#include "Texture.hpp"
#include "bware.hpp"
#include <new>
#include <stdint.h>
#include "../world/Scenery.hpp"
#include "../Gameplay/GRaceStatus.h"

extern int eDisableFixUpTables,eDirtySolids,eDirtyAnimations; // PC 915FDC,915FE0,915FE8
#pragma bss_seg(push, ".bss$705")
unsigned char* FrameMemoryBuffer[2]; // PC 915128
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$704")
int FrameMemoryBufferAmountUsed[2]; // PC 915120
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$711")
unsigned int FrameMemoryBufferSize; // PC 915F7C
#pragma bss_seg(pop)
unsigned char *CurrentBufferStart,*CurrentBufferPos,*CurrentBufferEnd; // PC 915F80,84,88
unsigned int FrameMallocAllocNum,FrameMallocFailed,FrameMallocFailAmount,FrameMallocMaxFailAmount;
int Eframelargest,Eframecurrent; // Original PS2 names; PC zero-filled words00915FA0/00915FA4.
#pragma bss_seg(push, ".bss$712")
unsigned int numOtherTex; // Original PS2 uint32; PC zero-filled word00915FA8.
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$707")
unsigned int OtherEcstacyTextures_name_hash[30];
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$708")
TextureInfo* OtherEcstacyTextures[30];
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$706")
unsigned int ModelCounts[NUM_POLY_COUNT_TYPES],PolyCounts[NUM_POLY_COUNT_TYPES]; // PC 915130,915158
#pragma bss_seg(pop)
#pragma data_seg(push, ".data$507")
char PolyCountNames[NUM_POLY_COUNT_TYPES][32]={"MAIN_CAR","REFL_CAR","RVMI_CAR","ENVM_SCENERY","MAIN_SCENERY","REFL_SCENERY","RVMI_SCENERY","MAIN_WRLDMDL","REFL_WRLDMDL","RVMI_WRLDMDL"}; // PC 8F2268
#pragma data_seg(pop)
void eFixUpTablesPlat();
void epInitViews();
void SetupSceneryCullInfoPlat(eView*,SceneryCullInfo&);
// PC004FAEE0..004FAEEF; own original scope00C35090, parameter info00C350C0.
void eTagHeadlightCallback(SceneryDrawInfo* info)
{
    info->SceneryInst->ExcludeFlags|=0x10000u;
}
void elInit();
void eInitEnvMap();
int eInitEnginePlat(); // Original PS2 F1 return; native startup returns zero.
namespace SimpleModelAnim { void Init(); }
// The original CPP-local class declaration also appears in AnimEngineManager.cpp.
class CAnimEngineManager {
public: static void Init(); static void Purge();
private: CAnimEngineManager(); ~CAnimEngineManager();
};
// Original global00C33DE8, native pointer00915F74.
SlotPool* ePolySlotPool;

// PC00405E80..00405EC3. Actual16-byte rounding wraps in32-bit arithmetic;
// an exact-end allocation fails and contributes its rounded byte count.
void* AllocateFrameMemory(unsigned int size)
{
    size=(size+15u)&~15u;
    unsigned char* previous=CurrentBufferPos;
    unsigned char* next=previous+size;
    if (next>=CurrentBufferEnd)
    {
        FrameMallocFailed=1;
        FrameMallocFailAmount+=size;
        return 0;
    }
    CurrentBufferPos=next;
    return previous;
}

// PC 004FAC80..004FACA3. PS2 eNotifyTextureLoading__FP11TexturePackP11TextureInfob.
void eNotifyTextureLoading(TexturePack* texture_pack,TextureInfo* texture_info,bool loading)
{
    eSolidNotifyTextureLoading(texture_pack,texture_info,loading);
    FEngFontNotifyTextureLoading(texture_pack,loading);
}

// PC 004FACB0..004FACEF. PS2 eFixUpTables__Fv.
void eFixUpTables()
{
    if (!eDisableFixUpTables && (eDirtySolids || eDirtyTextures))
    {
        eFixUpTablesPlat();eDirtySolids=0;eDirtyTextures=0;eDirtyAnimations=0;
    }
}

// PC 004FACF0..004FAD39. PS2 eAllocateFrameMallocBuffers__FUi.
void eAllocateFrameMallocBuffers(unsigned int total_size)
{
    unsigned int half=(total_size>>1)&0x7FFFFFF0u;
    FrameMemoryBuffer[0]=static_cast<unsigned char*>(::operator new[](half));
    FrameMemoryBuffer[1]=static_cast<unsigned char*>(::operator new[](half));
    CurrentBufferPos=FrameMemoryBuffer[0];CurrentBufferEnd=CurrentBufferPos+half;
    FrameMemoryBufferSize=half;FrameMallocAllocNum=0;
}

// PC005009D0..00500A7D. The allocator and light initialization operations
// are existing complete bodies, also emitted inline in this native caller.
void eInitEngine()
{
    eAllocateFrameMallocBuffers(0xC8000u);
    ePolySlotPool = bNewSlotPool(160, 32, "ePolySlotPool", 0);
    ePolySlotPool->Flags &= ~2u;
    eInitModels();
    eInitTextures();
    eInitSolids();
    epInitViews();
    elInit();
    eInitEnvMap();
    CAnimEngineManager::Init();
    SimpleModelAnim::Init();
    eInitEnginePlat();
}

// PC 004FAD40..004FAD7B. PS2 eFreeFrameMallocBuffers__Fv.
void eFreeFrameMallocBuffers()
{
    ::operator delete(FrameMemoryBuffer[0]);
    ::operator delete(FrameMemoryBuffer[1]);
    FrameMemoryBuffer[0]=0;FrameMemoryBuffer[1]=0;FrameMemoryBufferSize=0;
    CurrentBufferPos=0;CurrentBufferEnd=0;FrameMallocAllocNum=0;
}

// PC 004FAD80..004FAE18. PS2 eSwapFrameMallocBuffers__Fv.
void eSwapFrameMallocBuffers()
{
    if (FrameMallocFailed && FrameMallocFailAmount>FrameMallocMaxFailAmount)
        FrameMallocMaxFailAmount=FrameMallocFailAmount;
    unsigned char* first=FrameMemoryBuffer[0];
    unsigned char* second=FrameMemoryBuffer[1];
    int amount=static_cast<int>(reinterpret_cast<uintptr_t>(CurrentBufferPos)-reinterpret_cast<uintptr_t>(first));
    FrameMallocFailed=0;FrameMallocFailAmount=0;
    if (amount>Eframelargest) Eframelargest=amount;
    Eframecurrent=amount;
    int previous=FrameMemoryBufferAmountUsed[0];
    FrameMemoryBufferAmountUsed[0]=amount;FrameMemoryBufferAmountUsed[1]=previous;
    FrameMemoryBuffer[0]=second;FrameMemoryBuffer[1]=first;
    CurrentBufferStart=second;CurrentBufferPos=second;CurrentBufferEnd=second+FrameMemoryBufferSize;
    FrameMallocAllocNum=0;
}

// PC 004FAE20..004FAE3B. PS2 eGetSizeofFrameMallocBuffers__FPi.
int eGetSizeofFrameMallocBuffers(int* used)
{
    *used=static_cast<int>(static_cast<unsigned int>(FrameMemoryBufferAmountUsed[0])+static_cast<unsigned int>(FrameMemoryBufferAmountUsed[1]));
    return FrameMemoryBufferSize*2;
}

// PC 004FAED0..004FAED1. PS2 eSwapDynamicFrameMemory__Fv.
void eSwapDynamicFrameMemory() {}

// PC 004FAF10..004FAF48. PS2 eAddOtherEcstacyTexture__FUiP11TextureInfo.
void eAddOtherEcstacyTexture(unsigned int name_hash,TextureInfo* tex)
{
    for (unsigned int i=0;i<numOtherTex;++i) if (OtherEcstacyTextures_name_hash[i]==name_hash) return;
    OtherEcstacyTextures_name_hash[numOtherTex]=name_hash;OtherEcstacyTextures[numOtherTex]=tex;++numOtherTex;
}

// PC 004FAF50..004FAF79. PS2 eGetOtherEcstacyTexture__FUi.
TextureInfo* eGetOtherEcstacyTexture(unsigned int name_hash)
{
    for (unsigned int i=0;i<numOtherTex;++i) if (OtherEcstacyTextures_name_hash[i]==name_hash) return OtherEcstacyTextures[i];
    return 0;
}

// PC 004FAF80..004FAFF9. PS2 eRemoveOtherEcstacyTexture__FUi.
void eRemoveOtherEcstacyTexture(unsigned int name_hash)
{
    unsigned int index=0;
    for (;index<numOtherTex;++index) if (OtherEcstacyTextures_name_hash[index]==name_hash) break;
    if (index==numOtherTex || index==0xFFFFFFFFu) return;
    const unsigned int last=numOtherTex-1;
    for (unsigned int i=index;i<last;++i) OtherEcstacyTextures[i]=OtherEcstacyTextures[i+1];
    for (unsigned int i=index;i<last;++i) OtherEcstacyTextures_name_hash[i]=OtherEcstacyTextures_name_hash[i+1];
    numOtherTex=last;
}

// PC 004FB000..004FB003. PS2 eIsWidescreen__Fv.
bool eIsWidescreen() { return false; }

// PC 004FB010..004FB03D. PS2 AddPolyCount__F13polyCountEnumP6eModel.
void AddPolyCount(polyCountEnum type,eModel* model)
{
    eSolid* solid = model->Solid;
    if (solid) {
        ++ModelCounts[type];
        PolyCounts[type]=static_cast<int>(static_cast<unsigned int>(PolyCounts[type]) + solid->NumPolys);
    }
}

// PC 004FB040..004FB0A7. PS2 ClearPolyCounts__Fv.
void ClearPolyCounts()
{
    for (int i=0;i<NUM_POLY_COUNT_TYPES;++i) { ModelCounts[i]=0;PolyCounts[i]=0; }
}

// PC 004FB0B0..004FB0BC. PS2 GetPolyCount__F13polyCountEnum.
int GetPolyCount(polyCountEnum type) { return PolyCounts[type]; }

// PC 004FB0C0..004FB0CC. PS2 GetModelCount__F13polyCountEnum.
int GetModelCount(polyCountEnum type) { return ModelCounts[type]; }

// PC 004FB0D0..004FB0DD. PS2 GetPCType__F13polyCountEnum.
char* GetPCType(polyCountEnum type) { return PolyCountNames[type]; }

// Original declaration-only rendering boundaries, identified by PS2 named calls.
void UpdateTextureAnimations();
void UpdateAllScreenEFX();
unsigned int QueryFlushAccumulationBuffer();
void AccumulationBufferFlushed();

// PC 00504D00..00504D1E; PS2 ePostDisplay__Fv.
void ePostDisplay()
{
    UpdateTextureAnimations();
    UpdateAllScreenEFX();
    eResestLightFlarePool();
    if (QueryFlushAccumulationBuffer()) AccumulationBufferFlushed();
}


#include "../world/ScreenEffects.hpp"
namespace SimpleModelAnim { void Update(); }
void RenderSunAsFlare();
// PC-only counters and multiplier. Provisional spellings, R20 temporary_names.
#pragma bss_seg(".bss$129")
unsigned int numCopsActiveView;
#pragma bss_seg(MW_ZERO_SECTION)
#pragma bss_seg(".bss$128")
unsigned int numCopsActiveTotal;
#pragma bss_seg(MW_ZERO_SECTION)
#pragma bss_seg(".bss$127")
unsigned int numCopsActiveCherry;
#pragma bss_seg(MW_ZERO_SECTION)
#pragma data_seg(push, ".data$506")
float renderModifier = 1.0f;
#pragma data_seg(pop)

void ePreDisplay()
{
    TickSFX();
    RenderSunAsFlare();
    SimpleModelAnim::Update();
    DoTunnelBloom(eGetView(EVIEW_PLAYER1,false));
    DoTunnelBloom(eGetView(EVIEW_PLAYER2,false));
    DoTinting(eGetView(EVIEW_PLAYER1,false));
    DoTinting(eGetView(EVIEW_PLAYER2,false));
    UpdateLightFlareParameters();
    numCopsActiveView = eGetView(EVIEW_PLAYER1,false)->NumCopsInView;
    numCopsActiveTotal = eGetView(EVIEW_PLAYER1,false)->NumCopsTotal;
    numCopsActiveCherry = eGetView(EVIEW_PLAYER1,false)->NumCopsCherry;
    eGetView(EVIEW_PLAYER1,false)->NumCopsInView = 0;
    eGetView(EVIEW_PLAYER1,false)->NumCopsTotal = 0;
    eGetView(EVIEW_PLAYER1,false)->NumCopsCherry = 0;
    const float modifier = 1.0f - static_cast<float>(numCopsActiveCherry) * 0.2f;
    renderModifier = static_cast<float>(modifier);
    if (modifier < 0.25f) renderModifier = 0.25f;
}

// Native987AF8/987B00 are words0/2 of the actual shared frame-statistics
// reset region. This consumer interprets both words as signed integers.
extern unsigned int graphicsFrameStatistics[23];


int PcGetRenderCounterMean()
{
    const int count=static_cast<int>(graphicsFrameStatistics[0]);
    if (count > 0)
        return static_cast<int>(graphicsFrameStatistics[2]) / count;
    return 0;
}

// PC004FAE40..004FAECC; original own Ecstasy.cpp scope00C34D0C.
void SetupSceneryCullInfo(eView* view,SceneryCullInfo& info,int flags)
{
    const EVIEWMODE mode=eGetCurrentViewMode();
    const int id=view->ID;
    flags|=0x10;
    if (id==1 || id==2) flags|=2;
    if (mode==4 || mode==3) flags|=1;
    if (id>=18 && id<=23) flags|=0x100;
    if (GRaceStatus::Exists() && static_cast<int>(GRaceStatus::Get().GetPlayMode())==1) flags|=4;
    if (flags&0x1800) flags|=0x8000040;
    if (flags&0x1000) flags|=2;
    if (id==3) flags|=0x20;
    SetupSceneryCullInfoPlat(view,info);
    info.ExcludeFlags=flags;
}
