#pragma once
#include "../../Main/Event.h"
#include "../../../libs/support/utility/UMath.h"

class EMomentStrm : public Event
{
public:
    // Original nested type record 0x01208D38.
    struct StaticData : public Event::StaticData
    {
        const char* fAttribStrm;
        unsigned int fAttribKey;
    };
    EMomentStrm(UMath::Vector4 pPosition, UMath::Vector4 pVector, UMath::Vector4 pVelocity, unsigned int phSimable, const char* pAttribStrm, unsigned int pAttribKey);
    virtual ~EMomentStrm();
    virtual const char* GetEventName() const;
private:
    UMath::Vector4 fPosition;
    UMath::Vector4 fVector;
    UMath::Vector4 fVelocity;
    unsigned int fhSimable;
    const char* fAttribStrm;
    unsigned int fAttribKey;
};
