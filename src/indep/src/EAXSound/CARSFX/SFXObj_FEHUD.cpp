#include <cstring>
#include "../EAXSound.hpp"
extern int GameFlowSndState[15];
#include "../../../bware/inc/bware.hpp"
#include "../carsfx/SFXObj_FEHUD.hpp"

// PC TypeInfo 0x8efbfc; all four original fields traced.
SndBase::TypeInfo SFXObj_FEHUD::s_TypeInfo = {static_cast<int>(0x70u), const_cast<char*>("SFXObj_FEHUD"), &SndBase::s_TypeInfo, &SFXObj_FEHUD::CreateObject};


SndBase::TypeInfo* SFXObj_FEHUD::GetTypeInfo() const
{
    return &s_TypeInfo;
}


const char* SFXObj_FEHUD::GetTypeName() const
{
    return s_TypeInfo.typeName;
}


void SFXObj_FEHUD::Destroy()
{

}


void SFXObj_FEHUD::UpdateMixerOutputs()
{
    std::memset(GetOutputBlockPtr(), 0, 60);
    std::memcpy(GetOutputBlockPtr(), GameFlowSndState, 60);
}


void SFXObj_FEHUD::InitSFX()
{
    SndBase::InitSFX();
    g_pEAXSound->SetSFXBaseObject(this, static_cast<eMAINMAPSTATES>(0), 7, 0);
}


SFXObj_FEHUD::~SFXObj_FEHUD()
{
    g_pEAXSound->SetSFXBaseObject(0, eMM_MAIN, 7, 0);
}


SFXObj_FEHUD::SFXObj_FEHUD()
{

}


SndBase* SFXObj_FEHUD::CreateObject(unsigned int allocator)
{
    if (allocator == 0)
        return new (s_TypeInfo.typeName, false) SFXObj_FEHUD;
    return new (s_TypeInfo.typeName, true) SFXObj_FEHUD;
}
