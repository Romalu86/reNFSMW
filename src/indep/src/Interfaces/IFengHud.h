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

class IHud : public UTL::COM::IUnknown, public UTL::Collections::Listable<IHud,2> {
public:
    static void* _IHandle();
    virtual void Update(IPlayer* player,float deltaTime) = 0;
    virtual void Release() = 0;
    virtual void HideAll() = 0;
    virtual void FadeAll(bool fadeIn) = 0;
    virtual bool AreResourcesLoaded() = 0;
    virtual bool IsHudVisible() = 0;
    virtual void SetInPursuit(bool inPursuit) = 0;
    virtual void SetHasTurbo(bool hasTurbo) = 0;
    virtual void JoyEnable() = 0;
    virtual void JoyDisable() = 0;
    virtual void RefreshMiniMapItems() = 0;
protected:
    IHud(UTL::COM::Object* owner);
    virtual ~IHud();
private:
    IHud(const IHud& other);
    IHud& operator=(const IHud& other);
};

class IRaceOverMessage : public UTL::COM::IUnknown {
public:
    static void* _IHandle();
    virtual void RequestRaceOverMessage(IPlayer* player) = 0;
    virtual void DismissRaceOverMessage() = 0;
    virtual bool ShouldShowRaceOverMessage() = 0;
protected:
    IRaceOverMessage(UTL::COM::Object* owner);
    virtual ~IRaceOverMessage();
private:
    IRaceOverMessage(const IRaceOverMessage& raceOverMessage);
    IRaceOverMessage& operator=(const IRaceOverMessage& other);
};

class IGenericMessage : public UTL::COM::IUnknown {
public:
    static void* _IHandle();
    virtual bool RequestGenericMessage(const char* text,bool singleFrame,unsigned int fengHash,unsigned int iconTextureHash,unsigned int iconFengHash,GenericMessage_Priority priority) = 0;
    virtual void RequestGenericMessageZoomOut(unsigned int fengHash) = 0;
    virtual bool IsGenericMessageShowing() = 0;
    virtual GenericMessage_Priority GetCurrentGenericMessagePriority() = 0;
protected:
    IGenericMessage(UTL::COM::Object* owner);
    virtual ~IGenericMessage();
private:
    IGenericMessage(const IGenericMessage& genericMessage);
    IGenericMessage& operator=(const IGenericMessage& other);
};

class ISpeedometer : public UTL::COM::IUnknown {
public:
    static void* _IHandle();
    virtual void SetSpeed(float speed) = 0;
protected:
    ISpeedometer(UTL::COM::Object* owner);
    virtual ~ISpeedometer();
private:
    ISpeedometer(const ISpeedometer& speedometer);
    ISpeedometer& operator=(const ISpeedometer& other);
};

class ITachometer : public UTL::COM::IUnknown {
public:
    static void* _IHandle();
    virtual void SetRpm(float rpm) = 0;
    virtual void SetRevLimiter(float redline,float maxRpm) = 0;
    virtual void SetGear(GearID gear,ShiftPotential potential,bool hasGoodEnoughTraction) = 0;
    virtual void SetShifting(bool shifting) = 0;
    virtual void SetInPerfectLaunchRange(bool inPerfectLaunchRange) = 0;
protected:
    ITachometer(UTL::COM::Object* owner);
    virtual ~ITachometer();
private:
    ITachometer(const ITachometer& tachometer);
    ITachometer& operator=(const ITachometer& other);
};

class IShiftUpdater : public UTL::COM::IUnknown {
public:
    static void* _IHandle();
    virtual void SetGear(GearID gear,ShiftStatus status,ShiftPotential potential,bool hasGoodEnoughTraction) = 0;
    virtual void SetEngineBlown(bool engineBlown) = 0;
    virtual void SetEngineTemp(float engineTemp) = 0;
protected:
    IShiftUpdater(UTL::COM::Object* owner);
    virtual ~IShiftUpdater();
private:
    IShiftUpdater(const IShiftUpdater& shiftUpdater);
    IShiftUpdater& operator=(const IShiftUpdater& other);
};

class ITachometerDrag : public UTL::COM::IUnknown {
public:
    static void* _IHandle();
protected:
    ITachometerDrag(UTL::COM::Object* owner);
    virtual ~ITachometerDrag();
private:
    ITachometerDrag(const ITachometerDrag& tachometerDrag);
    ITachometerDrag& operator=(const ITachometerDrag& other);
};

class ITurbometer : public UTL::COM::IUnknown {
public:
    static void* _IHandle();
    virtual void SetInductionPsi(float inductionPsi) = 0;
protected:
    ITurbometer(UTL::COM::Object* owner);
    virtual ~ITurbometer();
private:
    ITurbometer(const ITurbometer& turbometer);
    ITurbometer& operator=(const ITurbometer& other);
};

class IEngineTempGauge : public UTL::COM::IUnknown {
public:
    static void* _IHandle();
    virtual void SetEngineTemp(float engineTemp) = 0;
protected:
    IEngineTempGauge(UTL::COM::Object* owner);
    virtual ~IEngineTempGauge();
private:
    IEngineTempGauge(const IEngineTempGauge& engineTempGauge);
    IEngineTempGauge& operator=(const IEngineTempGauge& other);
};

class INos : public UTL::COM::IUnknown {
public:
    static void* _IHandle();
    virtual void SetNos(float nos) = 0;
protected:
    INos(UTL::COM::Object* owner);
    virtual ~INos();
private:
    INos(const INos& other);
    INos& operator=(const INos& other);
};

class ISpeedBreakerMeter : public UTL::COM::IUnknown {
public:
    static void* _IHandle();
    virtual void SetPursuitLevel(float pursuitLevel) = 0;
protected:
    ISpeedBreakerMeter(UTL::COM::Object* owner);
    virtual ~ISpeedBreakerMeter();
private:
    ISpeedBreakerMeter(const ISpeedBreakerMeter& speedBreakerMeter);
    ISpeedBreakerMeter& operator=(const ISpeedBreakerMeter& other);
};

class IGetAwayMeter : public UTL::COM::IUnknown {
public:
    static void* _IHandle();
    virtual void SetGetAwayDistance(float getAwayDistance) = 0;
protected:
    IGetAwayMeter(UTL::COM::Object* owner);
    virtual ~IGetAwayMeter();
private:
    IGetAwayMeter(const IGetAwayMeter& getAwayMeter);
    IGetAwayMeter& operator=(const IGetAwayMeter& other);
};

class IPursuitBoard : public UTL::COM::IUnknown {
public:
    static void* _IHandle();
    virtual void SetInPursuit(bool inPursuit) = 0;
    virtual void SetIsHiding(bool isHiding) = 0;
    virtual void SetTimeUntilHidden(float timeUntilHidden) = 0;
    virtual void SetTimeUntilBusted(float seconds,bool busted) = 0;
    virtual void SetTimeUntilBackup(float timeUntilBackup) = 0;
    virtual void SetIsInView(bool isInView) = 0;
    virtual void SetPursuitDuration(float pursuitDuration) = 0;
    virtual void SetCooldownTimeRemaining(float cooldownTimeRemaining) = 0;
    virtual void SetCooldownTimeRequired(float cooldownTimeRequired) = 0;
    virtual void SetNumCopsInPursuit(int numCopsInPursuit) = 0;
    virtual void SetNumCopsDestroyed(int destroyedCount,UCrc32 vehicleType,int bounty,int multiplier) = 0;
    virtual void SetNumCopsDamaged(int numCopsDamaged) = 0;
    virtual void SetTotalNumCopsInvolved(int totalNumCopsInvolved) = 0;
    virtual void SetHeliInvolvedInPursuit(bool heliInvolvedInPursuit) = 0;
    virtual void SetPursuitRep(int pursuitRep) = 0;
protected:
    IPursuitBoard(UTL::COM::Object* owner);
    virtual ~IPursuitBoard();
private:
    IPursuitBoard(const IPursuitBoard& pursuitBoard);
    IPursuitBoard& operator=(const IPursuitBoard& other);
};

class IMilestoneBoard : public UTL::COM::IUnknown {
public:
    static void* _IHandle();
    virtual void SetInPursuit(bool inPursuit) = 0;
    virtual void SetChallengeSeries(bool challengeSeries) = 0;
    virtual void SetNumberOfMilestones(int numberOfMilestones) = 0;
    virtual void SetMilestoneIconHash(int milestoneNum,int hash) = 0;
    virtual void SetMilestoneType(int milestoneNum,unsigned int type) = 0;
    virtual void SetMilestoneGoal(int milestoneNum,float goal) = 0;
    virtual void SetMilestoneComplete(int milestoneNum,bool complete) = 0;
    virtual void SetMilestoneCurrValue(int milestoneNum,float currVal) = 0;
    virtual void SetMilestoneHeaderHash(int milestoneNum,int hash) = 0;
protected:
    IMilestoneBoard(UTL::COM::Object* owner);
    virtual ~IMilestoneBoard();
private:
    IMilestoneBoard(const IMilestoneBoard& milestoneBoard);
    IMilestoneBoard& operator=(const IMilestoneBoard& other);
};

class IBustedMeter : public UTL::COM::IUnknown {
public:
    static void* _IHandle();
    virtual void SetInPursuit(bool inPursuit) = 0;
    virtual void SetIsHiding(bool isHiding) = 0;
    virtual void SetTimeUntilBusted(float timeUntilBusted) = 0;
    virtual void SetIsBusted(bool isBusted) = 0;
protected:
    IBustedMeter(UTL::COM::Object* owner);
    virtual ~IBustedMeter();
private:
    IBustedMeter(const IBustedMeter& bustedMeter);
    IBustedMeter& operator=(const IBustedMeter& other);
};

class ITimeExtension : public UTL::COM::IUnknown {
public:
    static void* _IHandle();
    virtual void SetPlayerLapTime(float playerLapTime) = 0;
    virtual void RequestTimeExtensionMessage(IPlayer* iplayer,float timeToShow) = 0;
protected:
    ITimeExtension(UTL::COM::Object* owner);
    virtual ~ITimeExtension();
private:
    ITimeExtension(const ITimeExtension& timeExtension);
    ITimeExtension& operator=(const ITimeExtension& other);
};

class IRaceInformation : public UTL::COM::IUnknown {
public:
    static void* _IHandle();
    virtual void SetNumRacers(int numRacers) = 0;
    virtual void SetNumLaps(int numLaps) = 0;
    virtual void SetPlayerPosition(int playerPosition) = 0;
    virtual void SetPlayerLapNumber(int playerLapNumber) = 0;
    virtual void SetPlayerLapTime(float playerLapTime) = 0;
    virtual void SetSuddenDeathMode(bool suddenDeathMode) = 0;
    virtual void SetPlayerPercentComplete(float playerPercentComplete) = 0;
    virtual void SetPlayerTollboothsCrossed(int playerTollboothsCrossed) = 0;
    virtual void SetNumTollbooths(int numTollbooths) = 0;
protected:
    IRaceInformation(UTL::COM::Object* owner);
    virtual ~IRaceInformation();
private:
    IRaceInformation(const IRaceInformation& raceInformation);
    IRaceInformation& operator=(const IRaceInformation& other);
};

class ILeaderBoard : public UTL::COM::IUnknown {
public:
    static void* _IHandle();
    virtual void SetNumRacers(int numRacers) = 0;
    virtual void SetNumLaps(int numLaps) = 0;
    virtual void SetPlayerIndex(int playerIndex) = 0;
    virtual void SetRacerName(int pos,const char* name) = 0;
    virtual void SetRacerNum(int pos,int num) = 0;
    virtual void SetRacerTotalPoints(int pos,float points) = 0;
    virtual void SetRacerNumLapsCompleted(int pos,int numLaps,float timeValue,IPlayer* player) = 0;
    virtual void SetRacerPercentComplete(int pos,float percent,float timeValue,IPlayer* player) = 0;
    virtual void SetRacerHasHeadset(int pos,bool racerHasHeadset) = 0;
    virtual void SetRacerIsBusted(int pos,bool busted) = 0;
    virtual void SetRacerIsKoed(int pos,bool koed) = 0;
protected:
    ILeaderBoard(UTL::COM::Object* owner);
    virtual ~ILeaderBoard();
private:
    ILeaderBoard(const ILeaderBoard& leaderBoard);
    ILeaderBoard& operator=(const ILeaderBoard& other);
};

class ICostToState : public UTL::COM::IUnknown {
public:
    static void* _IHandle();
    virtual void SetCostToState(int costToState) = 0;
    virtual void SetInPursuit(bool inPursuit) = 0;
protected:
    ICostToState(UTL::COM::Object* owner);
    virtual ~ICostToState();
private:
    ICostToState(const ICostToState& costToState);
    ICostToState& operator=(const ICostToState& other);
};

class IReputation : public UTL::COM::IUnknown {
public:
    static void* _IHandle();
    virtual void SetReputationCareer(int reputationCareer) = 0;
    virtual void SetReputationPursuit(int reputationPursuit) = 0;
protected:
    IReputation(UTL::COM::Object* owner);
    virtual ~IReputation();
private:
    IReputation(const IReputation& reputation);
    IReputation& operator=(const IReputation& other);
};

class IWrongWay : public UTL::COM::IUnknown {
public:
    static void* _IHandle();
    virtual void SetWrongWay(bool wrongWay) = 0;
protected:
    IWrongWay(UTL::COM::Object* owner);
    virtual ~IWrongWay();
private:
    IWrongWay(const IWrongWay& wrongWay);
    IWrongWay& operator=(const IWrongWay& other);
};

class IHeatMeter : public UTL::COM::IUnknown {
public:
    static void* _IHandle();
    virtual void SetVehicleHeat(float vehicleHeat) = 0;
    virtual void SetPursuitHeat(float pursuitHeat) = 0;
protected:
    IHeatMeter(UTL::COM::Object* owner);
    virtual ~IHeatMeter();
private:
    IHeatMeter(const IHeatMeter& heatMeter);
    IHeatMeter& operator=(const IHeatMeter& other);
};

class ICountdown : public UTL::COM::IUnknown {
public:
    static void* _IHandle();
    virtual void BeginCountdown() = 0;
    virtual bool IsActive() = 0;
    virtual float GetSecondsBeforeRaceStart() = 0;
protected:
    ICountdown(UTL::COM::Object* owner);
    virtual ~ICountdown();
private:
    ICountdown(const ICountdown& countdown);
    ICountdown& operator=(const ICountdown& other);
};

class IMenuZoneTrigger : public UTL::COM::IUnknown {
public:
    static void* _IHandle();
    virtual bool ShouldSeeMenuZoneCluster() = 0;
    virtual bool IsPlayerInsideTrigger() = 0;
    virtual bool IsType(const char* t) = 0;

    virtual void EnterTrigger(GRuntimeInstance* instance) = 0;
    virtual void EnterTrigger(const char* triggerName) = 0;
    virtual void ExitTrigger() = 0;
    virtual void EnterTriggerForAutoSave() = 0;

    void ExitTriggerForAutoSave();
    virtual void RequestEventInfoDialog(int port) = 0;
    virtual void RequestZoneInfoDialog(int port) = 0;
    virtual void RequestDoAction() = 0;
protected:
    IMenuZoneTrigger(UTL::COM::Object* owner);
    virtual ~IMenuZoneTrigger();
private:
    IMenuZoneTrigger(const IMenuZoneTrigger& menuZoneTrigger);
    IMenuZoneTrigger& operator=(const IMenuZoneTrigger& other);
};

class IRadarDetector : public UTL::COM::IUnknown {
public:
    static void* _IHandle();
    enum RadarTarget { RADAR_TARGET_NONE=0, RADAR_TARGET_COP=1, RADAR_TARGET_CAMERA=2 };
    virtual void SetTarget(RadarTarget targetType,float range,float direction) = 0;
    virtual void SetInPursuit(bool inPursuit) = 0;
    virtual void SetIsCoolingDown(bool isCoolingDown) = 0;
protected:
    IRadarDetector(UTL::COM::Object* owner);
    virtual ~IRadarDetector();
private:
    IRadarDetector(const IRadarDetector& radarDetector);
    IRadarDetector& operator=(const IRadarDetector& other);
};

class IInfractions : public UTL::COM::IUnknown {
public:
    static void* _IHandle();
    virtual void RequestInfraction(const char* infractionString) = 0;
protected:
    IInfractions(UTL::COM::Object* owner);
    virtual ~IInfractions();
private:
    IInfractions(const IInfractions& infractions);
    IInfractions& operator=(const IInfractions& other);
};

class IAutoSaveIcon : public UTL::COM::IUnknown {
public:
    static void* _IHandle();
    virtual void RequestAutoSaveIcon() = 0;
    virtual bool IsAutoSaveIconShowing() = 0;
protected:
    IAutoSaveIcon(UTL::COM::Object* object);
    virtual ~IAutoSaveIcon();
private:
    IAutoSaveIcon(const IAutoSaveIcon& autoSaveIcon);
    IAutoSaveIcon& operator=(const IAutoSaveIcon& other);
};

inline void* IHud::_IHandle()
{ return reinterpret_cast<void*>(&_IHandle); }

inline IHud::~IHud()
{}

inline IHud::IHud(UTL::COM::Object* owner) : UTL::COM::IUnknown(owner,_IHandle()) {}

inline void* IRaceOverMessage::_IHandle()
{ return reinterpret_cast<void*>(&_IHandle); }

inline IRaceOverMessage::~IRaceOverMessage()
{}

inline IRaceOverMessage::IRaceOverMessage(UTL::COM::Object* owner) : UTL::COM::IUnknown(owner,_IHandle()) {}

inline void* IGenericMessage::_IHandle()
{ return reinterpret_cast<void*>(&_IHandle); }

inline IGenericMessage::~IGenericMessage()
{}

inline IGenericMessage::IGenericMessage(UTL::COM::Object* owner) : UTL::COM::IUnknown(owner,_IHandle()) {}

inline void* ISpeedometer::_IHandle()
{ return reinterpret_cast<void*>(&_IHandle); }

inline ISpeedometer::~ISpeedometer()
{}

inline ISpeedometer::ISpeedometer(UTL::COM::Object* owner) : UTL::COM::IUnknown(owner,_IHandle()) {}

inline void* ITachometer::_IHandle()
{ return reinterpret_cast<void*>(&_IHandle); }

inline ITachometer::~ITachometer()
{}

inline ITachometer::ITachometer(UTL::COM::Object* owner) : UTL::COM::IUnknown(owner,_IHandle()) {}

inline void* IShiftUpdater::_IHandle()
{ return reinterpret_cast<void*>(&_IHandle); }

inline IShiftUpdater::~IShiftUpdater()
{}

inline IShiftUpdater::IShiftUpdater(UTL::COM::Object* owner) : UTL::COM::IUnknown(owner,_IHandle()) {}

inline void* ITachometerDrag::_IHandle()
{ return reinterpret_cast<void*>(&_IHandle); }

inline ITachometerDrag::~ITachometerDrag()
{}

inline ITachometerDrag::ITachometerDrag(UTL::COM::Object* owner) : UTL::COM::IUnknown(owner,_IHandle()) {}

inline void* ITurbometer::_IHandle()
{ return reinterpret_cast<void*>(&_IHandle); }

inline ITurbometer::~ITurbometer()
{}

inline ITurbometer::ITurbometer(UTL::COM::Object* owner) : UTL::COM::IUnknown(owner,_IHandle()) {}

inline void* IEngineTempGauge::_IHandle()
{ return reinterpret_cast<void*>(&_IHandle); }

inline IEngineTempGauge::~IEngineTempGauge()
{}

inline IEngineTempGauge::IEngineTempGauge(UTL::COM::Object* owner) : UTL::COM::IUnknown(owner,_IHandle()) {}

inline void* INos::_IHandle()
{ return reinterpret_cast<void*>(&_IHandle); }

inline INos::~INos()
{}

inline INos::INos(UTL::COM::Object* owner) : UTL::COM::IUnknown(owner,_IHandle()) {}

inline void* ISpeedBreakerMeter::_IHandle()
{ return reinterpret_cast<void*>(&_IHandle); }

inline ISpeedBreakerMeter::~ISpeedBreakerMeter()
{}

inline ISpeedBreakerMeter::ISpeedBreakerMeter(UTL::COM::Object* owner) : UTL::COM::IUnknown(owner,_IHandle()) {}

inline void* IGetAwayMeter::_IHandle()
{ return reinterpret_cast<void*>(&_IHandle); }

inline IGetAwayMeter::~IGetAwayMeter()
{}

inline IGetAwayMeter::IGetAwayMeter(UTL::COM::Object* owner) : UTL::COM::IUnknown(owner,_IHandle()) {}

inline void* IPursuitBoard::_IHandle()
{ return reinterpret_cast<void*>(&_IHandle); }

inline IPursuitBoard::~IPursuitBoard()
{}

inline IPursuitBoard::IPursuitBoard(UTL::COM::Object* owner) : UTL::COM::IUnknown(owner,_IHandle()) {}

inline void* IMilestoneBoard::_IHandle()
{ return reinterpret_cast<void*>(&_IHandle); }

inline IMilestoneBoard::~IMilestoneBoard()
{}

inline IMilestoneBoard::IMilestoneBoard(UTL::COM::Object* owner) : UTL::COM::IUnknown(owner,_IHandle()) {}

inline void* IBustedMeter::_IHandle()
{ return reinterpret_cast<void*>(&_IHandle); }

inline IBustedMeter::~IBustedMeter()
{}

inline IBustedMeter::IBustedMeter(UTL::COM::Object* owner) : UTL::COM::IUnknown(owner,_IHandle()) {}

inline void* ITimeExtension::_IHandle()
{ return reinterpret_cast<void*>(&_IHandle); }

inline ITimeExtension::~ITimeExtension()
{}

inline ITimeExtension::ITimeExtension(UTL::COM::Object* owner) : UTL::COM::IUnknown(owner,_IHandle()) {}

inline void* IRaceInformation::_IHandle()
{ return reinterpret_cast<void*>(&_IHandle); }

inline IRaceInformation::~IRaceInformation()
{}

inline IRaceInformation::IRaceInformation(UTL::COM::Object* owner) : UTL::COM::IUnknown(owner,_IHandle()) {}

inline void* ILeaderBoard::_IHandle()
{ return reinterpret_cast<void*>(&_IHandle); }

inline ILeaderBoard::~ILeaderBoard()
{}

inline ILeaderBoard::ILeaderBoard(UTL::COM::Object* owner) : UTL::COM::IUnknown(owner,_IHandle()) {}

inline void* ICostToState::_IHandle()
{ return reinterpret_cast<void*>(&_IHandle); }

inline ICostToState::~ICostToState()
{}

inline ICostToState::ICostToState(UTL::COM::Object* owner) : UTL::COM::IUnknown(owner,_IHandle()) {}

inline void* IReputation::_IHandle()
{ return reinterpret_cast<void*>(&_IHandle); }

inline IReputation::~IReputation()
{}

inline IReputation::IReputation(UTL::COM::Object* owner) : UTL::COM::IUnknown(owner,_IHandle()) {}

inline void* IWrongWay::_IHandle()
{ return reinterpret_cast<void*>(&_IHandle); }

inline IWrongWay::~IWrongWay()
{}

inline IWrongWay::IWrongWay(UTL::COM::Object* owner) : UTL::COM::IUnknown(owner,_IHandle()) {}

inline void* IHeatMeter::_IHandle()
{ return reinterpret_cast<void*>(&_IHandle); }

inline IHeatMeter::~IHeatMeter()
{}

inline IHeatMeter::IHeatMeter(UTL::COM::Object* owner) : UTL::COM::IUnknown(owner,_IHandle()) {}

inline void* ICountdown::_IHandle()
{ return reinterpret_cast<void*>(&_IHandle); }

inline ICountdown::~ICountdown()
{}

inline ICountdown::ICountdown(UTL::COM::Object* owner) : UTL::COM::IUnknown(owner,_IHandle()) {}

inline void* IMenuZoneTrigger::_IHandle()
{ return reinterpret_cast<void*>(&_IHandle); }

inline IMenuZoneTrigger::~IMenuZoneTrigger()
{}

inline IMenuZoneTrigger::IMenuZoneTrigger(UTL::COM::Object* owner) : UTL::COM::IUnknown(owner,_IHandle()) {}

inline void* IRadarDetector::_IHandle()
{ return reinterpret_cast<void*>(&_IHandle); }

inline IRadarDetector::~IRadarDetector()
{}

inline IRadarDetector::IRadarDetector(UTL::COM::Object* owner) : UTL::COM::IUnknown(owner,_IHandle()) {}

inline void* IInfractions::_IHandle()
{ return reinterpret_cast<void*>(&_IHandle); }

inline IInfractions::~IInfractions()
{}

inline IInfractions::IInfractions(UTL::COM::Object* owner) : UTL::COM::IUnknown(owner,_IHandle()) {}
