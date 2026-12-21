#pragma once
#include "../../libs/support/utility/UCOM.h"
#include "../../libs/support/utility/UListable.h"
#include "../../libs/support/utility/UCrc.h"
#include "../Physics/PhysicsTypes.h"
class IPlayer;
class GRuntimeInstance;
enum GenericMessage_Priority { GenericMessage_Priority_None=0, GenericMessage_Priority_5=1,
    GenericMessage_Priority_4=2, GenericMessage_Priority_3=3,
    GenericMessage_Priority_2=4, GenericMessage_Priority_1=5 };
// Original IFengHud declarations. PC SetTimeUntilBusted has a second bool
// argument; PS2 has one float. IMenuZoneTrigger PC table is independently
// audited in R25; ITachometerDrag additional PC-only virtual declarations remain open.

class IHud : public UTL::COM::IUnknown, public UTL::Collections::Listable<IHud,2> {
public:
    static void* _IHandle();
    virtual void Update(IPlayer*,float) = 0;
    virtual void Release() = 0;
    virtual void HideAll() = 0;
    virtual void FadeAll(bool) = 0;
    virtual bool AreResourcesLoaded() = 0;
    virtual bool IsHudVisible() = 0;
    virtual void SetInPursuit(bool) = 0;
    virtual void SetHasTurbo(bool) = 0;
    virtual void JoyEnable() = 0;
    virtual void JoyDisable() = 0;
    virtual void RefreshMiniMapItems() = 0;
protected:
    IHud(UTL::COM::Object*);
    virtual ~IHud();
private:
    IHud(const IHud&);
    IHud& operator=(const IHud&);
};

class IRaceOverMessage : public UTL::COM::IUnknown {
public:
    static void* _IHandle();
    virtual void RequestRaceOverMessage(IPlayer*) = 0;
    virtual void DismissRaceOverMessage() = 0;
    virtual bool ShouldShowRaceOverMessage() = 0;
protected:
    IRaceOverMessage(UTL::COM::Object*);
    virtual ~IRaceOverMessage();
private:
    IRaceOverMessage(const IRaceOverMessage&);
    IRaceOverMessage& operator=(const IRaceOverMessage&);
};

class IGenericMessage : public UTL::COM::IUnknown {
public:
    static void* _IHandle();
    virtual bool RequestGenericMessage(const char*,bool,unsigned int,unsigned int,unsigned int,GenericMessage_Priority) = 0;
    virtual void RequestGenericMessageZoomOut(unsigned int) = 0;
    virtual bool IsGenericMessageShowing() = 0;
    virtual GenericMessage_Priority GetCurrentGenericMessagePriority() = 0;
protected:
    IGenericMessage(UTL::COM::Object*);
    virtual ~IGenericMessage();
private:
    IGenericMessage(const IGenericMessage&);
    IGenericMessage& operator=(const IGenericMessage&);
};

class ISpeedometer : public UTL::COM::IUnknown {
public:
    static void* _IHandle();
    virtual void SetSpeed(float) = 0;
protected:
    ISpeedometer(UTL::COM::Object*);
    virtual ~ISpeedometer();
private:
    ISpeedometer(const ISpeedometer&);
    ISpeedometer& operator=(const ISpeedometer&);
};

class ITachometer : public UTL::COM::IUnknown {
public:
    static void* _IHandle();
    virtual void SetRpm(float) = 0;
    virtual void SetRevLimiter(float,float) = 0;
    virtual void SetGear(GearID,ShiftPotential,bool) = 0;
    virtual void SetShifting(bool) = 0;
    virtual void SetInPerfectLaunchRange(bool) = 0;
protected:
    ITachometer(UTL::COM::Object*);
    virtual ~ITachometer();
private:
    ITachometer(const ITachometer&);
    ITachometer& operator=(const ITachometer&);
};

class IShiftUpdater : public UTL::COM::IUnknown {
public:
    static void* _IHandle();
    virtual void SetGear(GearID,ShiftStatus,ShiftPotential,bool) = 0;
    virtual void SetEngineBlown(bool) = 0;
    virtual void SetEngineTemp(float) = 0;
protected:
    IShiftUpdater(UTL::COM::Object*);
    virtual ~IShiftUpdater();
private:
    IShiftUpdater(const IShiftUpdater&);
    IShiftUpdater& operator=(const IShiftUpdater&);
};

class ITachometerDrag : public UTL::COM::IUnknown {
public:
    static void* _IHandle();
protected:
    ITachometerDrag(UTL::COM::Object*);
    virtual ~ITachometerDrag();
private:
    ITachometerDrag(const ITachometerDrag&);
    ITachometerDrag& operator=(const ITachometerDrag&);
};

class ITurbometer : public UTL::COM::IUnknown {
public:
    static void* _IHandle();
    virtual void SetInductionPsi(float) = 0;
protected:
    ITurbometer(UTL::COM::Object*);
    virtual ~ITurbometer();
private:
    ITurbometer(const ITurbometer&);
    ITurbometer& operator=(const ITurbometer&);
};

class IEngineTempGauge : public UTL::COM::IUnknown {
public:
    static void* _IHandle();
    virtual void SetEngineTemp(float) = 0;
protected:
    IEngineTempGauge(UTL::COM::Object*);
    virtual ~IEngineTempGauge();
private:
    IEngineTempGauge(const IEngineTempGauge&);
    IEngineTempGauge& operator=(const IEngineTempGauge&);
};

class INos : public UTL::COM::IUnknown {
public:
    static void* _IHandle();
    virtual void SetNos(float) = 0;
protected:
    INos(UTL::COM::Object*);
    virtual ~INos();
private:
    INos(const INos&);
    INos& operator=(const INos&);
};

class ISpeedBreakerMeter : public UTL::COM::IUnknown {
public:
    static void* _IHandle();
    virtual void SetPursuitLevel(float) = 0;
protected:
    ISpeedBreakerMeter(UTL::COM::Object*);
    virtual ~ISpeedBreakerMeter();
private:
    ISpeedBreakerMeter(const ISpeedBreakerMeter&);
    ISpeedBreakerMeter& operator=(const ISpeedBreakerMeter&);
};

class IGetAwayMeter : public UTL::COM::IUnknown {
public:
    static void* _IHandle();
    virtual void SetGetAwayDistance(float) = 0;
protected:
    IGetAwayMeter(UTL::COM::Object*);
    virtual ~IGetAwayMeter();
private:
    IGetAwayMeter(const IGetAwayMeter&);
    IGetAwayMeter& operator=(const IGetAwayMeter&);
};

class IPursuitBoard : public UTL::COM::IUnknown {
public:
    static void* _IHandle();
    virtual void SetInPursuit(bool) = 0;
    virtual void SetIsHiding(bool) = 0;
    virtual void SetTimeUntilHidden(float) = 0;
    virtual void SetTimeUntilBusted(float,bool) = 0;
    virtual void SetTimeUntilBackup(float) = 0;
    virtual void SetIsInView(bool) = 0;
    virtual void SetPursuitDuration(float) = 0;
    virtual void SetCooldownTimeRemaining(float) = 0;
    virtual void SetCooldownTimeRequired(float) = 0;
    virtual void SetNumCopsInPursuit(int) = 0;
    virtual void SetNumCopsDestroyed(int,UCrc32,int,int) = 0;
    virtual void SetNumCopsDamaged(int) = 0;
    virtual void SetTotalNumCopsInvolved(int) = 0;
    virtual void SetHeliInvolvedInPursuit(bool) = 0;
    virtual void SetPursuitRep(int) = 0;
protected:
    IPursuitBoard(UTL::COM::Object*);
    virtual ~IPursuitBoard();
private:
    IPursuitBoard(const IPursuitBoard&);
    IPursuitBoard& operator=(const IPursuitBoard&);
};

class IMilestoneBoard : public UTL::COM::IUnknown {
public:
    static void* _IHandle();
    virtual void SetInPursuit(bool) = 0;
    virtual void SetChallengeSeries(bool) = 0;
    virtual void SetNumberOfMilestones(int) = 0;
    virtual void SetMilestoneIconHash(int,int) = 0;
    virtual void SetMilestoneType(int,unsigned int) = 0;
    virtual void SetMilestoneGoal(int,float) = 0;
    virtual void SetMilestoneComplete(int,bool) = 0;
    virtual void SetMilestoneCurrValue(int,float) = 0;
    virtual void SetMilestoneHeaderHash(int,int) = 0;
protected:
    IMilestoneBoard(UTL::COM::Object*);
    virtual ~IMilestoneBoard();
private:
    IMilestoneBoard(const IMilestoneBoard&);
    IMilestoneBoard& operator=(const IMilestoneBoard&);
};

class IBustedMeter : public UTL::COM::IUnknown {
public:
    static void* _IHandle();
    virtual void SetInPursuit(bool) = 0;
    virtual void SetIsHiding(bool) = 0;
    virtual void SetTimeUntilBusted(float) = 0;
    virtual void SetIsBusted(bool) = 0;
protected:
    IBustedMeter(UTL::COM::Object*);
    virtual ~IBustedMeter();
private:
    IBustedMeter(const IBustedMeter&);
    IBustedMeter& operator=(const IBustedMeter&);
};

class ITimeExtension : public UTL::COM::IUnknown {
public:
    static void* _IHandle();
    virtual void SetPlayerLapTime(float) = 0;
    virtual void RequestTimeExtensionMessage(IPlayer*,float) = 0;
protected:
    ITimeExtension(UTL::COM::Object*);
    virtual ~ITimeExtension();
private:
    ITimeExtension(const ITimeExtension&);
    ITimeExtension& operator=(const ITimeExtension&);
};

class IRaceInformation : public UTL::COM::IUnknown {
public:
    static void* _IHandle();
    virtual void SetNumRacers(int) = 0;
    virtual void SetNumLaps(int) = 0;
    virtual void SetPlayerPosition(int) = 0;
    virtual void SetPlayerLapNumber(int) = 0;
    virtual void SetPlayerLapTime(float) = 0;
    virtual void SetSuddenDeathMode(bool) = 0;
    virtual void SetPlayerPercentComplete(float) = 0;
    virtual void SetPlayerTollboothsCrossed(int) = 0;
    virtual void SetNumTollbooths(int) = 0;
protected:
    IRaceInformation(UTL::COM::Object*);
    virtual ~IRaceInformation();
private:
    IRaceInformation(const IRaceInformation&);
    IRaceInformation& operator=(const IRaceInformation&);
};

class ILeaderBoard : public UTL::COM::IUnknown {
public:
    static void* _IHandle();
    virtual void SetNumRacers(int) = 0;
    virtual void SetNumLaps(int) = 0;
    virtual void SetPlayerIndex(int) = 0;
    virtual void SetRacerName(int,const char*) = 0;
    virtual void SetRacerNum(int,int) = 0;
    virtual void SetRacerTotalPoints(int,float) = 0;
    virtual void SetRacerNumLapsCompleted(int,int,float,IPlayer*) = 0;
    virtual void SetRacerPercentComplete(int,float,float,IPlayer*) = 0;
    virtual void SetRacerHasHeadset(int,bool) = 0;
    virtual void SetRacerIsBusted(int,bool) = 0;
    virtual void SetRacerIsKoed(int,bool) = 0;
protected:
    ILeaderBoard(UTL::COM::Object*);
    virtual ~ILeaderBoard();
private:
    ILeaderBoard(const ILeaderBoard&);
    ILeaderBoard& operator=(const ILeaderBoard&);
};

class ICostToState : public UTL::COM::IUnknown {
public:
    static void* _IHandle();
    virtual void SetCostToState(int) = 0;
    virtual void SetInPursuit(bool) = 0;
protected:
    ICostToState(UTL::COM::Object*);
    virtual ~ICostToState();
private:
    ICostToState(const ICostToState&);
    ICostToState& operator=(const ICostToState&);
};

class IReputation : public UTL::COM::IUnknown {
public:
    static void* _IHandle();
    virtual void SetReputationCareer(int) = 0;
    virtual void SetReputationPursuit(int) = 0;
protected:
    IReputation(UTL::COM::Object*);
    virtual ~IReputation();
private:
    IReputation(const IReputation&);
    IReputation& operator=(const IReputation&);
};

class IWrongWay : public UTL::COM::IUnknown {
public:
    static void* _IHandle();
    virtual void SetWrongWay(bool) = 0;
protected:
    IWrongWay(UTL::COM::Object*);
    virtual ~IWrongWay();
private:
    IWrongWay(const IWrongWay&);
    IWrongWay& operator=(const IWrongWay&);
};

class IHeatMeter : public UTL::COM::IUnknown {
public:
    static void* _IHandle();
    virtual void SetVehicleHeat(float) = 0;
    virtual void SetPursuitHeat(float) = 0;
protected:
    IHeatMeter(UTL::COM::Object*);
    virtual ~IHeatMeter();
private:
    IHeatMeter(const IHeatMeter&);
    IHeatMeter& operator=(const IHeatMeter&);
};

class ICountdown : public UTL::COM::IUnknown {
public:
    static void* _IHandle();
    virtual void BeginCountdown() = 0;
    virtual bool IsActive() = 0;
    virtual float GetSecondsBeforeRaceStart() = 0;
protected:
    ICountdown(UTL::COM::Object*);
    virtual ~ICountdown();
private:
    ICountdown(const ICountdown&);
    ICountdown& operator=(const ICountdown&);
};

class IMenuZoneTrigger : public UTL::COM::IUnknown {
public:
    static void* _IHandle();
    virtual bool ShouldSeeMenuZoneCluster() = 0;
    virtual bool IsPlayerInsideTrigger() = 0;
    virtual bool IsType(const char*) = 0;
    // Source overload group order retained for MSVC (its emitted group is reversed):
    // PC slot4 const char*, slot5 GRuntimeInstance*, slot6 Exit, slot7 auto-save.
    virtual void EnterTrigger(GRuntimeInstance*) = 0;
    virtual void EnterTrigger(const char*) = 0;
    virtual void ExitTrigger() = 0;
    virtual void EnterTriggerForAutoSave() = 0;
    // Original PS2-only declaration; no corresponding PC virtual slot.
    void ExitTriggerForAutoSave();
    virtual void RequestEventInfoDialog(int) = 0;
    virtual void RequestZoneInfoDialog(int) = 0;
    virtual void RequestDoAction() = 0;
protected:
    IMenuZoneTrigger(UTL::COM::Object*);
    virtual ~IMenuZoneTrigger();
private:
    IMenuZoneTrigger(const IMenuZoneTrigger&);
    IMenuZoneTrigger& operator=(const IMenuZoneTrigger&);
};

class IRadarDetector : public UTL::COM::IUnknown {
public:
    static void* _IHandle();
    enum RadarTarget { RADAR_TARGET_NONE=0, RADAR_TARGET_COP=1, RADAR_TARGET_CAMERA=2 };
    virtual void SetTarget(RadarTarget,float,float) = 0;
    virtual void SetInPursuit(bool) = 0;
    virtual void SetIsCoolingDown(bool) = 0;
protected:
    IRadarDetector(UTL::COM::Object*);
    virtual ~IRadarDetector();
private:
    IRadarDetector(const IRadarDetector&);
    IRadarDetector& operator=(const IRadarDetector&);
};

class IInfractions : public UTL::COM::IUnknown {
public:
    static void* _IHandle();
    virtual void RequestInfraction(const char*) = 0;
protected:
    IInfractions(UTL::COM::Object*);
    virtual ~IInfractions();
private:
    IInfractions(const IInfractions&);
    IInfractions& operator=(const IInfractions&);
};

class IAutoSaveIcon : public UTL::COM::IUnknown {
public:
    static void* _IHandle();
    virtual void RequestAutoSaveIcon() = 0;
    virtual bool IsAutoSaveIconShowing() = 0;
protected:
    IAutoSaveIcon(UTL::COM::Object*);
    virtual ~IAutoSaveIcon();
private:
    IAutoSaveIcon(const IAutoSaveIcon&);
    IAutoSaveIcon& operator=(const IAutoSaveIcon&);
};

// PC 00565030 | PS2 _IHandle__4IHud
inline void* IHud::_IHandle()
{ return reinterpret_cast<void*>(&_IHandle); }

// PC 0059C9D0 | PS2 _$_4IHud
inline IHud::~IHud()
{}

inline IHud::IHud(UTL::COM::Object* owner) : UTL::COM::IUnknown(owner,_IHandle()) {}

// PC 00565040 | PS2 _IHandle__16IRaceOverMessage
inline void* IRaceOverMessage::_IHandle()
{ return reinterpret_cast<void*>(&_IHandle); }

// PC 00565050 | PS2 _$_16IRaceOverMessage
inline IRaceOverMessage::~IRaceOverMessage()
{}

inline IRaceOverMessage::IRaceOverMessage(UTL::COM::Object* owner) : UTL::COM::IUnknown(owner,_IHandle()) {}

// PC 005650B0 | PS2 _IHandle__15IGenericMessage
inline void* IGenericMessage::_IHandle()
{ return reinterpret_cast<void*>(&_IHandle); }

// PC 005650C0 | PS2 _$_15IGenericMessage
inline IGenericMessage::~IGenericMessage()
{}

inline IGenericMessage::IGenericMessage(UTL::COM::Object* owner) : UTL::COM::IUnknown(owner,_IHandle()) {}

// PC 00565120 | PS2 _IHandle__12ISpeedometer
inline void* ISpeedometer::_IHandle()
{ return reinterpret_cast<void*>(&_IHandle); }

// PC 00565130 | PS2 _$_12ISpeedometer
inline ISpeedometer::~ISpeedometer()
{}

inline ISpeedometer::ISpeedometer(UTL::COM::Object* owner) : UTL::COM::IUnknown(owner,_IHandle()) {}

// PC 00565190 | PS2 _IHandle__11ITachometer
inline void* ITachometer::_IHandle()
{ return reinterpret_cast<void*>(&_IHandle); }

// PC 005651A0 | PS2 _$_11ITachometer
inline ITachometer::~ITachometer()
{}

inline ITachometer::ITachometer(UTL::COM::Object* owner) : UTL::COM::IUnknown(owner,_IHandle()) {}

// PC 00565200 | PS2 _IHandle__13IShiftUpdater
inline void* IShiftUpdater::_IHandle()
{ return reinterpret_cast<void*>(&_IHandle); }

// PC 00565210 | PS2 _$_13IShiftUpdater
inline IShiftUpdater::~IShiftUpdater()
{}

inline IShiftUpdater::IShiftUpdater(UTL::COM::Object* owner) : UTL::COM::IUnknown(owner,_IHandle()) {}

// PC 00565270 | PS2 _IHandle__15ITachometerDrag
inline void* ITachometerDrag::_IHandle()
{ return reinterpret_cast<void*>(&_IHandle); }

// PC 00565280 | PS2 _$_15ITachometerDrag
inline ITachometerDrag::~ITachometerDrag()
{}

inline ITachometerDrag::ITachometerDrag(UTL::COM::Object* owner) : UTL::COM::IUnknown(owner,_IHandle()) {}

// PC 005652E0 | PS2 _IHandle__11ITurbometer
inline void* ITurbometer::_IHandle()
{ return reinterpret_cast<void*>(&_IHandle); }

// PC 005652F0 | PS2 _$_11ITurbometer
inline ITurbometer::~ITurbometer()
{}

inline ITurbometer::ITurbometer(UTL::COM::Object* owner) : UTL::COM::IUnknown(owner,_IHandle()) {}

// PC 00565350 | PS2 _IHandle__16IEngineTempGauge
inline void* IEngineTempGauge::_IHandle()
{ return reinterpret_cast<void*>(&_IHandle); }

// PC 00565360 | PS2 _$_16IEngineTempGauge
inline IEngineTempGauge::~IEngineTempGauge()
{}

inline IEngineTempGauge::IEngineTempGauge(UTL::COM::Object* owner) : UTL::COM::IUnknown(owner,_IHandle()) {}

// PC 005653C0 | PS2 _IHandle__4INos
inline void* INos::_IHandle()
{ return reinterpret_cast<void*>(&_IHandle); }

// PC 005653D0 | PS2 _$_4INos
inline INos::~INos()
{}

inline INos::INos(UTL::COM::Object* owner) : UTL::COM::IUnknown(owner,_IHandle()) {}

// PC 00565430 | PS2 _IHandle__18ISpeedBreakerMeter
inline void* ISpeedBreakerMeter::_IHandle()
{ return reinterpret_cast<void*>(&_IHandle); }

// PC 00565440 | PS2 _$_18ISpeedBreakerMeter
inline ISpeedBreakerMeter::~ISpeedBreakerMeter()
{}

inline ISpeedBreakerMeter::ISpeedBreakerMeter(UTL::COM::Object* owner) : UTL::COM::IUnknown(owner,_IHandle()) {}

// PC 005654A0 | PS2 _IHandle__13IGetAwayMeter
inline void* IGetAwayMeter::_IHandle()
{ return reinterpret_cast<void*>(&_IHandle); }

// PC 005654B0 | PS2 _$_13IGetAwayMeter
inline IGetAwayMeter::~IGetAwayMeter()
{}

inline IGetAwayMeter::IGetAwayMeter(UTL::COM::Object* owner) : UTL::COM::IUnknown(owner,_IHandle()) {}

// PC 00565510 | PS2 _IHandle__13IPursuitBoard
inline void* IPursuitBoard::_IHandle()
{ return reinterpret_cast<void*>(&_IHandle); }

// PC 00565520 | PS2 _$_13IPursuitBoard
inline IPursuitBoard::~IPursuitBoard()
{}

inline IPursuitBoard::IPursuitBoard(UTL::COM::Object* owner) : UTL::COM::IUnknown(owner,_IHandle()) {}

// PC 00565580 | PS2 _IHandle__15IMilestoneBoard
inline void* IMilestoneBoard::_IHandle()
{ return reinterpret_cast<void*>(&_IHandle); }

// PC 00565590 | PS2 _$_15IMilestoneBoard
inline IMilestoneBoard::~IMilestoneBoard()
{}

inline IMilestoneBoard::IMilestoneBoard(UTL::COM::Object* owner) : UTL::COM::IUnknown(owner,_IHandle()) {}

// PC 005655F0 | PS2 _IHandle__12IBustedMeter
inline void* IBustedMeter::_IHandle()
{ return reinterpret_cast<void*>(&_IHandle); }

// PC 00565600 | PS2 _$_12IBustedMeter
inline IBustedMeter::~IBustedMeter()
{}

inline IBustedMeter::IBustedMeter(UTL::COM::Object* owner) : UTL::COM::IUnknown(owner,_IHandle()) {}

// PC 00565660 | PS2 _IHandle__14ITimeExtension
inline void* ITimeExtension::_IHandle()
{ return reinterpret_cast<void*>(&_IHandle); }

// PC 00565670 | PS2 _$_14ITimeExtension
inline ITimeExtension::~ITimeExtension()
{}

inline ITimeExtension::ITimeExtension(UTL::COM::Object* owner) : UTL::COM::IUnknown(owner,_IHandle()) {}

// PC 005656D0 | PS2 _IHandle__16IRaceInformation
inline void* IRaceInformation::_IHandle()
{ return reinterpret_cast<void*>(&_IHandle); }

// PC 005656E0 | PS2 _$_16IRaceInformation
inline IRaceInformation::~IRaceInformation()
{}

inline IRaceInformation::IRaceInformation(UTL::COM::Object* owner) : UTL::COM::IUnknown(owner,_IHandle()) {}

// PC 00565740 | PS2 _IHandle__12ILeaderBoard
inline void* ILeaderBoard::_IHandle()
{ return reinterpret_cast<void*>(&_IHandle); }

// PC 00565750 | PS2 _$_12ILeaderBoard
inline ILeaderBoard::~ILeaderBoard()
{}

inline ILeaderBoard::ILeaderBoard(UTL::COM::Object* owner) : UTL::COM::IUnknown(owner,_IHandle()) {}

// PC 005657B0 | PS2 _IHandle__12ICostToState
inline void* ICostToState::_IHandle()
{ return reinterpret_cast<void*>(&_IHandle); }

// PC 005657C0 | PS2 _$_12ICostToState
inline ICostToState::~ICostToState()
{}

inline ICostToState::ICostToState(UTL::COM::Object* owner) : UTL::COM::IUnknown(owner,_IHandle()) {}

// PC 004060A0 | PS2 _IHandle__11IReputation
inline void* IReputation::_IHandle()
{ return reinterpret_cast<void*>(&_IHandle); }

// PC 00565820 | PS2 _$_11IReputation
inline IReputation::~IReputation()
{}

inline IReputation::IReputation(UTL::COM::Object* owner) : UTL::COM::IUnknown(owner,_IHandle()) {}

// PC 00565880 | PS2 _IHandle__9IWrongWay
inline void* IWrongWay::_IHandle()
{ return reinterpret_cast<void*>(&_IHandle); }

// PC 00565890 | PS2 _$_9IWrongWay
inline IWrongWay::~IWrongWay()
{}

inline IWrongWay::IWrongWay(UTL::COM::Object* owner) : UTL::COM::IUnknown(owner,_IHandle()) {}

// PC 005658F0 | PS2 _IHandle__10IHeatMeter
inline void* IHeatMeter::_IHandle()
{ return reinterpret_cast<void*>(&_IHandle); }

// PC 00565900 | PS2 _$_10IHeatMeter
inline IHeatMeter::~IHeatMeter()
{}

inline IHeatMeter::IHeatMeter(UTL::COM::Object* owner) : UTL::COM::IUnknown(owner,_IHandle()) {}

// PC 004B4380 | PS2 _IHandle__10ICountdown
inline void* ICountdown::_IHandle()
{ return reinterpret_cast<void*>(&_IHandle); }

// PC 00565960 | PS2 _$_10ICountdown
inline ICountdown::~ICountdown()
{}

inline ICountdown::ICountdown(UTL::COM::Object* owner) : UTL::COM::IUnknown(owner,_IHandle()) {}

// PC 005659C0 | PS2 _IHandle__16IMenuZoneTrigger
inline void* IMenuZoneTrigger::_IHandle()
{ return reinterpret_cast<void*>(&_IHandle); }

// PC 005659D0 | PS2 _$_16IMenuZoneTrigger
inline IMenuZoneTrigger::~IMenuZoneTrigger()
{}

inline IMenuZoneTrigger::IMenuZoneTrigger(UTL::COM::Object* owner) : UTL::COM::IUnknown(owner,_IHandle()) {}

// PC 00565A30 | PS2 _IHandle__14IRadarDetector
inline void* IRadarDetector::_IHandle()
{ return reinterpret_cast<void*>(&_IHandle); }

// PC 00565A40 | PS2 _$_14IRadarDetector
inline IRadarDetector::~IRadarDetector()
{}

inline IRadarDetector::IRadarDetector(UTL::COM::Object* owner) : UTL::COM::IUnknown(owner,_IHandle()) {}

// PC 00565AA0 | PS2 _IHandle__12IInfractions
inline void* IInfractions::_IHandle()
{ return reinterpret_cast<void*>(&_IHandle); }

// PC 00565AB0 | PS2 _$_12IInfractions
inline IInfractions::~IInfractions()
{}

inline IInfractions::IInfractions(UTL::COM::Object* owner) : UTL::COM::IUnknown(owner,_IHandle()) {}
