#pragma once
#include "../../../libs/support/utility/UCOM.h"
class ICarAudio : public UTL::COM::IUnknown {
public:
    static void* _IHandle();
    virtual float GetRPM() const=0;
protected:
    ICarAudio(UTL::COM::Object*);
    virtual ~ICarAudio() {}
private:
    ICarAudio(const ICarAudio&);
    ICarAudio& operator=(const ICarAudio&);
};


inline void* ICarAudio::_IHandle() { return reinterpret_cast<void*>(&ICarAudio::_IHandle); }

// R25 complete PC reconstruction; see lane/evidence audit.
inline ICarAudio::ICarAudio(UTL::COM::Object* object)
    : UTL::COM::IUnknown(object, _IHandle())
{

}
