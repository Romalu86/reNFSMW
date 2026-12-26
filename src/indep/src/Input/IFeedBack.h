#pragma once
#include "../../libs/support/utility/UCOM.h"
#include "../interfaces/simables/Itransmission.h"
class SimSurface;
namespace Sim { namespace Collision { struct Info; } }
class IFeedback : public UTL::COM::IUnknown
{
public:
    static void* _IHandle();
    virtual void PauseEffects()=0;
    virtual void ResumeEffects()=0;
    virtual void ResetEffects()=0;
    virtual void BeginUpdate()=0;
    virtual void EndUpdate()=0;
    virtual void UpdateRoadNoise(bool front,const SimSurface& surface,float speed)=0;
    virtual void UpdateTireSkid(bool front,const SimSurface& surface,float speed)=0;
    virtual void UpdateTireSlip(bool front,const SimSurface& surface,float speed)=0;
    virtual void UpdateRPM(float powerband,float overrev,float throttle)=0;
    virtual void UpdateShiftPotential(ShiftPotential potential)=0;
    virtual void UpdateNOS(bool engaged,float NOSLevel)=0;
    virtual void UpdateEngineBlown(bool blown)=0;
    virtual void UpdateShifting(bool shifting)=0;
    virtual void ReportCollision(const Sim::Collision::Info& info,bool iamA)=0;
protected:
    IFeedback(UTL::COM::Object* object);
    virtual ~IFeedback();
private:
    IFeedback(const IFeedback& feedback);
    IFeedback& operator=(const IFeedback& other);
};

inline void* IFeedback::_IHandle() { return reinterpret_cast<void*>(&IFeedback::_IHandle); }

inline IFeedback::IFeedback(UTL::COM::Object* object)
    : UTL::COM::IUnknown(object, _IHandle()) {}

inline IFeedback::~IFeedback() {}
