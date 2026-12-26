#pragma once
#include "../../../Identifiers/Attributes.hpp"
#include "../../../Identifiers/Sound.hpp"
#include "attribsys.h"
#include "../../../../libs/support/utility/UMath.h"

namespace Attrib { namespace Gen {

class speechtune : public Instance {
public:
    int& MinHavocForSuspectBehavior() const { return *reinterpret_cast<int*>(static_cast<unsigned char*>(mLayoutPtr) + SPEECH_TUNE_OFFSET_MIN_HAVOC_FOR_SUSPECT_BEHAVIOR); }
    float& MinTimeConsideredStopped() const { return *reinterpret_cast<float*>(static_cast<unsigned char*>(mLayoutPtr) + SPEECH_TUNE_OFFSET_MIN_TIME_CONSIDERED_STOPPED); }
    float& NoLOSCommentaryTime() const { return *reinterpret_cast<float*>(static_cast<unsigned char*>(mLayoutPtr) + SPEECH_TUNE_OFFSET_NO_LOS_COMMENTARY_TIME); }
    float& PursuitInitDelay() const { return *reinterpret_cast<float*>(static_cast<unsigned char*>(mLayoutPtr) + SPEECH_TUNE_OFFSET_PURSUIT_INIT_DELAY); }
    float& RangeForSpotterBranch() const { return *reinterpret_cast<float*>(static_cast<unsigned char*>(mLayoutPtr) + SPEECH_TUNE_OFFSET_RANGE_FOR_SPOTTER_BRANCH); }
    float& BURemindTime() const { return *reinterpret_cast<float*>(static_cast<unsigned char*>(mLayoutPtr) + SPEECH_TUNE_OFFSET_BU_REMIND_TIME); }
    float& SuspectOutrunRange() const { return *reinterpret_cast<float*>(static_cast<unsigned char*>(mLayoutPtr) + SPEECH_TUNE_OFFSET_SUSPECT_OUTRUN_RANGE); }
    float& OutcomeTrackTime() const { return *reinterpret_cast<float*>(static_cast<unsigned char*>(mLayoutPtr) + SPEECH_TUNE_OFFSET_OUTCOME_TRACK_TIME); }
    float& OutcomeFailSpeed() const { return *reinterpret_cast<float*>(static_cast<unsigned char*>(mLayoutPtr) + SPEECH_TUNE_OFFSET_OUTCOME_FAIL_SPEED); }
    float& MinPursuitDurationForBailouts() const { return *reinterpret_cast<float*>(static_cast<unsigned char*>(mLayoutPtr) + SPEECH_TUNE_OFFSET_MIN_PURSUIT_DURATION_FOR_BAILOUTS); }
    signed char& HighIntensityMark() const { return *reinterpret_cast<signed char*>(static_cast<unsigned char*>(mLayoutPtr) + SPEECH_TUNE_OFFSET_HIGH_INTENSITY_MARK); }

    struct _LayoutStruct;

    float& RolloverCommentDelay() const
    { return *reinterpret_cast<float*>(static_cast<unsigned char*>(mLayoutPtr) + SPEECH_TUNE_OFFSET_ROLLOVER_COMMENT_DELAY); }

    float& MaxTurnRecognitionDistance() const
    { return *reinterpret_cast<float*>(static_cast<unsigned char*>(mLayoutPtr) + SPEECH_TUNE_OFFSET_MAX_TURN_RECOGNITION_DISTANCE); }

    float& MinAirborneHeightForComment() const
    { return *reinterpret_cast<float*>(static_cast<unsigned char*>(mLayoutPtr) + SPEECH_TUNE_OFFSET_MIN_AIRBORNE_HEIGHT_FOR_COMMENT); }

    float& HighSpeedCommentThreshold() const
    { return *reinterpret_cast<float*>(static_cast<unsigned char*>(mLayoutPtr) + SPEECH_TUNE_OFFSET_HIGH_SPEED_COMMENT_THRESHOLD); }

    signed char& MinContigFramesFor180() const
    { return *reinterpret_cast<signed char*>(static_cast<unsigned char*>(mLayoutPtr) + SPEECH_TUNE_OFFSET_MIN_CONTIG_FRAMES_FOR180); }

    static unsigned int ClassKey() { return ATTR_CLASS_SPEECH_TUNE; }

    void ChangeWithDefault(unsigned int collectionkey) { Instance::Change(FindCollectionWithDefault(ClassKey(), collectionkey)); }

    void Change(const Collection *collection) { Instance::Change(collection); }

    speechtune(const Collection* collection, unsigned int msgPort, UTL::COM::IUnknown* owner) : Instance(collection, msgPort, owner)
    {
        if (!mLayoutPtr)
            mLayoutPtr = DefaultDataArea(180);
    }

    ~speechtune() {}

    float& AIRacerProximity() const { return *reinterpret_cast<float*>(static_cast<unsigned char*>(mLayoutPtr) + SPEECH_TUNE_OFFSET_AI_RACER_PROXIMITY); }

    float& BlowbyInterval() const { return *reinterpret_cast<float*>(static_cast<unsigned char*>(mLayoutPtr) + SPEECH_TUNE_OFFSET_BLOWBY_INTERVAL); }

    float& CrashSlowdownPct() const { return *reinterpret_cast<float*>(static_cast<unsigned char*>(mLayoutPtr) + SPEECH_TUNE_OFFSET_CRASH_SLOWDOWN_PCT); }

    float& HangTimeForCommentary() const { return *reinterpret_cast<float*>(static_cast<unsigned char*>(mLayoutPtr) + SPEECH_TUNE_OFFSET_HANG_TIME_FOR_COMMENTARY); }

    float& MaxTimeFor180() const { return *reinterpret_cast<float*>(static_cast<unsigned char*>(mLayoutPtr) + SPEECH_TUNE_OFFSET_MAX_TIME_FOR180); }

    float& MinHealthForCommentary() const { return *reinterpret_cast<float*>(static_cast<unsigned char*>(mLayoutPtr) + SPEECH_TUNE_OFFSET_MIN_HEALTH_FOR_COMMENTARY); }

    float& MinIntensityCopSmash() const { return *reinterpret_cast<float*>(static_cast<unsigned char*>(mLayoutPtr) + SPEECH_TUNE_OFFSET_MIN_INTENSITY_COP_SMASH); }

    float& MinIntensityTrafficSmash() const { return *reinterpret_cast<float*>(static_cast<unsigned char*>(mLayoutPtr) + SPEECH_TUNE_OFFSET_MIN_INTENSITY_TRAFFIC_SMASH); }

    float& MinSpeedConsideredStopped() const { return *reinterpret_cast<float*>(static_cast<unsigned char*>(mLayoutPtr) + SPEECH_TUNE_OFFSET_MIN_SPEED_CONSIDERED_STOPPED); }

    float& PursuitDurationHighIntensity() const { return *reinterpret_cast<float*>(static_cast<unsigned char*>(mLayoutPtr) + SPEECH_TUNE_OFFSET_PURSUIT_DURATION_HIGH_INTENSITY); }

    float& RBOutcomeTimer() const { return *reinterpret_cast<float*>(static_cast<unsigned char*>(mLayoutPtr) + SPEECH_TUNE_OFFSET_RB_OUTCOME_TIMER); }

    float& RBPostOutcomeResetTime() const { return *reinterpret_cast<float*>(static_cast<unsigned char*>(mLayoutPtr) + SPEECH_TUNE_OFFSET_RB_POST_OUTCOME_RESET_TIME); }

    UMath::Vector2& SpeechDropoffRamp() const { return *reinterpret_cast<UMath::Vector2*>(static_cast<unsigned char*>(mLayoutPtr) + SPEECH_TUNE_OFFSET_SPEECH_DROPOFF_RAMP); }

    float& SpeedDiffForBlowby() const { return *reinterpret_cast<float*>(static_cast<unsigned char*>(mLayoutPtr) + SPEECH_TUNE_OFFSET_SPEED_DIFF_FOR_BLOWBY); }

    float& TimeConsideredLostNoLOS() const { return *reinterpret_cast<float*>(static_cast<unsigned char*>(mLayoutPtr) + SPEECH_TUNE_OFFSET_TIME_CONSIDERED_LOST_NO_LOS); }

    float& PlayerSmashSpeedRange(unsigned int index) const
    {
        Private* array = static_cast<Private*>(mLayoutPtr);
        if (index < array->GetLength())
            return reinterpret_cast<float*>(reinterpret_cast<unsigned char*>(array) + 8)[index];
        return *static_cast<float*>(DefaultDataArea(4));
    }

    float& PursuitInactivityTimer(unsigned int index) const
    {
        unsigned char* layout = static_cast<unsigned char*>(mLayoutPtr);
        if (index < reinterpret_cast<Private*>(layout + SPEECH_TUNE_OFFSET_PURSUIT_INACTIVITY_TIMER_ARRAY)->GetLength())
            return reinterpret_cast<float*>(layout + SPEECH_TUNE_OFFSET_PURSUIT_INACTIVITY_TIMER_VALUES)[index];
        return *static_cast<float*>(DefaultDataArea(4));
    }

};

} }
