#include "../Identifiers/Attributes.hpp"
#include "DebugVehicleSelection.h"
#include "../generated/attribsys/classes/pvehicle.h"
#include "../../libs/support/utility/UCrc.h"
#include "../interfaces/simentities/IPlayer.h"
#include "../interfaces/simables/ISimable.h"
#include "../Physics/PVehicle.h"

void bRefreshTweaker();

DebugVehicleSelection* DebugVehicleSelection::mThis = 0;
bool DebugVehicleSelection::mOnOff = false;
bool ChangePlayerVehicle = false;

void DebugVehicleSelection::Init()
{
    if (!mThis)
        mThis = new ("DebugVehicleSelection", 0) DebugVehicleSelection;
}

DebugVehicleSelection::DebugVehicleSelection()
    : UTL::COM::Object(1), IVehicleCache(this), mSelectionIndex(0),
      mCollisionObject(""), mCollisionSurface("")
{
    mSelectionList.reserve(32);
    InitSelectionList();
    mOnOff = true;
}

DebugVehicleSelection::~DebugVehicleSelection()
{
    mSelectionList.ReleaseStorage();
    mOnOff=false;
}

#pragma inline_depth(0)
bool DebugVehicleSelection::SwitchPlayerVehicle(const char* attribname)
{
    IPlayer* player=IPlayer::First(PLAYER_LOCAL);
    if (!player) return false;
    ISimable* previous=player->GetSimable();
    if (!previous) return false;
    UMath::Matrix4 transform;
    previous->GetTransform(transform);
    const unsigned int key=Attrib::StringToKey(attribname);
    const UMath::Vector3 initialVector={transform.v2.x,transform.v2.y,transform.v2.z};
    const UMath::Vector3 initialPosition={transform.v3.x,transform.v3.y,transform.v3.z};
    VehicleParams params(this,DRIVER_HUMAN,key,initialVector,initialPosition,2u,0,0);
    ISimable* replacement=ISimable::CreateInstance(UCrc32("PVehicle"),params);
    if (!replacement) return false;
    replacement->Attach(IPlayer::First(PLAYER_LOCAL));
    previous->Kill();
    return true;
}
#pragma inline_depth()

void DebugVehicleSelection::DeInit()
{
    if (mThis)
    {
        delete mThis;
        mThis = 0;
    }
}

void DebugVehicleSelection::ReportCollision(const char* objectname,
                                           const char* surfacename)
{
    mCollisionObject = objectname ? objectname : "";
    mCollisionSurface = surfacename ? surfacename : "";
}

void DebugVehicleSelection::Service()
{
    if (ChangePlayerVehicle)
    {
        mSelectionIndex = (mSelectionIndex + 1) %
            static_cast<unsigned int>(mSelectionList.size());
        SwitchPlayerVehicle(mSelectionList[mSelectionIndex]);
        ChangePlayerVehicle = false;
        bRefreshTweaker();
    }
}

#pragma inline_depth(0)
void DebugVehicleSelection::InitSelectionList()
{
    const Attrib::Class* aclass =
        Attrib::Database::Get()->GetClass(Attrib::Gen::pvehicle::ClassKey());
    unsigned int key = aclass->GetFirstCollection();
    mSelectionList.reserve(aclass->GetNumCollections());
    while (key)
    {
        Attrib::Gen::pvehicle atr(key, 0, 0);
        if (atr.MODEL().GetHash32() != UCrc32::kNull.GetValue())
        {
            unsigned int collectionKey = atr.GetParent();
            if (collectionKey == WORLD_ATTRIBUTE_KEY_RACERS)
            {
                const char* vehicleName = atr.CollectionName();
                mSelectionList.push_back(vehicleName);
            }
        }
        key = aclass->GetNextCollection(key);
    }
}
#pragma inline_depth()
