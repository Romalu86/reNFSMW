#pragma once
#include "../SFX_base.hpp"

// Original class/interface declaration subsets. The two recovered static-data
// accessors do not read instance storage. Full PC layouts, other overrides,
// constructors and factory bodies remain pending; do not instantiate these
// incomplete class reconstructions as final engine objects.

class SFXObj_Movies : public CARSFX
{
public:
    SFXObj_Movies();
    virtual ~SFXObj_Movies();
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
    void SetupSFX(CSTATE_Base* state ) 
    {
    }
    void InitSFX() 
    {
    }
    void Destroy() ;
    void UpdateParams(float t ) 
    {
    }
    void ProcessUpdate() 
    {
    }
protected:
    static TypeInfo s_TypeInfo;
};

static_assert(sizeof(SFXObj_Movies) == 0x28, "PC SFXObj_Movies size");
static_assert(__alignof(SFXObj_Movies) == 4, "PC SFXObj_Movies alignment");
