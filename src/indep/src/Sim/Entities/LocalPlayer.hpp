#pragma once
#include "../SimEntity.h"
#include "../SimTypes.h"
#include "../../input/IFeedBack.h"
#include "../../input/ISteeringWheel.h"
#include "../../interfaces/simentities/IPlayer.h"
#include "../../interfaces/simactivities/IActivity.h"
#include "../../interfaces/simables/IAI.h"
// Native allocation is 0x8C bytes. The PC-only pursuit handle is named in the
// temporary-name journal; its type and use follow the native UpdateHud body.
class LocalPlayer : public Sim::Entity, public IPlayer, public Sim::Collision::IListener {
public:
    static void* operator new(std::size_t size) noexcept;
    static void operator delete(void* memory, std::size_t size);
    static Sim::IEntity* Construct(Sim::Param params);
    virtual void SetRenderPort(int renderport);
    virtual int GetRenderPort() const;
    virtual PlayerSettings* GetSettings() const;
    virtual int GetSettingsIndex() const;
    virtual void SetSettings(int index);
    virtual IHud* GetHud() const;
    virtual void SetHud(ePlayerHudType type);
    virtual void SetControllerPort(int port);
    virtual int GetControllerPort() const;
    virtual IFeedback* GetFFB();
    virtual ISteeringWheel* GetSteeringDevice();
    virtual ISimable* GetSimable() const;
    bool PcIsLocalPlayer() const ;
    virtual const UMath::Vector3& GetPosition() const;
    virtual bool SetPosition(const UMath::Vector3& position);
    virtual void OnAttached(IAttachable* other);
    virtual void OnDetached(IAttachable* other);
    virtual bool InGameBreaker() const;
    virtual bool CanRechargeNOS() const;
    virtual void ResetGameBreaker(bool full);
    virtual void ChargeGameBreaker(float amount);
    virtual bool ToggleGameBreaker();
    virtual void OnCollision(const Sim::Collision::Info& info);
protected:
    LocalPlayer(Sim::Param params);
    virtual ~LocalPlayer();
    virtual bool OnTask(HSIMTASK task, float dT);
    void ReleaseHud();
    void UpdateHud(float dT);
    void SetGameBreaker(bool on);
    bool CanDoGameBreaker();
    void DoGameBreaker(float dT, float dT_real);
    void DoFFB();
    bool CanUpdateForceFeedback();
    void DoRadar(bool inPursuit, bool isCoolingDown);
    void UpdateNeighbourhood();
private:
    IFeedback* mFFB;
    ISteeringWheel* mWheelDevice;
    int mRenderPort;
    int mControllerPort;
    int mSettingIndex;
    const char* mName;
    unsigned int mNeighbourhoodHash;
    IHud* mHud;
    HSIMTASK mHudTask;
    Sim::IActivity* mSpeech;
    bool mInGameBreaker;
    float mGameBreakerCharge;
    HACTIVITY mCostToStatePursuitHandle;
};

#if defined(_MSC_VER) && defined(_M_IX86)
static_assert(sizeof(LocalPlayer) == 0x8C, "Native LocalPlayer layout");
#endif

inline Sim::IEntity* LocalPlayer::Construct(Sim::Param params)
{
    return new LocalPlayer(params);
}


inline void LocalPlayer::SetRenderPort(int renderport)
{
    mRenderPort = renderport;
}


inline int LocalPlayer::GetRenderPort() const
{
    return mRenderPort;
}


inline int LocalPlayer::GetSettingsIndex() const
{
    return mSettingIndex;
}


inline void LocalPlayer::SetSettings(int index)
{
    mSettingIndex = index;
}


inline IHud* LocalPlayer::GetHud() const
{
    return mHud;
}


inline int LocalPlayer::GetControllerPort() const
{
    return mControllerPort;
}


inline ISimable* LocalPlayer::GetSimable() const
{
    return Sim::Entity::GetSimable();
}


inline const UMath::Vector3& LocalPlayer::GetPosition() const
{
    return Sim::Entity::GetPosition();
}


inline bool LocalPlayer::SetPosition(const UMath::Vector3& position)
{
    return Sim::Entity::SetPosition(position);
}


inline bool LocalPlayer::InGameBreaker() const
{
    return mInGameBreaker;
}


inline void LocalPlayer::ChargeGameBreaker(float amount)
{
    float value = amount + mGameBreakerCharge;
    float charge = value < 1.0f ? value : 1.0f;
    mGameBreakerCharge = 0.0f > charge ? 0.0f : charge;
}


inline void* LocalPlayer::operator new(std::size_t size) noexcept
{
    return gFastMem.Alloc(static_cast<unsigned int>(size), 0);
}


inline void LocalPlayer::operator delete(void* memory, std::size_t size)
{
    if (memory)
        gFastMem.Free(memory, static_cast<unsigned int>(size), 0);
}
