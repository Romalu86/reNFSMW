#include "../../../../Identifiers/Menus.hpp"
#include "../../common/FEMenuScreen.hpp"
#include "../career/uiRepSheetRivalStreamer.hpp"
#include "../../../database/VehicleDB.hpp"
#include "../../../fenginterfaces/FEngInterface.hpp"
#include "../../../fenginterfaces/FEngInterfaceFEImages.hpp"
#include "../../../FEPackageManager.hpp"
#include "../FEPkg_GarageMain.hpp"
#include "../../../../../bware/inc/bware.hpp"
bool eIsWidescreen();
char* GetLocalizedString(unsigned int string_label);
unsigned int FEngHashString(const char* fmt,...);

class Showcase : public MenuScreen
{
public:
    Showcase(ScreenConstructorData* sd);~Showcase() ;
    void NotificationMessage(unsigned int msg,FEObject* pObj,unsigned int param1,unsigned int param2) ;
    static const char* FromPackage;
    static unsigned int FromArgs,FromIndex,FromCarHandle,BlackListNumber;
    static int FromFilter;
private:
    FECarRecord* car;FEImage* pTagImg;uiRepSheetRivalStreamer RivalStreamer;
};

const char* Showcase::FromPackage="";
unsigned int Showcase::FromArgs=0;
unsigned int Showcase::FromIndex=0;
unsigned int Showcase::BlackListNumber=0;
int Showcase::FromFilter=-1;

Showcase::Showcase(ScreenConstructorData* sd)
: MenuScreen(sd),RivalStreamer(sd->PackageFilename,false)
{
    if(eIsWidescreen()) {
        const char* package=GetPackageName();cFEng* feng=cFEng::Get();
        unsigned int hash=bStringHash("CURRENT_GEN_WIDESCREEN");
        feng->QueuePackageMessage(hash,package,0);
    }
    car=reinterpret_cast<FECarRecord*>(static_cast<unsigned int>(sd->Arg));
    if(car) {
        unsigned int number=BlackListNumber;
        if(number>0) {
            char text[32];const char* format=GetLocalizedString(FE_TEXT_BLACKLIST_LOWER);
            FEngSNPrintf(text,32,format,number);
            FEPrintf(GetPackageName(),FE_REP_SHEET_RIVAL_TITLE_UINT,"%s",text);
            cFEng::Get()->QueuePackageMessage(FE_KEY_SHOWCASE,GetPackageName(),0);
            FEPrintf(GetPackageName(),FE_KEY_SHOW_CASE_RANK,"%d",BlackListNumber);
            number=BlackListNumber;const char* package=GetPackageName();
            unsigned int hash=FEngHashString("BLACKLIST_RIVAL_%02d_AKA",number);
            FEngSetLanguageHash(package,FE_REP_SHEET_RIVAL_ALIAS_UINT,hash);
            pTagImg=FEngFindImage(GetPackageName(),FE_KEY_RIVAL_TAG);
            RivalStreamer.Init(BlackListNumber,0,pTagImg,0);
        } else {
            FECarRecord* record=car;const char* package=GetPackageName();
            unsigned int hash=record->GetManuLogoHash();
            FEngSetTextureHash(FEngFindImage(package,FE_KEY_QUICK_RACE_LOGO),hash);
            record=car;package=GetPackageName();hash=record->GetLogoHash();
            FEngSetTextureHash(FEngFindImage(package,FE_CUSTOM_CAR_BADGE),hash);
            RivalStreamer.Init(1,0,0,0);
        }
    }
    FEngSetButtonTexture(FEngFindImage(GetPackageName(),FE_KEY_CAMERA_CONTROL),FE_KEY_RIGHT_ANALOG);
    FEngSetButtonTexture(FEngFindImage(GetPackageName(),FE_KEY_LEFT_SHOULDER_BUTTON),FE_KEY_LEFT_SHOULDER_BUTTON);
    FEngSetButtonTexture(FEngFindImage(GetPackageName(),FE_KEY_RIGHT_SHOULDER_BUTTON),FE_KEY_RIGHT_SHOULDER_BUTTON);
}

Showcase::~Showcase() {}

void Showcase::NotificationMessage(unsigned int message,FEObject* pObj,unsigned int param1,unsigned int param2)
{
    if(message==FE_MSG_PAD_ACCEPT||message==FE_KEY_PAD_BACK) {
        unsigned int args=FromArgs;const char* package=FromPackage;
        cFEng::Get()->QueuePackageSwitch(package,static_cast<int>(args),0,false);
        if(BlackListNumber>0) {
            car->Handle=FE_CAR_INVALID_HANDLE;
            static_cast<GarageMainScreen*>(FEngFindScreen("GarageMain.fng"))->DisableCarRendering();
        }
        FromArgs=0;BlackListNumber=0;
    }
}
