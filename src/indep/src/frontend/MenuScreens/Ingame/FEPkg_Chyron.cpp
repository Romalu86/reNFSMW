#include "../common/FEMenuScreen.hpp"
#include "../../fenginterfaces/FEngInterface.hpp"
#include "../../FEPackageManager.hpp"
#include "../../database/FEDatabase.hpp"
#include "../../FEngFont.hpp"
#include "../../MemoryCard/MemoryCard.hpp"
#include "../../../feng/FEString.h"
#include "../../../misc/Timer.hpp"
#include "../../../misc/GameFlow.hpp"
#include "../../../Camera/ICE/ICEManager.hpp"
#include "../../../Gameplay/GRaceStatus.h"
#include "../../../Gameplay/GRaceDatabase.h"
#include "../../../../bware/inc/bware.hpp"
#include <cstddef>
static void* ChyronScreenPtr=0;
// Original CPP-local class; no header is introduced. PC has a proven extra
// signed delay-tick word at+2C, registered as a temporary variable name.
class Chyron : public MenuScreen
{
public:
    static char *mTitle,*mArtist,*mAlbum;
    static void* operator new(std::size_t) noexcept;
    static void* operator new(std::size_t,char*);
    static void* operator new(std::size_t,char*,int);
    static void operator delete(void*) noexcept;
    Chyron(ScreenConstructorData*);~Chyron() ;
    void NotificationMessage(unsigned int,FEObject*,unsigned int,unsigned int) ;
    void Start();
    int delayTick_;
};
char* Chyron::mTitle=const_cast<char*>("Uninitialized");
char* Chyron::mArtist=const_cast<char*>("Uninitialized");
char* Chyron::mAlbum=const_cast<char*>("Uninitialized");


Chyron::Chyron(ScreenConstructorData* sd):MenuScreen(sd),delayTick_(0) {}


void InitChyron() { ChyronScreenPtr=bMalloc(static_cast<int>(sizeof(Chyron)),0); }


void CloseChyron() { bFree(ChyronScreenPtr);ChyronScreenPtr=0; }


MenuScreen* CreateChyronScreen(ScreenConstructorData* sd) { return new Chyron(sd); }


void Chyron::NotificationMessage(unsigned int msg ,FEObject* object ,unsigned int param1 ,unsigned int param2 )
{
    if(delayTick_!=0&&delayTick_!=0x7FFFFFFF) {
        if(TheGameFlowManager.IsInFrontend() || static_cast<int>(static_cast<unsigned int>(RealTimer.GetPackedTime())-static_cast<unsigned int>(delayTick_))*0.00025f>=5.0f) Start();
    }
}


void Chyron::Start()
{
    if(delayTick_!=0&&delayTick_!=0x7FFFFFFF) delayTick_=0;
    FEString* title=FEngFindString(GetPackageName(),0xF5387816u);
    FEString* artist=FEngFindString(GetPackageName(),0x11DB9E17u);
    FEString* album=FEngFindString(GetPackageName(),0x48097852u);
    unsigned short widestring[256];
    FEngFont* font=FindFont(title->Handle);bStrCpy(widestring,mTitle);
    float maxString=font->GetTextWidth(reinterpret_cast<const short*>(widestring),title->Flags);
    font=FindFont(artist->Handle);bStrCpy(widestring,mArtist);
    float width=font->GetTextWidth(reinterpret_cast<const short*>(widestring),artist->Flags);
    maxString=maxString>width?maxString:width;
    bStrCpy(widestring,mAlbum);font=FindFont(album->Handle);
    width=font->GetTextWidth(reinterpret_cast<const short*>(widestring),album->Flags);
    maxString=maxString>width?maxString:width;
    unsigned int startScript=maxString<=185.0f?0x57521F29u:(maxString<=250.0f?0x57520493u:0x73D17048u);
    FEPrintf(title,mTitle);FEPrintf(artist,mArtist);FEPrintf(album,mAlbum);
    cFEng::Get()->QueuePackageMessage(startScript,GetPackageName(),0);
    const char* position;
    if(TheGameFlowManager.IsInFrontend()) position="TRAX_POS_2";
    else {
        MemoryCard* card=MemoryCard::GetInstance();bool autoSave=card->IsAutoSaving()||card->AutoSaveRequested();
        GRaceParameters* race=0;
        if(autoSave&&GRaceStatus::Exists()) race=GRaceStatus::Get().GetRaceParameters();
        position=race&&race->GetIsDDayRace()?"TRAX_POS_3":"TRAX_POS_1";
    }
    const char* package=GetPackageName();cFEng* feng=cFEng::Get();unsigned int script=FEHashUpper(position);
    feng->QueuePackageMessage(script,package,0);
    bool frontend=TheGameFlowManager.IsInFrontend();bool widescreen=FEDatabase->GetOptionsSettings()->TheVideoSettings.WideScreen;
    const char* mode=frontend?(widescreen?"WIDESCREEN_MODE":"NORMAL_MODE"):(widescreen?"WIDESCREEN_MODEHUD":"NORMAL_MODEHUD");
    script=FEHashUpper(mode);cFEng::Get()->QueuePackageMessage(script,0,0);
}


void DismissChyron() { if(cFEng::Get()->IsPackagePushed("EA_Trax.fng")) cFEng::Get()->PopNoControlPackage("EA_Trax.fng"); }


void SummonChyron(char* title,char* artist,char* album)
{
    if(TheICEManager.IsEditorOn()) return;
    if(title&&artist&&album) {Chyron::mTitle=title;Chyron::mArtist=artist;Chyron::mAlbum=album;}
    DismissChyron();
    if(!cFEng::Get()->IsPackagePushed("EA_Trax.fng")) cFEng::Get()->PushNoControlPackage("EA_Trax.fng",static_cast<FE_PACKAGE_PRIORITY>(104));
    Chyron* chyron=static_cast<Chyron*>(FEngFindScreen("EA_Trax.fng"));
    if(chyron) chyron->delayTick_=static_cast<int>(RealTimer.GetPackedTime());
}


Chyron::~Chyron() {}


void* Chyron::operator new(std::size_t size ) noexcept { return ChyronScreenPtr; }
void Chyron::operator delete(void*) noexcept {}
