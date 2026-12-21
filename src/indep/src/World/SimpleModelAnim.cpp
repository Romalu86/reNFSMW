#include "../../bware/inc/bware.hpp"
#include "../misc/Timer.hpp"
#include "../ecstasy/Ecstasy.hpp"
#include "../ecstasy/eMath.hpp"
namespace SimpleModelAnim
{
enum SimpleModelAnimType
{
    SIMPLEMODELANIM_ROTATEX=1,SIMPLEMODELANIM_ROTATEY=2,SIMPLEMODELANIM_ROTATEZ=4
};
struct SimpleModelAnimInfo
{
    unsigned int mHash;
    SimpleModelAnimType mRotationType;
    float mRotationSpeed,mRotationAngle,mLastAnimTime;
};
SimpleModelAnimInfo gSimpleSolidHashList[2] = {
    {0,SIMPLEMODELANIM_ROTATEY,50.0f,0.0f,0.0f},
    {0,SIMPLEMODELANIM_ROTATEZ,50.0f,0.0f,0.0f}
};
// PC0073D2C0.
void Init()
{
    gSimpleSolidHashList[0].mHash = bStringHash("XO_WINDMILL_BLADE_1B_JG_00");
    gSimpleSolidHashList[1].mHash = bStringHash("XB_DONUTSIGNB_1B_BK_00");
}
// PC0073D300..0073D319. Original spelling is unproved; this complete
// startup dependency synchronizes both native animation timestamps.
void SynchronizeAnimationTimes()
{
    const float time = WorldTimer.GetSeconds();
    gSimpleSolidHashList[0].mLastAnimTime=time;
    gSimpleSolidHashList[1].mLastAnimTime=time;
}
// PC0073D320. One subtraction per update, not modulo normalization.
void Update()
{
    const float time = WorldTimer.GetSeconds();
    for (int i = 0; i < 2; ++i)
    {
        SimpleModelAnimInfo& animation = gSimpleSolidHashList[i];
        animation.mRotationAngle += (time-animation.mLastAnimTime) * animation.mRotationSpeed;
        animation.mLastAnimTime = time;
        if (animation.mRotationAngle >= 360.0f) animation.mRotationAngle -= 360.0f;
    }
}

// PC0073D3C0..0073D4DE; original own procedure0189785C.
void Animate(eModel* model,eSolid* solid,bMatrix4* local_world)
{
    for (int i=0;i<2;++i)
    {
        SimpleModelAnimInfo& animation=gSimpleSolidHashList[i];
        if (solid->NameHash!=animation.mHash)
            continue;
        bMatrix4* modelMatrix=model->GetPivotMatrix();
        bMatrix4 localInverse;
        PcCopyMatrix4(&localInverse,local_world);
        bInvertMatrix(&localInverse,&localInverse);
        eMulMatrix(modelMatrix,local_world,&localInverse);
        if (animation.mRotationType&SIMPLEMODELANIM_ROTATEX)
        {
            const int degrees=static_cast<int>(static_cast<long long>(
                animation.mRotationAngle*65536.0f));
            eRotateX(modelMatrix,modelMatrix,static_cast<unsigned short>(degrees/360));
        }
        if (animation.mRotationType&SIMPLEMODELANIM_ROTATEY)
        {
            const int degrees=static_cast<int>(static_cast<long long>(
                animation.mRotationAngle*65536.0f));
            eRotateY(modelMatrix,modelMatrix,static_cast<unsigned short>(degrees/360));
        }
        if (animation.mRotationType&SIMPLEMODELANIM_ROTATEZ)
        {
            const int degrees=static_cast<int>(static_cast<long long>(
                animation.mRotationAngle*65536.0f));
            eRotateZ(modelMatrix,modelMatrix,static_cast<unsigned short>(degrees/360));
        }
        eMulMatrix(local_world,modelMatrix,local_world);
    }
}
}

namespace SimpleModelAnim
{
// PC0073D4E0..0073D4FC. Descriptive PC-only name; the original namespace
// and its two-entry gSimpleSolidHashList are independently established.
bool IsAnimatedModel(unsigned int hash)
{ for (unsigned int i = 0; i < 2; ++i) if (gSimpleSolidHashList[i].mHash == hash) return true; return false; }
}
