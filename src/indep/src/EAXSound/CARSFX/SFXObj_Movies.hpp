#pragma once
#include "../SFX_base.hpp"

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
    void AttachController(SFXCTL* psfxctl )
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
