#pragma once
enum eAemsUpgradeLevel;
#include "../SndBase.hpp"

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

    eAemsUpgradeLevel m_UGL;
};

inline void SFXCTL::UpdateParams(float t )
{

}

#pragma inline_depth(0)
inline SFXCTL::~SFXCTL()
{

}
#pragma inline_depth()
