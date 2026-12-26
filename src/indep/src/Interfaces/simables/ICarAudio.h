#pragma once
#include "../../../libs/support/utility/UCOM.h"
class ICarAudio : public UTL::COM::IUnknown {
public:
    static void* _IHandle();
    virtual float GetRPM() const=0;
protected:
    ICarAudio(UTL::COM::Object* object);
    virtual ~ICarAudio() {}
private:
    ICarAudio(const ICarAudio& carAudio);
    ICarAudio& operator=(const ICarAudio& other);
};

inline void* ICarAudio::_IHandle() { return reinterpret_cast<void*>(&ICarAudio::_IHandle); }

inline ICarAudio::ICarAudio(UTL::COM::Object* object)
    : UTL::COM::IUnknown(object, _IHandle())
{

}
