#pragma once
#include "../../../libs/support/utility/UCOM.h"
#include "../../../libs/support/utility/UListable.h"
// Original FDR12 00D663D0; native instance 0092C678 and vtable 008B0580.
class IGameState : public UTL::COM::IUnknown,
                   public UTL::Collections::Singleton<IGameState>
{
public:
    static void* _IHandle();
    virtual bool InGameBreaker() const = 0;
    virtual void RaceReset() = 0;
protected:
    IGameState(UTL::COM::Object*);
    virtual ~IGameState();
private:
    IGameState(const IGameState&);
    IGameState& operator=(const IGameState&);
};


inline void* IGameState::_IHandle() { return reinterpret_cast<void*>(&IGameState::_IHandle); }


inline IGameState::IGameState(UTL::COM::Object* object)
    : UTL::COM::IUnknown(object, _IHandle()) {}


inline IGameState::~IGameState() {}
