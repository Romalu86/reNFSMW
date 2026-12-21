#include "PhotoFinish.hpp"
#include <cstring>
#include <cstdint>
#include "../../../world/TrackStreamer.hpp"
#include "../../../ecstasy/Texture.hpp"
#include "../../fenginterfaces/FEngInterface.hpp"
#include "../../fenginterfaces/FEngInterfaceFEObjects.hpp"
#include "../../fenginterfaces/FEngInterfaceFEImages.hpp"
#include "../../../Gameplay/GRaceStatus.h"
#include "../../../camera/CameraAI.hpp"
#include "../../../Camera/ICE/ICEManager.hpp"
#include "../../../eaxsound/EAXSound.hpp"
void SetSoundControlState(bool,eSNDCTLSTATE,char*);
#include "../../../Main/Event.h"
#include "../../../../bware/inc/bware.hpp"
bool photoFinishRestartSelected_=false;
#pragma bss_seg(".bss$223")
bool photoFinishActive_;
#pragma bss_seg(MW_ZERO_SECTION)
#pragma bss_seg(".bss$220")
float PhotoFinishScreen::mSpeedtrapSpeed;
#pragma bss_seg(MW_ZERO_SECTION)
// PC-only result value written by FE_ShowSpeedTrapScreen; native zero-filled
// global storage. Its descriptive identifier is recorded separately.
#pragma bss_seg(".bss$221")
float photoFinishBounty_;
#pragma bss_seg(MW_ZERO_SECTION)

// PC 0058E7C0; MenuScreen44, named16-byte tail and streamer312 give372.
MenuScreen* PhotoFinishScreen::Create(ScreenConstructorData* sd)
{
    return ::new ("PhotoFinishScreen", 0) PhotoFinishScreen(sd);
}

class EMomentStrm : public Event
{
public:
    // Original nested type record 0x01208D38.
    struct StaticData : public Event::StaticData
    {
        const char* fAttribStrm;
        unsigned int fAttribKey;
    };
    EMomentStrm(UMath::Vector4 pPosition, UMath::Vector4 pVector, UMath::Vector4 pVelocity, unsigned int phSimable, const char* pAttribStrm, unsigned int pAttribKey);
    virtual ~EMomentStrm();
    virtual const char* GetEventName() const;
private:
    UMath::Vector4 fPosition;
    UMath::Vector4 fVector;
    UMath::Vector4 fVelocity;
    unsigned int fhSimable;
    const char* fAttribStrm;
    unsigned int fAttribKey;
};



class ESndGameState : public Event
{
public:
    // Original nested type record 0x011FF0D8.
    struct StaticData : public Event::StaticData
    {
        int fState;
        bool fTurningOn;
    };
    ESndGameState(int pState, bool pTurningOn);
    virtual ~ESndGameState();
    virtual const char* GetEventName() const;
private:
    int fState;
    bool fTurningOn;
};

SillyTextureStreamerManager::SillyTextureStreamerManager(const char* pack)
{
    bStrNCpy(BundleFileName,pack,256);
    std::memset(LoadInfos,0,sizeof(LoadInfos));
    mCurrentLoadingIndex=-1;mCurrentlyLoading=true;poolSpaceReady_=false;
    TheTrackStreamer.DisableZoneSwitching();
    TheTrackStreamer.MakeSpaceInPool(0x300000,MakeSpaceInPoolCallbackBridge,static_cast<int>(reinterpret_cast<std::uintptr_t>(this)));
}

SillyTextureStreamerManager::~SillyTextureStreamerManager()
{
    if(!poolSpaceReady_) TheTrackStreamer.WaitForCurrentLoadingToComplete();
    eWaitForStreamingTexturePackLoading(0);
    for(int i=0;i<4;++i)
    {
        if (LoadInfos[i].LoadingTexture)
        {
            unsigned int hash=LoadInfos[i].LoadingTexture;
            eUnloadStreamingTexture(&hash,1);
        }
    }
    eUnloadStreamingTexturePack(BundleFileName);
    TheTrackStreamer.EnableZoneSwitching();
}

void SillyTextureStreamerManager::MakeSpaceInPoolCallback()
{
    poolSpaceReady_=true;
    eLoadStreamingTexturePack(BundleFileName,LoadCallbackBridge,static_cast<unsigned int>(reinterpret_cast<std::uintptr_t>(this)),0);
}

void SillyTextureStreamerManager::LoadCallback()
{
    int index=mCurrentLoadingIndex;mCurrentlyLoading=false;
    if(index>=0)
    {
        FEngSetTextureHash(LoadInfos[index].LoadIntoImage,LoadInfos[index].LoadingTexture);
        FEngSetVisible(LoadInfos[index].LoadIntoImage);
        LoadInfos[index].IsLoaded=true;mCurrentLoadingIndex=-1;
    }
    for(int i=0;i<4;++i)
    {
        if(LoadInfos[i].LoadingTexture && !LoadInfos[i].IsLoaded)
        {
            mCurrentlyLoading=true;mCurrentLoadingIndex=i;
            unsigned int hash=LoadInfos[i].LoadingTexture;
            eLoadStreamingTexture(&hash,1,LoadCallbackBridge,static_cast<unsigned int>(reinterpret_cast<std::uintptr_t>(this)),7);return;
        }
    }
    cFEng::Get()->MakeLoadedPackagesDirty();
}

void SillyTextureStreamerManager::Load(unsigned int hash,FEImage* image)
{
    for(int i=0;i<4;++i)
    {
        if(LoadInfos[i].LoadingTexture==0)
        {
            LoadInfos[i].LoadingTexture=hash;LoadInfos[i].LoadIntoImage=image;
            FEngSetInvisible(image);
            if(!mCurrentlyLoading) LoadCallback();
            return;
        }
    }
}

void SillyTextureStreamerManager::Unload(unsigned int hash)
{
    for(int i=0;i<4;++i)
    {
        if(LoadInfos[i].LoadingTexture==hash)
        {
            unsigned int texture=LoadInfos[i].LoadingTexture;eUnloadStreamingTexture(&texture,1);
            LoadInfos[i].LoadingTexture=0;LoadInfos[i].IsLoaded=false;
        }
    }
}

void SillyTextureStreamerManager::UnloadAll()
{
    for(int i=0;i<4;++i)
    {
        if(LoadInfos[i].IsLoaded)
        {
            unsigned int hash=LoadInfos[i].LoadingTexture;eUnloadStreamingTexture(&hash,1);
            LoadInfos[i].LoadingTexture=0;LoadInfos[i].IsLoaded=false;
        }
    }
}

PhotoFinishScreen::PhotoFinishScreen(ScreenConstructorData* sd) : MenuScreen(sd),fResultType(static_cast<FERESULTTYPE>(sd->Arg)),mPhotoHash(0),StreamTex("GLOBAL\\HUDTEXTURESPHOTOFINISH.BIN")
{
    if(fResultType==FERESULTTYPE_RACE)
    {
        bool boss=GRaceStatus::Get().GetRaceParameters()->GetIsBossRace();
        bool career=static_cast<int>(GRaceStatus::Get().GetRaceContext())==2;
        if(career && boss) mPhotoHash=bStringHash("PHOTOFINISH_RIVAL");
        else mPhotoHash=bStringHash(GRaceStatus::Get().GetRaceParameters()->GetPhotoFinishTexture());
        FEImage* image=FEngFindImage(GetPackageName(),0x286A9CD4);
        StreamTex.Load(mPhotoHash,image);
    }
    mSlowdownTimer=RealTimer;
    CameraAI::StartCinematicSlowdown(static_cast<EVIEW_ID>(1),0.75f);
    SetSoundControlState(true,static_cast<eSNDCTLSTATE>(15),const_cast<char*>("CinemSlow"));
    new EMomentStrm(UMath::Vector4::kZero,UMath::Vector4::kZero,UMath::Vector4::kZero,0,0,0x9FE1EE17);
}

#pragma inline_depth(0)
PhotoFinishScreen::~PhotoFinishScreen()
{
    StreamTex.UnloadAll();
    if(photoFinishRestartSelected_) { photoFinishRestartSelected_=false;new ERestartRace(); }
    TheICEManager.SetGenericCameraToPlay("","");
    new ESndGameState(7,false);
    SetSoundControlState(false,static_cast<eSNDCTLSTATE>(1),const_cast<char*>("PhotoFin"));
    photoFinishActive_=false;
}
#pragma inline_depth()


#include "../../database/FEDatabase.hpp"
#include "../../MemoryCard/MemoryCard.hpp"
#include "../Memcard/uiMemcardInterface.hpp"
#include "../../hud/FEPkg_Hud.hpp"
#include "../../../Gameplay/GRaceDatabase.h"
#include "../../../interfaces/simables/ISimable.h"
#include "../../../Generated/Messages/MFlowReadyForOutro.h"
#include "../../../Generated/Messages/MMiscSound.h"
#include <cstdarg>
void SoundPause(bool,eSNDPAUSE_REASON);
char* GetLocalizedString(unsigned int);
enum eDialogTitle { dialog_none=0,dialog_alert=1,dialog_info=2,dialog_confirmation=3 };
enum eDialogFirstButtons { first_dialog_button1=0,first_dialog_button2=1,first_dialog_button3=2 };
struct feDialogConfig;
class feDialogScreen;
class DialogInterface {
private:
    static int ShowMessage(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,const char* fmt,va_list arg_list);
    static int ShowOk(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,const char* fmt,va_list arg_list);
    static int ShowOkCancel(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,const char* fmt,va_list arg_list);
    static int ShowOneButton(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button_text_hash,unsigned int button_pressed_message,unsigned int cancel_message,bool dismissable,const char* fmt,va_list arg_list);
    static int ShowTwoButtons(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button1_text_hash,unsigned int button2_text_hash,unsigned int button1_pressed_message,unsigned int button2_pressed_message,unsigned int cancel_message,bool dismissable,eDialogFirstButtons first_button,const char* fmt,va_list arg_list);
    static int ShowThreeButtons(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button1_text_hash,unsigned int button2_text_hash,unsigned int button3_text_hash,unsigned int button1_pressed_message,unsigned int button2_pressed_message,unsigned int button3_pressed_message,unsigned int cancel_message,eDialogFirstButtons first_button,const char* fmt,va_list arg_list);
public:
    static int ShowMessage(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,const char* fmt,...);
    static int ShowMessage(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int message_hash,...);
    static int ShowOk(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,const char* fmt,...);
    static int ShowOk(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int message_hash,...);
    static int ShowOkCancel(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,const char* fmt,...);
    static int ShowOkCancel(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int message_hash,...);
    static int ShowOneButton(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button_text_hash,unsigned int button_pressed_message,unsigned int cancel_message,const char* fmt,...);
    static int ShowOneButton(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button_text_hash,unsigned int button_pressed_message,unsigned int cancel_message,unsigned int blurb_fmt,...);
    static int ShowOneButton(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button_text_hash,unsigned int button_pressed_message,const char* fmt,...);
    static int ShowOneButton(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button_text_hash,unsigned int button_pressed_message,unsigned int blurb_fmt,...);
    static int ShowTwoButtons(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button1_text_hash,unsigned int button2_text_hash,unsigned int button1_pressed_message,unsigned int button2_pressed_message,unsigned int cancel_message,eDialogFirstButtons first_button,const char* fmt,...);
    static int ShowTwoButtons(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button1_text_hash,unsigned int button2_text_hash,unsigned int button1_pressed_message,unsigned int button2_pressed_message,unsigned int cancel_message,eDialogFirstButtons first_button,unsigned int blurb_fmt,...);
    static int ShowTwoButtons(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button1_text_hash,unsigned int button2_text_hash,unsigned int button1_pressed_message,unsigned int button2_pressed_message,eDialogFirstButtons first_button,const char* fmt,...);
    static int ShowTwoButtons(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button1_text_hash,unsigned int button2_text_hash,unsigned int button1_pressed_message,unsigned int button2_pressed_message,eDialogFirstButtons first_button,unsigned int blurb_fmt,...);
    static int ShowThreeButtons(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button1_text_hash,unsigned int button2_text_hash,unsigned int button3_text_hash,unsigned int button1_pressed_message,unsigned int button2_pressed_message,unsigned int button3_pressed_message,unsigned int cancel_message,eDialogFirstButtons first_button,const char* fmt,...);
    static int ShowThreeButtons(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button1_text_hash,unsigned int button2_text_hash,unsigned int button3_text_hash,unsigned int button1_pressed_message,unsigned int button2_pressed_message,unsigned int button3_pressed_message,unsigned int cancel_message,eDialogFirstButtons first_button,unsigned int blurb_fmt,...);
    static int ShowDialog(feDialogConfig* conf);
    static void DismissDialog(int handle); static feDialogScreen* FindDialogBox(int handle);
    static bool SetButtonText(int ButtonNum,const char* pText,bool bTextIsUTF8);
    static void SetBlurbIsUTF8(); static void SetDismissedByAnotherDialogMsg(unsigned int Msg);
};

void PhotoFinishScreen::NotificationMessage(unsigned int message,FEObject*,unsigned int,unsigned int)
{
    switch (message)
    {
    case 0xC519BFC3u:
        if (fResultType!=FERESULTTYPE_SPEEDTRAP)
        {
            cFEng::Get()->QueuePackageMessage(bStringHash("PAD_BUTTON4_CB"),GetPackageName(),0);
            if (!cFEng::Get()->IsPackagePushed("InGameBackground.fng"))
                cFEng::Get()->QueuePackagePush("InGameBackground.fng",0,0,false);
            new EShowResults(fResultType,false);
        }
        return;
    case 0x406415E3u:
        if (fResultType==FERESULTTYPE_SPEEDTRAP)
        {
            new EUnPause();
            new EAutoSave();
            MFlowReadyForOutro().Post(UCrc32(0x20D60DBFu));
            SoundPause(false,eSNDPAUSE_PHOTOFINISH);
            SetSoundControlState(false,SNDSTATE_MINILOAD,const_cast<char*>("PhotoFinish"));
            return;
        }
        if (FEngIsScriptSet(GetPackageName(),0x286A9CD4u,0x0016A259u) ||
            FEngIsScriptRunning(GetPackageName(),0x286A9CD4u,0x5079C8F8u)) return;
        if (GRaceStatus::Exists() && static_cast<int>(GRaceStatus::Get().GetRaceContext())==2)
        {
            if (GRaceStatus::Get().GetRaceParameters()->GetIsBossRace())
            {
                const int binNumber=FEDatabase->GetCareerSettings()->CurrentBin;
                GRaceBin* bin=GRaceDatabase::Get().GetBinNumber(binNumber);
                unsigned int unfinished=0;
                for (unsigned int race=0;race<bin->GetBossRaceCount();++race)
                    if (!GRaceDatabase::Get().CheckRaceScoreFlags(bin->GetBossRaceHash(race),GRaceDatabase::kCompleted_ContextCareer))
                        ++unfinished;
                new EFadeScreenOn(false);
                if (binNumber!=1 && unfinished==0)
                    new EQuitToFE(static_cast<eGarageType>(2),"SafeHouseRivalChallenge.fng");
                else if (binNumber==1 && unfinished==1)
                {
                    cFEng::Get()->QueuePackagePop(1);
                    MFlowReadyForOutro().Post(UCrc32(0x20D60DBFu));
                }
                else
                {
                    cFEng::Get()->QueuePackagePop(1);
                    new ERaceSheetOn(2);
                }
            }
            else
            {
                new EUnPause();
                MFlowReadyForOutro().Post(UCrc32(0x20D60DBFu));
            }
        }
        else if ((FEDatabase->GetGameMode()&2u) && MemoryCard::GetInstance()->ShouldDoAutoSave(false))
            MemcardEnter(0,0,0x100B1u,0,0,0,0);
        else new EQuitToFE(static_cast<eGarageType>(1),0);
        return;
    case 0xC519BFC4u:
        if (fResultType!=FERESULTTYPE_SPEEDTRAP)
            DialogInterface::ShowTwoButtons(GetPackageName(),"InGameDialog.fng",dialog_alert,
                0x417B2601u,0x1A294DADu,0xE1A57D51u,0xB4623F67u,0xB4623F67u,
                first_dialog_button2,0x4D3399A8u);
        return;
    case 0xE1A57D51u:
        cFEng::Get()->QueuePackageMessage(bStringHash("PAD_BUTTON5_CB"),GetPackageName(),0);
        photoFinishRestartSelected_=true;
        new EUnPause();
        return;
    case 0xC98356BAu:
    {
        const Timer now=RealTimer;
        if (mSlowdownTimer.IsSet() && (now-mSlowdownTimer).GetSeconds()>=0.75f)
        {
            mSlowdownTimer.UnSet();
            mIceCamTimer=RealTimer;
            HideEverySingleHud();
            FEManager::RequestPauseSimulation(GetPackageName());
            TheICEManager.SetUseRealTime(true);
            const char* track;
            if (fResultType==FERESULTTYPE_PURSUIT) track="DefaultFinish";
            else if (fResultType==FERESULTTYPE_SPEEDTRAP) track="DefaultSpeed";
            else track=GRaceStatus::Get().GetRaceParameters()->GetPhotoFinishCamera();
            new ECinematicMoment("Cinematics",track,0.0f);
            return;
        }
        if (!mIceCamTimer.IsSet() || (now-mIceCamTimer).GetSeconds()<0.75f) return;
        mIceCamTimer.UnSet();
        if (!FEngIsScriptSet(GetPackageName(),0x47FF4E7Cu,0x0013C37Bu))
            FEngSetScript(GetPackageName(),0x47FF4E7Cu,0x0013C37Bu,true);
        if (fResultType==FERESULTTYPE_SPEEDTRAP)
        {
            if (!FEngIsScriptSet(GetPackageName(),0x857FB472u,0x5079C8F8u))
                FEngSetScript(GetPackageName(),0x857FB472u,0x5079C8F8u,true);
            FEngSetScript(GetPackageName(),bStringHash("SPEEDTRAP_GROUP"),0x5079C8F8u,true);
            cFEng::Get()->QueuePackageMessage(bStringHash("SPEEDTRAP"),GetPackageName(),0);
        }
        else
        {
            const char* group;
            if (static_cast<unsigned int>(mPhotoHash)==bStringHash("PHOTOFINISH_TOOBOOTH")) group="TOLL_BOOTH_GROUP";
            else if (static_cast<unsigned int>(mPhotoHash)==bStringHash("PHOTOFINISH_RIVAL")) group="RIVAL_GROUP";
            else group="SPRINT_GROUP";
            FEngSetScript(GetPackageName(),bStringHash(group),0x5079C8F8u,true);
            if (!FEngIsScriptSet(GetPackageName(),0x286A9CD4u,0x5079C8F8u))
                FEngSetScript(GetPackageName(),0x286A9CD4u,0x5079C8F8u,true);
        }
        Setup();
        TheICEManager.SetUseRealTime(false);
        MMiscSound(2).Send(UCrc32(stringhash32("Snd")));
        new ESndGameState(7,true);
        SoundPause(true,eSNDPAUSE_PHOTOFINISH);
        SetSoundControlState(false,static_cast<eSNDCTLSTATE>(15),const_cast<char*>("CinemSlow"));
        SetSoundControlState(true,SNDSTATE_PAUSE,const_cast<char*>("PhotoFinish"));
        return;
    }
    default:
        return;
    }
}

void PhotoFinishScreen::Setup()
{
    const volatile float milesPerHourPerMeterPerSecond = 2.236989974975586f;
    FEManager::Get()->AllowControllerError(true);
    const unsigned int speedUnit=FEDatabase->GetGameplaySettings()->SpeedoUnits==1 ? 0x8569A25Fu : 0x8569AB44u;
    if (fResultType==FERESULTTYPE_SPEEDTRAP)
    {
        const double speed=static_cast<double>(mSpeedtrapSpeed)*
            (speedUnit==0x8569A25Fu ? 3.5999999046325684f : 2.236989974975586f);
        FEPrintf(GetPackageName(),bStringHash("SPEEDTRAP_SPEED"),"%$0.0f %s",speed,GetLocalizedString(speedUnit));
        FEPrintf(GetPackageName(),bStringHash("BOUNTY_TEXT"),GetLocalizedString(0x060C058Au),
            static_cast<int>(static_cast<long long>(photoFinishBounty_)));
    }
    else
    {
        GRacerInfo& racer=GRaceStatus::Get().GetRacerInfo(0);
        for (int index=0;index<GRaceStatus::Get().GetRacerCount();++index)
        {
            racer=GRaceStatus::Get().GetRacerInfo(index);
            if (racer.GetSimable()->IsPlayer()) break;
        }
        const float cash=GRaceStatus::Get().GetRaceParameters()->GetCashValue();
        float speed=racer.GetTopSpeed()*2.236989974975586f;
        float points=racer.GetPointTotal();
        if (FEDatabase->GetGameplaySettings()->SpeedoUnits==1)
            speed*=1.6093100309371948f;
        else points=static_cast<float>(static_cast<double>(points)*0.2777799963951111f*milesPerHourPerMeterPerSecond);
        char remaining[32];
        char elapsed[32];
        Timer remainingTime(GRaceStatus::Get().GetRaceTimeRemaining());
        remainingTime.PrintToString(remaining,0);
        Timer elapsedTime(racer.GetRaceTime());
        elapsedTime.PrintToString(elapsed,0);
        char summary[64];
        const char* units=GetLocalizedString(speedUnit);
        bSNPrintf(summary,64,"%s %s %$0.0f %s",elapsed,GetLocalizedString(0x00000474u),
            static_cast<double>(speed),units);
        unsigned int reward;
        if (FEngIsScriptSet(GetPackageName(),bStringHash("TOLL_BOOTH_GROUP"),0x5079C8F8u))
        {
            FEPrintf(GetPackageName(),0x8BB39726u,"%$0.0f %s",static_cast<double>(speed),GetLocalizedString(speedUnit));
            FEPrintf(GetPackageName(),0x424BB244u,"%s",elapsed);
            FEPrintf(GetPackageName(),0x8A7F929Cu,"+%s",remaining);
            reward=0x42423E94u;
        }
        else if (FEngIsScriptSet(GetPackageName(),bStringHash("RIVAL_GROUP"),0x5079C8F8u))
        {
            GRaceParameters* race=GRaceStatus::Get().GetRaceParameters();
            if (race && static_cast<int>(race->GetRaceType())==5)
            {
                const char* pointUnits=GetLocalizedString(speedUnit);
                const char* label=GetLocalizedString(0x7F54569Du);
                FEPrintf(GetPackageName(),0x37BEA03Bu,"%s: %$0.0f %s",label,static_cast<double>(points),pointUnits);
            }
            else FEPrintf(GetPackageName(),0x37BEA03Bu,"%s",summary);
            reward=0x9F4DF5BBu;
        }
        else
        {
            GRaceParameters* race=GRaceStatus::Get().GetRaceParameters();
            if (race && static_cast<int>(race->GetRaceType())==5)
            {
                const char* pointUnits=GetLocalizedString(speedUnit);
                const char* label=GetLocalizedString(0x7F54569Du);
                FEPrintf(GetPackageName(),0xAB6AAFDDu,"%s: %$0.0f %s",label,static_cast<double>(points),pointUnits);
            }
            else FEPrintf(GetPackageName(),0xAB6AAFDDu,"%s",summary);
            reward=0x3D1773DDu;
        }
        if (cash>0.0f && static_cast<int>(GRaceStatus::Get().GetRaceContext())!=0)
            FEPrintf(GetPackageName(),reward,"%s: %$0.0f",GetLocalizedString(0xB7F2B3C8u),static_cast<double>(cash));
        else FEngSetInvisible(FEngFindObject(GetPackageName(),reward));
    }
    GRaceParameters* race=GRaceStatus::Get().GetRaceParameters();
    if (race && race->GetEventHash()==Attrib::StringHash32("19.8.31"))
    {
        DialogInterface::ShowOneButton(GetPackageName(),"",dialog_alert,0x417B2601u,0x1FAB5998u,0x4C54B7EAu);
        FEDatabase->GetCareerSettings()->SpecialFlags|=0x2000u;
    }
}
