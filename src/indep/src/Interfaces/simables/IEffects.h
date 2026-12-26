#pragma once
#include "../../../libs/support/utility/UCOM.h"
#include "../../../libs/support/utility/UMath.h"
class SimSurface;
class ISimable;

class IEffects : public UTL::COM::IUnknown
{
public:
    static void* _IHandle();
    virtual void HitGround(const SimSurface& surface, const SimSurface& otherSurface, float impulse,
                           const UMath::Vector3& position, const UMath::Vector3& velocity, const UMath::Vector3& normal) = 0;
    virtual void HitWorld(const SimSurface& surface, const SimSurface& otherSurface, float impulse,
                          const UMath::Vector3& position, const UMath::Vector3& velocity, const UMath::Vector3& normal) = 0;
    virtual void HitObject(const SimSurface& surface, const SimSurface& otherSurface, ISimable* simable, float impulse,
                           const UMath::Vector3& position, const UMath::Vector3& velocity, const UMath::Vector3& normal) = 0;
    virtual void ScrapeObject(const SimSurface& surface, const SimSurface& otherSurface, ISimable* simable,
                              const UMath::Vector3& position, const UMath::Vector3& velocity, const UMath::Vector3& normal) = 0;
    virtual void ScrapeGround(const SimSurface& surface, const SimSurface& otherSurface,
                              const UMath::Vector3& position, const UMath::Vector3& velocity, const UMath::Vector3& normal) = 0;
    virtual void ScrapeWorld(const SimSurface& surface, const SimSurface& otherSurface,
                             const UMath::Vector3& position, const UMath::Vector3& velocity, const UMath::Vector3& normal) = 0;
    virtual void Purge() = 0;
protected:
    IEffects(UTL::COM::Object* object);
    virtual ~IEffects();
private:
    IEffects(const IEffects& effects);
    IEffects& operator=(const IEffects& other);
};

inline void* IEffects::_IHandle()
{
    return reinterpret_cast<void*>(&IEffects::_IHandle);
}
