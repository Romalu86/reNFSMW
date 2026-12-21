#pragma once
#include "../../camera/CameraMover.hpp"
#include "ICEPoint.hpp"
#include "ICEData.hpp"
#include "ICEAnchor.hpp"
// Original type FDR4 009357C8. Named members below correspond to PC80..12F.
// CameraMover now has its named native128-byte data layout; one original PC
// virtual slot remains unresolved. Complete target virtual ABI stays open.
class ICEMover : public CameraMover
{
public:
    ICEMover(int,ICEAnchor*); virtual ~ICEMover(); void Update(float) ;
    void EyeCubicInit(ICE::Cubic3D*,ICE::Matrix4*,ICE::Vector3*);
    void LookCubicInit(ICE::Cubic3D*,ICE::Matrix4*,ICE::Vector3*);
    void DutchCubicInit(ICE::Cubic1D*); void FovCubicInit(ICE::Cubic1D*);
    void GetEye(ICE::Vector3*,float); void GetLook(ICE::Vector3*,float);
    float GetDutch(float); unsigned short GetFOV(float);
    float GetNearClip(float); float GetNoiseAmplitude(float); float GetNoiseFrequency(float);
    float GetFocalDistance(float); float GetAperture(float); float GetLetterbox(float); float GetSimSpeed(float);
    bool IsViolatingTopology(); bool IsSmooth(); ICEAnchor* GetICEAnchor();
private:
    void SetDesired(bool,bool);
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
