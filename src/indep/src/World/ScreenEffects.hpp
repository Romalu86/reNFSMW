#pragma once
class eView;
class ScreenEffectDB;
enum ScreenEffectType { SE_TINT=0,SE_MOTION_BLUR=1,SE_VISUAL_SIG=2,SE_GLARE=3,SE_FE_BLUR=4,SE_NUM_TYPES=5 };
enum ScreenEffectControl { SEC_FRAME=0,SEC_BOOLEAN=1,SEC_FUNCTION=2 };
enum ScreenEffectPalette { EFX_CAMERA_FLASH=0,EFX_TUNNEL=1,EFX_UNIQUE=2,EFX_NUMBER=3 };
struct ScreenEffectInf
{
    ScreenEffectControl Controller;
    unsigned int frameNum,active;
};
struct ScreenEffectDef
{
    float r,g,b,a,intensity,data[14];
    void (*UpdateFnc)(ScreenEffectType,ScreenEffectDB*);
};
struct ScreenEffectPaletteDef
{
    int NumEffects;
    ScreenEffectType SE_type[3];
    ScreenEffectDef SE_Def[3];
    ScreenEffectControl SE_Controller[3];
};
class ScreenEffectDB
{
    eView* MyView;
    ScreenEffectInf SE_inf[5];
    ScreenEffectDef SE_data[5];
    unsigned int numType[5];
    float SE_time;
public:
    ScreenEffectDB();
    void Update(float);
    void AddScreenEffect(ScreenEffectType,float,float,float,float);
    void AddScreenEffect(ScreenEffectType,ScreenEffectDef*,unsigned int,ScreenEffectControl);
    void AddPaletteEffect(ScreenEffectPalette);
    void AddPaletteEffect(ScreenEffectPaletteDef*);
    void RemovePaletteEffect(ScreenEffectPalette);
    void RemovePaletteEffect(ScreenEffectPaletteDef*);
    unsigned int IsActive(ScreenEffectType type) { return SE_inf[type].active; }
    void RemoveScreenEffect(ScreenEffectType type) { SE_inf[type].active=0;numType[type]=0; }
    void SetDATA(ScreenEffectType type,float data,int index) { SE_data[type].data[index]=data; }
    void SetController(ScreenEffectType type,ScreenEffectControl control) { SE_inf[type].Controller=control; }
    ScreenEffectControl GetController(ScreenEffectType type) { return SE_inf[type].Controller; }
    float GetIntensity(ScreenEffectType);
    float GetDATA(ScreenEffectType,int);
    // Original FDR11 00C318A4; actual direct data use in006DE300.
    ScreenEffectDef* GetData(ScreenEffectType type) { return &SE_data[type]; }
    // Native inline006C072A/006C07D2; original named setter.
    void SetMyView(eView* view) { MyView=view; }
};
extern ScreenEffectPaletteDef SE_PaletteFile[3];
void TickSFX();
void UpdateAllScreenEFX();
void FlushAccumulationBuffer();
void AccumulationBufferFlushed();
unsigned int QueryFlushAccumulationBuffer();
void DoTinting(eView*);
void DoTunnelBloom(eView*);
static_assert(sizeof(ScreenEffectInf)==12,"PC ScreenEffectInf");
static_assert(sizeof(ScreenEffectDef)==80,"PC ScreenEffectDef");
static_assert(sizeof(ScreenEffectPaletteDef)==268,"PC ScreenEffectPaletteDef");
static_assert(sizeof(ScreenEffectDB)==488,"PC ScreenEffectDB");
