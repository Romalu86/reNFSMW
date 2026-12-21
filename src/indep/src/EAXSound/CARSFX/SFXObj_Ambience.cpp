#include "../EAXSound.hpp"
#include "../carsfx/SFXObj_Ambience.hpp"

// PC TypeInfo 0x8efbbc; all four original fields traced.
SndBase::TypeInfo SFXObj_Ambience::s_TypeInfo = {static_cast<int>(0x20u), const_cast<char*>("SFXObj_Ambience"), &SndBase::s_TypeInfo, &SFXObj_Ambience::CreateObject};


SndBase::TypeInfo* SFXObj_Ambience::GetTypeInfo() const
{
    return &s_TypeInfo;
}


const char* SFXObj_Ambience::GetTypeName() const
{
    return s_TypeInfo.typeName;
}


void SFXObj_Ambience::Destroy()
{

}


void SFXObj_Ambience::UpdateParams(float t )
{

}


void SFXObj_Ambience::InitSFX()
{
    SndBase::InitSFX();
    g_pEAXSound->SetSFXBaseObject(this, static_cast<eMAINMAPSTATES>(0), 2, 0);
}


SFXObj_Ambience::~SFXObj_Ambience()
{

}


SFXObj_Ambience::SFXObj_Ambience()
{

}


SndBase* SFXObj_Ambience::CreateObject(unsigned int allocator)
{
    if (allocator == 0)
        return new (s_TypeInfo.typeName, false) SFXObj_Ambience;
    return new (s_TypeInfo.typeName, true) SFXObj_Ambience;
}
