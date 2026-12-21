#pragma once
#include "../../../libs/support/utility/UCOM.h"
class OnlineRacer;
// Original FDR0 006F7E5C; native three-method interface after destructor.
class IOnlinePlayer : public UTL::COM::IUnknown
{
public:
    static void* _IHandle();
    virtual void SetOnlineRacer(OnlineRacer*) = 0;
    virtual OnlineRacer* GetOnlineRacer() = 0;
    virtual void Reposition() = 0;
protected:
    IOnlinePlayer(UTL::COM::Object*);
    virtual ~IOnlinePlayer();
private:
    IOnlinePlayer(const IOnlinePlayer&);
    IOnlinePlayer& operator=(const IOnlinePlayer&);
};


inline void* IOnlinePlayer::_IHandle() { return reinterpret_cast<void*>(&IOnlinePlayer::_IHandle); }


inline IOnlinePlayer::IOnlinePlayer(UTL::COM::Object* object)
    : UTL::COM::IUnknown(object, _IHandle()) {}


inline IOnlinePlayer::~IOnlinePlayer() {}
