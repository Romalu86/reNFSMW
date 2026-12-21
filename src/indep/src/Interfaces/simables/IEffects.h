#pragma once
#include "../../../libs/support/utility/UCOM.h"
#include "../../../libs/support/utility/UMath.h"
class SimSurface;
class ISimable;

// Original FDR23 type01370288 and IEffects.h own source scopes.
class IEffects : public UTL::COM::IUnknown
{
public:
    static void* _IHandle();
    virtual void HitGround(const SimSurface&, const SimSurface&, float,
                           const UMath::Vector3&, const UMath::Vector3&, const UMath::Vector3&) = 0;
    virtual void HitWorld(const SimSurface&, const SimSurface&, float,
                          const UMath::Vector3&, const UMath::Vector3&, const UMath::Vector3&) = 0;
    virtual void HitObject(const SimSurface&, const SimSurface&, ISimable*, float,
                           const UMath::Vector3&, const UMath::Vector3&, const UMath::Vector3&) = 0;
    virtual void ScrapeObject(const SimSurface&, const SimSurface&, ISimable*,
                              const UMath::Vector3&, const UMath::Vector3&, const UMath::Vector3&) = 0;
    virtual void ScrapeGround(const SimSurface&, const SimSurface&,
                              const UMath::Vector3&, const UMath::Vector3&, const UMath::Vector3&) = 0;
    virtual void ScrapeWorld(const SimSurface&, const SimSurface&,
                             const UMath::Vector3&, const UMath::Vector3&, const UMath::Vector3&) = 0;
    virtual void Purge() = 0;
protected:
    IEffects(UTL::COM::Object*);
    virtual ~IEffects();
private:
    IEffects(const IEffects&);
    IEffects& operator=(const IEffects&);
};

// Native00668A90..00668A96 returns the original interface-token function.
inline void* IEffects::_IHandle()
{
    return reinterpret_cast<void*>(&IEffects::_IHandle);
}
