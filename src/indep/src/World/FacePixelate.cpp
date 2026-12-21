#include "FacePixelate.hpp"
#include "../ecstasy/Ecstasy.hpp"
#include "../misc/GameFlow.hpp"
#include <cstring>

bool FacePixelation::mPixelationOn=false;
float FacePixelation::mWidth=16.0f;
float FacePixelation::mHeight=16.0f;
bVector3 FacePixelation::mWorldPos;

// PC0073D040: all three components are read before any write; the fourth
// bVector3 storage word is untouched. Original snapshot local names are unknown.
void FacePixelation::SetLocation(bVector3& worldPos)
{
    long double pc_y=worldPos.y;
    long double pc_z=worldPos.z;
    unsigned int pc_x_bits;
    std::memcpy(&pc_x_bits,&worldPos.x,sizeof(pc_x_bits));
    std::memcpy(&mWorldPos.x,&pc_x_bits,sizeof(pc_x_bits));
    mWorldPos.y=static_cast<float>(pc_y);
    mWorldPos.z=static_cast<float>(pc_z);
}

// PC0073D060: retain output order, including intervening reads.
void FacePixelation::GetData(float* x,float* y,float* width,float* height)
{
    *x=mScreenX;
    *y=mScreenY;
    *width=mWidth;
    *height=mHeight;
}

// PC0073D090, allocated as12 bytes by epInitViews.
FacePixelation::FacePixelation(eView* view)
{
    MyView=view;
    mScreenX=0.0f;
    mScreenY=0.0f;
}

// PC0073D0C0: PC coordinates are rescaled to640x480 after projection.
void FacePixelation::Render()
{
    if (!TheGameFlowManager.IsInGame() || !mPixelationOn) return;
    __declspec(align(16)) bVector3 FaceScreenPosition;
    MyView->GetScreenPosition(&FaceScreenPosition,&mWorldPos);
    FaceScreenPosition.x=static_cast<float>(
        (640.0f/static_cast<float>(eGetScreenWidth()))*FaceScreenPosition.x);
    int pc_screen_height=eGetScreenHeight();
    mScreenX=FaceScreenPosition.x;
    mScreenY=static_cast<float>(
        (480.0f/static_cast<float>(pc_screen_height))*FaceScreenPosition.y);
}
