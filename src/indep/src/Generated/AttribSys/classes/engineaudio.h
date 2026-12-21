#pragma once
#include "attribsys.h"
#include "../../../../libs/support/utility/UMath.h"

// Original enum values; declaration-owner placement remains pending.
enum eENGINE_GROUP
{
    eENGINE_V4 = 0,
    eENGINE_V6 = 1,
    eENGINE_V8 = 2
};

namespace Attrib { namespace Gen {

class engineaudio : public Instance {
public:
    // PC storage: names and types come from PS2 declarations except the
    // explicitly provisional Ginsu negative-acceleration RPM member. Its float
    // storage and position are established by the PC mixer consumers.
    struct _LayoutStruct
    {
        StringKey Filename_GinsuDecel;
        StringKey BankName_mainRAM;
        StringKey Filename_GinsuAccel;
        RefSpec acceltrans;
        const char* CollectionName;
        eENGINE_GROUP EngType;
        unsigned int DECEL_AEMSVol;
        float DECEL_GINSUMix_S_RPM;
        unsigned int GINSU_Decel_MaxRPM;
        float GINSU_DECEL_FADE_IN;
        float Priority;
        float GINSU_DECEL_FADE_OUT;
        unsigned int GinsuDecelVol;
        unsigned int GINSU_Decel_MinRPM;
        float DecelDeltaRPMThreshold;
        float AEMSMix_S_RPM;
        float GinsuNegativeAccelerationMixRpm;
        float AEMSMix_L_RPM;
        unsigned int GINSUAccelVol;
        float AccelDeltaRPMThreshold;
        float GINSUMix_S_RPM;
        float DECEL_GINSUMix_L_RPM;
        unsigned int AEMSVol;
        float DECEL_AEMSMix_L_RPM;
        float DECEL_AEMSMix_S_RPM;
        float GINSUMix_L_RPM;
        unsigned int CarID;
        float MinRPM;
        float MaxRPM;
        unsigned short Master_Vol;
        bool MaybeV8;
        bool Tranny;
    };
    float& AccelDeltaRPMThreshold() const;
    float& AEMSMix_S_RPM() const;
    float& DECEL_AEMSMix_L_RPM() const;
    float& DECEL_AEMSMix_S_RPM() const;
    float& DECEL_GINSUMix_L_RPM() const;
    float& DECEL_GINSUMix_S_RPM() const;
    float& DecelDeltaRPMThreshold() const;
    float& GinsuNegativeAccelerationMixRpm() const;
    unsigned int& GINSU_Decel_MaxRPM() const;
    unsigned int& GINSU_Decel_MinRPM() const;
    unsigned int& GINSUAccelVol() const;
    unsigned int& GinsuDecelVol() const;
    float& GINSUMix_L_RPM() const;
    float& GINSUMix_S_RPM() const;
    unsigned short& Master_Vol() const;
    float& MaxRPM() const;
    float& MinRPM() const;
    unsigned int& CarID() const;
    const char*& CollectionName() const;
    bool& Tranny() const;
    // PC 004AB400.
    static unsigned int ClassKey() { return 0x50EAB0E6u; }
    // PC 004B89A0.
    void ChangeWithDefault(unsigned int key) { Instance::Change(FindCollectionWithDefault(ClassKey(), key)); }
    // PC 004AB3F0.
    void Change(const Collection *collection) { Instance::Change(collection); }
    // PC 004D2470; original own-header definition scope retained.
    StringKey& BankName_auxRAM(unsigned int index) const
    {
        StringKey* value = static_cast<StringKey*>(GetAttributePointer(0x04935EABu, index));
        if (!value)
            value = static_cast<StringKey*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    // PC 004AB4C0; original own-header definition scope retained.
    float& Ginsu_ACL_Neg_S_RPM() const
    {
        float* value = static_cast<float*>(GetAttributePointer(0x38AFE02Eu, 0));
        if (!value)
            value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    // PC 004AB520; original own-header definition scope retained.
    unsigned int& GINSU_LowPassCutoff() const
    {
        unsigned int* value = static_cast<unsigned int*>(GetAttributePointer(0xE3836473u, 0));
        if (!value)
            value = static_cast<unsigned int*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    // PC 004AB5B0; original own-header definition scope retained.
    UMath::Matrix4& PhysicsRPM_Map() const
    {
        UMath::Matrix4* value = static_cast<UMath::Matrix4*>(GetAttributePointer(0x07E3C833u, 0));
        if (!value)
            value = static_cast<UMath::Matrix4*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    // PC 004D2510; original own-header definition scope retained.
    StringKey& SweetBank(unsigned int index) const
    {
        StringKey* value = static_cast<StringKey*>(GetAttributePointer(0xEE501C6Au, index));
        if (!value)
            value = static_cast<StringKey*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    // PC 004D25A0; original own-header definition scope retained.
    int& Vol_ShiftSweets() const
    {
        int* value = static_cast<int*>(GetAttributePointer(0x34BECA33u, 0));
        if (!value)
            value = static_cast<int*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    // PC 004D25C0; original own-header definition scope retained.
    int& Vol_Sputters() const
    {
        int* value = static_cast<int*>(GetAttributePointer(0xC1EDDD78u, 0));
        if (!value)
            value = static_cast<int*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    // PC 004AB370; original explicit collection constructor.
    engineaudio(const Collection* collection, unsigned int msgPort, UTL::COM::IUnknown* owner) : Instance(collection, msgPort, owner)
    {
        if (!mLayoutPtr)
            mLayoutPtr = DefaultDataArea(168);
    }

    // PC 004D23F0; original explicit ref constructor.
    engineaudio(const RefSpec& reference, unsigned int msgPort, UTL::COM::IUnknown* owner) : Instance(reference, msgPort, owner)
    {
        if (!mLayoutPtr)
            mLayoutPtr = DefaultDataArea(168);
    }

    // PC 004E4F20; original explicit key constructor.
    engineaudio(unsigned int collectionKey, unsigned int msgPort, UTL::COM::IUnknown* owner) : Instance(FindCollection(ClassKey(), collectionKey), msgPort, owner)
    {
        if (!mLayoutPtr)
            mLayoutPtr = DefaultDataArea(168);
    }

    // PC 004AB3E0; explicit original destructor calls the Instance base destructor.
    ~engineaudio() {}

    // PC 004D2530.
    unsigned int Num_SweetBank() const { return Get(0xEE501C6Au).GetLength(); }

    // PC 004D2460: named layout field +0x30.
    RefSpec& acceltrans() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->acceltrans; }

    // PC 004AB420: named layout field +0x70.
    float& AEMSMix_L_RPM() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->AEMSMix_L_RPM; }

    // PC 004AB440: named layout field +0x84.
    unsigned int& AEMSVol() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->AEMSVol; }

    // PC 004D2490: named layout field +0x10.
    StringKey& BankName_mainRAM() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->BankName_mainRAM; }

    // PC 004AB470: named layout field +0x44.
    unsigned int& DECEL_AEMSVol() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->DECEL_AEMSVol; }

    // PC 004D24C0: named layout field +0x40.
    eENGINE_GROUP& EngType() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->EngType; }

    // PC 004D24D0: named layout field +0x20.
    StringKey& Filename_GinsuAccel() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->Filename_GinsuAccel; }

    // PC 004D24E0: named layout field +0x0.
    StringKey& Filename_GinsuDecel() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->Filename_GinsuDecel; }

    // PC 004AB4E0: named layout field +0x50.
    float& GINSU_DECEL_FADE_IN() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->GINSU_DECEL_FADE_IN; }

    // PC 004AB4F0: named layout field +0x58.
    float& GINSU_DECEL_FADE_OUT() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->GINSU_DECEL_FADE_OUT; }

    // PC 004D24F0: named layout field +0xA2.
    bool& MaybeV8() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->MaybeV8; }

    // PC 004D2500: named layout field +0x54.
    float& Priority() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->Priority; }

};

} }

// PC layout address 0x78; original typed getter.
inline float& Attrib::Gen::engineaudio::AccelDeltaRPMThreshold() const
{
    return static_cast<_LayoutStruct*>(mLayoutPtr)->AccelDeltaRPMThreshold;
}

// PC layout address 0x68; original typed getter.
inline float& Attrib::Gen::engineaudio::AEMSMix_S_RPM() const
{
    return static_cast<_LayoutStruct*>(mLayoutPtr)->AEMSMix_S_RPM;
}

// PC layout address 0x88; original typed getter.
inline float& Attrib::Gen::engineaudio::DECEL_AEMSMix_L_RPM() const
{
    return static_cast<_LayoutStruct*>(mLayoutPtr)->DECEL_AEMSMix_L_RPM;
}

// PC layout address 0x8c; original typed getter.
inline float& Attrib::Gen::engineaudio::DECEL_AEMSMix_S_RPM() const
{
    return static_cast<_LayoutStruct*>(mLayoutPtr)->DECEL_AEMSMix_S_RPM;
}

// PC layout address 0x80; original typed getter.
inline float& Attrib::Gen::engineaudio::DECEL_GINSUMix_L_RPM() const
{
    return static_cast<_LayoutStruct*>(mLayoutPtr)->DECEL_GINSUMix_L_RPM;
}

// PC layout address 0x48; original typed getter.
inline float& Attrib::Gen::engineaudio::DECEL_GINSUMix_S_RPM() const
{
    return static_cast<_LayoutStruct*>(mLayoutPtr)->DECEL_GINSUMix_S_RPM;
}

// PC layout address 0x64; original typed getter.
inline float& Attrib::Gen::engineaudio::DecelDeltaRPMThreshold() const
{
    return static_cast<_LayoutStruct*>(mLayoutPtr)->DecelDeltaRPMThreshold;
}

// PC layout address 0x6c; original typed getter spelling remains provisional.
inline float& Attrib::Gen::engineaudio::GinsuNegativeAccelerationMixRpm() const
{
    return static_cast<_LayoutStruct*>(mLayoutPtr)->GinsuNegativeAccelerationMixRpm;
}

// PC layout address 0x4c; original typed getter.
inline unsigned int& Attrib::Gen::engineaudio::GINSU_Decel_MaxRPM() const
{
    return static_cast<_LayoutStruct*>(mLayoutPtr)->GINSU_Decel_MaxRPM;
}

// PC layout address 0x60; original typed getter.
inline unsigned int& Attrib::Gen::engineaudio::GINSU_Decel_MinRPM() const
{
    return static_cast<_LayoutStruct*>(mLayoutPtr)->GINSU_Decel_MinRPM;
}

// PC layout address 0x74; original typed getter.
inline unsigned int& Attrib::Gen::engineaudio::GINSUAccelVol() const
{
    return static_cast<_LayoutStruct*>(mLayoutPtr)->GINSUAccelVol;
}

// PC layout address 0x5c; original typed getter.
inline unsigned int& Attrib::Gen::engineaudio::GinsuDecelVol() const
{
    return static_cast<_LayoutStruct*>(mLayoutPtr)->GinsuDecelVol;
}

// PC layout address 0x90; original typed getter.
inline float& Attrib::Gen::engineaudio::GINSUMix_L_RPM() const
{
    return static_cast<_LayoutStruct*>(mLayoutPtr)->GINSUMix_L_RPM;
}

// PC layout address 0x7c; original typed getter.
inline float& Attrib::Gen::engineaudio::GINSUMix_S_RPM() const
{
    return static_cast<_LayoutStruct*>(mLayoutPtr)->GINSUMix_S_RPM;
}

// PC layout address 0xa0; original typed getter.
inline unsigned short& Attrib::Gen::engineaudio::Master_Vol() const
{
    return static_cast<_LayoutStruct*>(mLayoutPtr)->Master_Vol;
}

// PC layout address 0x9c; original typed getter.
inline float& Attrib::Gen::engineaudio::MaxRPM() const
{
    return static_cast<_LayoutStruct*>(mLayoutPtr)->MaxRPM;
}

// PC layout address 0x98; original typed getter.
inline float& Attrib::Gen::engineaudio::MinRPM() const
{
    return static_cast<_LayoutStruct*>(mLayoutPtr)->MinRPM;
}

// PC layout address 0x94; original typed getter.
inline unsigned int& Attrib::Gen::engineaudio::CarID() const
{
    return static_cast<_LayoutStruct*>(mLayoutPtr)->CarID;
}

// PC layout address 0x3c; original typed getter.
inline const char*& Attrib::Gen::engineaudio::CollectionName() const
{
    return static_cast<_LayoutStruct*>(mLayoutPtr)->CollectionName;
}

// PC layout address 0xa3; original typed getter.
inline bool& Attrib::Gen::engineaudio::Tranny() const
{
    return static_cast<_LayoutStruct*>(mLayoutPtr)->Tranny;
}

#if defined(_M_IX86) || defined(__i386__)
static_assert(offsetof(Attrib::Gen::engineaudio::_LayoutStruct, GinsuNegativeAccelerationMixRpm) == 0x6C, "engineaudio negative acceleration RPM offset");
static_assert(offsetof(Attrib::Gen::engineaudio::_LayoutStruct, AEMSMix_L_RPM) == 0x70, "engineaudio AEMS RPM offset");
static_assert(offsetof(Attrib::Gen::engineaudio::_LayoutStruct, AEMSVol) == 0x84, "engineaudio AEMS volume offset");
static_assert(offsetof(Attrib::Gen::engineaudio::_LayoutStruct, Master_Vol) == 0xA0, "engineaudio master volume offset");
static_assert(offsetof(Attrib::Gen::engineaudio::_LayoutStruct, MaybeV8) == 0xA2, "engineaudio engine flag offset");
static_assert(offsetof(Attrib::Gen::engineaudio::_LayoutStruct, Tranny) == 0xA3, "engineaudio transmission flag offset");
#endif
#if defined(_MSC_VER) && defined(_M_IX86)
static_assert(sizeof(Attrib::Gen::engineaudio::_LayoutStruct) == 168, "engineaudio native layout size");
#endif
