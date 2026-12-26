#pragma once
#include "../../bware/inc/bMath.hpp"

class eView;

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

    bool IsEnabled() { return mPixelationOn; }
    static void SetLocation(bVector3& worldPos);
private:

    friend void RenderFacePixelation(eView* view,bool enabled);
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
