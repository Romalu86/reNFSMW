#include "../../common/FEMenuScreen.hpp"
#include "../career/uiRepSheetRivalStreamer.hpp"
#include "../../../database/VehicleDB.hpp"
#include "../../../fenginterfaces/FEngInterface.hpp"
#include "../../../fenginterfaces/FEngInterfaceFEImages.hpp"
#include "../../../FEPackageManager.hpp"
#include "../FEPkg_GarageMain.hpp"
#include "../../../../../bware/inc/bware.hpp"
bool eIsWidescreen();
char* GetLocalizedString(unsigned int);
unsigned int FEngHashString(const char*,...);
// Original CPP-local class; identical declaration in CarCustomize.cpp for static data consumers.
class Showcase : public MenuScreen
{
public:
    Showcase(ScreenConstructorData*);~Showcase() ;
    void NotificationMessage(unsigned int,FEObject*,unsigned int,unsigned int) ;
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
            char text[32];const char* format=GetLocalizedString(0x3A64DE21u);
            FEngSNPrintf(text,32,format,number);
            FEPrintf(GetPackageName(),0x242657CEu,"%s",text);
            cFEng::Get()->QueuePackageMessage(0x89D0649Cu,GetPackageName(),0);
            FEPrintf(GetPackageName(),0xB695A891u,"%d",BlackListNumber);
            number=BlackListNumber;const char* package=GetPackageName();
            unsigned int hash=FEngHashString("BLACKLIST_RIVAL_%02d_AKA",number);
            FEngSetLanguageHash(package,0x7AC3D0C9u,hash);
            pTagImg=FEngFindImage(GetPackageName(),0xF5A2A087u);
            RivalStreamer.Init(BlackListNumber,0,pTagImg,0);
        } else {
            FECarRecord* record=car;const char* package=GetPackageName();
            unsigned int hash=record->GetManuLogoHash();
            FEngSetTextureHash(FEngFindImage(package,0x3E01AD1Du),hash);
            record=car;package=GetPackageName();hash=record->GetLogoHash();
            FEngSetTextureHash(FEngFindImage(package,0xB05DD708u),hash);
            RivalStreamer.Init(1,0,0,0);
        }
    }
    FEngSetButtonTexture(FEngFindImage(GetPackageName(),0x66BE0542u),0xFBB0B78Eu);
    FEngSetButtonTexture(FEngFindImage(GetPackageName(),0x5BCu),0x5BCu);
    FEngSetButtonTexture(FEngFindImage(GetPackageName(),0x682u),0x682u);
}


Showcase::~Showcase() {}


void Showcase::NotificationMessage(unsigned int message,FEObject*,unsigned int,unsigned int)
{
    if(message==0x406415E3u||message==0x911AB364u) {
        unsigned int args=FromArgs;const char* package=FromPackage;
        cFEng::Get()->QueuePackageSwitch(package,static_cast<int>(args),0,false);
        if(BlackListNumber>0) {
            car->Handle=0xFFFFFFFFu;
            static_cast<GarageMainScreen*>(FEngFindScreen("GarageMain.fng"))->DisableCarRendering();
        }
        FromArgs=0;BlackListNumber=0;
    }
}
