#pragma once
#include "GRuntimeInstance.h"
#include "../../libs/support/utility/UMath.h"

class GMarker : public GRuntimeInstance
{
public:
    GMarker(const unsigned int& key);
    virtual ~GMarker();
    virtual GameplayObjType GetType() const { return kGameplayObjType_Marker; }
    const UMath::Vector3& GetPosition() const { return mPosition; }
    const UMath::Vector3& GetDirection() const { return mDirection; }
private:
    UMath::Vector3 mPosition;
    UMath::Vector3 mDirection;
};

#if defined(_M_IX86) || defined(__i386__)
static_assert(sizeof(GMarker) == 64, "PC marker layout");
#endif
