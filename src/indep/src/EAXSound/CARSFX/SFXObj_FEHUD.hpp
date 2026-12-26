#pragma once
#include "../SFX_base.hpp"

class SFXObj_FEHUD : public CARSFX
{
public:
    SFXObj_FEHUD();
    virtual ~SFXObj_FEHUD();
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
protected:
    static TypeInfo s_TypeInfo;
public:

    void UpdateMixerOutputs();
public:

    void InitSFX();
};

inline SndBase::TypeInfo* SFXObj_FEHUD::GetStaticTypeInfo()
{
    return &s_TypeInfo;
}
