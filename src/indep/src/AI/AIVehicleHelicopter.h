#pragma once
#include "AIVehiclePursuit.h"
#include "../interfaces/simables/IHelicopter.h"
#include "../world/HeliSheet.hpp"
class ISimpleChopper;
// Original named payload; inherited and HeliSheetCoordinate ABI remain open.
class AIVehicleHelicopter : public AIVehiclePursuit, public IAIHelicopter {
    friend struct VehicleFamilyBindings;
  public:
    static Behavior *Construct(const BehaviorParams &bp);

    
    void Update(float dT);

    void UpdateFuel(float dT);

    
    bool CanSeeTarget(AITarget *target);

  protected:
    AIVehicleHelicopter(const BehaviorParams &bp);
    ~AIVehicleHelicopter();

    
    float GetDesiredHeightOverDest() const ;

    
    void SetDesiredHeightOverDest(float height) ;

    
    void SetLookAtPosition(UMath::Vector3 la) ;

    
    UMath::Vector3 GetLookAtPosition() const ;

    
    void SetDestinationVelocity(const UMath::Vector3 &v);
    void SteerToNav(WRoadNav *road_nav, float height, float speed, bool bStopAtDest);
    bool StartPathToPoint(UMath::Vector3 &point);
    void SetFuelFull();

    
    bool StrafeToDestIsSet() const ;

    
    void SetStrafeToDest(bool strafe) ;

    
    bool FilterHeliAltitude(UMath::Vector3 &point);

    
    void RestrictPointToRoadNet(UMath::Vector3 &seekPosition);

    virtual HeliSheetCoordinate &GetHeliSheetCoord() const ;

    
    float GetFuelTimeRemaining() ;

    
    void SetShadowScale(float s) ;

    
    float GetShadowScale() ;

    
    void SetDustStormIntensity(float d) ;

    
    float GetDustStormIntensity() ;

  private:
    
    void OnDriving(float dT);

    bool CheckHeliSheet(const UMath::Vector3 &myPosition, const UMath::Vector3 &LookAheadDest, const UMath::Vector3 &myWorkingPosition,
                        UMath::Vector3 &dest, UMath::Vector3 &smoothingVel);

    void AvoidCamera(UMath::Vector3 &dest);

  private:
    UMath::Vector3 mDestinationVelocity;          
    UMath::Vector3 mLookAtPosition;               
    UMath::Vector3 mLastPlaceHeliSawPerp;         
    float mHeight;                                
    bool mStrafeToDest;                           
    bool mPerpHiddenFromMe;                       
    float mHeliFuelTimeRemaining;                 
    float mShadowScale;                           
    float mDustStormIntensity;                    
    HeliSheetCoordinate mHeliSheetCoord;          
    HeliSheetCoordinate mSecondaryHeliSheetCoord; 
    HeliSheetCoordinate mThirdHeliSheetCoord;     
    ISimpleChopper *mISimpleChopper;              
};


inline float AIVehicleHelicopter::GetDesiredHeightOverDest() const
{
    return mHeight;
}


inline void AIVehicleHelicopter::SetDesiredHeightOverDest(float height)
{
    mHeight = height;
}


inline void AIVehicleHelicopter::SetLookAtPosition(UMath::Vector3 la)
{
    mLookAtPosition = la;
}


inline UMath::Vector3 AIVehicleHelicopter::GetLookAtPosition() const
{
    return mLookAtPosition;
}


inline bool AIVehicleHelicopter::StrafeToDestIsSet() const
{
    return mStrafeToDest;
}


inline void AIVehicleHelicopter::SetStrafeToDest(bool strafe)
{
    mStrafeToDest = strafe;
}


inline float AIVehicleHelicopter::GetFuelTimeRemaining()
{
    return mHeliFuelTimeRemaining;
}


inline void AIVehicleHelicopter::SetShadowScale(float s)
{
    mShadowScale = s;
}


inline float AIVehicleHelicopter::GetShadowScale()
{
    return mShadowScale;
}


inline void AIVehicleHelicopter::SetDustStormIntensity(float d)
{
    mDustStormIntensity = d;
}


inline float AIVehicleHelicopter::GetDustStormIntensity()
{
    return mDustStormIntensity;
}

// PC 004325B0; the original const method returns a mutable coordinate reference.
inline HeliSheetCoordinate& AIVehicleHelicopter::GetHeliSheetCoord() const
{
    return const_cast<HeliSheetCoordinate&>(mHeliSheetCoord);
}
