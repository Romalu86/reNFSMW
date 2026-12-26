#pragma once
#include "../SFX_base.hpp"

class SFXObj_Ambience : public CARSFX
{
public:
    SFXObj_Ambience();
    virtual ~SFXObj_Ambience();
    TypeInfo* GetTypeInfo() const ;
    const char* GetTypeName() const ;
    static TypeInfo* GetStaticTypeInfo();
    static SndBase* CreateObject(unsigned int allocator);
    int GetController(int index )
    {
        return -1;
    }
    void AttachController(SFXCTL* psfxctl )
    {
    }
    void Destroy() ;
    void UpdateParams(float t) ;
    void ProcessUpdate()
    {
    }
protected:
    static TypeInfo s_TypeInfo;
public:

    void InitSFX();
};

inline SndBase::TypeInfo* SFXObj_Ambience::GetStaticTypeInfo()
{
    return &s_TypeInfo;
}
