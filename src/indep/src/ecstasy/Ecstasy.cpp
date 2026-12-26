#include "../Identifiers/GraphicsValues.hpp"
#include "../Identifiers/RenderingFlags.hpp"
#include "Ecstasy.hpp"
#include "Texture.hpp"
#include "bware.hpp"
#include <new>
#include <stdint.h>
#include "../world/Scenery.hpp"
#include "../Gameplay/GRaceStatus.h"

extern int eDisableFixUpTables,eDirtySolids,eDirtyAnimations;
#pragma bss_seg(push, ".bss$705")
unsigned char* FrameMemoryBuffer[2];
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$704")
int FrameMemoryBufferAmountUsed[2];
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$711")
unsigned int FrameMemoryBufferSize;
#pragma bss_seg(pop)
unsigned char *CurrentBufferStart,*CurrentBufferPos,*CurrentBufferEnd;
unsigned int FrameMallocAllocNum,FrameMallocFailed,FrameMallocFailAmount,FrameMallocMaxFailAmount;
int Eframelargest,Eframecurrent;
#pragma bss_seg(push, ".bss$712")
unsigned int numOtherTex;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$707")
unsigned int OtherEcstacyTextures_name_hash[30];
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$708")
TextureInfo* OtherEcstacyTextures[30];
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$706")
unsigned int ModelCounts[NUM_POLY_COUNT_TYPES],PolyCounts[NUM_POLY_COUNT_TYPES];
#pragma bss_seg(pop)
#pragma data_seg(push, ".data$507")
char PolyCountNames[NUM_POLY_COUNT_TYPES][32]={"MAIN_CAR","REFL_CAR","RVMI_CAR","ENVM_SCENERY","MAIN_SCENERY","REFL_SCENERY","RVMI_SCENERY","MAIN_WRLDMDL","REFL_WRLDMDL","RVMI_WRLDMDL"};
#pragma data_seg(pop)
void eFixUpTablesPlat();
void epInitViews();
void SetupSceneryCullInfoPlat(eView* view,SceneryCullInfo& info);

void eTagHeadlightCallback(SceneryDrawInfo* info)
{
    info->SceneryInst->ExcludeFlags|=SCENERY_CULL_HEADLIGHT;
}
void elInit();
void eInitEnvMap();
int eInitEnginePlat();
namespace SimpleModelAnim { void Init(); }

class CAnimEngineManager {
public: static void Init(); static void Purge();
private: CAnimEngineManager(); ~CAnimEngineManager();
};

SlotPool* ePolySlotPool;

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

void eNotifyTextureLoading(TexturePack* texture_pack,TextureInfo* texture_info,bool loading)
{
    eSolidNotifyTextureLoading(texture_pack,texture_info,loading);
    FEngFontNotifyTextureLoading(texture_pack,loading);
}

void eFixUpTables()
{
    if (!eDisableFixUpTables && (eDirtySolids || eDirtyTextures))
    {
        eFixUpTablesPlat();eDirtySolids=0;eDirtyTextures=0;eDirtyAnimations=0;
    }
}

void eAllocateFrameMallocBuffers(unsigned int total_size)
{
    unsigned int half=(total_size>>1)&FRAME_MALLOC_HALF_SIZE_MASK;
    FrameMemoryBuffer[0]=static_cast<unsigned char*>(::operator new[](half));
    FrameMemoryBuffer[1]=static_cast<unsigned char*>(::operator new[](half));
    CurrentBufferPos=FrameMemoryBuffer[0];CurrentBufferEnd=CurrentBufferPos+half;
    FrameMemoryBufferSize=half;FrameMallocAllocNum=0;
}

void eInitEngine()
{
    eAllocateFrameMallocBuffers(FRAME_MALLOC_TOTAL_BYTES);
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

void eFreeFrameMallocBuffers()
{
    ::operator delete(FrameMemoryBuffer[0]);
    ::operator delete(FrameMemoryBuffer[1]);
    FrameMemoryBuffer[0]=0;FrameMemoryBuffer[1]=0;FrameMemoryBufferSize=0;
    CurrentBufferPos=0;CurrentBufferEnd=0;FrameMallocAllocNum=0;
}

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

int eGetSizeofFrameMallocBuffers(int* pamount_used)
{
    *pamount_used=static_cast<int>(static_cast<unsigned int>(FrameMemoryBufferAmountUsed[0])+static_cast<unsigned int>(FrameMemoryBufferAmountUsed[1]));
    return FrameMemoryBufferSize*2;
}

void eSwapDynamicFrameMemory() {}

void eAddOtherEcstacyTexture(unsigned int name_hash,TextureInfo* tex)
{
    for (unsigned int i=0;i<numOtherTex;++i) if (OtherEcstacyTextures_name_hash[i]==name_hash) return;
    OtherEcstacyTextures_name_hash[numOtherTex]=name_hash;OtherEcstacyTextures[numOtherTex]=tex;++numOtherTex;
}

TextureInfo* eGetOtherEcstacyTexture(unsigned int name_hash)
{
    for (unsigned int i=0;i<numOtherTex;++i) if (OtherEcstacyTextures_name_hash[i]==name_hash) return OtherEcstacyTextures[i];
    return 0;
}

void eRemoveOtherEcstacyTexture(unsigned int name_hash)
{
    unsigned int index=0;
    for (;index<numOtherTex;++index) if (OtherEcstacyTextures_name_hash[index]==name_hash) break;
    if (index==numOtherTex || index==OTHER_TEXTURE_INDEX_NOT_FOUND) return;
    const unsigned int last=numOtherTex-1;
    for (unsigned int i=index;i<last;++i) OtherEcstacyTextures[i]=OtherEcstacyTextures[i+1];
    for (unsigned int i=index;i<last;++i) OtherEcstacyTextures_name_hash[i]=OtherEcstacyTextures_name_hash[i+1];
    numOtherTex=last;
}

bool eIsWidescreen() { return false; }

void AddPolyCount(polyCountEnum type,eModel* model)
{
    eSolid* solid = model->Solid;
    if (solid) {
        ++ModelCounts[type];
        PolyCounts[type]=static_cast<int>(static_cast<unsigned int>(PolyCounts[type]) + solid->NumPolys);
    }
}

void ClearPolyCounts()
{
    for (int i=0;i<NUM_POLY_COUNT_TYPES;++i) { ModelCounts[i]=0;PolyCounts[i]=0; }
}

int GetPolyCount(polyCountEnum type) { return PolyCounts[type]; }

int GetModelCount(polyCountEnum type) { return ModelCounts[type]; }

char* GetPCType(polyCountEnum type) { return PolyCountNames[type]; }

void UpdateTextureAnimations();
void UpdateAllScreenEFX();
unsigned int QueryFlushAccumulationBuffer();
void AccumulationBufferFlushed();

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

extern unsigned int graphicsFrameStatistics[23];

int PcGetRenderCounterMean()
{
    const int count=static_cast<int>(graphicsFrameStatistics[0]);
    if (count > 0)
        return static_cast<int>(graphicsFrameStatistics[2]) / count;
    return 0;
}

void SetupSceneryCullInfo(eView* view,SceneryCullInfo& info,int exclude_flags)
{
    const EVIEWMODE mode=eGetCurrentViewMode();
    const int id=view->ID;
    exclude_flags|=SCENERY_CULL_DEFAULT_EXCLUSION;
    if (id==1 || id==2) exclude_flags|=2;
    if (mode==4 || mode==3) exclude_flags|=1;
    if (id>=18 && id<=23) exclude_flags|=SCENERY_CULL_ENVIRONMENT_MAP;
    if (GRaceStatus::Exists() && static_cast<int>(GRaceStatus::Get().GetPlayMode())==1) exclude_flags|=4;
    if (exclude_flags&SCENERY_CULL_REFLECTION_OR_SECONDARY) exclude_flags|=SCENERY_CULL_SECONDARY_EXCLUSIONS;
    if (exclude_flags&SCENERY_CULL_SECONDARY_VIEW) exclude_flags|=2;
    if (id==3) exclude_flags|=SCENERY_CULL_REAR_VIEW_MIRROR;
    SetupSceneryCullInfoPlat(view,info);
    info.ExcludeFlags=exclude_flags;
}
