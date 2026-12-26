#pragma once
#include "../../bware/inc/bList.hpp"
#include <new>

class Car : public bTNode<Car>
{
public:

    int GetDriverNumber() { return 0; }
};

#include "CarInfo.hpp"
class CarRenderInfo;class eModel;

class __declspec(align(16)) FrontEndRenderingCar : public bTNode<FrontEndRenderingCar>
{
public:
    FrontEndRenderingCar(RideInfo* ride_info,int view_id);~FrontEndRenderingCar();void ReInit(RideInfo* ride_info);
    static void operator delete(void* memory) noexcept { ::operator delete(memory); }
    void SetPosition(bVector3* vector);void SetBodyMatrix(bMatrix4* matrix);void SetTireMatrices(bMatrix4* matrix);void SetBrakeMatrices(bMatrix4* matrix);
    void SetTireMatrix(int wheelIndex,bMatrix4* matrix);void SetBrakeMatrix(int wheelIndex,bMatrix4* matrix);void SetOverrideModel(eModel* model);
    void OverRideAlpha(unsigned char nAlphaBits,bool bSemiTrans,bool bWriteZ);void RestoreAlpha();bool LookupWheelPosition(unsigned int index,bVector4* position);bool LookupWheelRadius(unsigned int index,float& radius);
    RideInfo* GetRideInfo() { return &mRideInfo; }
    CarRenderInfo* GetRenderInfo();CarType GetCarType();
private: RideInfo mRideInfo;
public:
    CarRenderInfo* RenderInfo;int ViewID;bVector3 Position;bMatrix4 BodyMatrix,TireMatrices[4],BrakeMatrices[4];
    eModel* OverrideModel;int Visible,nPasses,Reflection,LightsOn,CopLightsOn;
};

inline CarRenderInfo* FrontEndRenderingCar::GetRenderInfo() { return RenderInfo; }
inline CarType FrontEndRenderingCar::GetCarType() { return mRideInfo.Type; }
