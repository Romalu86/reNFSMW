#pragma once
#include "SFXCTL_3DObjPos.hpp"

// Original class/interface declaration subsets. The two recovered static-data
// accessors do not read instance storage. Full PC layouts, other overrides,
// constructors and factory bodies remain pending; do not instantiate these
// incomplete class reconstructions as final engine objects.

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

static_assert(sizeof(SFXCTL_3DCarPos) == 0x5c, "PC SFXCTL_3DCarPos size");
static_assert(__alignof(SFXCTL_3DCarPos) == 4, "PC SFXCTL_3DCarPos alignment");
