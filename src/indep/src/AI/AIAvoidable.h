#pragma once
#include "../../libs/support/utility/UStandard.h"
#include "../../libs/support/utility/UMath.h"
#include "../../libs/support/utility/UCOM.h"
#include "../../libs/support/miscellaneous/SAP.h"
#include <cstddef>
struct _type_AIAvoidableNeighbors;
class AIAvoidable;
typedef UTL::Std::list<AIAvoidable*, _type_AIAvoidableNeighbors> AvoidableList;
class IVehicle;
namespace AISteer {
void VehicleSeperation(UMath::Vector3&,IVehicle*,const AvoidableList&,float,float);
}
class AIAvoidable
{
public:
    struct Grid;
    typedef AvoidableList Neighbors;
    AIAvoidable* FindOverlap(UMath::Vector4* normal) const;
    const Neighbors& GetAvoidableNeighbors() { return mNeighbors; }
    static void UpdateAllAvoidables(float dT);
    static void DrawAll();
protected:
    AIAvoidable(UTL::COM::IUnknown* object);
    void SetAvoidableObject(UTL::COM::IUnknown* pUnk);
    virtual ~AIAvoidable();
    virtual bool OnUpdateAvoidable(UMath::Vector3& position, float& sweep) = 0;
private:
    // Native WRoadNav avoidance reads this object's existing COM owner.
    // The original access relationship spelling is not established.
    friend class WRoadNav;
    friend void AISteer::VehicleSeperation(UMath::Vector3&,IVehicle*,const AvoidableList&,float,float);
    static void OnOverLap(AIAvoidable& first, AIAvoidable& second, float dT);
    static void Validate(AIAvoidable* avoidable);
    Grid* mGridNode;
    Neighbors mNeighbors;
    UTL::COM::IUnknown* mUnk;
    static AvoidableList mAll;
};


inline void AIAvoidable::SetAvoidableObject(UTL::COM::IUnknown* pUnk) { mUnk=pUnk; }

// Literal original nested108-byte class, no additional fields.
struct AIAvoidable::Grid : public SAP::Grid<AIAvoidable>
{
    Grid(AIAvoidable& owner,const UMath::Vector3& position,float radius)
        :SAP::Grid<AIAvoidable>(owner,position,radius) {}
    
    static void operator delete(void* memory,std::size_t size)
    {
        if (memory)
            gFastMem.Free(memory,static_cast<unsigned int>(size),0);
    }
};
