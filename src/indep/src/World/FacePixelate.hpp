#pragma once
#include "../../bware/inc/bMath.hpp"

class eView;

// Original FacePixelation declaration, FDR30 raw0189476C; PC object size12.
class FacePixelation
{
public:
    FacePixelation(eView* view);
    ~FacePixelation();
    void GetData(float* x,float* y,float* width,float* height);
    void Update(float x,float y)
    {
        mScreenX=x;
        mScreenY=y;
    }
    void Render();
    // Original FDR11 00C72C38; native inline006DF65F reads this static flag.
    bool IsEnabled() { return mPixelationOn; }
    static void SetLocation(bVector3& worldPos);
private:
    // The full native screen renderer reads this same original static byte.
    // Preserve its narrow access relation; original friend syntax is unproved.
    friend void RenderFacePixelation(eView*,bool);
    friend class ENISPixelate;
    friend class NISActivity;
    eView* MyView;
    float mScreenX;
    float mScreenY;
    static bool mPixelationOn;
    static float mWidth;
    static float mHeight;
    static bVector3 mWorldPos;
};
