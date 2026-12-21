#pragma once
enum eAemsUpgradeLevel;
#include "../SndBase.hpp"

// Original class/interface declaration subsets. The two recovered static-data
// accessors do not read instance storage. Full PC layouts, other overrides,
// constructors and factory bodies remain pending; do not instantiate these
// incomplete class reconstructions as final engine objects.

class SFXCTL : public SndBase
{
public:
    SFXCTL();
    virtual ~SFXCTL();
    TypeInfo* GetTypeInfo() const ;
    const char* GetTypeName() const ;
    static TypeInfo* GetStaticTypeInfo();
    void InitSFX() ;
    void UpdateParams(float t) ;
protected:
    static TypeInfo s_TypeInfo;
public:
    // Original named declaration subset; complete derived ABI remains open.
    eAemsUpgradeLevel m_UGL;
};

static_assert(sizeof(SFXCTL) == 0x28, "PC SFXCTL base size");


inline void SFXCTL::UpdateParams(float t )
{

}


#pragma inline_depth(0)
inline SFXCTL::~SFXCTL()
{

}
#pragma inline_depth()
