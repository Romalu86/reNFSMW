#pragma once
#include "AIAction.h"
#include "../../libs/support/utility/FastMem.h"
#include <cstddef>
class AIGoal : public UTL::COM::Factory<ISimable*, AIGoal, UCrc32>
{
public:
    static void* operator new(std::size_t size) noexcept { return gFastMem.Alloc(static_cast<unsigned int>(size), 0); }
    static void operator delete(void* memory, std::size_t size) noexcept
    {
        if (memory)
            gFastMem.Free(memory, static_cast<unsigned int>(size), 0);
    }
    virtual ~AIGoal();
    virtual void ChooseAction(float dT);
    virtual void Update(float dT);
    virtual void OnBehaviorChange(const UCrc32& mechanic);
    UCrc32 GetActionName();
    bool IsCurrentAction(UCrc32 name);
protected:
    AIGoal(ISimable* owner);
    ISimable* GetOwner() const;
    void AddAction(const char* name);
    AIAction::List& GetActions() const;
    AIAction* mCurrentAction;
private:
    AIAction::List mActions;
    ISimable* mOwner;
};


inline UCrc32 AIGoal::GetActionName()
{
    return mCurrentAction ? mCurrentAction->GetActionName() : UCrc32(static_cast<const char*>(0));
}


inline bool AIGoal::IsCurrentAction(UCrc32 name)
{
    return mCurrentAction ? name.GetValue() == mCurrentAction->GetActionName().GetValue() : false;
}


inline ISimable* AIGoal::GetOwner() const
{
    return mOwner;
}
