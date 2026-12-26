#pragma once
#include "../../../libs/support/utility/UCOM.h"
class OnlineRacer;

class IOnlinePlayer : public UTL::COM::IUnknown
{
public:
    static void* _IHandle();
    virtual void SetOnlineRacer(OnlineRacer* racer) = 0;
    virtual OnlineRacer* GetOnlineRacer() = 0;
    virtual void Reposition() = 0;
protected:
    IOnlinePlayer(UTL::COM::Object* object);
    virtual ~IOnlinePlayer();
private:
    IOnlinePlayer(const IOnlinePlayer& onlinePlayer);
    IOnlinePlayer& operator=(const IOnlinePlayer& other);
};

inline void* IOnlinePlayer::_IHandle() { return reinterpret_cast<void*>(&IOnlinePlayer::_IHandle); }

inline IOnlinePlayer::IOnlinePlayer(UTL::COM::Object* object)
    : UTL::COM::IUnknown(object, _IHandle()) {}

inline IOnlinePlayer::~IOnlinePlayer() {}
