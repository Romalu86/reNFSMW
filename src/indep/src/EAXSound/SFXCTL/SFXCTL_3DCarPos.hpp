#pragma once
#include "SFXCTL_3DObjPos.hpp"

class SFXCTL_3DCarPos : public SFXCTL_3DObjPos
{
public:
    SFXCTL_3DCarPos();
    virtual ~SFXCTL_3DCarPos();
    TypeInfo* GetTypeInfo() const ;
    const char* GetTypeName() const ;
    static TypeInfo* GetStaticTypeInfo();
    static SndBase* CreateObject(unsigned int allocator);
protected:
    static TypeInfo s_TypeInfo;
};

inline SndBase::TypeInfo* SFXCTL_3DCarPos::GetStaticTypeInfo()
{
    return &s_TypeInfo;
}
