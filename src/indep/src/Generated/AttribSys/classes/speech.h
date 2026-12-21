#pragma once
#include "attribsys.h"
#include <cstddef>

// Original enum values; declaration-owner placement remains pending.
enum SPCHType_1_EventID
{
    kSPCH1_EventID_Acknowledge = 57,
    kSPCH1_EventID_Spotter = 58,
    kSPCH1_EventID_SpotterReply = 59,
    kSPCH1_EventID_InitPursuit = 61,
    kSPCH1_EventID_PrimaryEngage = 62,
    kSPCH1_EventID_Bullhorn = 64,
    kSPCH1_EventID_SelfStrategy = 66,
    kSPCH1_EventID_CallForBU = 67,
    kSPCH1_EventID_UnitBUReply = 68,
    kSPCH1_EventID_DispPursuitEscalation = 70,
    kSPCH1_EventID_BUReminder = 73,
    kSPCH1_EventID_DispBackupUpdate = 74,
    kSPCH1_EventID_CallForRB = 76,
    kSPCH1_EventID_DispRBReply = 77,
    kSPCH1_EventID_DispRBUpdate = 78,
    kSPCH1_EventID_RBApproach = 79,
    kSPCH1_EventID_RBEngage = 80,
    kSPCH1_EventID_CallForSafety = 81,
    kSPCH1_EventID_ProjectileLaunch = 82,
    kSPCH1_EventID_InitStrategy = 83,
    kSPCH1_EventID_CallToPosition = 84,
    kSPCH1_EventID_CallToPositionRem = 86,
    kSPCH1_EventID_StrategyExecute = 89,
    kSPCH1_EventID_AnticipateSuccess = 90,
    kSPCH1_EventID_OutcomeFail = 93,
    kSPCH1_EventID_StrategyReset = 94,
    kSPCH1_EventID_Arrest = 95,
    kSPCH1_EventID_DispArrestReply = 96,
    kSPCH1_EventID_CollisionWorld = 98,
    kSPCH1_EventID_DispPursuitUpdate = 99,
    kSPCH1_EventID_PursuitUpdateRep = 100,
    kSPCH1_EventID_Disp911Report = 102,
    kSPCH1_EventID_Unit911Reply = 103,
    kSPCH1_EventID_SuspectUTurn = 104,
    kSPCH1_EventID_SuspectOutrun = 105,
    kSPCH1_EventID_LostVisual = 106,
    kSPCH1_EventID_RegainVisual = 107,
    kSPCH1_EventID_LostSuspect = 108,
    kSPCH1_EventID_CallForEV = 112,
    kSPCH1_EventID_IntentToRam = 113,
    kSPCH1_EventID_Bailout = 114,
    kSPCH1_EventID_FocusChange = 115,
    kSPCH1_EventID_SuspectBehaviour = 116,
    kSPCH1_EventID_DriverHistory = 118,
    kSPCH1_EventID_PursuitApproaching = 119,
    kSPCH1_EventID_ProjectileHit = 120,
    kSPCH1_EventID_ProjectileMiss = 144,
    kSPCH1_EventID_RBReminder = 145,
    kSPCH1_EventID_BUArrives = 150,
    kSPCH1_EventID_RBAverted = 152,
    kSPCH1_EventID_Interrupt = 153,
    kSPCH1_EventID_AttmptVehStp = 154,
    kSPCH1_EventID_VehicleReport = 155,
    kSPCH1_EventID_LocationReport = 158,
    kSPCH1_EventID_SuspectConfirmed = 159,
    kSPCH1_EventID_ReInitPursuit = 160,
    kSPCH1_EventID_InitialCallForBU = 161,
    kSPCH1_EventID_NegativeBUReply = 162,
    kSPCH1_EventID_NegativeRBReply = 163,
    kSPCH1_EventID_UnitDisabled = 164,
    kSPCH1_EventID_BailoutDeny = 165,
    kSPCH1_EventID_OffroadMoment = 166,
    kSPCH1_EventID_HeliLostVisual = 169,
    kSPCH1_EventID_HeliIntentToBail = 170,
    kSPCH1_EventID_SwarmingReply = 171,
    kSPCH1_EventID_AnticipateFail = 173,
    kSPCH1_EventID_DispGoAhead = 174,
    kSPCH1_EventID_HeliSelfStrategy = 175,
    kSPCH1_EventID_HeliBailout = 176,
    kSPCH1_EventID_HeliSwarming = 177,
    kSPCH1_EventID_HeliSpotter = 178,
    kSPCH1_EventID_HeliHazardAlert = 179,
    kSPCH1_EventID_DispTimeExpired = 180,
    kSPCH1_EventID_DispPursEscGen = 181,
    kSPCH1_EventID_VehicleReportTag = 182,
    kSPCH1_EventID_DispBreakAway = 183,
    kSPCH1_EventID_DispBackupReply = 184,
    kSPCH1_EventID_StaticInterrupt = 185,
    kSPCH1_EventID_InterruptRam = 186,
    kSPCH1_EventID_E3_Setup = 197,
    kSPCH1_EventID_InterruptRamHigh = 198,
    kSPCH1_EventID_RegainVisualInterrupt = 200,
    kSPCH1_EventID_CellCall = 204,
    kSPCH1_EventID_InitialCallForBU_MS = 205,
    kSPCH1_EventID_InterruptRam_RE = 206,
    kSPCH1_EventID_InterruptRam_HO = 207,
    kSPCH1_EventID_InterruptRam_SS = 208,
    kSPCH1_EventID_InterruptRam_TB = 209,
    kSPCH1_EventID_CollWorld_Civi = 210,
    kSPCH1_EventID_CollWorld_Spin = 211,
    kSPCH1_EventID_CollWorld_Air = 212,
    kSPCH1_EventID_CollWorld_Flip = 213,
    kSPCH1_EventID_Spotted = 214,
    kSPCH1_EventID_BullhornPrefix = 215,
    kSPCH1_EventID_SpotterWanted = 216,
    kSPCH1_EventID_SuspectBrake = 217,
    kSPCH1_EventID_CallForRB_sub = 218,
    kSPCH1_EventID_WeatherReport = 219,
    kSPCH1_EventID_HeatJump = 220,
    kSPCH1_EventID_CallForSwarming = 221,
    kSPCH1_EventID_BullhornArrest = 222,
    kSPCH1_EventID_DispJurisShift = 223,
    kSPCH1_EventID_DispEVReply = 224,
    kSPCH1_EventID_DispNoVehDescrip = 225,
    kSPCH1_EventID_DispCustPaint = 226,
    kSPCH1_EventID_DispSubRB = 227,
    kSPCH1_EventID_DispBUETA = 228,
    kSPCH1_EventID_DispHeliBUETA = 229,
    kSPCH1_EventID_HeliQuadrent = 230,
    kSPCH1_EventID_HeliQuadrentMoving = 231,
    kSPCH1_EventID_MoreDetails = 232,
    kSPCH1_EventID_DirectionHigh = 233,
    kSPCH1_EventID_SuperPursuitReply = 234,
    kSPCH1_EventID_SwarmingReplyFollow = 235,
    kSPCH1_EventID_QuadrentForming = 236,
    kSPCH1_EventID_SuspectPossiblyGone = 237,
    kSPCH1_EventID_QuadrentMoving = 238,
    kSPCH1_EventID_OtherLead = 239,
    kSPCH1_EventID_PossibleSuspect = 240,
    kSPCH1_EventID_WrongSuspect = 241,
    kSPCH1_EventID_SuspectGone = 242,
    kSPCH1_EventID_RBWarning = 243,
    kSPCH1_EventID_RBPosition = 244,
    kSPCH1_EventID_ExtraRBEngage = 245,
    kSPCH1_EventID_ExtraRBAverted = 246,
    kSPCH1_EventID_CrossBUReply = 247,
    kSPCH1_EventID_CrossFailReply = 248,
    kSPCH1_EventID_CrossRBFailReply = 249,
    kSPCH1_EventID_CrossPursuitEsc = 250,
    kSPCH1_EventID_CrossSelfStrategy = 251,
    kSPCH1_EventID_CrossMultiStrategy = 252,
    kSPCH1_EventID_CrossBailoutDeny_sub = 254,
    kSPCH1_EventID_Disp911CsPnt = 255,
    kSPCH1_EventID_Disp911NoDescrip = 256,
    kSPCH1_EventID_DispVehDescrip = 257,
    kSPCH1_EventID_DispVehDescripVinyls = 258,
    kSPCH1_EventID_HeliBullhornArrest = 259,
    kSPCH1_EventID_D_Day = 260,
    kSPCH1_EventID_DispIntroRace = 263,
    kSPCH1_EventID_MaxEventID = 264
};

namespace Attrib { namespace Gen {

class speech : public Instance {
public:
    SPCHType_1_EventID& SpeechID() const;
    struct _LayoutStruct
    {
        const char* CollectionName;
        SPCHType_1_EventID SpeechID;
        float dependencyWindow;
        float expiry;
        float CullingRange;
        float Interval;
        short priority;
        bool DoNotDropout;
    };
    static_assert(sizeof(_LayoutStruct)==28, "speech layout size");
    static_assert(offsetof(_LayoutStruct,priority)==24, "speech priority position");
    static_assert(offsetof(_LayoutStruct,DoNotDropout)==26, "speech dropout position");
    float DependencyWindow() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->dependencyWindow; }
    float& expiry() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->expiry; }
    float& CullingRange() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->CullingRange; }
    float& Interval() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->Interval; }
    // PC 004AAFC0.
    static unsigned int ClassKey() { return 0xC593DD47u; }
    // PC 006FE050; original own-header definition scope retained.
    bool& cache_OnCreate() const
    {
        bool* value = static_cast<bool*>(GetAttributePointer(0xB6F42D73u, 0));
        if (!value)
            value = static_cast<bool*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    // PC 006FE070; original own-header definition scope retained.
    unsigned char& Clarity() const
    {
        unsigned char* value = static_cast<unsigned char*>(GetAttributePointer(0xFE3254EAu, 0));
        if (!value)
            value = static_cast<unsigned char*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    // PC 006FE0B0; original own-header definition scope retained.
    float& DeadAir() const
    {
        float* value = static_cast<float*>(GetAttributePointer(0x793293DDu, 0));
        if (!value)
            value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    // PC 006FE0D0; original own-header definition scope retained.
    RefSpec& DepFollow(unsigned int index) const
    {
        RefSpec* value = static_cast<RefSpec*>(GetAttributePointer(0xC8C5D475u, index));
        if (!value)
            value = static_cast<RefSpec*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    // PC 006FE160; original own-header definition scope retained.
    float& EnforceDeadAir() const
    {
        float* value = static_cast<float*>(GetAttributePointer(0xDB3BD2F3u, 0));
        if (!value)
            value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    // PC 006FE190; original own-header definition scope retained.
    float& InitDelay() const
    {
        float* value = static_cast<float*>(GetAttributePointer(0xFFBDAD32u, 0));
        if (!value)
            value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    // PC 006FE1B0; original own-header definition scope retained.
    bool& interrupt() const
    {
        bool* value = static_cast<bool*>(GetAttributePointer(0xAECBB4ADu, 0));
        if (!value)
            value = static_cast<bool*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    // PC 006FE1D0; original own-header definition scope retained.
    bool& Interruptable() const
    {
        bool* value = static_cast<bool*>(GetAttributePointer(0x87930ED2u, 0));
        if (!value)
            value = static_cast<bool*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    // PC 006FE200; original own-header definition scope retained.
    signed char& MaxHeat() const
    {
        signed char* value = static_cast<signed char*>(GetAttributePointer(0x77F20778u, 0));
        if (!value)
            value = static_cast<signed char*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    // PC 006FE220; original own-header definition scope retained.
    int& MaxPlayback() const
    {
        int* value = static_cast<int*>(GetAttributePointer(0x7E18C2F8u, 0));
        if (!value)
            value = static_cast<int*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    // PC 006FE240; original own-header definition scope retained.
    float& MaxPlayerSpeed() const
    {
        float* value = static_cast<float*>(GetAttributePointer(0xB9BEFDE0u, 0));
        if (!value)
            value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    // PC 006FE260; original own-header definition scope retained.
    signed char& MinHeat() const
    {
        signed char* value = static_cast<signed char*>(GetAttributePointer(0x69603485u, 0));
        if (!value)
            value = static_cast<signed char*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    // PC 006FE280; original own-header definition scope retained.
    float& MinPlayerSpeed() const
    {
        float* value = static_cast<float*>(GetAttributePointer(0x0994E624u, 0));
        if (!value)
            value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    // PC 006FE2A0; original own-header definition scope retained.
    bool& OnScreenOnly() const
    {
        bool* value = static_cast<bool*>(GetAttributePointer(0x4B331604u, 0));
        if (!value)
            value = static_cast<bool*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    // PC 006FE2C0; original own-header definition scope retained.
    bool& Pan() const
    {
        bool* value = static_cast<bool*>(GetAttributePointer(0x4D663BFCu, 0));
        if (!value)
            value = static_cast<bool*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    // PC 006FE2F0; original own-header definition scope retained.
    bool& RadioChirp() const
    {
        bool* value = static_cast<bool*>(GetAttributePointer(0x2976B959u, 0));
        if (!value)
            value = static_cast<bool*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    // PC 006FE310; original own-header definition scope retained.
    RefSpec& RecallList(unsigned int index) const
    {
        RefSpec* value = static_cast<RefSpec*>(GetAttributePointer(0x4710D6D5u, index));
        if (!value)
            value = static_cast<RefSpec*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    // PC 006FE390; original own-header definition scope retained.
    bool& reqLOS() const
    {
        bool* value = static_cast<bool*>(GetAttributePointer(0xE0241FC1u, 0));
        if (!value)
            value = static_cast<bool*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    // PC 004B8880; original explicit key constructor.
    speech(unsigned int collectionKey, unsigned int msgPort, UTL::COM::IUnknown* owner) : Instance(FindCollection(ClassKey(), collectionKey), msgPort, owner)
    {
        if (!mLayoutPtr)
            mLayoutPtr = DefaultDataArea(28);
    }

    // PC 004AAFB0; explicit original destructor calls the Instance base destructor.
    ~speech() {}

    // PC 006FE0F0.
    unsigned int Num_DepFollow() const { return Get(0xC8C5D475u).GetLength(); }

    // PC 006FE330.
    unsigned int Num_RecallList() const { return Get(0x4710D6D5u).GetLength(); }

    // PC 006FE150: named layout field +0x1A.
    bool& DoNotDropout() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->DoNotDropout; }

    // PC 006FE2E0: named layout field +0x18.
    short& priority() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->priority; }

};

} }

// R24 native effect and original own header definition scope.
inline SPCHType_1_EventID& Attrib::Gen::speech::SpeechID() const
{
    return static_cast<_LayoutStruct*>(mLayoutPtr)->SpeechID;
}
