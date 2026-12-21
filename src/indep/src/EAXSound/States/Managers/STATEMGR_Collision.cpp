#include "AudioStateManagerTypes.hpp"
#include "STATEMGR_Base.hpp"
#include "../STATE_Collision.hpp"

// Original class declaration in its proven consuming translation unit.
// The shared declaration is in AudioStateManagerTypes.hpp.


CSTATEMGR_Collision::CSTATEMGR_Collision()
{

}


CSTATEMGR_Collision::~CSTATEMGR_Collision()
{

}


void CSTATEMGR_Collision::EnterWorld(eSndGameMode mode)
{
    for (int n=0; n<10; ++n)
    {
        CSTATE_Base* state=CreateState(0,1);
        state->Setup(1);
    }
    CSTATEMGR_Base::EnterWorld(mode);
}

// PC 004D9950; R24 independent native audit in evidence.
void CSTATEMGR_Collision::UpdateParams(float t)
{
    CSTATEMGR_Base::UpdateParams(t);
}

// PC 004D9960; R24 independent native audit in evidence.
int GetCollisionPriority(Sound::CollisionEvent* collision)
{
    if (collision->IsDescribed(0x400u)) return 10;
    if (collision->IsDescribed(1u)) {
        if (collision->GetDescription() & 0xCu) return static_cast<float>(collision->GetIntensity()) > 100.0f ? 9 : 8;
        if (collision->IsDescribed(2u) && !(static_cast<float>(collision->GetIntensity()) > 100.0f)) return 6;
        return 7;
    }
    if (collision->IsDescribed(0x10u)) {
        if (collision->GetDescription() & 0xCu) return static_cast<float>(collision->GetIntensity()) > 100.0f ? 6 : 5;
        if (collision->IsDescribed(2u) && static_cast<float>(collision->GetIntensity()) > 100.0f) return 5;
        return 4;
    }
    if (collision->IsDescribed(2u) && collision->IsDescribed(4u) && static_cast<float>(collision->GetIntensity()) > 100.0f) return 4;
    return 3;
}

// PC 004D9A30; R24 independent native audit in evidence.
#pragma optimize("y", off)
CSTATE_Base* CSTATEMGR_Collision::GetFreeState(void* ObjectPtr)
{
    Sound::CollisionEvent* pCollision = static_cast<Sound::CollisionEvent*>(ObjectPtr);
    CSTATE_Base* nativeHead = m_pHeadStateObj;
    if (nativeHead && pCollision->IsDescribed(2u)) {
        for (CSTATE_Collision* curcollision = static_cast<CSTATE_Collision*>(nativeHead); curcollision;
             curcollision = static_cast<CSTATE_Collision*>(curcollision->m_pNextState)) {
            if (!curcollision->IsAttached()) continue;
            Sound::CollisionEvent* nativeCurrentCollision = curcollision->m_pCollisionEvent;
            if (nativeCurrentCollision->GetAge() > 0.25f || !nativeCurrentCollision->IsDescribed(2u) || nativeCurrentCollision->IsDescribed(0x200u)) continue;
            if (static_cast<float>(pCollision->GetIntensity()) > 70.0f && static_cast<float>(nativeCurrentCollision->GetIntensity()) < 70.0f) continue;
            if ((pCollision->GetActor() == nativeCurrentCollision->GetActor() && pCollision->GetActee() == nativeCurrentCollision->GetActee()) ||
                (pCollision->GetActor() == nativeCurrentCollision->GetActee() && pCollision->GetActee() == nativeCurrentCollision->GetActor())) return 0;
        }
    }
    CSTATE_Base* CurReturn = nativeHead;
    while (CurReturn) {
        if (!CurReturn->IsAttached()) return CurReturn;
        CurReturn = CurReturn->m_pNextState;
    }
    int curpriority = GetCollisionPriority(pCollision);
    CSTATE_Collision* smallestFound = 0;
    int smalledpriority = 11;
    for (CSTATE_Collision* curcollision = static_cast<CSTATE_Collision*>(nativeHead); curcollision;
         curcollision = static_cast<CSTATE_Collision*>(curcollision->m_pNextState)) {
        if (curcollision->IsAttached()) {
            int newpriority = GetCollisionPriority(curcollision->m_pCollisionEvent);
            if (smalledpriority > newpriority) {
                smallestFound = curcollision;
                smalledpriority = newpriority;
            }
        }
    }
    if (curpriority > smalledpriority) {
        smallestFound->Detach();
        return smallestFound;
    }
    return 0;
}
#pragma optimize("", on)
