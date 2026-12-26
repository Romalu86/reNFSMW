#pragma once
#include "../Identifiers/EngineLimits.hpp"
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

enum CameraMoverTypes
{
    CM_NONE_TYPE=0,CM_DRIVE_CUBIC=1,CM_DEBUG_WORLD=2,CM_ROAD_EDITOR=3,
    CM_ORBIT_CAR=4,CM_REAR_VIEW_MIRROR=5,CM_TRACK_CAR=6,CM_TRACK_COP=7,
    CM_MAX=8,CM_SELECT_CAR=9,CM_STILL=10,CM_ZONE_FREEZE=11,CM_ZONE_PREVIEW=12,
    CM_AUTO_PILOT=13,CM_ICE=14,CM_ANIMATION_CONTROLLER=15,CM_COP_VIEW=16,
    CM_ANIMATION_ENTITY=17,CM_SHOWCASE=18
};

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

class CameraAnchor
{
public:
    CameraAnchor(int modelhash);
    ~CameraAnchor();
    void Update(float elapsed,const bMatrix4& orientpos,const bVector3& velocity,const bVector3& inputAcceleration);
    unsigned int GetWorldID() const; void SetWorldID(unsigned int id);
    void SetModel(int model_hash);
    void SetZoom(float zoom);
    POV* GetPov(int pov_type);
    short GetPOVType();
    float GetCollisionDamping() const; void SetCollisionDamping(float value);
    float GetDrift() const; void SetDrift(float value);
    float GetGroundCollision() const; void SetGroundCollision(float value);
    float GetObjectCollision() const; void SetObjectCollision(float value);
    void SetDimension(const bVector3& dimension);
    bVector3* GetVelocity(); float GetVelocityMagnitude();
    bVector3* GetUpVector(); bVector3* GetLeftVector(); bVector3* GetForwardVector();
    bVector3* GetGeometryPosition(); bVector3* GetAcceleration(); bMatrix4* GetGeometryOrientation();
    bool IsUpsideDown();
    void SetSurface(const SimSurface& surface);
    float GetTopSpeed() const; void SetTopSpeed(float speed);
    bool IsNosEngaged() const; void SetNosEngaged(bool engaged);
    bool IsBrakeEngaged() const; void SetBrakeEngaged(bool engaged);
    bool IsDragRace() const; void SetDragRace(bool active);
    bool IsOverRev() const; void SetOverRev(bool active);
    bool IsTouchingGround(); void SetTouchingGround(bool active);
    bool IsVehicleDestroyed(); void SetVehicleDestroyed(bool destroyed);
    bool IsGearChanging(); void SetGearChanging(bool changing);
    bool IsCloseToRoadBlock(); void SetCloseToRoadBlock(bool close);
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

};
inline short CameraAnchor::GetPOVType() { return mPOV.Type; }

class CameraMover : public bTNode<CameraMover>, public WCollisionMgr::ICollisionHandler
{
public:
    CameraMover(int view_id,CameraMoverTypes type);
    virtual ~CameraMover();
    virtual void Update(float dT);
    virtual void Render(eView* view);
    virtual CameraAnchor* GetAnchor();
    virtual void SetLookBack(bool value);
    virtual void SetLookbackSpeed(float speed);
    virtual void SetDisableLag(bool disable);
    virtual void SetPovType(int pov_type);
    virtual bool OutsidePOV();
    virtual bool RenderCarPOV();
    virtual float MinDistToWall();
    virtual unsigned short GetLookbackAngle();
    virtual void ResetState();
    bool OnWCollide(const WCollisionMgr::WorldCollisionInfo& cInfo,const UMath::Vector3& cPoint,void* userdata) ;
    virtual void Enable();
    virtual void Disable();
    bool IsEnabled(); bool IsDriveCamera();
    CameraMoverTypes GetType(); int GetViewID();
    unsigned int GetAnchorID(); Camera* GetCamera();
    bVector3* GetPosition(); bVector3* GetDirection();
    float GetDistanceTo(const bVector3* position);

    virtual bool RenderDashboard() { return false; }
    virtual bVector3* GetTarget();
    bool MinGapTopology(bMatrix4* pMatrix,bVector3* pCarPos);
    void FovCubicInit(tCubic1D* pFov);
    void EyeCubicInit(tCubic3D* pEye,bMatrix4* pMatrix,bVector3* pVelocity);
    void LookCubicInit(tCubic3D* pLook,bMatrix4* pMatrix,bVector3* pVelocity);
    void SetEyeLook(tCubic3D* pEye,tCubic3D* pLook,bMatrix4* pMatrix,bVector3* pVelocity);
    void SetEyeLook(tCubic3D* pEye,tCubic3D* pLook,tCubic1D* pFov,bMatrix4* pMatrix,bVector3* pVelocity);
    bool IsSomethingInBetween(const UMath::Vector4& first,const UMath::Vector4& second);
    bool IsSomethingInBetween(const bVector3* startPoint,const bVector3* endPoint);
protected:
    static void ComputeBankedUpVector(bVector3* up,bVector3* eye,bVector3* look,unsigned short bank);
    void IsoProjectionMatrix(bMatrix4* pMatrix,bVector3* pEye,bVector3* pLook,bVector2* pProjection);
    bool EnforceMinGapToWalls(WCollider* collider,bVector3* pCarPos,bVector3* pCameraPos,bVector4* pAdjust);
    void HandheldNoise(bMatrix4* world_to_camera,float f_scale,bool useWorldTimer);
    void ChopperNoise(bMatrix4* world_to_camera,float f_scale,bool useWorldTimer);
    bVector3* DutchAroundCar(bVector3* pCarPos,bVector3* pCarVelocity);
    void TerrainVelocityNoise(bMatrix4* world_to_camera,CameraAnchor* p_car,float f_speed_scale,float f_terrain_scale);
    bool MinGapCars(bMatrix4* pMatrix,bVector3* pCarPos,bVector3* pCarVelocity);
    float AdjustHeightAroundCar(const bVector3* position,bVector3* pCarPos,bVector3* pCarVelocity);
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

inline void CameraMover::SetLookBack(bool b)
{

}

inline void CameraMover::SetLookbackSpeed(float speed)
{

}

inline void CameraMover::SetDisableLag(bool disable)
{

}

inline void CameraMover::SetPovType(int pov_type)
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

template<class T> class tAverage;
struct POV;
struct CubicPovData;
class CubicCameraMover : public CameraMover
{
public:
    CubicCameraMover(int nView,CameraAnchor* p_car,int pov_type,bool smooth,bool disable_lag,bool look_back,bool perfect_focus);
    ~CubicCameraMover() ;
    void Update(float dT) ;
    void SetPovType(int pov_type) ;
    void SetLookBack(bool b) ;
    void SetDisableLag(bool off) ;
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
    void MakeSpace(bMatrix4* pMatrix); void SetDesired(bMatrix4* pCarToWorld,POV* pov,CubicPovData* pov_data,bool bSnapForward);
    void SetForward(POV* pov,bool bSnap); void CameraAccelCurve(bVector3* pAccel); void CameraSpeedHug(bVector3* pEyeOffset);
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
    TrackCarCameraMover(int nView,CameraAnchor* pCar,bool focus_effects); ~TrackCarCameraMover() ;
    CameraAnchor* GetAnchor() ; void Init(); bVector3* GetTarget() ;
    void Update(float dT) ;
private:
    void SpringFilter(bVector3& filteredPosition,bVector3* currentPosition,bVector3* targetPosition,bVector3* velocity);
    __declspec(align(16)) bVector3 Eye,Look;
    CameraAnchor* CarToFollow;
    tCubic1D FocalDistCubic;
    bool FocusEffects; int CameraType;
};
class Bezier
{
public:
    Bezier();  void SetControlPoints(bMatrix4* points); void GetPoint(bVector3* pPoint,float parameter);
private:
    bMatrix4* pControlPoints;
    __declspec(align(16)) bMatrix4 mBasis;
};
class TrackCopCameraMover : public CameraMover
{
public:
    TrackCopCameraMover(int nView,CameraAnchor* pCar,bool focus_effects); ~TrackCopCameraMover() ;
    CameraAnchor* GetAnchor() ; bool RenderCarPOV() ;
    void SetRenderCarPOV(bool render); bVector3* GetTarget() ; void Update(float dT) ;
private:
    bool FindPursuitVehiclePosition(bVector3* copPos); void Init();
    Bezier ZoomSpline; bMatrix4 ZoomVerts; float ZoomSplineParam;
    Bezier EyeSpline; bMatrix4 EyeVerts; float EyeSplineParam;
    Bezier LookSpline; bMatrix4 LookVerts; float LookSplineParam;
    CameraAnchor* CarToFollow; tCubic1D FocalDistCubic;
    bool FocusEffects,bRenderCarPOV;
};
class RearViewMirrorCameraMover : public CameraMover
{
public:
    RearViewMirrorCameraMover(int view_id,CameraAnchor* car); ~RearViewMirrorCameraMover() ;
    CameraAnchor* GetAnchor() ; void Update(float dT) ;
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
    SelectCarCameraMover(int view_id); ~SelectCarCameraMover() ;
    void Update(float dT) ;
    void SetVRotateSpeed(float f); void SetHRotateSpeed(float f); void SetZoomSpeed(float f);
    void SetCurrentOrientation(bVector3& orbit,float roll,float fov,bVector3& lookAt);
    void SetDesiredOrientation(bVector3& orbit,float roll,float fov,bVector3& lookAt,float animSpeed,float damping,int periods);
    float GetTotalAnimationTime(); float GetCurrentAnimationTime();
    float GetVAngle(); float GetHAngle(); float GetZoom();
private:
    static void CreateCameraMatrix(bMatrix4* camera_matrix,SelectCarCameraData* camera_data);
    float FindBestAngleGoal(float start,float goal);
    int ControlMode,DramaticMode,LookingAtParts;
    SelectCarCameraData CurrentCameraData,StartAnimCameraData,GoalAnimCameraData;
    float RadiusSpeed,OrbitVSpeed,OrbitHSpeed,Damping;
    int Periods;
    float CurrentAnimationTime,TotalAnimationTime;
};

inline void CubicCameraMover::SetLookBack(bool value)
{ bLookBack=value; }

inline void CubicCameraMover::SetDisableLag(bool off)
{ bAccelLag=!off; }

inline unsigned short CubicCameraMover::GetLookbackAngle()
{ return bLookBack?B_ANGLE_HALF_TURN_INT:0; }

inline CameraAnchor* TrackCarCameraMover::GetAnchor()
{ return CarToFollow; }

inline CameraAnchor* TrackCopCameraMover::GetAnchor()
{ return CarToFollow; }

inline bool TrackCopCameraMover::RenderCarPOV()
{ return bRenderCarPOV; }

inline CameraAnchor* RearViewMirrorCameraMover::GetAnchor()
{ return pCar; }

inline bVector3* CameraAnchor::GetVelocity() { return &mVelocity; }

inline bVector3* CameraAnchor::GetLeftVector() { return reinterpret_cast<bVector3*>(&mGeomRot.v1); }

inline bVector3* CameraAnchor::GetForwardVector() { return reinterpret_cast<bVector3*>(&mGeomRot.v0); }

inline bMatrix4* CameraAnchor::GetGeometryOrientation() { return &mGeomRot; }

inline bool CameraAnchor::IsUpsideDown() { return mGeomRot.v2.z<0.0f; }

inline float CameraAnchor::GetTopSpeed() const { return mTopSpeed; }

inline bool CameraAnchor::IsNosEngaged() const { return mIsNosEngaged; }

inline bool CameraAnchor::IsBrakeEngaged() const { return mIsBrakeEngaged; }

inline bool CameraAnchor::IsDragRace() const { return mIsDragRace; }

inline bool CameraAnchor::IsOverRev() const { return mIsOverRev; }

inline bool CameraAnchor::IsCloseToRoadBlock() { return mIsCloseToRoadBlock; }

inline CameraMoverTypes CameraMover::GetType() { return Type; }
inline Camera* CameraMover::GetCamera() { return pCamera; }
inline bVector3* CameraMover::GetPosition() { return pCamera->GetPosition(); }
inline bVector3* CameraMover::GetDirection() { return pCamera->GetDirection(); }
inline CameraAnchor* CubicCameraMover::GetAnchor() { return pCar; }

class BBController
{
public:
    BBController(float start,float end);
    virtual ~BBController();
    float GetValue(float param);
protected:
    virtual float Function(float domain)=0;
private:
    float DomainStart,DomainEnd;
};
class SinController : public BBController
{
public:
    SinController(float start,float end,float rangemin,float rangemax);
    ~SinController() ;
protected:
    float Function(float domain) ;
private:
    float RangeMin,RangeMax;
};
class LinController : public BBController
{
public:
    LinController(float start,float end,float rangemin,float rangemax);
    ~LinController() ;
protected:
    float Function(float domain) ;
private:
    float RangeMin,RangeMax;
};

#include "../frontend/FEJoyInput.hpp"
class ActionQueue;
class DebugWorldCameraMover : public CameraMover
{
public:
    DebugWorldCameraMover(int view_id,const bVector3* start_position,const bVector3* start_direction,JoystickPort jp);
    ~DebugWorldCameraMover() ;
    void Update(float dT) ;
    static void SetEye(const bVector3& eye);
    static void SetLook(const bVector3& look);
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
    ShowcaseCameraMover(int nView,CameraAnchor* p_car,bool flipSide);
    ~ShowcaseCameraMover() ;
    void ResetState() ;
    void Update(float dT) ;
    void SetShowcaseCameraParams(float lat_ang,float up_ang,float dist,float carpos_bias_x,float carpos_bias_y,float carpos_bias_z,float fov,float fd,float dof);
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
    StillCameraMover(int view_id);
    ~StillCameraMover() ;
    void Update(float dT) ;
    void SetEye(const bVector3* eye); void SetLook(const bVector3* look);
    void SetUp(bVector3* up); void SetFOV(unsigned short fov);
private:
    __declspec(align(16)) bVector3 Eye,Look,Up;
    unsigned short FOV;
};
inline void Bezier::SetControlPoints(bMatrix4* points) { pControlPoints=points; }
inline void TrackCopCameraMover::SetRenderCarPOV(bool render) { bRenderCarPOV=render; }

inline bool CameraMover::IsDriveCamera()
{
    return Type==CM_DRIVE_CUBIC;
}
