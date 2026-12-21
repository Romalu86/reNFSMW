#include "LuaPostOffice.h"
#include "../Main/Event.h"
#include "../Gameplay/GActivity.h"
#include <algorithm>
#include <LuaStack.h>

LuaPostOffice* LuaPostOffice::fObj;

LuaPostOffice::LuaPostOffice()
{
    EventManager::BindMessagesToLua(mBindingHandlers);
    for (unsigned int i = 0; i < mBindingHandlers.size(); ++i)
        Hermes::Handler::SetIDFilter(mBindingHandlers[i], false);
}

// Native 0061F590..0061F6AD. Re-read the live handler-vector extent after
// each destruction, then release its allocation before clearing subscribers.
LuaPostOffice::~LuaPostOffice()
{
    for (unsigned int index = 0; index < mBindingHandlers.size(); ++index)
        Hermes::Handler::Destroy(mBindingHandlers[index]);
    mBindingHandlers.ReleaseStorage();
    mSubscribers.clear();
}

void LuaPostOffice::Init()
{
    fObj = new ("LuaPostOffice", 0) LuaPostOffice;
}

void LuaPostOffice::Shutdown()
{
    delete fObj;
    fObj = 0;
}

void LuaPostOffice::RouteMessage(LuaMessageDeliveryInfo* deliveryInfo)
{
    UTL::Std::vector<GActivity*, _type_ID_LuaActivityList>& subscribers =
        mSubscribers[deliveryInfo->GetMessageKind()];
    if (subscribers.empty())
        return;
    UTL::Std::vector<GActivity*, _type_ID_LuaActivityList> snapshot;
    snapshot.reserve(subscribers.size());
    for (UTL::Std::vector<GActivity*, _type_ID_LuaActivityList>::iterator iterObj =
             subscribers.begin(); iterObj != subscribers.end(); ++iterObj)
        snapshot.push_back(*iterObj);
    deliveryInfo->SetLuaState(LuaRuntime::Get().GetState());
    for (UTL::Std::vector<GActivity*, _type_ID_LuaActivityList>::iterator iterSnap =
             snapshot.begin(); iterSnap != snapshot.end(); ++iterSnap)
    {
        GActivity* activity = *iterSnap;
        deliveryInfo->SetActivityContext(activity);
        activity->HandleMessage(deliveryInfo);
    }
}

#pragma optimize("s", on)
#pragma inline_depth(1)
void LuaPostOffice::RegisterHandler(unsigned int kind, GActivity* activity)
{
    UTL::Std::vector<GActivity*, _type_ID_LuaActivityList>& subscribers =
        mSubscribers[kind];
    if (std::find(subscribers.begin(), subscribers.end(), activity) == subscribers.end())
        subscribers.push_back(activity);
}
#pragma inline_depth()
#pragma optimize("", on)

void LuaPostOffice::UnregisterHandler(unsigned int kind, GActivity* activity)
{
    UTL::Std::vector<GActivity*, _type_ID_LuaActivityList>& subscribers =
        mSubscribers[kind];
    subscribers.erase(std::remove(subscribers.begin(), subscribers.end(), activity),
                      subscribers.end());
}

void LuaMessageDeliveryInfo::BuildMessageTable()
{
    if (!mLuaTableBuilt)
    {
        if (mBuildTableFunc)
            mBuildTableFunc(mLuaState, mMessageBase);
        else
            LuaStack::PushNil(mLuaState);
        mLuaTableBuilt = true;
    }
}
