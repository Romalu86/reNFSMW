#pragma once
#include "../generated/attribsys/classes/speech.h"
#include "../eaxsound/AudioMemBase.hpp"
#include "../../libs/support/utility/UMath.h"
#include <cstddef>
#include "../misc/Timer.hpp"
struct HSIMABLE__;
namespace Csis {
enum Type_heat_level { Type_heat_level_2=1, Type_heat_level_3=2, Type_heat_level_4=4, Type_heat_level_5=8, Type_heat_level_6=16, Type_heat_level_7=32, Type_heat_level_8=64, Type_heat_level_9=128, Type_heat_level_10=256 };
enum Type_code { Type_code_Use_10_code=1, Type_code_dont_use_10_code=2 };
}
namespace Speech {
struct Battalion {
    Battalion(int battalion,int unit) : name(battalion),number(unit) {}
    int name, number;
};
}
class EAXCharacter : public AudioMemBase {
public:
    EAXCharacter(int speaker, HSIMABLE__* handle, int callsign, int unit);
    static void* operator new(std::size_t size);
    static void operator delete(void* memory);
    ~EAXCharacter() ;
    virtual void Ack();
    virtual void Deny();
    virtual void InterruptStatic();
    virtual void InterruptExpletive();
    virtual void InterruptViolent();
    virtual void InterruptComposedLow();
    virtual void InterruptComposedHigh();
    virtual void DriverHistory();
    virtual void HeatJump(Csis::Type_heat_level level);
    virtual HSIMABLE__* GetHandle();
    virtual void SetHandle(HSIMABLE__* handle);
    virtual int GetSpeakerID();
    virtual int GetCallsign();
    virtual int GetUnitNumber();
    virtual void SetCallsign(int callsign);
    virtual void SetUnitNumber(int unit);
    virtual void SetSpeakerID(int speaker);
    virtual void SetPosition(const UMath::Vector3& pos);
    virtual UMath::Vector3 GetPosition();
    virtual void SetSpeed(float speed);
    virtual void Update();
    virtual float GetDistance();
    virtual float GetHealth();
    virtual bool IsActive();
    virtual void SetActive(bool active);
    virtual float GetSpeed();
    virtual bool IsDead();
    virtual bool HasLOS();
    virtual void SetLOS(bool los);
    virtual Csis::Type_code GetRandomizedCode();
    virtual void Reset();
protected:
    int mTimeLastSpoken, mLastEvent, mSpeakerID;
    HSIMABLE__* mHandle;
    Speech::Battalion mCallsign;
    UMath::Vector3 mPos;
    float mSpeed, mDistance, mHealth;
    bool mDestroyed, mActive, mSuspectLOS;
private:
    EAXCharacter(const EAXCharacter&);
    EAXCharacter& operator=(const EAXCharacter&);
};


inline HSIMABLE__* EAXCharacter::GetHandle()
{
    return mHandle;
}


inline void EAXCharacter::SetHandle(HSIMABLE__* handle)
{
    mHandle = handle;
}


inline int EAXCharacter::GetSpeakerID()
{
    return mSpeakerID;
}


inline int EAXCharacter::GetCallsign()
{
    return mCallsign.name;
}


inline int EAXCharacter::GetUnitNumber()
{
    return mCallsign.number;
}


inline void EAXCharacter::SetCallsign(int callsign)
{
    mCallsign.name = callsign;
}


inline void EAXCharacter::SetUnitNumber(int unit)
{
    mCallsign.number = unit;
}


inline void EAXCharacter::SetSpeakerID(int speaker)
{
    mSpeakerID = speaker;
}


inline void EAXCharacter::SetPosition(const UMath::Vector3& pos)
{
    mPos = pos;
}


inline UMath::Vector3 EAXCharacter::GetPosition()
{
    return mPos;
}


inline void EAXCharacter::SetSpeed(float speed)
{
    mSpeed = speed;
}


inline float EAXCharacter::GetDistance()
{
    return mDistance;
}


inline float EAXCharacter::GetHealth()
{
    return mHealth;
}


inline bool EAXCharacter::IsActive()
{
    return mActive;
}


inline void EAXCharacter::SetActive(bool active)
{
    mActive = active;
}


inline float EAXCharacter::GetSpeed()
{
    return mSpeed;
}


inline bool EAXCharacter::IsDead()
{
    return mDestroyed;
}


inline bool EAXCharacter::HasLOS()
{
    return mSuspectLOS;
}


inline void EAXCharacter::SetLOS(bool los)
{
    mSuspectLOS = los;
}


inline Csis::Type_code EAXCharacter::GetRandomizedCode()
{
    return Csis::Type_code_dont_use_10_code;
}

// Original Csis declarations used by these event consumers; package owner placement pending.
namespace Csis {
struct InterfaceId;
class FunctionHandle;
enum Type_intensity { Type_intensity_Normal=1, Type_intensity_High=2 };
enum Type_region { Type_region_College_Town=1, Type_region_Coastal=2, Type_region_City=4, Type_region_Alpine=8 };
enum Type_yes_no { Type_yes_no_Yes_True=1, Type_yes_no_No_False=2 };
struct AcknowledgeStruct { int speaker_id; Type_intensity intensity; Type_yes_no yes_no; };
struct Interrupts_StaticInterruptStruct {};
struct Interrupts_InterruptRamStruct { int speaker_id; };
struct Interrupts_InterruptRamHighStruct { int speaker_id; };
struct Interrupts_InterruptStruct { int speaker_id; Type_intensity intensity; };
struct AnytimeEvents_DriverHistoryStruct { int speaker_id; Type_region region; };
extern InterfaceId AcknowledgeId, Interrupts_StaticInterruptId, Interrupts_InterruptRamId, Interrupts_InterruptRamHighId, Interrupts_InterruptId, AnytimeEvents_DriverHistoryId;
extern FunctionHandle gAcknowledgeHandle, gInterrupts_StaticInterruptHandle, gInterrupts_InterruptRamHandle, gInterrupts_InterruptRamHighHandle, gInterrupts_InterruptHandle, gAnytimeEvents_DriverHistoryHandle;
}

enum RoadNames { untagged=0, on_Highway99=1, thru_Campus_Interchange=2, on_Kilgore_Bridge=3, thru_Camden_Interchange=4, thru_Petersburg_Interchange=5, thru_Stadium_Interchange=6, past_Ironwood_Estates=7, past_Hillcrest=8, on_Hillcrest_Drive=9, on_Union_Row=10, past_Rosewood_Park=11, on_Clubhouse_Road=12, on_Campus_Circle=13, on_Campus_Way=14, on_Chancellor_Way=15, past_Rosewood_College_Hospital=16, past_Rosewood_College_Research_Center=17, past_Diamond_Park=18, on_State_Street=19, on_Hollis_Blvd=20, on_Rockridge_Drive=21, past_Heritage_Heights=22, past_Highlander_Stadium=23, past_Hickley_Field=24, on_Stadium_Blvd=25, past_Forest_Green_Country_Club=26, past_Rosewood_Bus_Station=27, on_Boundary_Road=28, past_Boundary_Mall=29, on_Riverside_Drive=30, on_Bristol_Road=31, on_North_Bay_Road=32, on_Cannery_Way=33, through_Dunwich_Village=34, on_Fisher_Road=35, through_North_Bay=36, past_North_Bay_Cannery=37, over_Seagate_Bridge=38, on_Route_55=39, on_Chase_Road=40, past_Asylum=41, past_Horn=42, past_Camden_Beach=43, on_Coast_Road=44, past_Ocean_Hills=45, on_Ocean_Hills_Drive=46, thru_Boardwalk=47, over_Seaside_bridge=48, on_Seaside_Highway=49, past_Beacon_Point=50, past_Beacon_Point_Marina=51, on_Harbour_Road=52, past_Shipyard=53, thru_Camden_Tunnel=54, over_Bay_Bridge=55, on_Camden_Tunnel_Road=56, on_Bayshore_Blvd=57, over_Terminal_Bridge=58, past_Omega_Power_Station=59, past_Penitentiary=60, by_Smugglers_Wharf=61, past_Omega_Industries=62, past_Point_Camden_trainyard=63, on_Highway_201=64, thru_Valley_Interchange=65, thru_Lyons_Tunnel=66, over_Ironhorse_Bridge=67, on_Hastings_Road=68, on_Warrant_Road=69, on_Lennox_Road=70, near_Grand_Terrace=71, past_Projects=72, on_Bond_Blvd=73, past_City_Park=74, past_Fairmount_Bowl=75, past_Riverfront_Stadium=76, through_Little_Italy=77, thru_Financial_District=78, through_Downtown=79, through_Century_Square=80, Seaside_Interchange=81, on_I17=82, thru_Student_Housing=83, thru_Skyview_Interchange=84, over_Beacon_Bridge=85, past_Cascade_Park=86, on_Waterfront_Road=87, offroad_Gas_Station=88, offroad_Campus=89, offroad_Golf_Course=90, offroad_Hospital=91, offroad_Strip_Mall=92, offroad_Stadium=93, offroad_Park=94, offroad_Trailer_Park=95, offroad_Junkyard=96, offroad_Boatyard=97, offroad_Refinery=98, offroad_Trainyard=99, offroad_Boardwalk=100, offroad_Beach=101, offroad_Subway=102, offroad_Hotel=103, offroad_Museum=104, offroad_Police_Station=105, offroad_Hydro_Plant=106, MAX_ROADNAMES=107 };

namespace Speech { enum SpeakerID { Dispatch=1, Heli=2, Primary1=3, Primary2=4, Primary3=5, Secondary1=6, Secondary2=7, Secondary3=8, Cross=9, NUM_SPEAKER_ID=10 }; }

class EAXCop : public EAXCharacter {
  public:
    EAXCop(int speakerID, HSIMABLE__* handle, int bID, int cID);
    ~EAXCop() ;

    bool operator<(const EAXCop &from) const ;

    virtual void AttemptVehicleStop();
    virtual void VehicleReport();
    virtual void InitiatePursuit();
    virtual void LocationReport();
    virtual void SelfStrategy(int type);
    virtual void InitialCallForBackup();
    virtual void CallForBackup(int type);
    virtual void UnitBackupReply();
    virtual void InitiateStrategy(int type);
    virtual void CallToPosition(EAXCop *cop);
    virtual void CallToPositionReminder();
    virtual void StrategyExecute();
    virtual void Collision(int collisionType, float force, EAXCop *spkr);
    virtual void AnticipateSuccess();
    virtual void AnticipateFail();
    virtual void OutcomeFail(short intensity);
    virtual void StrategyReset(bool new_strategy);
    virtual void SuspectBehavior();
    virtual void SuspectOutrun();
    virtual void SuspectUTurn();
    virtual void LostSuspect();
    virtual void LostVisual();
    virtual void RegainVisual();
    virtual void SwarmingReply();
    virtual void Arrest();
    virtual void PursuitUpdateReply();
    virtual void ReinitiatePursuit();
    virtual void NegativeBackupReply();
    virtual void BackupReminder(int type);
    virtual void BackupArrives();
    virtual void IntentToRam();
    virtual void CallforEV(unsigned int type);
    virtual void UnitDisabled(int other);
    virtual void Bailout();
    virtual void LoBailout();
    virtual void HiBailout();
    virtual void BailoutTraffic();
    virtual void BailoutBadRoad();
    virtual void Spotter();
    virtual void SpotterReply();
    virtual void Reply911();
    virtual void DenyBailout();
    virtual void PrimaryEngage();
    virtual void Bullhorn();
    virtual void PreBullhorn();
    virtual void BullhornArrest();
    virtual void SuspectConfirmed();
    virtual void FocusChange();
    virtual void Spotted();
    virtual void DirectionChange();
    virtual void CallForSwarming();
    virtual void SpotterWanted();
    virtual void Offroad(unsigned int id, bool subsequent);
    virtual void WeatherReport();
    virtual void CallForRB();
    virtual void RBReminder();
    virtual void NegRBReply();
    virtual void RBApproach();
    virtual void RBEngage(bool spikes_hit);
    virtual void PursuitApproaching();
    virtual void RBAverted();
    virtual void CallForSubRB();
    virtual void RearEnded(Csis::Type_intensity intensity);
    virtual void HeadOn(Csis::Type_intensity intensity);
    virtual void SideSwiped(Csis::Type_intensity intensity);
    virtual void TBoned(Csis::Type_intensity intensity);
    virtual void SuspectRollover(Csis::Type_intensity intensity);
    virtual void SuspectAirborne(Csis::Type_intensity intensity);
    virtual void SuspectSpunout(Csis::Type_intensity intensity);
    virtual void SuspectBrake();
    virtual void SwapVoices(EAXCop *cop);
    virtual bool IsPrimary();

    virtual bool IsHeli() ;

    virtual bool IsCross() ;
    virtual void SetInFormation(bool yes) ;
    virtual bool GetInFormation() ;
    virtual void SetInPosition(bool yes) ;
    virtual bool GetInPosition() ;
    virtual void SetTgtOffset(const UMath::Vector3 &off) ;

    virtual UMath::Vector3 GetTgtOffset() ;

    virtual bool SetRank(int newrank);

    virtual bool GetRank() ;

    
    void Update() ;
    void Reset() ;
    void SetActive(bool activity) ;

    virtual void JustHitTraffic() ;

    virtual void WasRammed() ;

    virtual int GetTimesRammed() ;

    virtual float GetTimeLastSeen() ;
    virtual float GetTimeAirborne() ;
    virtual float GetTimeLastRammed() ;

    virtual float GetTimeLastClosing() ;

    
    virtual float IsAhead() ;

    virtual void SetAhead(bool ahead) ;

  private:
    virtual void Impact_Suspect_World();
    virtual void Impact_Suspect_Semi();
    virtual void Impact_Suspect_Train();
    virtual void Impact_Suspect_Guardrail();
    virtual void Impact_Suspect_GasStation();
    virtual void Impact_Suspect_Spikebelt();
    virtual void Impact_Suspect_Traffic(Csis::Type_intensity intensity);

    int GetBackupTypeFromDispatch(int type);

    int mRank;                 
    bool mInFormation;         
    bool mInPosition;          
    bool mAhead;               
    float mPctTractiveTires;   
    Timer mTimeAirborne;       
    int mTrafficHitCount;      
    Timer mTimeNoLOS;          
    int mNumRammed;            
    Timer mLastRammedTime;     
    Timer mT_lastactivity;     
    Timer mT_closingDist;      
    RoadNames mOrigin;         
    RoadNames mCurrRoad;       
    UMath::Vector3 mTgtOffset; 
};


inline bool EAXCop::IsHeli()
{
    return false;
}


inline bool EAXCop::IsCross()
{
    return static_cast<bool>(mSpeakerID == Speech::Cross);
}


inline void EAXCop::SetInFormation(bool yes)
{
    mInFormation = yes;
}


inline bool EAXCop::GetInFormation()
{
    return mInFormation;
}


inline void EAXCop::SetInPosition(bool yes)
{
    mInPosition = yes;
}


inline bool EAXCop::GetInPosition()
{
    return mInPosition;
}


inline void EAXCop::SetTgtOffset(const UMath::Vector3& off)
{
    mTgtOffset = off;
}


inline UMath::Vector3 EAXCop::GetTgtOffset()
{
    return mTgtOffset;
}


inline bool EAXCop::GetRank()
{
    return static_cast<bool>(mRank);
}


inline void EAXCop::JustHitTraffic()
{
    ++mTrafficHitCount;
}


inline void EAXCop::WasRammed()
{
    ++mNumRammed;
    mLastRammedTime = WorldTimer;
}


inline int EAXCop::GetTimesRammed()
{
    return mNumRammed;
}


inline float EAXCop::GetTimeLastSeen()
{
    return (WorldTimer - mTimeNoLOS).GetSeconds();
}


inline float EAXCop::GetTimeAirborne()
{
    return (WorldTimer - mTimeAirborne).GetSeconds();
}


inline float EAXCop::GetTimeLastRammed()
{
    return (WorldTimer - mLastRammedTime).GetSeconds();
}


inline float EAXCop::GetTimeLastClosing()
{
    return (WorldTimer - mT_closingDist).GetSeconds();
}


inline float EAXCop::IsAhead()
{
    return static_cast<float>(mAhead);
}


inline void EAXCop::SetAhead(bool ahead)
{
    mAhead = ahead;
}

namespace Csis { struct Backup_UnitBUReplyStruct { int speaker_id; };
extern InterfaceId Backup_UnitBUReplyId; extern FunctionHandle gBackup_UnitBUReplyHandle; }

namespace Csis { struct Outcome_AnticipateSuccessStruct { int speaker_id; };
extern InterfaceId Outcome_AnticipateSuccessId; extern FunctionHandle gOutcome_AnticipateSuccessHandle; }

namespace Csis { struct Outcome_AnticipateFailStruct { int speaker_id; };
extern InterfaceId Outcome_AnticipateFailId; extern FunctionHandle gOutcome_AnticipateFailHandle; }

namespace Csis { struct ExtraCops_SwarmingReplyStruct {  };
extern InterfaceId ExtraCops_SwarmingReplyId; extern FunctionHandle gExtraCops_SwarmingReplyHandle; }

namespace Csis { struct AnytimeEvents_PursuitUpdateRepStruct { int speaker_id; };
extern InterfaceId AnytimeEvents_PursuitUpdateRepId; extern FunctionHandle gAnytimeEvents_PursuitUpdateRepHandle; }

namespace Csis { enum Type_subject_battalion { Type_subject_battalion_Rosewood=1, Type_subject_battalion_Coastal=2, Type_subject_battalion_City=4, Type_subject_battalion_Alpine=8, Type_subject_battalion_Super_Pursuit=16, Type_subject_battalion_Rhino_Units=32, Type_subject_battalion_Air_Support=64, Type_subject_battalion_All_Units=128 }; }

namespace Csis { enum Type_subject_call_sign_id { Type_subject_call_sign_id_CallSign01=1, Type_subject_call_sign_id_CallSign02=2, Type_subject_call_sign_id_CallSign03=4, Type_subject_call_sign_id_CallSign04=8, Type_subject_call_sign_id_CallSign05=16, Type_subject_call_sign_id_CallSign06=32, Type_subject_call_sign_id_CallSign07=64, Type_subject_call_sign_id_CallSign08=128, Type_subject_call_sign_id_CallSign09=256, Type_subject_call_sign_id_CallSign10=512, Type_subject_call_sign_id_CallSign11=1024, Type_subject_call_sign_id_CallSign12=2048, Type_subject_call_sign_id_CallSign13=4096, Type_subject_call_sign_id_CallSign14=8192, Type_subject_call_sign_id_CallSign15=16384, Type_subject_call_sign_id_CallSign16=32768, Type_subject_call_sign_id_CallSign17=65536, Type_subject_call_sign_id_CallSign18=131072, Type_subject_call_sign_id_CallSign19=262144, Type_subject_call_sign_id_CallSign20=524288, Type_subject_call_sign_id_district_units=1048576, Type_subject_call_sign_id_none=2097152, Type_subject_call_sign_id_pursuit_units=4194304, Type_subject_call_sign_id_cover_units=8388608, Type_subject_call_sign_id_all_units=16777216 }; }

namespace Csis { struct Backup_NegativeBUReplyStruct { int speaker_id; Type_yes_no yes_no; Type_subject_battalion subject_battalion; Type_subject_call_sign_id subject_call_sign_id; };
extern InterfaceId Backup_NegativeBUReplyId; extern FunctionHandle gBackup_NegativeBUReplyHandle; }

namespace Csis { struct AnytimeEvents_Unit911ReplyStruct { int speaker_id; };
extern InterfaceId AnytimeEvents_Unit911ReplyId; extern FunctionHandle gAnytimeEvents_Unit911ReplyHandle; }

namespace Csis { struct AnytimeEvents_BailoutDenyStruct { int speaker_id; };
extern InterfaceId AnytimeEvents_BailoutDenyId; extern FunctionHandle gAnytimeEvents_BailoutDenyHandle; }

namespace Csis { struct Setup_BullhornPrefixStruct { int speaker_id; };
extern InterfaceId Setup_BullhornPrefixId; extern FunctionHandle gSetup_BullhornPrefixHandle; }

namespace Csis { struct Backup_CallForSwarmingStruct { int speaker_id; };
extern InterfaceId Backup_CallForSwarmingId; extern FunctionHandle gBackup_CallForSwarmingHandle; }

namespace Csis { struct Setup_SpotterWantedStruct { int speaker_id; };
extern InterfaceId Setup_SpotterWantedId; extern FunctionHandle gSetup_SpotterWantedHandle; }

namespace Csis { struct AnytimeEvents_WeatherReportStruct { int speaker_id; };
extern InterfaceId AnytimeEvents_WeatherReportId; extern FunctionHandle gAnytimeEvents_WeatherReportHandle; }

namespace Csis { struct StaticRoadblock_RBAvertedStruct { int speaker_id; };
extern InterfaceId StaticRoadblock_RBAvertedId; extern FunctionHandle gStaticRoadblock_RBAvertedHandle; }

namespace Csis { struct Interrupts_InterruptRam_REStruct { int speaker_id; Type_intensity intensity; };
extern InterfaceId Interrupts_InterruptRam_REId; extern FunctionHandle gInterrupts_InterruptRam_REHandle; }

namespace Csis { struct Interrupts_InterruptRam_HOStruct { int speaker_id; Type_intensity intensity; };
extern InterfaceId Interrupts_InterruptRam_HOId; extern FunctionHandle gInterrupts_InterruptRam_HOHandle; }

namespace Csis { struct Interrupts_InterruptRam_SSStruct { int speaker_id; Type_intensity intensity; };
extern InterfaceId Interrupts_InterruptRam_SSId; extern FunctionHandle gInterrupts_InterruptRam_SSHandle; }

namespace Csis { struct Interrupts_InterruptRam_TBStruct { int speaker_id; Type_intensity intensity; };
extern InterfaceId Interrupts_InterruptRam_TBId; extern FunctionHandle gInterrupts_InterruptRam_TBHandle; }

namespace Csis { struct AnytimeEvents_CollWorld_FlipStruct { int speaker_id; Type_intensity intensity; };
extern InterfaceId AnytimeEvents_CollWorld_FlipId; extern FunctionHandle gAnytimeEvents_CollWorld_FlipHandle; }

namespace Csis { struct AnytimeEvents_CollWorld_AirStruct { int speaker_id; Type_intensity intensity; };
extern InterfaceId AnytimeEvents_CollWorld_AirId; extern FunctionHandle gAnytimeEvents_CollWorld_AirHandle; }

namespace Csis { struct AnytimeEvents_CollWorld_SpinStruct { int speaker_id; Type_intensity intensity; };
extern InterfaceId AnytimeEvents_CollWorld_SpinId; extern FunctionHandle gAnytimeEvents_CollWorld_SpinHandle; }

namespace Csis { struct AnytimeEvents_SuspectBrakeStruct { int speaker_id; };
extern InterfaceId AnytimeEvents_SuspectBrakeId; extern FunctionHandle gAnytimeEvents_SuspectBrakeHandle; }

namespace Csis { struct AnytimeEvents_CollWorld_CiviStruct { int speaker_id; Type_intensity intensity; };
extern InterfaceId AnytimeEvents_CollWorld_CiviId; extern FunctionHandle gAnytimeEvents_CollWorld_CiviHandle; }

namespace Csis { struct StaticRoadblock_RBReminderStruct { int speaker_id; Type_code code; };
extern InterfaceId StaticRoadblock_RBReminderId; extern FunctionHandle gStaticRoadblock_RBReminderHandle; }

namespace Csis { struct StaticRoadblock_NegativeRBReplyStruct { int speaker_id; };
extern InterfaceId StaticRoadblock_NegativeRBReplyId; extern FunctionHandle gStaticRoadblock_NegativeRBReplyHandle; }

namespace Csis { enum Type_offroad_moment_id { Type_offroad_moment_id_gas_station=1, Type_offroad_moment_id_campus=2, Type_offroad_moment_id_golf_course=4, Type_offroad_moment_id_hospital=8, Type_offroad_moment_id_strip_mall=16, Type_offroad_moment_id_stadium=32, Type_offroad_moment_id_park=64, Type_offroad_moment_id_trailer_park=128, Type_offroad_moment_id_junkyard=256, Type_offroad_moment_id_boatyard=512, Type_offroad_moment_id_refinery=1024, Type_offroad_moment_id_trainyard=2048, Type_offroad_moment_id_boardwalk=4096, Type_offroad_moment_id_beach=8192, Type_offroad_moment_id_subway=16384, Type_offroad_moment_id_hotel=32768, Type_offroad_moment_id_museum=65536, Type_offroad_moment_id_police_station=131072, Type_offroad_moment_id_hydro_plant=262144, Type_offroad_moment_id_construction_yard=524288, Type_offroad_moment_id_bus_station=1048576, Type_offroad_moment_id_drive_in_theatre=2097152, Type_offroad_moment_id_penitentiary=4194304, Type_offroad_moment_id_fishery=8388608 }; }

namespace Csis { enum Type_first_subsequent { Type_first_subsequent_first_time=1, Type_first_subsequent_subsequent_time=2 }; }

namespace Csis { struct AnytimeEvents_OffroadMomentStruct { int speaker_id; Type_offroad_moment_id offroad_moment_id; Type_first_subsequent first_subsequent; };
extern InterfaceId AnytimeEvents_OffroadMomentId; extern FunctionHandle gAnytimeEvents_OffroadMomentHandle; }

namespace Csis { enum Type_speaker_battalion { Type_speaker_battalion_Rosewood=1, Type_speaker_battalion_Coastal=2, Type_speaker_battalion_City=4, Type_speaker_battalion_Alpine=8, Type_speaker_battalion_Super_Pursuit=16, Type_speaker_battalion_Rhino_Units=32, Type_speaker_battalion_Air_Support=64, Type_speaker_battalion_All_Units=128, Type_speaker_battalion_Dispatch=256 }; }

namespace Csis { enum Type_speaker_call_sign_id { Type_speaker_call_sign_id_CallSign01=1, Type_speaker_call_sign_id_CallSign02=2, Type_speaker_call_sign_id_CallSign03=4, Type_speaker_call_sign_id_CallSign04=8, Type_speaker_call_sign_id_CallSign05=16, Type_speaker_call_sign_id_CallSign06=32, Type_speaker_call_sign_id_CallSign07=64, Type_speaker_call_sign_id_CallSign08=128, Type_speaker_call_sign_id_CallSign09=256, Type_speaker_call_sign_id_CallSign10=512, Type_speaker_call_sign_id_CallSign11=1024, Type_speaker_call_sign_id_CallSign12=2048, Type_speaker_call_sign_id_CallSign13=4096, Type_speaker_call_sign_id_CallSign14=8192, Type_speaker_call_sign_id_CallSign15=16384, Type_speaker_call_sign_id_CallSign16=32768, Type_speaker_call_sign_id_CallSign17=65536, Type_speaker_call_sign_id_CallSign18=131072, Type_speaker_call_sign_id_CallSign19=262144, Type_speaker_call_sign_id_CallSign20=524288, Type_speaker_call_sign_id_All_units=1048576, Type_speaker_call_sign_id_none=2097152 }; }

namespace Csis { struct Setup_PrimaryEngageStruct { int speaker_id; Type_speaker_battalion speaker_battalion; Type_speaker_call_sign_id speaker_call_sign_id; };
extern InterfaceId Setup_PrimaryEngageId; extern FunctionHandle gSetup_PrimaryEngageHandle; }

namespace Csis { enum Type_car_color { Type_car_color_Red=1, Type_car_color_Black=2, Type_car_color_White=4, Type_car_color_Blue=8, Type_car_color_Green=16, Type_car_color_Orange=32, Type_car_color_Silver=64, Type_car_color_Gold=128, Type_car_color_Purple=256, Type_car_color_Brown=512, Type_car_color_Yellow=1024, Type_car_color_Pink=2048, Type_car_color_Beige=4096 }; }



// SPCHType_1_EventID is shared from the existing generated speech header.


namespace Csis { enum Type_backup_type { Type_backup_type_all_available_units=1, Type_backup_type_Air_support=2, Type_backup_type_Rhino_Unit=4, Type_backup_type_generic_more_backup=8 }; }

namespace Csis { enum Type_num_suspects { Type_num_suspects_one_suspect=1, Type_num_suspects_multiple_suspects=2 }; }

namespace Csis { struct Setup_InitPursuitStruct { int speaker_id; Type_num_suspects num_suspects; };
extern InterfaceId Setup_InitPursuitId; extern FunctionHandle gSetup_InitPursuitHandle; }

namespace Csis { struct Setup_InitialCallForBU_MSStruct { int speaker_id; };
extern InterfaceId Setup_InitialCallForBU_MSId; extern FunctionHandle gSetup_InitialCallForBU_MSHandle; }

namespace Csis { struct Setup_InitialCallForBUStruct { int speaker_id; Type_code code; };
extern InterfaceId Setup_InitialCallForBUId; extern FunctionHandle gSetup_InitialCallForBUHandle; }

namespace Csis { struct Backup_CallForBUStruct { int speaker_id; Type_code code; Type_backup_type backup_type; };
extern InterfaceId Backup_CallForBUId; extern FunctionHandle gBackup_CallForBUHandle; }

namespace Csis { enum Type_rolling_strategy_type { Type_rolling_strategy_type_Offset=1, Type_rolling_strategy_type_Rolling_Roadblock=2, Type_rolling_strategy_type_Box=4, Type_rolling_strategy_type_Rolling_Chicane=8, Type_rolling_strategy_type_Herding=16, Type_rolling_strategy_type_Pit=32, Type_rolling_strategy_type_Smokescreen=64, Type_rolling_strategy_type_Rolling_Spikes=128 }; }

namespace Csis { struct RollingStrategy_InitStrategyStruct { int speaker_id; Type_code code; Type_rolling_strategy_type rolling_strategy_type; };
extern InterfaceId RollingStrategy_InitStrategyId; extern FunctionHandle gRollingStrategy_InitStrategyHandle; }

namespace Csis { struct RollingStrategy_CallToPositionRemStruct { int speaker_id; Type_intensity intensity; };
extern InterfaceId RollingStrategy_CallToPositionRemId; extern FunctionHandle gRollingStrategy_CallToPositionRemHandle; }

namespace Csis { struct RollingStrategy_StrategyExecuteStruct { int speaker_id; Type_intensity intensity; };
extern InterfaceId RollingStrategy_StrategyExecuteId; extern FunctionHandle gRollingStrategy_StrategyExecuteHandle; }

namespace Csis { struct Outcome_OutcomeFailStruct { int speaker_id; Type_intensity intensity; };
extern InterfaceId Outcome_OutcomeFailId; extern FunctionHandle gOutcome_OutcomeFailHandle; }

namespace Csis { enum Type_same_new { Type_same_new_same_strategy=1, Type_same_new_new_strategy=2 }; }

namespace Csis { struct Outcome_StrategyResetStruct { int speaker_id; Type_same_new same_new; Type_intensity intensity; };
extern InterfaceId Outcome_StrategyResetId; extern FunctionHandle gOutcome_StrategyResetHandle; }

namespace Csis { struct AnytimeEvents_SuspectBehaviourStruct { int speaker_id; Type_num_suspects num_suspects; };
extern InterfaceId AnytimeEvents_SuspectBehaviourId; extern FunctionHandle gAnytimeEvents_SuspectBehaviourHandle; }

namespace Csis { struct AnytimeEvents_SuspectOutrunStruct { int speaker_id; Type_intensity intensity; };
extern InterfaceId AnytimeEvents_SuspectOutrunId; extern FunctionHandle gAnytimeEvents_SuspectOutrunHandle; }

namespace Csis { struct AnytimeEvents_SuspectUTurnStruct { int speaker_id; Type_intensity intensity; };
extern InterfaceId AnytimeEvents_SuspectUTurnId; extern FunctionHandle gAnytimeEvents_SuspectUTurnHandle; }

namespace Csis { struct AnytimeEvents_LostSuspectStruct { int speaker_id; Type_intensity intensity; };
extern InterfaceId AnytimeEvents_LostSuspectId; extern FunctionHandle gAnytimeEvents_LostSuspectHandle; }

namespace Csis { struct AnytimeEvents_LostVisualStruct { int speaker_id; Type_intensity intensity; };
extern InterfaceId AnytimeEvents_LostVisualId; extern FunctionHandle gAnytimeEvents_LostVisualHandle; }

namespace Csis { struct AnytimeEvents_RegainVisualStruct { int speaker_id; Type_intensity intensity; };
extern InterfaceId AnytimeEvents_RegainVisualId; extern FunctionHandle gAnytimeEvents_RegainVisualHandle; }

namespace Csis { struct Arrest_ArrestStruct { int speaker_id; Type_intensity intensity; };
extern InterfaceId Arrest_ArrestId; extern FunctionHandle gArrest_ArrestHandle; }

namespace Csis { struct Backup_BUReminderStruct { int speaker_id; Type_code code; Type_backup_type backup_type; };
extern InterfaceId Backup_BUReminderId; extern FunctionHandle gBackup_BUReminderHandle; }

namespace Csis { struct Backup_BUArrivesStruct { int speaker_id; Type_speaker_battalion speaker_battalion; Type_speaker_call_sign_id speaker_call_sign_id; };
extern InterfaceId Backup_BUArrivesId; extern FunctionHandle gBackup_BUArrivesHandle; }

namespace Csis { struct AnytimeEvents_IntentToRamStruct { int speaker_id; Type_intensity intensity; };
extern InterfaceId AnytimeEvents_IntentToRamId; extern FunctionHandle gAnytimeEvents_IntentToRamHandle; }

namespace Csis { enum Type_ev_type { Type_ev_type_multiple_units_down=1, Type_ev_type_gas_station_fire=2, Type_ev_type_heli_down=4 }; }

namespace Csis { struct AnytimeEvents_CallForEVStruct { int speaker_id; Type_ev_type ev_type; };
extern InterfaceId AnytimeEvents_CallForEVId; extern FunctionHandle gAnytimeEvents_CallForEVHandle; }

namespace Csis { enum Type_self_other { Type_self_other_context_about_self=1, Type_self_other_context_about_other_unit=2 }; }

namespace Csis { struct AnytimeEvents_UnitDisabledStruct { int speaker_id; Type_intensity intensity; Type_self_other self_other; };
extern InterfaceId AnytimeEvents_UnitDisabledId; extern FunctionHandle gAnytimeEvents_UnitDisabledHandle; }

namespace Csis { enum Type_bailout_type { Type_bailout_type_Generic_low_intensity=1, Type_bailout_type_Heavy_traffic=2, Type_bailout_type_Road_conditions=4, Type_bailout_type_Damage_Sustained=8, Type_bailout_type_Generic_high_intensity=16 }; }

namespace Csis { struct AnytimeEvents_BailoutStruct { int speaker_id; Type_bailout_type bailout_type; };
extern InterfaceId AnytimeEvents_BailoutId; extern FunctionHandle gAnytimeEvents_BailoutHandle; }

namespace Csis { struct Setup_SpotterStruct { int speaker_id; Type_num_suspects num_suspects; };
extern InterfaceId Setup_SpotterId; extern FunctionHandle gSetup_SpotterHandle; }

namespace Csis { struct Setup_SpotterReplyStruct { int speaker_id; Type_num_suspects num_suspects; };
extern InterfaceId Setup_SpotterReplyId; extern FunctionHandle gSetup_SpotterReplyHandle; }

namespace Csis { struct Setup_BullhornStruct { int speaker_id; };
extern InterfaceId Setup_BullhornId; extern FunctionHandle gSetup_BullhornHandle; }

namespace Csis { struct Arrest_BullhornArrestStruct { int speaker_id; Type_intensity intensity; };
extern InterfaceId Arrest_BullhornArrestId; extern FunctionHandle gArrest_BullhornArrestHandle; }

namespace Csis { struct Setup_SuspectConfirmedStruct { int speaker_id; Type_num_suspects num_suspects; };
extern InterfaceId Setup_SuspectConfirmedId; extern FunctionHandle gSetup_SuspectConfirmedHandle; }

namespace Csis { struct AnytimeEvents_FocusChangeStruct { int speaker_id; Type_intensity intensity; };
extern InterfaceId AnytimeEvents_FocusChangeId; extern FunctionHandle gAnytimeEvents_FocusChangeHandle; }

namespace Csis { struct AnytimeEvents_SpottedStruct { int speaker_id; Type_intensity intensity; };
extern InterfaceId AnytimeEvents_SpottedId; extern FunctionHandle gAnytimeEvents_SpottedHandle; }

namespace Csis { enum Type_direction { Type_direction_Northbound=1, Type_direction_Southbound=2, Type_direction_Eastbound=4, Type_direction_Westbound=8 }; }

namespace Csis { struct AnytimeEvents_DirectionHighStruct { int speaker_id; Type_direction direction; };
extern InterfaceId AnytimeEvents_DirectionHighId; extern FunctionHandle gAnytimeEvents_DirectionHighHandle; }

namespace Csis { enum Type_roadblock_type { Type_roadblock_type_Roadblock_Generic_=1, Type_roadblock_type_Spikes=2, Type_roadblock_type_Heli_Roadblock_disp_only_=4, Type_roadblock_type_Multiple_Roadblocks_disp_only_=8 }; }

namespace Csis { struct StaticRoadblock_CallForRBStruct { int speaker_id; Type_code code; Type_roadblock_type roadblock_type; };
extern InterfaceId StaticRoadblock_CallForRBId; extern FunctionHandle gStaticRoadblock_CallForRBHandle; }

namespace Csis { struct StaticRoadblock_RBApproachStruct { int speaker_id; Type_roadblock_type roadblock_type; };
extern InterfaceId StaticRoadblock_RBApproachId; extern FunctionHandle gStaticRoadblock_RBApproachHandle; }

namespace Csis { enum Type_roadblock_engage_type { Type_roadblock_engage_type_roadblock=1, Type_roadblock_engage_type_spikes=2 }; }

namespace Csis { struct StaticRoadblock_RBEngageStruct { int speaker_id; Type_roadblock_engage_type roadblock_engage_type; };
extern InterfaceId StaticRoadblock_RBEngageId; extern FunctionHandle gStaticRoadblock_RBEngageHandle; }

namespace Csis { struct StaticRoadblock_PursuitApproachingStruct { int speaker_id; Type_num_suspects num_suspects; };
extern InterfaceId StaticRoadblock_PursuitApproachingId; extern FunctionHandle gStaticRoadblock_PursuitApproachingHandle; }

namespace Csis { struct StaticRoadblock_CallForRB_subStruct { int speaker_id; };
extern InterfaceId StaticRoadblock_CallForRB_subId; extern FunctionHandle gStaticRoadblock_CallForRB_subHandle; }

namespace Csis { enum Type_world_object_type { Type_world_object_type_generic=1, Type_world_object_type_guardrail=2, Type_world_object_type_train=4, Type_world_object_type_semi=8, Type_world_object_type_gas_station=16, Type_world_object_type_spike_belt=32, Type_world_object_type_low_heat_collision=64 }; }

namespace Csis { enum Type_num_units { Type_num_units_one_unit_in_pursuit=1, Type_num_units_multiple_units_in_pursuit=2 }; }

namespace Csis { struct AnytimeEvents_CollisionWorldStruct { int speaker_id; Type_world_object_type world_object_type; Type_num_units num_units; };
extern InterfaceId AnytimeEvents_CollisionWorldId; extern FunctionHandle gAnytimeEvents_CollisionWorldHandle; }

namespace Csis { enum Type_heli_hazard_alert_type { Type_heli_hazard_alert_type_windy_roads=1, Type_heli_hazard_alert_type_approaching_highway=2, Type_heli_hazard_alert_type_approaching_tunnel=4, Type_heli_hazard_alert_type_approaching_city=8, Type_heli_hazard_alert_type_approaching_airport=16, Type_heli_hazard_alert_type_approaching_blimp=32 }; }

namespace Csis { enum Type_heli_bailout_type { Type_heli_bailout_type_flight_conditions=1, Type_heli_bailout_type_low_ammo=2, Type_heli_bailout_type_fuel_low=4, Type_heli_bailout_type_damage_sustained=8 }; }

class EAXAirSupport : public EAXCop {
public:
    EAXAirSupport(int speakerID, HSIMABLE__* handle);
    ~EAXAirSupport() ;
    void SelfStrategy(int type) ;
    virtual void JoinRB();
    void LostVisual() ;
    virtual void IntentToBail();
    void Bailout() ;
    virtual void Swarming();
    void Spotter() ;
    virtual void HazardAlert(Csis::Type_heli_hazard_alert_type type);
    void BullhornArrest() ;
    virtual void Quadrant();
    virtual void QuadrantMoving();
    void Update() ;
    bool IsHeli() ;
private:
    EAXAirSupport(const EAXAirSupport&);
    const EAXAirSupport& operator=(const EAXAirSupport&);
    Csis::Type_heli_bailout_type GetCauseOfBailout();
};

namespace Csis { enum Type_heli_self_strategy_type { Type_heli_self_strategy_type_offset_folloe=1, Type_heli_self_strategy_type_heli_roadblock=2, Type_heli_self_strategy_type_ram=4, Type_heli_self_strategy_type_smokescreen=8, Type_heli_self_strategy_type_rolling_spikes=16 }; }

namespace Csis { struct HeliSpecific_HeliSelfStrategyStruct { int speaker_id; Type_heli_self_strategy_type heli_self_strategy_type; };
extern InterfaceId HeliSpecific_HeliSelfStrategyId; extern FunctionHandle gHeliSpecific_HeliSelfStrategyHandle; }

namespace Csis { enum Type_heli_lost_visual { Type_heli_lost_visual_In_tunnel=1, Type_heli_lost_visual_behind_building=2, Type_heli_lost_visual_Under_trees=4, Type_heli_lost_visual_Generic=8, Type_heli_lost_visual_Restricted_Airspace=16 }; }

namespace Csis { struct HeliSpecific_HeliLostVisualStruct { int speaker_id; Type_heli_lost_visual heli_lost_visual; };
extern InterfaceId HeliSpecific_HeliLostVisualId; extern FunctionHandle gHeliSpecific_HeliLostVisualHandle; }

namespace Csis { struct HeliSpecific_HeliIntentToBailStruct { int speaker_id; Type_heli_bailout_type heli_bailout_type; };
extern InterfaceId HeliSpecific_HeliIntentToBailId; extern FunctionHandle gHeliSpecific_HeliIntentToBailHandle; }

namespace Csis { struct HeliSpecific_HeliBailoutStruct { int speaker_id; Type_heli_bailout_type heli_bailout_type; };
extern InterfaceId HeliSpecific_HeliBailoutId; extern FunctionHandle gHeliSpecific_HeliBailoutHandle; }

namespace Csis { struct HeliSpecific_HeliSwarmingStruct { int speaker_id; };
extern InterfaceId HeliSpecific_HeliSwarmingId; extern FunctionHandle gHeliSpecific_HeliSwarmingHandle; }

namespace Csis { struct HeliSpecific_HeliSpotterStruct { int speaker_id; };
extern InterfaceId HeliSpecific_HeliSpotterId; extern FunctionHandle gHeliSpecific_HeliSpotterHandle; }

namespace Csis { struct HeliSpecific_HeliHazardAlertStruct { int speaker_id; Type_heli_hazard_alert_type heli_hazard_alert_type; };
extern InterfaceId HeliSpecific_HeliHazardAlertId; extern FunctionHandle gHeliSpecific_HeliHazardAlertHandle; }

namespace Csis { struct HeliSpecific_HeliBullhornArrestStruct { int speaker_id; };
extern InterfaceId HeliSpecific_HeliBullhornArrestId; extern FunctionHandle gHeliSpecific_HeliBullhornArrestHandle; }

namespace Csis { struct HeliSpecific_HeliQuadrentStruct { int speaker_id; };
extern InterfaceId HeliSpecific_HeliQuadrentId; extern FunctionHandle gHeliSpecific_HeliQuadrentHandle; }

namespace Csis { struct HeliSpecific_HeliQuadrentMovingStruct { int speaker_id; };
extern InterfaceId HeliSpecific_HeliQuadrentMovingId; extern FunctionHandle gHeliSpecific_HeliQuadrentMovingHandle; }


inline bool EAXAirSupport::IsHeli()
{
    return true;
}

namespace Csis { enum Type_jurisdiction { Type_jurisdiction_state=1, Type_jurisdiction_federal=2 }; }

namespace Csis { enum Type_location_region { Type_location_region_college_town=1, Type_location_region_coastal=2, Type_location_region_coastal_extra=4, Type_location_region_city=8 }; }

namespace Csis { enum Type_location { Type_location_Location_1=1, Type_location_Location_2=2, Type_location_Location_3=4, Type_location_Location_4=8, Type_location_Location_5=16, Type_location_Location_6=32, Type_location_Location_7=64, Type_location_Location_8=128, Type_location_Location_9=256, Type_location_Location_10=512, Type_location_Location_11=1024, Type_location_Location_12=2048, Type_location_Location_13=4096, Type_location_Location_14=8192, Type_location_Location_15=16384, Type_location_Location_16=32768, Type_location_Location_17=65536, Type_location_Location_18=131072, Type_location_Location_19=262144, Type_location_Location_20=524288, Type_location_Location_21=1048576, Type_location_Location_22=2097152, Type_location_Location_23=4194304, Type_location_Location_24=8388608, Type_location_Location_25=16777216, Type_location_Location_26=33554432, Type_location_Location_27=67108864, Type_location_Location_28=134217728, Type_location_Location_29=268435456, Type_location_Location_30=536870912, Type_location_Location_31=1073741824 }; }

namespace Csis { enum Type_pursuit_type { Type_pursuit_type_Generic_Speeder=1, Type_pursuit_type_Possible_Wanted=2, Type_pursuit_type_Hit_and_Run=4, Type_pursuit_type_Reckless=8, Type_pursuit_type_Unit_Rammed=16 }; }

class EAXDispatch : public EAXCharacter {
public:
    EAXDispatch(int speaker);
    ~EAXDispatch() ;
    void Update() ;
    void PursuitUpdate(EAXCop* cop);
    void BackupReply(EAXCop* cop, int yes, int type);
    void ArrestReply();
    void BackupUpdate(EAXCop* cop, int yes);
    void BreakAway();
    void GoAhead();
    void Report911(Csis::Type_pursuit_type infraction);
    void TimeExpired();
    void PursuitEscalation();
    void PursuitEscalationGeneric();
    void EVReply();
    void JurisShift(Csis::Type_jurisdiction jurisdiction);
    void BackupETA();
    void VehicleDescription();
    void NoVehicleDescription();
    void VehicleVinyls();
    void VehicleCustomPaint();
    void RBReply(EAXCop* cop, signed char true_false, unsigned int type);
    void RBUpdate(EAXCop* cop, signed char true_false);
    void SubRBReply();
private:
    EAXDispatch(const EAXDispatch&);
    EAXDispatch& operator=(const EAXDispatch&);
};

namespace Csis { enum Type_disp_backup_type { Type_disp_backup_type_No_available_units=1, Type_disp_backup_type_1_unit=2, Type_disp_backup_type_all_available_units=4, Type_disp_backup_type_Air_Support=8, Type_disp_backup_type_Rhino_Unit=16, Type_disp_backup_type_Generic_ground_units=32, Type_disp_backup_type_Super_Pursuit=64 }; }

namespace Csis { struct Backup_DispBackupReplyStruct { int speaker_id; Type_yes_no yes_no; Type_subject_battalion subject_battalion; Type_subject_call_sign_id subject_call_sign_id; Type_code code; Type_disp_backup_type disp_backup_type; };
extern InterfaceId Backup_DispBackupReplyId; extern FunctionHandle gBackup_DispBackupReplyHandle; }

namespace Csis { struct Arrest_DispArrestReplyStruct { int speaker_id; };
extern InterfaceId Arrest_DispArrestReplyId; extern FunctionHandle gArrest_DispArrestReplyHandle; }

namespace Csis { struct AnytimeEvents_DispPursuitUpdateStruct { int speaker_id; Type_subject_battalion subject_battalion; Type_subject_call_sign_id subject_call_sign_id; };
extern InterfaceId AnytimeEvents_DispPursuitUpdateId; extern FunctionHandle gAnytimeEvents_DispPursuitUpdateHandle; }

namespace Csis { struct AnytimeEvents_DispPursEscGenStruct { int speaker_id; Type_num_suspects num_suspects; };
extern InterfaceId AnytimeEvents_DispPursEscGenId; extern FunctionHandle gAnytimeEvents_DispPursEscGenHandle; }

namespace Csis { enum Type_address_group_type { Type_address_group_type_college_town=1, Type_address_group_type_city=2, Type_address_group_type_coastal=4, Type_address_group_type_alpine=8, Type_address_group_type_generic_any_=16 }; }

namespace Csis { struct AnytimeEvents_DispPursuitEscalationStruct { int speaker_id; Type_address_group_type address_group_type; Type_pursuit_type pursuit_type; Type_num_suspects num_suspects; Type_direction direction; Type_location location; Type_location_region location_region; };
extern InterfaceId AnytimeEvents_DispPursuitEscalationId; extern FunctionHandle gAnytimeEvents_DispPursuitEscalationHandle; }

namespace Csis { struct Backup_DispBackupUpdateStruct { int speaker_id; Type_yes_no yes_no; };
extern InterfaceId Backup_DispBackupUpdateId; extern FunctionHandle gBackup_DispBackupUpdateHandle; }

namespace Csis { struct AnytimeEvents_DispBreakAwayStruct { int speaker_id; Type_location_region location_region; Type_location location; Type_direction direction; };
extern InterfaceId AnytimeEvents_DispBreakAwayId; extern FunctionHandle gAnytimeEvents_DispBreakAwayHandle; }

namespace Csis { struct Setup_DispGoAheadStruct { int speaker_id; };
extern InterfaceId Setup_DispGoAheadId; extern FunctionHandle gSetup_DispGoAheadHandle; }

namespace Csis { struct AnytimeEvents_DispTimeExpiredStruct { int speaker_id; };
extern InterfaceId AnytimeEvents_DispTimeExpiredId; extern FunctionHandle gAnytimeEvents_DispTimeExpiredHandle; }

namespace Csis { enum Type_encounter { Type_encounter_first_encounter=1, Type_encounter_subsequent_encounter=2 }; }

namespace Csis { struct AnytimeEvents_Disp911ReportStruct { int speaker_id; Type_pursuit_type pursuit_type; Type_num_suspects num_suspects; Type_encounter encounter; Type_direction direction; Type_location location; Type_location_region location_region; Type_address_group_type address_group_type; };
extern InterfaceId AnytimeEvents_Disp911ReportId; extern FunctionHandle gAnytimeEvents_Disp911ReportHandle; }

namespace Csis { struct StaticRoadblock_DispRBUpdateStruct { int speaker_id; Type_code code; Type_yes_no yes_no; Type_roadblock_type roadblock_type; };
extern InterfaceId StaticRoadblock_DispRBUpdateId; extern FunctionHandle gStaticRoadblock_DispRBUpdateHandle; }

namespace Csis { struct StaticRoadblock_DispRBReplyStruct { int speaker_id; Type_code code; Type_roadblock_type roadblock_type; Type_yes_no yes_no; Type_subject_battalion subject_battalion; Type_subject_call_sign_id subject_call_sign_id; };
extern InterfaceId StaticRoadblock_DispRBReplyId; extern FunctionHandle gStaticRoadblock_DispRBReplyHandle; }

namespace Csis { struct AnytimeEvents_DispJurisShiftStruct { int speaker_id; Type_jurisdiction jurisdiction; };
extern InterfaceId AnytimeEvents_DispJurisShiftId; extern FunctionHandle gAnytimeEvents_DispJurisShiftHandle; }

namespace Csis { enum Type_disp_backup_eta { Type_disp_backup_eta_15sec=1, Type_disp_backup_eta_30sec=2, Type_disp_backup_eta_1min=4, Type_disp_backup_eta_1min30sec=8, Type_disp_backup_eta_2min=16, Type_disp_backup_eta_2min_=32 }; }

namespace Csis { struct Backup_DispBUETAStruct { int speaker_id; Type_disp_backup_eta disp_backup_eta; };
extern InterfaceId Backup_DispBUETAId; extern FunctionHandle gBackup_DispBUETAHandle; }

namespace Csis { enum Type_car_type { Type_car_type_McLaren=1, Type_car_type_Porsche=2, Type_car_type_FordGT=4, Type_car_type_Viper=8, Type_car_type_AstonMartin=16, Type_car_type_Corvette=32, Type_car_type_BMW=64, Type_car_type_Mercedes=128, Type_car_type_Audi=256, Type_car_type_Mitsubishi=512, Type_car_type_Mustang=1024, Type_car_type_Lotus=2048, Type_car_type_Subaru=4096, Type_car_type_Camaro=8192, Type_car_type_GTO=16384, Type_car_type_Nissan=32768, Type_car_type_Mazda=65536, Type_car_type_Renault=131072, Type_car_type_Lexus=262144, Type_car_type_Mini=524288, Type_car_type_Volkswagen=1048576, Type_car_type_SUV=2097152, Type_car_type_Pickup=4194304, Type_car_type_Pagani=8388608, Type_car_type_Lamborghini=16777216, Type_car_type_Chrysler=33554432, Type_car_type_Opel=67108864, Type_car_type_Sedan=134217728, Type_car_type_SportsCar=268435456, Type_car_type_Supra=536870912, Type_car_type_Cadillac=1073741824 }; }

namespace Csis { struct Setup_DispVehDescripStruct { int speaker_id; Type_car_color car_color; Type_car_type car_type; };
extern InterfaceId Setup_DispVehDescripId; extern FunctionHandle gSetup_DispVehDescripHandle; }

namespace Csis { struct Setup_DispNoVehDescripStruct { int speaker_id; };
extern InterfaceId Setup_DispNoVehDescripId; extern FunctionHandle gSetup_DispNoVehDescripHandle; }

namespace Csis { struct StaticRoadblock_DispSubRBStruct { int speaker_id; };
extern InterfaceId StaticRoadblock_DispSubRBId; extern FunctionHandle gStaticRoadblock_DispSubRBHandle; }

namespace Csis { struct AnytimeEvents_DispEVReplyStruct { int speaker_id; };
extern InterfaceId AnytimeEvents_DispEVReplyId; extern FunctionHandle gAnytimeEvents_DispEVReplyHandle; }

namespace Csis { struct Setup_DispVehDescripVinylsStruct { int speaker_id; Type_car_color car_color; Type_car_type car_type; };
extern InterfaceId Setup_DispVehDescripVinylsId; extern FunctionHandle gSetup_DispVehDescripVinylsHandle; }

namespace Csis { struct Setup_DispCustPaintStruct { int speaker_id; Type_car_type car_type; };
extern InterfaceId Setup_DispCustPaintId; extern FunctionHandle gSetup_DispCustPaintHandle; }

namespace Csis { enum Type_cell_call_bucket { Type_cell_call_bucket_situational_call=1, Type_cell_call_bucket_bucket_01=2, Type_cell_call_bucket_bucket_02=4, Type_cell_call_bucket_bucket_03=8, Type_cell_call_bucket_bucket_04=16, Type_cell_call_bucket_bucket_05=32, Type_cell_call_bucket_bucket_06=64, Type_cell_call_bucket_bucket_07=128, Type_cell_call_bucket_bucket_08=256, Type_cell_call_bucket_bucket_09=512, Type_cell_call_bucket_bucket_10=1024, Type_cell_call_bucket_bucket_11=2048, Type_cell_call_bucket_bucket_12=4096, Type_cell_call_bucket_bucket_13=8192, Type_cell_call_bucket_bucket_14=16384, Type_cell_call_bucket_bucket_15=32768, Type_cell_call_bucket_bucket_16=65536 }; }

namespace Csis { enum Type_cell_call_number { Type_cell_call_number_call_01=1, Type_cell_call_number_call_02=2, Type_cell_call_number_call_03=4, Type_cell_call_number_call_04=8, Type_cell_call_number_call_05=16, Type_cell_call_number_call_06=32, Type_cell_call_number_call_07=64, Type_cell_call_number_call_08=128, Type_cell_call_number_call_09=256, Type_cell_call_number_call_10=512 }; }

namespace Csis { struct CellCallStruct { Type_cell_call_bucket cell_call_bucket; Type_cell_call_number cell_call_number; };
extern InterfaceId CellCallId; extern FunctionHandle gCellCallHandle; }

namespace Csis { struct Setup_MoreDetailsStruct { int speaker_id; };
extern InterfaceId Setup_MoreDetailsId; extern FunctionHandle gSetup_MoreDetailsHandle; }

namespace Csis { struct ExtraCops_RBWarningStruct {  };
extern InterfaceId ExtraCops_RBWarningId; extern FunctionHandle gExtraCops_RBWarningHandle; }

namespace Csis { enum Type_spikebelt_position { Type_spikebelt_position_left=1, Type_spikebelt_position_center=2, Type_spikebelt_position_right=4 }; }

namespace Csis { struct ExtraCops_RBPositionStruct { Type_spikebelt_position spikebelt_position; };
extern InterfaceId ExtraCops_RBPositionId; extern FunctionHandle gExtraCops_RBPositionHandle; }

namespace Csis { struct ExtraCops_ExtraRBEngageStruct { Type_roadblock_engage_type roadblock_engage_type; };
extern InterfaceId ExtraCops_ExtraRBEngageId; extern FunctionHandle gExtraCops_ExtraRBEngageHandle; }

namespace Csis { struct ExtraCops_ExtraRBAvertedStruct { Type_roadblock_engage_type roadblock_engage_type; };
extern InterfaceId ExtraCops_ExtraRBAvertedId; extern FunctionHandle gExtraCops_ExtraRBAvertedHandle; }

namespace Csis { struct ExtraCops_SwarmingReplyFollowStruct {  };
extern InterfaceId ExtraCops_SwarmingReplyFollowId; extern FunctionHandle gExtraCops_SwarmingReplyFollowHandle; }

namespace Csis { struct ExtraCops_QuadrentFormingStruct {  };
extern InterfaceId ExtraCops_QuadrentFormingId; extern FunctionHandle gExtraCops_QuadrentFormingHandle; }

namespace Csis { struct ExtraCops_SuspectPossiblyGoneStruct {  };
extern InterfaceId ExtraCops_SuspectPossiblyGoneId; extern FunctionHandle gExtraCops_SuspectPossiblyGoneHandle; }

namespace Csis { struct ExtraCops_QuadrentMovingStruct {  };
extern InterfaceId ExtraCops_QuadrentMovingId; extern FunctionHandle gExtraCops_QuadrentMovingHandle; }

namespace Csis { struct ExtraCops_OtherLeadStruct {  };
extern InterfaceId ExtraCops_OtherLeadId; extern FunctionHandle gExtraCops_OtherLeadHandle; }

namespace Csis { struct ExtraCops_PossibleSuspectStruct {  };
extern InterfaceId ExtraCops_PossibleSuspectId; extern FunctionHandle gExtraCops_PossibleSuspectHandle; }

namespace Csis { struct ExtraCops_WrongSuspectStruct {  };
extern InterfaceId ExtraCops_WrongSuspectId; extern FunctionHandle gExtraCops_WrongSuspectHandle; }

namespace Csis { struct D_DayStruct {  };
extern InterfaceId D_DayId; extern FunctionHandle gD_DayHandle; }

namespace Csis { struct DispIntroRaceStruct {  };
extern InterfaceId DispIntroRaceId; extern FunctionHandle gDispIntroRaceHandle; }

namespace Csis { struct ExtraCops_SuperPursuitReplyStruct {  };
extern InterfaceId ExtraCops_SuperPursuitReplyId; extern FunctionHandle gExtraCops_SuperPursuitReplyHandle; }

namespace Csis { struct ExtraCops_SuspectGoneStruct {  };
extern InterfaceId ExtraCops_SuspectGoneId; extern FunctionHandle gExtraCops_SuspectGoneHandle; }

namespace Csis { struct E3_Events_E3_SetupStruct {  };
extern InterfaceId E3_Events_E3_SetupId; extern FunctionHandle gE3_Events_E3_SetupHandle; }

namespace Csis { struct Setup_AttmptVehStpStruct { int speaker_id; Type_pursuit_type pursuit_type; Type_num_suspects num_suspects; Type_speaker_battalion speaker_battalion; Type_speaker_call_sign_id speaker_call_sign_id; };
extern InterfaceId Setup_AttmptVehStpId; extern FunctionHandle gSetup_AttmptVehStpHandle; }

namespace Csis { enum Type_time_since_lost { Type_time_since_lost_lost_recently=1, Type_time_since_lost_lost_for_X_time=2 }; }

namespace Csis { struct Setup_ReInitPursuitStruct { int speaker_id; Type_time_since_lost time_since_lost; Type_num_suspects num_suspects; };
extern InterfaceId Setup_ReInitPursuitId; extern FunctionHandle gSetup_ReInitPursuitHandle; }

namespace Csis { enum Type_speed { Type_speed_over_speed_limit=1, Type_speed_speeds_in_excess_of_100=2, Type_speed_speeds_in_excess_of_120=4, Type_speed_speeds_in_excess_of_140=8, Type_speed_speeds_in_excess_of_160=16, Type_speed_speeds_in_excess_of_180=32, Type_speed_speeds_in_excess_of_200=64, Type_speed_speeds_in_excess_of_220=128, Type_speed_speeds_in_excess_of_240=256, Type_speed_speeds_in_excess_of_260=512, Type_speed_speeds_in_excess_of_280=1024, Type_speed_speeds_in_excess_of_300=2048 }; }

namespace Csis { enum Type_measurement { Type_measurement_generic=1, Type_measurement_imperial_only=2, Type_measurement_metric_only=4 }; }

namespace Csis { struct Setup_VehicleReportStruct { int speaker_id; Type_car_color car_color; Type_car_type car_type; Type_speed speed; Type_measurement measurement; };
extern InterfaceId Setup_VehicleReportId; extern FunctionHandle gSetup_VehicleReportHandle; }

namespace Csis { struct Setup_LocationReportStruct { int speaker_id; Type_num_suspects num_suspects; Type_direction direction; Type_encounter encounter; Type_location_region location_region; Type_location location; };
extern InterfaceId Setup_LocationReportId; extern FunctionHandle gSetup_LocationReportHandle; }

namespace Csis { enum Type_self_strategy_type { Type_self_strategy_type_Offset=1, Type_self_strategy_type_Rolling_Roadblock=2, Type_self_strategy_type_Herding=4, Type_self_strategy_type_Ram=8, Type_self_strategy_type_Side_Ram=16, Type_self_strategy_type_Pit=32, Type_self_strategy_type_Self_Pit=64, Type_self_strategy_type_Rolling_Spikes=128, Type_self_strategy_type_Smokescreen=256 }; }

namespace Csis { struct Setup_SelfStrategyStruct { int speaker_id; Type_code code; Type_self_strategy_type self_strategy_type; };
extern InterfaceId Setup_SelfStrategyId; extern FunctionHandle gSetup_SelfStrategyHandle; }

class MiscSpeech {
public:
    static void ForcedRhinoArrival(int speakerid);
    static void CrossDialog(int ID);
    static void PlayE3Specific();
    static bool GetSPAMLocation(int SPAMID, Csis::Type_offroad_moment_id& id);
    static bool GetLocation(RoadNames id, Csis::Type_location_region& region, Csis::Type_location& location);
    static void RBWarning();
    static void RBPosition(int pos);
    static void RBEngaged(bool spikes_hit);
    static void RBAverted();
    static void SwarmingReply();
    static void SuperPursuitReply();
    static void SwarmingReplyFollow();
    static void QuadrantForming();
    static void SuspectPossiblyGone();
    static void QuadrantMoving();
    static void OtherLead();
    static void PossibleSuspect();
    static void WrongSuspect();
    static void SuspectGone();
    static void D_Day();
    static void DispIntroRace();
    static int MoreDetails(int spkrID);
    static int Unit911Reply(int spkrID);
    static int LostSuspect(int spkrID);
    static void SMSCellCall(int SMS_ID);
    static bool MapSMSToSPCHEnums(int SMS_ID, Csis::CellCallStruct& data);
    static bool IsSMSValid(int SMS_ID);
    static bool IsVehicleTypeOK();
};

// Original Csis declarations; external generated owner placement remains open.
namespace Csis {
struct AnytimeEvents_HeatJumpStruct { int speaker_id; Type_heat_level heat_level; };
extern InterfaceId AnytimeEvents_HeatJumpId;
extern FunctionHandle gAnytimeEvents_HeatJumpHandle;
}

// Original Csis declarations, FDR28 type0165E360/0165E720; no new definition credit.
namespace Csis {
enum Type_position { Type_position_Right_Side=1, Type_position_Left_Side=2,
    Type_position_Ahead=4, Type_position_Behind=8 };
struct RollingStrategy_CallToPositionStruct {
    int speaker_id;
    Type_intensity intensity;
    Type_position position;
    Type_subject_battalion subject_battalion;
    Type_subject_call_sign_id subject_call_sign_id;
};
extern InterfaceId RollingStrategy_CallToPositionId;
extern FunctionHandle gRollingStrategy_CallToPositionHandle;
}

// Complete PC bailout-event function; original name and source scope unknown.
int ScheduleForcedPursuitBailout(int speakerId);


inline EAXCharacter::EAXCharacter(int speaker, HSIMABLE__* handle, int callsign, int unit) : mSpeakerID(speaker), mHandle(handle), mCallsign(callsign, unit), mPos(UMath::Vector3::kZero), mSpeed(0.0f), mDistance(0.0f), mHealth(1.0f), mDestroyed(false), mActive(false), mSuspectLOS(false)
{

}
