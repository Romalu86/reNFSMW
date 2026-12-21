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
    virtual void UpdateRoadNoise(bool,const SimSurface&,float)=0;
    virtual void UpdateTireSkid(bool,const SimSurface&,float)=0;
    virtual void UpdateTireSlip(bool,const SimSurface&,float)=0;
    virtual void UpdateRPM(float,float,float)=0;
    virtual void UpdateShiftPotential(ShiftPotential)=0;
    virtual void UpdateNOS(bool,float)=0;
    virtual void UpdateEngineBlown(bool)=0;
    virtual void UpdateShifting(bool)=0;
    virtual void ReportCollision(const Sim::Collision::Info&,bool)=0;
protected:
    IFeedback(UTL::COM::Object*);
    virtual ~IFeedback();
private:
    IFeedback(const IFeedback&);
    IFeedback& operator=(const IFeedback&);
};


inline void* IFeedback::_IHandle() { return reinterpret_cast<void*>(&IFeedback::_IHandle); }


inline IFeedback::IFeedback(UTL::COM::Object* object)
    : UTL::COM::IUnknown(object, _IHandle()) {}


inline IFeedback::~IFeedback() {}
