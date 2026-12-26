#include "../../Main/Event.h"
#include "../../Gameplay/GRaceStatus.h"
#include "../../Gameplay/GManager.h"
#include "../../frontend/database/FEDatabase.hpp"
#include "../../frontend/careers/UnlockSystem.hpp"
namespace Attrib { class Vault; }
class LoggingAttribAllocator;
struct AttribVaultPackEntry;
struct AttribVaultPackImage;
struct GObjectBlock;
class GVault
{
    friend class GRaceParameters;
public:
    GVault(AttribVaultPackEntry* entry, const char* name);
    ~GVault();
    void LoadResident(AttribVaultPackImage* image);
    void PreloadTransient(AttribVaultPackImage* image, int pool);
    void LoadSyncTransient();
    void LoadAsyncTransient();
    void Unload();
    void CreateGameplayObjects();
    void DestroyGameplayObjects();
    unsigned int InitTransient(unsigned char* binData, unsigned char* vaultData);
    const char* GetName() const;
    Attrib::Vault* GetAttribVault() const { return mVault; }
    GObjectBlock* GetObjectBlock() const;
    unsigned int GetObjectCount() const;
    unsigned int GetFootprint() const { return mGameObjSize + mAttribObjSize + mBinSize; }
    unsigned int GetDataOffset() const;
    unsigned int GetDataSize() const;
    unsigned int GetLoadDataOffset() const;
    unsigned int GetLoadDataSize() const;
    bool IsLoaded() const;
    bool IsResident() const;
    bool IsTransient() const;
    bool IsRaceBin() const;
    void SetRaceBin();
private:
    Attrib::Vault* mVault;
    const char* mVaultName;
    unsigned int mFlags;
    unsigned char* mBinResidentData;
    unsigned int mBinOffset, mBinSize, mVltOffset, mVltSize;
    LoggingAttribAllocator* mAttribAllocator;
    unsigned int mAttribObjSize, mAttribAllocChecksum;
    unsigned char* mAttribTransientData;
    unsigned int mGameObjSize, mGameObjCount;
    GObjectBlock* mGameObjBlock;
    unsigned char* mGameObjData;
};
class EAwardUpgrade : public Event
{
public:

    struct StaticData : public Event::StaticData
    {
        unsigned int fUpgradeKey;
    };
    EAwardUpgrade(unsigned int pUpgradeKey);
    virtual ~EAwardUpgrade();
    virtual const char* GetEventName() const;
private:
    unsigned int fUpgradeKey;
};
extern "C" {
#include <lua.h>
}
#include "../../Main/Event.h"

class WTrigger;
struct HSIMABLE__;
struct HMODEL__;
class GRuntimeInstance;
class IPlayer;
class GRacerInfo;
class GMarker;
class GMilestone;
namespace CARP { struct Trigger; struct CollisionObject; }
namespace Physics { struct Tunings; }
namespace UTL { namespace COM { class IUnknown; } }

class EEnterBin : public Event
{
public:

    struct StaticData : public Event::StaticData
    {
        int fBinIndex;
    };
    EEnterBin(int pBinIndex);
    virtual ~EEnterBin();
    virtual const char* GetEventName() const;
private:
    int fBinIndex;
};

#pragma optimize("w", on)
EEnterBin::~EEnterBin()
{
}
#pragma optimize("", on)

const char* EEnterBin::GetEventName() const
{
    return "EEnterBin";
}

void EEnterBin_ResolveEvent_Callback(void* staticData , const UGroup* context )
{
}

void EEnterBin_MakeEvent_Callback(const void* staticData)
{
    const EEnterBin::StaticData* data = static_cast<const EEnterBin::StaticData*>(staticData);
    new (static_cast<int>(sizeof(EEnterBin))) EEnterBin(data->fBinIndex);
}

int EEnterBin_MakeEvent_LuaBinding(lua_State* luaState)
{
    if (lua_gettop(luaState) == 1)
    {
        new (static_cast<int>(sizeof(EEnterBin))) EEnterBin(static_cast<int>(lua_tonumber(luaState, 1)));
    }
    return 0;
}

EEnterBin::EEnterBin(int pBinIndex)
    : Event(16), fBinIndex(pBinIndex)
{
    for (unsigned int bin=static_cast<unsigned int>(FEDatabase->GetCareerSettings()->CurrentBin)-1u;bin>=static_cast<unsigned int>(fBinIndex);--bin)
    {
        FEDatabase->GetCareerSettings()->CurrentBin=static_cast<unsigned char>(bin);
        GManager::Get().EnableBinMilestones(bin);
        GManager::Get().EnableBinSpeedTraps(bin);
        if (!GManager::Get().GetInGameplay())
            if (GRaceBin* raceBin=GRaceDatabase::Get().GetBinNumber(bin))
            {
                if (raceBin->GetChildVault() && !raceBin->GetChildVault()->IsLoaded())
                    raceBin->GetChildVault()->LoadSyncTransient();
                for (int entity=0;entity<57;++entity)
                    UnlockSystem::ClearNewUnlock(static_cast<eUnlockableEntity>(entity),UNLOCK_QUICK_RACE|UNLOCK_CAREER_MODE);
                for (unsigned int unlock=0;unlock<raceBin->GetBaselineUnlockCount();++unlock)
                    if (unsigned int key=raceBin->GetBaselineUnlock(unlock)) new EAwardUpgrade(key);
            }
    }
    if (GRaceStatus::Exists()) GRaceStatus::Get().RefreshBinWhileInGame();
}
