#include "../AIGoal.h"
#include "../../interfaces/simables/ISimable.h"

// The PC constructors call the shared list allocator at 0041B8E0.
namespace UTL { namespace Std {
template __declspec(noinline) NativeList<AIAction*, Allocator<AIAction*, _type_list> >::Node* NativeList<AIAction*, Allocator<AIAction*, _type_list> >::AllocateHead();

// PC 0041C3C0 stores an AIAction pointer directly in the new node.
template<> __declspec(noinline) NativeList<AIAction*, Allocator<AIAction*, _type_list> >::Node* NativeList<AIAction*, Allocator<AIAction*, _type_list> >::AllocateNode(
    Node* next, Node* previous, AIAction* const& value)
{
    Node* node = mAllocator.allocate(1);
    if (node)
    {
        node->next = next;
        node->previous = previous;
        node->value = value;
    }
    return node;
}
} }


AIGoal::~AIGoal()
{
    for (AIAction::List::const_iterator it = mActions.begin(); it != mActions.end(); ++it)
        delete *it;
    mActions.clear();
    mCurrentAction = 0;
}


void AIGoal::OnBehaviorChange(const UCrc32& mechanic)
{
    for (AIAction::List::const_iterator it = mActions.begin(); it != mActions.end(); ++it)
        (*it)->OnBehaviorChange(mechanic);
}


void AIGoal::ChooseAction(float dT)
{
    bool currentDone = false;
    float currentScore = 0.0f;
    if (mCurrentAction)
    {
        currentDone = mCurrentAction->IsFinished();
        currentScore = mCurrentAction->GetScore();
    }
    AIAction* newAction = 0;
    for (AIAction::List::const_iterator it = mActions.begin(); it != mActions.end(); ++it)
    {
        AIAction* action = *it;
        if (action != mCurrentAction && action->CanBeAttempted(dT))
        {
            if (currentDone || action->GetScore() >= currentScore)
            {
                newAction = action;
                currentDone = false;
                currentScore = action->GetScore();
            }
        }
    }
    if (newAction)
    {
        if (mCurrentAction)
            mCurrentAction->FinishAction(dT);
        mCurrentAction = newAction;
        newAction->BeginAction(dT);
    }
}


void AIGoal::Update(float dT)
{
    ChooseAction(dT);
    if (mCurrentAction)
        mCurrentAction->Update(dT);
}


AIGoal::AIGoal(ISimable* owner)
    : mOwner(owner)
{
    mCurrentAction = 0;
}

class AIGoalNone : public AIGoal
{
public:
    AIGoalNone(ISimable* owner);
    virtual ~AIGoalNone() {}
    static AIGoal* Construct(ISimable* owner);
};

class AIGoalTraffic : public AIGoal
{
public:
    AIGoalTraffic(ISimable* owner);
    virtual ~AIGoalTraffic() {}
    static AIGoal* Construct(ISimable* owner);
};

class AIGoalPatrol : public AIGoal
{
public:
    AIGoalPatrol(ISimable* owner);
    virtual ~AIGoalPatrol() {}
    static AIGoal* Construct(ISimable* owner);
};

class AIGoalPursuit : public AIGoal
{
public:
    AIGoalPursuit(ISimable* owner);
    virtual ~AIGoalPursuit();
    static AIGoal* Construct(ISimable* owner);
    virtual void Update(float dT);

private:
    float mFwdCG;
};

class AIGoalStopShort : public AIGoal
{
public:
    AIGoalStopShort(ISimable* owner);
    virtual ~AIGoalStopShort() {}
    static AIGoal* Construct(ISimable* owner);
};

class AIGoalRam : public AIGoal
{
public:
    AIGoalRam(ISimable* owner);
    virtual ~AIGoalRam() {}
    static AIGoal* Construct(ISimable* owner);
};

class AIGoalPit : public AIGoal
{
public:
    AIGoalPit(ISimable* owner);
    virtual ~AIGoalPit() {}
    static AIGoal* Construct(ISimable* owner);
};

class AIGoalPullOver : public AIGoal
{
public:
    AIGoalPullOver(ISimable* owner);
    virtual ~AIGoalPullOver() {}
    static AIGoal* Construct(ISimable* owner);
};

class AIGoalHeadOnRam : public AIGoal
{
public:
    AIGoalHeadOnRam(ISimable* owner);
    virtual ~AIGoalHeadOnRam() {}
    static AIGoal* Construct(ISimable* owner);
};

class AIGoalStaticRoadBlock : public AIGoal
{
public:
    AIGoalStaticRoadBlock(ISimable* owner);
    virtual ~AIGoalStaticRoadBlock();
    static AIGoal* Construct(ISimable* owner);
};

class AIGoalFleePursuit : public AIGoal
{
public:
    AIGoalFleePursuit(ISimable* owner);
    virtual ~AIGoalFleePursuit() {}
    static AIGoal* Construct(ISimable* owner);
};

class AIGoalHeliPursuit : public AIGoal
{
public:
    AIGoalHeliPursuit(ISimable* owner);
    virtual ~AIGoalHeliPursuit() {}
    static AIGoal* Construct(ISimable* owner);
};

class AIGoalHeliExit : public AIGoal
{
public:
    AIGoalHeliExit(ISimable* owner);
    virtual ~AIGoalHeliExit() {}
    static AIGoal* Construct(ISimable* owner);
    virtual void Update(float dT);
};

class AIGoalRacer : public AIGoal
{
public:
    AIGoalRacer(ISimable* owner);
    virtual ~AIGoalRacer() {}
    static AIGoal* Construct(ISimable* owner);
};


AIGoalNone::AIGoalNone(ISimable* isimable) : AIGoal(isimable)
{
    AddAction("AIActionNone");
}


AIGoalTraffic::AIGoalTraffic(ISimable* isimable) : AIGoal(isimable)
{
    AddAction("AIActionTraffic");
    ChooseAction(0.0f);
}


AIGoalPatrol::AIGoalPatrol(ISimable* isimable) : AIGoal(isimable)
{
    AddAction("AIActionTraffic");
    AddAction("AIActionTooDamaged");
    ChooseAction(0.0f);
}


AIGoalPursuit::AIGoalPursuit(ISimable* isimable) : AIGoal(isimable), mFwdCG(0.0f)
{
    AddAction("AIActionPursuitOffRoad");
    AddAction("AIActionRace");
    if (!GetOwner()->IsPlayer())
        AddAction("AIActionTraffic");
    AddAction("AIActionTooDamaged");
    AddAction("AIActionGetUnstuck");
    AddAction("AIActionAirborne");
    ChooseAction(0.0f);
}


AIGoalStopShort::AIGoalStopShort(ISimable* isimable) : AIGoal(isimable)
{
    AddAction("AIActionStopShort");
    AddAction("AIActionTooDamaged");
    AddAction("AIActionGetUnstuck");
    AddAction("AIActionAirborne");
    ChooseAction(0.0f);
}


AIGoalRam::AIGoalRam(ISimable* isimable) : AIGoal(isimable)
{
    AddAction("AIActionRam");
    AddAction("AIActionPursuitOffRoad");
    AddAction("AIActionRace");
    AddAction("AIActionTooDamaged");
    AddAction("AIActionGetUnstuck");
    AddAction("AIActionAirborne");
    ChooseAction(0.0f);
}


AIGoalPit::AIGoalPit(ISimable* isimable) : AIGoal(isimable)
{
    AddAction("AIActionRam");
    AddAction("AIActionPursuitOffRoad");
    AddAction("AIActionRace");
    AddAction("AIActionTooDamaged");
    AddAction("AIActionGetUnstuck");
    AddAction("AIActionAirborne");
    ChooseAction(0.0f);
}


AIGoalStaticRoadBlock::AIGoalStaticRoadBlock(ISimable* isimable) : AIGoal(isimable)
{
    AddAction("AIActionStaticRoadBlock");
    ChooseAction(0.0f);
}

AIGoalPullOver::AIGoalPullOver(ISimable* owner) : AIGoal(owner)
{
    AddAction("AIActionRam");
    AddAction("AIActionPursuitOffRoad");
    AddAction("AIActionRace");
    AddAction("AIActionTooDamaged");
    AddAction("AIActionGetUnstuck");
    AddAction("AIActionAirborne");
    ChooseAction(0.0f);
}

AIGoalHeadOnRam::AIGoalHeadOnRam(ISimable* owner) : AIGoal(owner)
{
    IPursuitAI* pursuit;
    owner->PcQueryInterface(&pursuit);
    if(pursuit)
    {
        const UMath::Vector3 rear={0.0f,0.0f,-3.0f};
        const UMath::Vector3 offset=rear;
        pursuit->SetInPositionOffset(offset);
    }
    AddAction("AIActionHeadOnRam");
    AddAction("AIActionRace");
    AddAction("AIActionTooDamaged");
    AddAction("AIActionGetUnstuck");
    AddAction("AIActionAirborne");
    ChooseAction(0.0f);
}


AIGoalFleePursuit::AIGoalFleePursuit(ISimable* isimable) : AIGoal(isimable)
{
    AddAction("AIActionRace");
    AddAction("AIActionTooDamaged");
    AddAction("AIActionGetUnstuck");
    AddAction("AIActionAirborne");
    ChooseAction(0.0f);
}


AIGoalHeliPursuit::AIGoalHeliPursuit(ISimable* isimable) : AIGoal(isimable)
{
    AddAction("AIActionHeliPursuit");
    AddAction("AIActionTooDamaged");
    ChooseAction(0.0f);
}


AIGoalHeliExit::AIGoalHeliExit(ISimable* isimable) : AIGoal(isimable)
{
    AddAction("AIActionHeliExit");
    AddAction("AIActionTooDamaged");
    ChooseAction(0.0f);
}


AIGoalRacer::AIGoalRacer(ISimable* isimable) : AIGoal(isimable)
{
    AddAction("AIActionRace");
    AddAction("AIActionGetUnstuck");
    ChooseAction(0.0f);
}


AIGoal* AIGoalNone::Construct(ISimable* isimable)
{
    return new AIGoalNone(isimable);
}


AIGoal* AIGoalTraffic::Construct(ISimable* isimable)
{
    return new AIGoalTraffic(isimable);
}


AIGoal* AIGoalPatrol::Construct(ISimable* isimable)
{
    return new AIGoalPatrol(isimable);
}


AIGoal* AIGoalPursuit::Construct(ISimable* isimable)
{
    return new AIGoalPursuit(isimable);
}


AIGoal* AIGoalStopShort::Construct(ISimable* isimable)
{
    return new AIGoalStopShort(isimable);
}


AIGoal* AIGoalRam::Construct(ISimable* isimable)
{
    return new AIGoalRam(isimable);
}


AIGoal* AIGoalPit::Construct(ISimable* isimable)
{
    return new AIGoalPit(isimable);
}


AIGoal* AIGoalPullOver::Construct(ISimable* isimable)
{
    // Both registered goals construct the same dynamic type.
    return new AIGoalRam(isimable);
}


AIGoal* AIGoalHeadOnRam::Construct(ISimable* isimable)
{
    return new AIGoalHeadOnRam(isimable);
}


AIGoal* AIGoalStaticRoadBlock::Construct(ISimable* isimable)
{
    return new AIGoalStaticRoadBlock(isimable);
}


AIGoal* AIGoalFleePursuit::Construct(ISimable* isimable)
{
    return new AIGoalFleePursuit(isimable);
}


AIGoal* AIGoalHeliPursuit::Construct(ISimable* isimable)
{
    return new AIGoalHeliPursuit(isimable);
}


AIGoal* AIGoalHeliExit::Construct(ISimable* isimable)
{
    return new AIGoalHeliExit(isimable);
}


AIGoal* AIGoalRacer::Construct(ISimable* isimable)
{
    return new AIGoalRacer(isimable);
}


void AIGoalPursuit::Update(float dT)
{
    AIGoal::Update(dT);
}

// Original global factory registration; compiler initializer receives no function credit.
AIGoal::Prototype _AIGoalNone(UCrc32("AIGoalNone"), AIGoalNone::Construct);

// Original global factory registration; compiler initializer receives no function credit.
AIGoal::Prototype _AIGoalTraffic(UCrc32("AIGoalTraffic"), AIGoalTraffic::Construct);

// Original global factory registration; compiler initializer receives no function credit.
AIGoal::Prototype _AIGoalPatrol(UCrc32("AIGoalPatrol"), AIGoalPatrol::Construct);

// Original global factory registration; compiler initializer receives no function credit.
AIGoal::Prototype _AIGoalPursuit(UCrc32("AIGoalPursuit"), AIGoalPursuit::Construct);

// Original global factory registration; compiler initializer receives no function credit.
AIGoal::Prototype _AIGoalStopShort(UCrc32("AIGoalStopShort"), AIGoalStopShort::Construct);

// Original global factory registration; compiler initializer receives no function credit.
AIGoal::Prototype _AIGoalRam(UCrc32("AIGoalRam"), AIGoalRam::Construct);

// Original global factory registration; compiler initializer receives no function credit.
AIGoal::Prototype _AIGoalPit(UCrc32("AIGoalPit"), AIGoalPit::Construct);

// Original global factory registration; compiler initializer receives no function credit.
AIGoal::Prototype _AIGoalPullOver(UCrc32("AIGoalPullOver"), AIGoalPullOver::Construct);

// Original global factory registration; compiler initializer receives no function credit.
AIGoal::Prototype _AIGoalHeadOnRam(UCrc32("AIGoalHeadOnRam"), AIGoalHeadOnRam::Construct);

// Original global factory registration; compiler initializer receives no function credit.
AIGoal::Prototype _AIGoalStaticRoadBlock(UCrc32("AIGoalStaticRoadBlock"), AIGoalStaticRoadBlock::Construct);

// Original global factory registration; compiler initializer receives no function credit.
AIGoal::Prototype _AIGoalFleePursuit(UCrc32("AIGoalFleePursuit"), AIGoalFleePursuit::Construct);

// Original global factory registration; compiler initializer receives no function credit.
AIGoal::Prototype _AIGoalHeliPursuit(UCrc32("AIGoalHeliPursuit"), AIGoalHeliPursuit::Construct);

// Original global factory registration; compiler initializer receives no function credit.
AIGoal::Prototype _AIGoalHeliExit(UCrc32("AIGoalHeliExit"), AIGoalHeliExit::Construct);

// Original global factory registration; compiler initializer receives no function credit.
AIGoal::Prototype _AIGoalRacer(UCrc32("AIGoalRacer"), AIGoalRacer::Construct);

// Explicit original own CPP destructor scopes; deleting wrappers add zero.
AIGoalPursuit::~AIGoalPursuit() {}
AIGoalStaticRoadBlock::~AIGoalStaticRoadBlock() {}

void AIGoalHeliExit::Update(float dT)
{
    ChooseAction(dT);
    if(mCurrentAction) mCurrentAction->Update(dT);
    if(IsCurrentAction(UCrc32("AIActionHeliExit"))&&mCurrentAction->IsFinished()) {
        IVehicleAI* vehicle;
        GetOwner()->PcQueryInterface(&vehicle);
        vehicle->UnSpawn();
    }
}

void AIGoal::AddAction(const char* name)
{
    AIActionParams params(GetOwner());
    AIAction* action=AIAction::CreateInstance(UCrc32(name),&params);
    action->SetActionName(name);
    mActions.push_back(action);
}
