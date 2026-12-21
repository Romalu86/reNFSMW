#include "../../frontend/fenginterfaces/FEngInterface.hpp"
#include "../../Main/Event.h"

class ELoadingScreenOff : public Event
{
public:
    // Original nested type record 0x01206BE4.
    struct StaticData : public Event::StaticData
    {
    };
    ELoadingScreenOff();
    virtual ~ELoadingScreenOff();
    virtual const char* GetEventName() const;
};

// Original IceOverlay type00994FAC, globals009B45FC/009B4608.
// Declaration placed in its original consumer; exact type header placement is open.
namespace ICE { struct IceOverlay { unsigned char nOverlay; char* sName; }; }
ICE::IceOverlay gIceOverlays[5]={
    {0,const_cast<char*>("<NONE>")},{1,const_cast<char*>("FLASHERS.fng")},{2,const_cast<char*>("BLACK_FADE_OUT.fng")},
    {3,const_cast<char*>("BUSTED_OVERLAY.fng")},{4,const_cast<char*>("BLACK_BACKGROUND.fng")}
};
static unsigned char gOverlay;
namespace ICE
{
    char* GetOverlayName(unsigned char);
    unsigned char GetRelativeOverlay(unsigned char,int);
    void ShowOverlay(unsigned char); void HideOverlay();
}


static int GetOverlayIndex(unsigned char overlay)
{
    int index = 0;
    for (int i = 0; i < 5; ++i) {
        if (overlay == gIceOverlays[i].nOverlay) {
            index = i;
            break;
        }
    }
    return index;
}


char* ICE::GetOverlayName(unsigned char overlay)
{
    return gIceOverlays[GetOverlayIndex(overlay)].sName;
}


unsigned char ICE::GetRelativeOverlay(unsigned char overlay,int increment)
{
    int index=GetOverlayIndex(overlay)+increment;
    if (index<0) index+=((-1-index)/5+1)*5;
    return gIceOverlays[index%5].nOverlay;
}


void ICE::ShowOverlay(unsigned char overlay)
{
    if (overlay!=0 && ((gOverlay&0x7f)==0 || (gOverlay&0x80)!=0))
    {
        new ELoadingScreenOff();
        gOverlay=overlay;
        cFEng::Get()->PushNoControlPackage(GetOverlayName(overlay),FE_PACKAGE_PRIORITY_SECOND_CLOSEST);
    }
}


void ICE::HideOverlay()
{
    if ((gOverlay&0x7f)!=0)
    {
        if (cFEng::Get()->IsPackagePushed(GetOverlayName(static_cast<unsigned char>(gOverlay&0x7f))))
        {
            cFEng::Get()->PopNoControlPackage(GetOverlayName(static_cast<unsigned char>(gOverlay&0x7f)));
            gOverlay=0;
        }
        else gOverlay|=0x80;
    }
}
