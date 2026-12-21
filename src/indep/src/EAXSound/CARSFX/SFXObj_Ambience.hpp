#pragma once
#include "../SFX_base.hpp"

// Original class/interface declaration subsets. The two recovered static-data
// accessors do not read instance storage. Full PC layouts, other overrides,
// constructors and factory bodies remain pending; do not instantiate these
// incomplete class reconstructions as final engine objects.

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
    void AttachController(SFXCTL* control ) 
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
    // Original named declaration subset; complete derived ABI remains open.
    void InitSFX();
};


inline SndBase::TypeInfo* SFXObj_Ambience::GetStaticTypeInfo()
{
    return &s_TypeInfo;
}

static_assert(sizeof(SFXObj_Ambience) == 0x28, "PC SFXObj_Ambience size");
static_assert(__alignof(SFXObj_Ambience) == 4, "PC SFXObj_Ambience alignment");
