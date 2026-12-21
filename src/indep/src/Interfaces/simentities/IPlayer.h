#pragma once
#include "../../../libs/support/utility/UCOM.h"
#include "../../../libs/support/utility/UListable.h"
#include "../../../libs/support/utility/UMath.h"
class ISimable;
class PlayerSettings;
class IHud;
class IFeedback;
class ISteeringWheel;
enum ePlayerHudType {
    PHT_NONE=0, PHT_STANDARD=1, PHT_DRAG=2, PHT_SPLIT1=3,
    PHT_SPLIT2=4, PHT_DRAG_SPLIT1=5, PHT_DRAG_SPLIT2=6
};
enum ePlayerList { PLAYER_ALL=0, PLAYER_LOCAL=1, PLAYER_REMOTE=2, PLAYER_MAX=3 };
// Original declarations plus the observed PC-only bool dispatch at native +8.
// PcIsLocalPlayer is a journaled temporary name: the LocalPlayer override returns
// true and the RemotePlayer table counterpart returns false. This establishes
// this dispatch entry, not the complete inherited/allocating ABI.
class IPlayer : public UTL::COM::IUnknown,
                public UTL::Collections::ListableSet<IPlayer,8,ePlayerList,PLAYER_MAX> {
public:
    static void* _IHandle();
protected:
    IPlayer(UTL::COM::Object* owner);
    virtual ~IPlayer();
private:
    IPlayer(const IPlayer&);
    IPlayer& operator=(const IPlayer&);
public:
    // The native base table has twenty pure dispatch slots after its destructor.
    virtual ISimable* GetSimable() const = 0;
    virtual bool PcIsLocalPlayer() const = 0; // R26 native slot+8; original spelling unknown.
    virtual const UMath::Vector3& GetPosition() const = 0;
    virtual bool SetPosition(const UMath::Vector3& position) = 0;
    virtual PlayerSettings* GetSettings() const = 0;
    virtual void SetSettings(int fe_index) = 0;
    virtual int GetSettingsIndex() const = 0;
    virtual IHud* GetHud() const = 0;
    virtual void SetHud(ePlayerHudType type) = 0;
    virtual void SetRenderPort(int renderport) = 0;
    virtual int GetRenderPort() const = 0;
    virtual void SetControllerPort(int port) = 0;
    virtual int GetControllerPort() const = 0;
    virtual IFeedback* GetFFB() = 0;
    virtual ISteeringWheel* GetSteeringDevice() = 0;
    virtual bool InGameBreaker() const = 0;
    virtual bool CanRechargeNOS() const = 0;
    virtual void ResetGameBreaker(bool full) = 0;
    virtual void ChargeGameBreaker(float amount) = 0;
    virtual bool ToggleGameBreaker() = 0;
};


inline void* IPlayer::_IHandle() { return reinterpret_cast<void*>(&IPlayer::_IHandle); }


inline IPlayer::IPlayer(UTL::COM::Object* object)
    : UTL::COM::IUnknown(object, _IHandle()) {}


inline IPlayer::~IPlayer() {}
