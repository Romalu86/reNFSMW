#include "../../Identifiers/AnimationFlags.hpp"
#include "../../frontend/fenginterfaces/FEngInterface.hpp"
#include "../../Main/Event.h"

class ELoadingScreenOff : public Event
{
public:

    struct StaticData : public Event::StaticData
    {
    };
    ELoadingScreenOff();
    virtual ~ELoadingScreenOff();
    virtual const char* GetEventName() const;
};

namespace ICE { struct IceOverlay { unsigned char nOverlay; char* sName; }; }
ICE::IceOverlay gIceOverlays[5]={
    {0,const_cast<char*>("<NONE>")},{1,const_cast<char*>("FLASHERS.fng")},{2,const_cast<char*>("BLACK_FADE_OUT.fng")},
    {3,const_cast<char*>("BUSTED_OVERLAY.fng")},{4,const_cast<char*>("BLACK_BACKGROUND.fng")}
};
static unsigned char gOverlay;
namespace ICE
{
    char* GetOverlayName(unsigned char overlay);
    unsigned char GetRelativeOverlay(unsigned char overlay,int inc);
    void ShowOverlay(unsigned char overlay); void HideOverlay();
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
    if (overlay!=0 && ((gOverlay&CAMERA_OVERLAY_ID_MASK)==0 || (gOverlay&CAMERA_OVERLAY_PENDING_POP)!=0))
    {
        new ELoadingScreenOff();
        gOverlay=overlay;
        cFEng::Get()->PushNoControlPackage(GetOverlayName(overlay),FE_PACKAGE_PRIORITY_SECOND_CLOSEST);
    }
}

void ICE::HideOverlay()
{
    if ((gOverlay&CAMERA_OVERLAY_ID_MASK)!=0)
    {
        if (cFEng::Get()->IsPackagePushed(GetOverlayName(static_cast<unsigned char>(gOverlay&CAMERA_OVERLAY_ID_MASK))))
        {
            cFEng::Get()->PopNoControlPackage(GetOverlayName(static_cast<unsigned char>(gOverlay&CAMERA_OVERLAY_ID_MASK)));
            gOverlay=0;
        }
        else gOverlay|=CAMERA_OVERLAY_PENDING_POP;
    }
}
