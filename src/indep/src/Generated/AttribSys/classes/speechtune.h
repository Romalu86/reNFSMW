#pragma once
#include "attribsys.h"
#include "../../../../libs/support/utility/UMath.h"

namespace Attrib { namespace Gen {

class speechtune : public Instance {
public:
    int& MinHavocForSuspectBehavior() const { return *reinterpret_cast<int*>(static_cast<unsigned char*>(mLayoutPtr) + 0x88); }
    float& MinTimeConsideredStopped() const { return *reinterpret_cast<float*>(static_cast<unsigned char*>(mLayoutPtr) + 0x90); }
    float& NoLOSCommentaryTime() const { return *reinterpret_cast<float*>(static_cast<unsigned char*>(mLayoutPtr) + 0xAC); }
    float& PursuitInitDelay() const { return *reinterpret_cast<float*>(static_cast<unsigned char*>(mLayoutPtr) + 0x74); }
    float& RangeForSpotterBranch() const { return *reinterpret_cast<float*>(static_cast<unsigned char*>(mLayoutPtr) + 0x68); }
    float& BURemindTime() const { return *reinterpret_cast<float*>(static_cast<unsigned char*>(mLayoutPtr) + 0x40); }
    float& SuspectOutrunRange() const { return *reinterpret_cast<float*>(static_cast<unsigned char*>(mLayoutPtr) + 0xA8); }
    float& OutcomeTrackTime() const { return *reinterpret_cast<float*>(static_cast<unsigned char*>(mLayoutPtr) + 0x64); }
    float& OutcomeFailSpeed() const { return *reinterpret_cast<float*>(static_cast<unsigned char*>(mLayoutPtr) + 0x2C); }
    float& MinPursuitDurationForBailouts() const { return *reinterpret_cast<float*>(static_cast<unsigned char*>(mLayoutPtr) + 0x58); }
    signed char& HighIntensityMark() const { return *reinterpret_cast<signed char*>(static_cast<unsigned char*>(mLayoutPtr) + 0xB0); }
    // PC attribute payload is180 bytes. Its observed typed accessors below
    // use the native byte offsets. The full original PC layout declaration is
    // unavailable; the164-byte PS2 field order must not describe this payload.
    struct _LayoutStruct;
    // Four actual PC-only property getters. Descriptive spellings are
    // provisional; these are the complete emitted return-reference bodies.
    // Native006FE760.
    float& RolloverCommentDelay() const
    { return *reinterpret_cast<float*>(static_cast<unsigned char*>(mLayoutPtr) + 0x5C); }
    // Native006FE790.
    float& MaxTurnRecognitionDistance() const
    { return *reinterpret_cast<float*>(static_cast<unsigned char*>(mLayoutPtr) + 0x4C); }
    // Native006FE7E0.
    float& MinAirborneHeightForComment() const
    { return *reinterpret_cast<float*>(static_cast<unsigned char*>(mLayoutPtr) + 0x84); }
    // Native006FE950.
    float& HighSpeedCommentThreshold() const
    { return *reinterpret_cast<float*>(static_cast<unsigned char*>(mLayoutPtr) + 0x70); }
    // Original property, native006FE7B0.
    signed char& MinContigFramesFor180() const
    { return *reinterpret_cast<signed char*>(static_cast<unsigned char*>(mLayoutPtr) + 0xB1); }

    // PC 006FE710.
    static unsigned int ClassKey() { return 0xBC683501u; }
    // PC 00704000.
    void ChangeWithDefault(unsigned int collectionkey) { Instance::Change(FindCollectionWithDefault(ClassKey(), collectionkey)); }
    // PC 006FE700.
    void Change(const Collection *collection) { Instance::Change(collection); }
    // PC 006FE680; original explicit collection constructor.
    speechtune(const Collection* collection, unsigned int msgPort, UTL::COM::IUnknown* owner) : Instance(collection, msgPort, owner)
    {
        if (!mLayoutPtr)
            mLayoutPtr = DefaultDataArea(180);
    }

    // PC 006FE6F0; explicit original destructor calls the Instance base destructor.
    ~speechtune() {}

    // PC 006FE720: named layout field +0x44.
    float& AIRacerProximity() const { return *reinterpret_cast<float*>(static_cast<unsigned char*>(mLayoutPtr) + 0x44); }

    // PC 006FE730: named layout field +0x38.
    float& BlowbyInterval() const { return *reinterpret_cast<float*>(static_cast<unsigned char*>(mLayoutPtr) + 0x38); }

    // PC 006FE750: named layout field +0x98.
    float& CrashSlowdownPct() const { return *reinterpret_cast<float*>(static_cast<unsigned char*>(mLayoutPtr) + 0x98); }

    // PC 006FE770: named layout field +0x3C.
    float& HangTimeForCommentary() const { return *reinterpret_cast<float*>(static_cast<unsigned char*>(mLayoutPtr) + 0x3C); }

    // PC 006FE7A0: named layout field +0xA4.
    float& MaxTimeFor180() const { return *reinterpret_cast<float*>(static_cast<unsigned char*>(mLayoutPtr) + 0xA4); }

    // PC 006FE7D0: named layout field +0x9C.
    float& MinHealthForCommentary() const { return *reinterpret_cast<float*>(static_cast<unsigned char*>(mLayoutPtr) + 0x9C); }

    // PC 006FE7F0: named layout field +0x48.
    float& MinIntensityCopSmash() const { return *reinterpret_cast<float*>(static_cast<unsigned char*>(mLayoutPtr) + 0x48); }

    // PC 006FE800: named layout field +0x54.
    float& MinIntensityTrafficSmash() const { return *reinterpret_cast<float*>(static_cast<unsigned char*>(mLayoutPtr) + 0x54); }

    // PC 006FE820: named layout field +0x8C.
    float& MinSpeedConsideredStopped() const { return *reinterpret_cast<float*>(static_cast<unsigned char*>(mLayoutPtr) + 0x8C); }

    // PC 006FE8B0: named layout field +0x94.
    float& PursuitDurationHighIntensity() const { return *reinterpret_cast<float*>(static_cast<unsigned char*>(mLayoutPtr) + 0x94); }

    // PC 006FE910: named layout field +0x6C.
    float& RBOutcomeTimer() const { return *reinterpret_cast<float*>(static_cast<unsigned char*>(mLayoutPtr) + 0x6C); }

    // PC 006FE920: named layout field +0x80.
    float& RBPostOutcomeResetTime() const { return *reinterpret_cast<float*>(static_cast<unsigned char*>(mLayoutPtr) + 0x80); }

    // PC 006FE930: named layout field +0x24.
    UMath::Vector2& SpeechDropoffRamp() const { return *reinterpret_cast<UMath::Vector2*>(static_cast<unsigned char*>(mLayoutPtr) + 0x24); }

    // PC 006FE940: named layout field +0x34.
    float& SpeedDiffForBlowby() const { return *reinterpret_cast<float*>(static_cast<unsigned char*>(mLayoutPtr) + 0x34); }

    // PC 006FE970: named layout field +0x7C.
    float& TimeConsideredLostNoLOS() const { return *reinterpret_cast<float*>(static_cast<unsigned char*>(mLayoutPtr) + 0x7C); }

    // PC 006FE870; original checked layout-array access.
    float& PlayerSmashSpeedRange(unsigned int index) const
    {
        Private* array = static_cast<Private*>(mLayoutPtr);
        if (index < array->GetLength())
            return reinterpret_cast<float*>(reinterpret_cast<unsigned char*>(array) + 8)[index];
        return *static_cast<float*>(DefaultDataArea(4));
    }

    // PC 006FE8C0; original checked layout-array access.
    float& PursuitInactivityTimer(unsigned int index) const
    {
        unsigned char* layout = static_cast<unsigned char*>(mLayoutPtr);
        if (index < reinterpret_cast<Private*>(layout + 0x10)->GetLength())
            return reinterpret_cast<float*>(layout + 0x18)[index];
        return *static_cast<float*>(DefaultDataArea(4));
    }

};

} }
