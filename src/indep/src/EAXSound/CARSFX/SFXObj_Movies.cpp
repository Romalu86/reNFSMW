#include "../../Identifiers/Sound.hpp"
#include "SFXObj_Movies.hpp"

SndBase::TypeInfo SFXObj_Movies::s_TypeInfo = {static_cast<int>(AUDIO_EFFECT_KEY_MOVIES), const_cast<char*>("SFXObj_Movies"), &SndBase::s_TypeInfo, &SFXObj_Movies::CreateObject};

SndBase::TypeInfo* SFXObj_Movies::GetTypeInfo() const
{
    return &s_TypeInfo;
}

const char* SFXObj_Movies::GetTypeName() const
{
    return s_TypeInfo.typeName;
}

void SFXObj_Movies::Destroy()
{

}

SndBase* SFXObj_Movies::CreateObject(unsigned int allocator)
{
    if (allocator == 0)
        return new (s_TypeInfo.typeName, false) SFXObj_Movies;
    return new (s_TypeInfo.typeName, true) SFXObj_Movies;
}

SFXObj_Movies::SFXObj_Movies()
{

}

SFXObj_Movies::~SFXObj_Movies()
{

}
