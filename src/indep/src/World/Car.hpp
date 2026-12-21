#pragma once
#include "../../bware/inc/bList.hpp"
#include <new>

// Original legacy Car type, FDR30 0x017B46D8: bTNode base, size8,
// no additional data members. Only the required original method declarations
// are present; unrecovered methods have no replacement bodies.
class Car : public bTNode<Car>
{
public:
    
    // Release legacy Car has no driver payload. Both actual list lookups
    // (740420/740490) inline this zero; original definition placement provisional.
    int GetDriverNumber() { return 0; }
};

#include "CarInfo.hpp"
class CarRenderInfo;class eModel;
// Original Car.hpp named members and complete 1424-byte object extent.
class __declspec(align(16)) FrontEndRenderingCar : public bTNode<FrontEndRenderingCar>
{
public:
    FrontEndRenderingCar(RideInfo*,int);~FrontEndRenderingCar();void ReInit(RideInfo*);
    static void operator delete(void* memory) noexcept { ::operator delete(memory); }
    void SetPosition(bVector3*);void SetBodyMatrix(bMatrix4*);void SetTireMatrices(bMatrix4*);void SetBrakeMatrices(bMatrix4*);
    void SetTireMatrix(int,bMatrix4*);void SetBrakeMatrix(int,bMatrix4*);void SetOverrideModel(eModel*);
    void OverRideAlpha(unsigned char,bool,bool);void RestoreAlpha();bool LookupWheelPosition(unsigned int,bVector4*);bool LookupWheelRadius(unsigned int,float&);
    RideInfo* GetRideInfo() { return &mRideInfo; }
    CarRenderInfo* GetRenderInfo();CarType GetCarType();
private: RideInfo mRideInfo;
public:
    CarRenderInfo* RenderInfo;int ViewID;bVector3 Position;bMatrix4 BodyMatrix,TireMatrices[4],BrakeMatrices[4];
    eModel* OverrideModel;int Visible,nPasses,Reflection,LightsOn,CopLightsOn;
};

// Original Car.hpp lines665/666, native inline consumers in CarRender.cpp.
inline CarRenderInfo* FrontEndRenderingCar::GetRenderInfo() { return RenderInfo; }
inline CarType FrontEndRenderingCar::GetCarType() { return mRideInfo.Type; }
