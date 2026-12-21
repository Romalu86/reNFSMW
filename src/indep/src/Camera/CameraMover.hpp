#pragma once
#include "Camera.hpp"
#include <cmath>
#include <cstddef>
#include "../Generated/AttribSys/Classes/ecar.h"
#include "../Generated/AttribSys/Classes/camerainfo.h"
#include "../misc/Point.hpp"
#include "../world/WCollisionMgr.h"
#include "../World/WWorldPos.h"
#include "../Sim/SimSurface.h"
#include "../../bware/inc/bList.hpp"
class eView;
class WCollider;
// Original enum: FDR4 0090A4A8.
enum CameraMoverTypes
{
    CM_NONE_TYPE=0,CM_DRIVE_CUBIC=1,CM_DEBUG_WORLD=2,CM_ROAD_EDITOR=3,
    CM_ORBIT_CAR=4,CM_REAR_VIEW_MIRROR=5,CM_TRACK_CAR=6,CM_TRACK_COP=7,
    CM_MAX=8,CM_SELECT_CAR=9,CM_STILL=10,CM_ZONE_FREEZE=11,CM_ZONE_PREVIEW=12,
    CM_AUTO_PILOT=13,CM_ICE=14,CM_ANIMATION_CONTROLLER=15,CM_COP_VIEW=16,
    CM_ANIMATION_ENTITY=17,CM_SHOWCASE=18
};
// Original POV fields: FDR0 00708AC4; pad4 is the original float[2]
// (type4409=ar1;0;1;14), not an invented padding member.
struct POV
{
    short Type;
    unsigned short Angle;
    float Lag,Height,LatOffset;
    unsigned short Fov;
    float Stiffness;
    short AllowTilting;
    float pad4[2];
};
static_assert(sizeof(POV)==36 && offsetof(POV,pad4)==28,"Original POV record");
// Complete named CameraAnchor storage. Native ctor4716A0 and destructor46A660
// place mPOV+C8, ecar+EC and camerainfo+100; original allocation120, alignment16.
class CameraAnchor
{
public:
    CameraAnchor(int);
    ~CameraAnchor();
    void Update(float,const bMatrix4&,const bVector3&,const bVector3&);
    unsigned int GetWorldID() const; void SetWorldID(unsigned int);
    void SetModel(int);
    void SetZoom(float);
    POV* GetPov(int);
    short GetPOVType();
    float GetCollisionDamping() const; void SetCollisionDamping(float);
    float GetDrift() const; void SetDrift(float);
    float GetGroundCollision() const; void SetGroundCollision(float);
    float GetObjectCollision() const; void SetObjectCollision(float);
    void SetDimension(const bVector3&);
    bVector3* GetVelocity(); float GetVelocityMagnitude();
    bVector3* GetUpVector(); bVector3* GetLeftVector(); bVector3* GetForwardVector();
    bVector3* GetGeometryPosition(); bVector3* GetAcceleration(); bMatrix4* GetGeometryOrientation();
    bool IsUpsideDown();
    void SetSurface(const SimSurface&);
    float GetTopSpeed() const; void SetTopSpeed(float);
    bool IsNosEngaged() const; void SetNosEngaged(bool);
    bool IsBrakeEngaged() const; void SetBrakeEngaged(bool);
    bool IsDragRace() const; void SetDragRace(bool);
    bool IsOverRev() const; void SetOverRev(bool);
    bool IsTouchingGround(); void SetTouchingGround(bool);
    bool IsVehicleDestroyed(); void SetVehicleDestroyed(bool);
    bool IsGearChanging(); void SetGearChanging(bool);
    bool IsCloseToRoadBlock(); void SetCloseToRoadBlock(bool);
private:
    void ApplyCameraInfo(unsigned int index,float zoom);
    bVector3 mVelocity;
    float mVelMag,mTopSpeed;
    __declspec(align(16)) bVector3 mGeomPos;
    bVector3 mDimension,mAccel;
    bMatrix4 mGeomRot;
    int mModel;
    unsigned int mWorldID;
    SimSurface mSurface;
    float mCollisionDamping,mDrift,mGroundCollision,mObjectCollision;
    bool mIsNosEngaged,mIsBrakeEngaged,mIsDragRace,mIsOverRev,mIsTouchingGround;
    bool mIsVehicleDestroyed,mIsGearChanging,mIsCloseToRoadBlock;
    float mZoom;
    POV mPOV;
    Attrib::Gen::ecar mModelAttributes;
    Attrib::Gen::camerainfo mCameraInfoAttributes;
    friend struct CameraAnchorLayout;
    friend class CameraMover;
};
struct CameraAnchorLayout
{
    static_assert(offsetof(CameraAnchor,mPOV)==0xC8,"Native POV receiver");
    static_assert(offsetof(CameraAnchor,mModelAttributes)==0xEC,"Native ecar lifetime");
    static_assert(offsetof(CameraAnchor,mCameraInfoAttributes)==0x100,"Native camera attributes lifetime");
    static_assert(sizeof(CameraAnchor)==0x120,"Native complete anchor allocation");
};
inline short CameraAnchor::GetPOVType() { return mPOV.Type; }

// PC named data layout: mCollider+24, mWPos+28 (0x3C), clearance/adjust
// fields+64/+68/+6C, vSavedForward+70, overall native128 bytes. The PC-only
// bool slot+40 precedes GetTarget+44; its descriptive name is journaled.
class CameraMover : public bTNode<CameraMover>, public WCollisionMgr::ICollisionHandler
{
public:
    CameraMover(int view_id,CameraMoverTypes type);
    virtual ~CameraMover();
    virtual void Update(float dT);
    virtual void Render(eView* view);
    virtual CameraAnchor* GetAnchor();
    virtual void SetLookBack(bool value);
    virtual void SetLookbackSpeed(float value);
    virtual void SetDisableLag(bool value);
    virtual void SetPovType(int value);
    virtual bool OutsidePOV();
    virtual bool RenderCarPOV();
    virtual float MinDistToWall();
    virtual unsigned short GetLookbackAngle();
    virtual void ResetState();
    bool OnWCollide(const WCollisionMgr::WorldCollisionInfo&,const UMath::Vector3&,void*) ;
    virtual void Enable();
    virtual void Disable();
    bool IsEnabled(); bool IsDriveCamera();
    CameraMoverTypes GetType(); int GetViewID();
    unsigned int GetAnchorID(); Camera* GetCamera();
    bVector3* GetPosition(); bVector3* GetDirection();
    float GetDistanceTo(const bVector3* position);
    // PC-only virtual identity: base470A00 returnsfalse; Cubic46AF70 tests
    // nPovTypeUsed==1 && !bLookBack. Original spelling is not asserted.
    virtual bool RenderDashboard() { return false; }
    virtual bVector3* GetTarget();
    bool MinGapTopology(bMatrix4*,bVector3*);
    void FovCubicInit(tCubic1D* p);
    void EyeCubicInit(tCubic3D*,bMatrix4*,bVector3*);
    void LookCubicInit(tCubic3D*,bMatrix4*,bVector3*);
    void SetEyeLook(tCubic3D* eye,tCubic3D* look,bMatrix4* matrix,bVector3* velocity);
    void SetEyeLook(tCubic3D* eye,tCubic3D* look,tCubic1D* fov,bMatrix4* matrix,bVector3* velocity);
    bool IsSomethingInBetween(const UMath::Vector4&,const UMath::Vector4&);
    bool IsSomethingInBetween(const bVector3*,const bVector3*);
protected:
    static void ComputeBankedUpVector(bVector3*,bVector3*,bVector3*,unsigned short);
    void IsoProjectionMatrix(bMatrix4*,bVector3*,bVector3*,bVector2*);
    bool EnforceMinGapToWalls(WCollider*,bVector3*,bVector3*,bVector4*);
    void HandheldNoise(bMatrix4* world_to_camera,float f_scale,bool useWorldTimer);
    void ChopperNoise(bMatrix4* world_to_camera,float f_scale,bool useWorldTimer);
    bVector3* DutchAroundCar(bVector3*,bVector3*);
    void TerrainVelocityNoise(bMatrix4*,CameraAnchor*,float,float);
    bool MinGapCars(bMatrix4*,bVector3*,bVector3*);
    float AdjustHeightAroundCar(const bVector3*,bVector3*,bVector3*);
    CameraMoverTypes Type;
    int ViewID,Enabled;
    eView* pView;
    Camera* pCamera;
    int RenderDash;
    WCollider* mCollider;
    WWorldPos mWPos;
    float fAccumulatedClearance,fAccumulatedAdjust,fSavedAdjust;
    __declspec(align(16)) bVector3 vSavedForward;
};
void CameraMoverRestartRace();
void UpdateCameraMovers(float dT);
extern bool UseTotaledCarCamera;


inline bVector3* CameraMover::GetTarget()
{
    return pCamera->GetTarget();
}


inline CameraAnchor* CameraMover::GetAnchor()
{
    return 0;
}


inline void CameraMover::SetLookBack(bool)
{

}


inline void CameraMover::SetLookbackSpeed(float)
{

}


inline void CameraMover::SetDisableLag(bool)
{

}


inline void CameraMover::SetPovType(int)
{

}


inline bool CameraMover::OutsidePOV()
{
    return true;
}


inline bool CameraMover::RenderCarPOV()
{
    return true;
}


inline unsigned short CameraMover::GetLookbackAngle()
{
    return 0;
}


inline void CameraMover::ResetState()
{

}


inline unsigned int CameraAnchor::GetWorldID() const
{
    return mWorldID;
}


inline void CameraAnchor::SetWorldID(unsigned int id)
{
    mWorldID=id;
}


inline void CameraAnchor::SetZoom(float zoom)
{
    mZoom=zoom;
}


inline float CameraAnchor::GetCollisionDamping() const
{
    return mCollisionDamping;
}


inline void CameraAnchor::SetCollisionDamping(float value)
{
    mCollisionDamping=value;
}


inline float CameraAnchor::GetDrift() const
{
    return mDrift;
}


inline void CameraAnchor::SetDrift(float value)
{
    mDrift=value;
}


inline void CameraAnchor::SetGroundCollision(float value)
{
    mGroundCollision=value;
}


inline void CameraAnchor::SetObjectCollision(float value)
{
    mObjectCollision=value;
}


inline void CameraAnchor::SetDimension(const bVector3& dimension)
{
    mDimension.x=dimension.x; mDimension.y=dimension.y; mDimension.z=dimension.z;
}


inline float CameraAnchor::GetVelocityMagnitude()
{
    return mVelMag;
}


inline bVector3* CameraAnchor::GetGeometryPosition()
{
    return &mGeomPos;
}


inline bVector3* CameraAnchor::GetAcceleration()
{
    return &mAccel;
}


inline bVector3* CameraAnchor::GetUpVector()
{
    return reinterpret_cast<bVector3*>(&mGeomRot.v2);
}


inline void CameraAnchor::SetTopSpeed(float speed)
{
    mTopSpeed=speed;
}


inline void CameraAnchor::SetNosEngaged(bool engaged)
{
    mIsNosEngaged=engaged;
}


inline void CameraAnchor::SetBrakeEngaged(bool engaged)
{
    mIsBrakeEngaged=engaged;
}


inline void CameraAnchor::SetDragRace(bool active)
{
    mIsDragRace=active;
}


inline void CameraAnchor::SetOverRev(bool active)
{
    mIsOverRev=active;
}


inline bool CameraAnchor::IsTouchingGround()
{
    return mIsTouchingGround;
}


inline void CameraAnchor::SetTouchingGround(bool active)
{
    mIsTouchingGround=active;
}


inline void CameraAnchor::SetVehicleDestroyed(bool destroyed)
{
    mIsVehicleDestroyed=destroyed;
}


inline bool CameraAnchor::IsGearChanging()
{
    return mIsGearChanging;
}


inline void CameraAnchor::SetGearChanging(bool changing)
{
    mIsGearChanging=changing;
}


inline void CameraAnchor::SetCloseToRoadBlock(bool close)
{
    mIsCloseToRoadBlock=close;
}


inline void CameraAnchor::SetSurface(const SimSurface& surface)
{
    mSurface=surface;
}

// Original CameraMover.hpp own procedure, PC004AAB60.
inline float CameraMover::GetDistanceTo(const bVector3* to)
{
    const bVector3* eye = pCamera->GetPosition();
    __declspec(align(16)) bVector3 rel;
    rel.x = eye->x - to->x;
    rel.y = eye->y - to->y;
    rel.z = eye->z - to->z;
    const float d = rel.x * rel.x;
    return std::sqrt((d + rel.z * rel.z) + rel.y * rel.y);
}

// Original derived declarations from FDR4. Named CameraMover data tail is
// now complete; its extra unknown PC virtual slot keeps full virtual ABI open.
template<class T> class tAverage;
struct POV;
struct CubicPovData;
class CubicCameraMover : public CameraMover
{
public:
    CubicCameraMover(int,CameraAnchor*,int,bool,bool,bool,bool);
    ~CubicCameraMover() ;
    void Update(float) ;
    void SetPovType(int) ;
    void SetLookBack(bool) ;
    void SetDisableLag(bool) ;
    void SetSnapNext();
    bool OutsidePOV() ;
    bool RenderCarPOV() ;
    bool RenderDashboard() ;
    bool HighliteMode();
    void ResetState() ;
    unsigned short GetLookbackAngle() ;
    float MinDistToWall() ;
    bool IsUnderVehicle();
    CameraAnchor* GetAnchor() ;
private:
    void MakeSpace(bMatrix4*); void SetDesired(bMatrix4*,POV*,CubicPovData*,bool);
    void SetForward(POV*,bool); void CameraAccelCurve(bVector3*); void CameraSpeedHug(bVector3*);
    CameraAnchor* pCar;
    tCubic1D* pFov;
    tCubic3D *pEye,*pLook,*pForward,*pUp;
    int nPovType,nPovTypeUsed;
    bool bAccelLag,bLookBack,bSnapNext,bPerfectFocus,bFirstTime;
    Timer tLastGrounded,tLastUnderVehicle,tLastGearChange;
    float smoothTransitionSeconds;
    __declspec(align(16)) bVector3 vSavedEye;
    bVector2 vCameraImpcat,vCameraImpcatTimer;
    tAverage<bVector3>* pAvgAccel;
};
class TrackCarCameraMover : public CameraMover
{
public:
    TrackCarCameraMover(int,CameraAnchor*,bool); ~TrackCarCameraMover() ;
    CameraAnchor* GetAnchor() ; void Init(); bVector3* GetTarget() ;
    void Update(float) ;
private:
    void SpringFilter(bVector3&,bVector3*,bVector3*,bVector3*);
    __declspec(align(16)) bVector3 Eye,Look;
    CameraAnchor* CarToFollow;
    tCubic1D FocalDistCubic;
    bool FocusEffects; int CameraType;
};
class Bezier
{
public:
    Bezier();  void SetControlPoints(bMatrix4*); void GetPoint(bVector3*,float);
private:
    bMatrix4* pControlPoints;
    __declspec(align(16)) bMatrix4 mBasis;
};
class TrackCopCameraMover : public CameraMover
{
public:
    TrackCopCameraMover(int,CameraAnchor*,bool); ~TrackCopCameraMover() ;
    CameraAnchor* GetAnchor() ; bool RenderCarPOV() ;
    void SetRenderCarPOV(bool); bVector3* GetTarget() ; void Update(float) ;
private:
    bool FindPursuitVehiclePosition(bVector3*); void Init();
    Bezier ZoomSpline; bMatrix4 ZoomVerts; float ZoomSplineParam;
    Bezier EyeSpline; bMatrix4 EyeVerts; float EyeSplineParam;
    Bezier LookSpline; bMatrix4 LookVerts; float LookSplineParam;
    CameraAnchor* CarToFollow; tCubic1D FocalDistCubic;
    bool FocusEffects,bRenderCarPOV;
};
class RearViewMirrorCameraMover : public CameraMover
{
public:
    RearViewMirrorCameraMover(int,CameraAnchor*); ~RearViewMirrorCameraMover() ;
    CameraAnchor* GetAnchor() ; void Update(float) ;
private:
    CameraAnchor* pCar;
};
struct SelectCarCameraData
{
    float OrbitVAngle,OrbitHAngle,Radius,RollAngle,FOV;
    __declspec(align(16)) bVector3 LookAt;
};
class SelectCarCameraMover : public CameraMover
{
public:
    SelectCarCameraMover(int); ~SelectCarCameraMover() ;
    void Update(float) ;
    void SetVRotateSpeed(float); void SetHRotateSpeed(float); void SetZoomSpeed(float);
    void SetCurrentOrientation(bVector3&,float,float,bVector3&);
    void SetDesiredOrientation(bVector3&,float,float,bVector3&,float,float,int);
    float GetTotalAnimationTime(); float GetCurrentAnimationTime();
    float GetVAngle(); float GetHAngle(); float GetZoom();
private:
    static void CreateCameraMatrix(bMatrix4*,SelectCarCameraData*);
    float FindBestAngleGoal(float,float);
    int ControlMode,DramaticMode,LookingAtParts;
    SelectCarCameraData CurrentCameraData,StartAnimCameraData,GoalAnimCameraData;
    float RadiusSpeed,OrbitVSpeed,OrbitHSpeed,Damping;
    int Periods;
    float CurrentAnimationTime,TotalAnimationTime;
};

// PC 004741A0 | PS2 SetLookBack__16CubicCameraMoverb
inline void CubicCameraMover::SetLookBack(bool value)
{ bLookBack=value; }

// PC 004741B0 | PS2 SetDisableLag__16CubicCameraMoverb
inline void CubicCameraMover::SetDisableLag(bool value)
{ bAccelLag=!value; }

// PC 004741D0 | PS2 GetLookbackAngle__16CubicCameraMover
inline unsigned short CubicCameraMover::GetLookbackAngle()
{ return bLookBack?0x8000:0; }

// PC 004744A0 | PS2 GetAnchor__19TrackCarCameraMover
inline CameraAnchor* TrackCarCameraMover::GetAnchor()
{ return CarToFollow; }

// PC 00475150 | PS2 GetAnchor__19TrackCopCameraMover
inline CameraAnchor* TrackCopCameraMover::GetAnchor()
{ return CarToFollow; }

// PC 00475160 | PS2 RenderCarPOV__19TrackCopCameraMover
inline bool TrackCopCameraMover::RenderCarPOV()
{ return bRenderCarPOV; }

// PC 00476670 | PS2 GetAnchor__25RearViewMirrorCameraMover
inline CameraAnchor* RearViewMirrorCameraMover::GetAnchor()
{ return pCar; }

// Original CameraMover.hpp own line876; complete native header leaf00468110.
inline bVector3* CameraAnchor::GetVelocity() { return &mVelocity; }

// Original CameraMover.hpp own line889; complete native header leaf00468140.
inline bVector3* CameraAnchor::GetLeftVector() { return reinterpret_cast<bVector3*>(&mGeomRot.v1); }

// Original CameraMover.hpp own line890; complete native header leaf00468150.
inline bVector3* CameraAnchor::GetForwardVector() { return reinterpret_cast<bVector3*>(&mGeomRot.v0); }

// Original CameraMover.hpp own line893; complete native header leaf00468180.
inline bMatrix4* CameraAnchor::GetGeometryOrientation() { return &mGeomRot; }

// Original CameraMover.hpp own line894; complete native header leaf00468190.
inline bool CameraAnchor::IsUpsideDown() { return mGeomRot.v2.z<0.0f; }

// Original CameraMover.hpp own line900; complete native header leaf004681E0.
inline float CameraAnchor::GetTopSpeed() const { return mTopSpeed; }

// Original CameraMover.hpp own line903; complete native header leaf00468200.
inline bool CameraAnchor::IsNosEngaged() const { return mIsNosEngaged; }

// Original CameraMover.hpp own line906; complete native header leaf00468220.
inline bool CameraAnchor::IsBrakeEngaged() const { return mIsBrakeEngaged; }

// Original CameraMover.hpp own line909; complete native header leaf00468240.
inline bool CameraAnchor::IsDragRace() const { return mIsDragRace; }

// Original CameraMover.hpp own line912; complete native header leaf00468260.
inline bool CameraAnchor::IsOverRev() const { return mIsOverRev; }

// Original CameraMover.hpp own line924; complete native header leaf004682D0.
inline bool CameraAnchor::IsCloseToRoadBlock() { return mIsCloseToRoadBlock; }

inline CameraMoverTypes CameraMover::GetType() { return Type; }
inline Camera* CameraMover::GetCamera() { return pCamera; }
inline bVector3* CameraMover::GetPosition() { return pCamera->GetPosition(); }
inline bVector3* CameraMover::GetDirection() { return pCamera->GetDirection(); }
inline CameraAnchor* CubicCameraMover::GetAnchor() { return pCar; }

// Original CameraMover.hpp declarations, also present in independent FDR0/1/4.
// PC polymorphic base12 bytes: DomainStart+4, DomainEnd+8; derived20 bytes.
class BBController
{
public:
    BBController(float,float);
    virtual ~BBController();
    float GetValue(float);
protected:
    virtual float Function(float)=0;
private:
    float DomainStart,DomainEnd;
};
class SinController : public BBController
{
public:
    SinController(float,float,float,float);
    ~SinController() ;
protected:
    float Function(float) ;
private:
    float RangeMin,RangeMax;
};
class LinController : public BBController
{
public:
    LinController(float,float,float,float);
    ~LinController() ;
protected:
    float Function(float) ;
private:
    float RangeMin,RangeMax;
};

#include "../frontend/FEJoyInput.hpp"
class ActionQueue;
class DebugWorldCameraMover : public CameraMover
{
public:
    DebugWorldCameraMover(int,const bVector3*,const bVector3*,JoystickPort);
    ~DebugWorldCameraMover() ;
    void Update(float) ;
    static void SetEye(const bVector3&);
    static void SetLook(const bVector3&);
private:
    void JoyHandler();
    static unsigned short FOV;
    static bVector3 Eye,Look,Up;
    static int NeedsUpdateBeforeProceed;
    float HeightInc,ForwardInc,ForwardAnalogInc,StrafeInc;
    short TurnHInc,TurnVInc;
    float RoadNetworkXInc,RoadNetworkYInc;
    static float TurboSpeed,SuperTurboSpeed,SlowSpeed;
    static int TurboOn,SuperTurboOn,SlowOn;
    JoystickPort JoyPort;
    float PrevNearZ;
    ActionQueue* mActionQ;
};
class ShowcaseCameraMover : public CameraMover
{
public:
    ShowcaseCameraMover(int,CameraAnchor*,bool);
    ~ShowcaseCameraMover() ;
    void ResetState() ;
    void Update(float) ;
    void SetShowcaseCameraParams(float,float,float,float,float,float,float,float,float);
private:
    void SetFromTweakables();
    void BuildPhotoCameraMatrix();
    CameraAnchor* pCar;
    float mLatAng,mUpAng,mDist;
    __declspec(align(16)) bVector3 mCarPosBias;
    float mFOV,mFd,mDOF;
    __declspec(align(16)) bMatrix4 mCameraMatrix;
};
class StillCameraMover : public CameraMover
{
public:
    StillCameraMover(int);
    ~StillCameraMover() ;
    void Update(float) ;
    void SetEye(const bVector3*); void SetLook(const bVector3*);
    void SetUp(bVector3*); void SetFOV(unsigned short);
private:
    __declspec(align(16)) bVector3 Eye,Look,Up;
    unsigned short FOV;
};
inline void Bezier::SetControlPoints(bMatrix4* points) { pControlPoints=points; }
inline void TrackCopCameraMover::SetRenderCarPOV(bool value) { bRenderCarPOV=value; }

// PC 004BA002; original CameraMover.hpp own source line131.
inline bool CameraMover::IsDriveCamera()
{
    return Type==CM_DRIVE_CUBIC;
}
