#pragma once
#include "../../../libs/support/utility/UCOM.h"
#include "../../../libs/support/utility/UListable.h"

class IGameState : public UTL::COM::IUnknown,
                   public UTL::Collections::Singleton<IGameState>
{
public:
    static void* _IHandle();
    virtual bool InGameBreaker() const = 0;
    virtual void RaceReset() = 0;
protected:
    IGameState(UTL::COM::Object* object);
    virtual ~IGameState();
private:
    IGameState(const IGameState& gameState);
    IGameState& operator=(const IGameState& other);
};

inline void* IGameState::_IHandle() { return reinterpret_cast<void*>(&IGameState::_IHandle); }

inline IGameState::IGameState(UTL::COM::Object* object)
    : UTL::COM::IUnknown(object, _IHandle()) {}

inline IGameState::~IGameState() {}
