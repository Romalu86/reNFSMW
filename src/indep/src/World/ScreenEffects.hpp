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
    void Update(float deltatime);
    void AddScreenEffect(ScreenEffectType type,float intensity,float r,float g,float b);
    void AddScreenEffect(ScreenEffectType type,ScreenEffectDef* info,unsigned int lock,ScreenEffectControl controller);
    void AddPaletteEffect(ScreenEffectPalette palette);
    void AddPaletteEffect(ScreenEffectPaletteDef* palette);
    void RemovePaletteEffect(ScreenEffectPalette palette);
    void RemovePaletteEffect(ScreenEffectPaletteDef* palette);
    unsigned int IsActive(ScreenEffectType type) { return SE_inf[type].active; }
    void RemoveScreenEffect(ScreenEffectType type) { SE_inf[type].active=0;numType[type]=0; }
    void SetDATA(ScreenEffectType type,float data,int index) { SE_data[type].data[index]=data; }
    void SetController(ScreenEffectType type,ScreenEffectControl control) { SE_inf[type].Controller=control; }
    ScreenEffectControl GetController(ScreenEffectType type) { return SE_inf[type].Controller; }
    float GetIntensity(ScreenEffectType type);
    float GetDATA(ScreenEffectType screenEffectType,int index);

    ScreenEffectDef* GetData(ScreenEffectType type) { return &SE_data[type]; }

    void SetMyView(eView* view) { MyView=view; }
};
extern ScreenEffectPaletteDef SE_PaletteFile[3];
void TickSFX();
void UpdateAllScreenEFX();
void FlushAccumulationBuffer();
void AccumulationBufferFlushed();
unsigned int QueryFlushAccumulationBuffer();
void DoTinting(eView* view);
void DoTunnelBloom(eView* view);
