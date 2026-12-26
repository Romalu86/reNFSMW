#pragma once
#include "../../camera/CameraMover.hpp"
#include "ICEPoint.hpp"
#include "ICEData.hpp"
#include "ICEAnchor.hpp"

class ICEMover : public CameraMover
{
public:
    ICEMover(int nView,ICEAnchor* pCar); virtual ~ICEMover(); void Update(float dT) ;
    void EyeCubicInit(ICE::Cubic3D* pEye,ICE::Matrix4* pMatrix,ICE::Vector3* pVelocity);
    void LookCubicInit(ICE::Cubic3D* pLook,ICE::Matrix4* pMatrix,ICE::Vector3* pVelocity);
    void DutchCubicInit(ICE::Cubic1D* pDutch); void FovCubicInit(ICE::Cubic1D* pFov);
    void GetEye(ICE::Vector3* vEye,float f_param); void GetLook(ICE::Vector3* vLook,float f_param);
    float GetDutch(float f_param); unsigned short GetFOV(float f_param);
    float GetNearClip(float f_param); float GetNoiseAmplitude(float f_param); float GetNoiseFrequency(float f_param);
    float GetFocalDistance(float f_param); float GetAperture(float f_param); float GetLetterbox(float f_param); float GetSimSpeed(float f_param);
    bool IsViolatingTopology(); bool IsSmooth(); ICEAnchor* GetICEAnchor();
private:
    void SetDesired(bool b_snap,bool b_refresh);
    ICEAnchor* pCar;
    ICE::Cubic3D *pEye,*pLook;
    ICE::Cubic1D *pDutch,*pFov,*pNearClip,*pNoiseAmplitude,*pNoiseFrequency;
    ICE::Cubic1D *pFocalDistance,*pAperture,*pLetterbox,*pSimSpeed;
    ICE::Cubic3D* pAccelOffset;
    float fParameter0,fParameter1;
    int nSpaceEye,nSpaceLook;
    ICEData* pICEData;
    bool bViolatesTopology;
    __declspec(align(16)) ICE::Matrix4 mHybridToWorld;
    ICE::Vector3 vSmoothCarPos,vSmoothCarFwd;
};

inline ICEAnchor* ICEMover::GetICEAnchor() { return pCar; }
