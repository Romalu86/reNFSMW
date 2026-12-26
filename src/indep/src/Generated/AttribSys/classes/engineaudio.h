#pragma once
#include "../../../Identifiers/Attributes.hpp"
#include "attribsys.h"
#include "../../../../libs/support/utility/UMath.h"

enum eENGINE_GROUP
{
    eENGINE_V4 = 0,
    eENGINE_V6 = 1,
    eENGINE_V8 = 2
};

namespace Attrib { namespace Gen {

class engineaudio : public Instance {
public:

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

    static unsigned int ClassKey() { return ATTR_CLASS_ENGINE_AUDIO; }

    void ChangeWithDefault(unsigned int collectionkey) { Instance::Change(FindCollectionWithDefault(ClassKey(), collectionkey)); }

    void Change(const Collection *collection) { Instance::Change(collection); }

    StringKey& BankName_auxRAM(unsigned int index) const
    {
        StringKey* value = static_cast<StringKey*>(GetAttributePointer(ATTR_KEY_BANK_NAME_AUX_RAM, index));
        if (!value)
            value = static_cast<StringKey*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    float& Ginsu_ACL_Neg_S_RPM() const
    {
        float* value = static_cast<float*>(GetAttributePointer(ATTR_KEY_GINSU_ACL_NEG_SRPM, 0));
        if (!value)
            value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    unsigned int& GINSU_LowPassCutoff() const
    {
        unsigned int* value = static_cast<unsigned int*>(GetAttributePointer(ATTR_KEY_GINSU_LOW_PASS_CUTOFF, 0));
        if (!value)
            value = static_cast<unsigned int*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    UMath::Matrix4& PhysicsRPM_Map() const
    {
        UMath::Matrix4* value = static_cast<UMath::Matrix4*>(GetAttributePointer(ATTR_KEY_PHYSICS_RPM_MAP, 0));
        if (!value)
            value = static_cast<UMath::Matrix4*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    StringKey& SweetBank(unsigned int index) const
    {
        StringKey* value = static_cast<StringKey*>(GetAttributePointer(ATTR_KEY_SWEET_BANK, index));
        if (!value)
            value = static_cast<StringKey*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    int& Vol_ShiftSweets() const
    {
        int* value = static_cast<int*>(GetAttributePointer(ATTR_KEY_VOL_SHIFT_SWEETS, 0));
        if (!value)
            value = static_cast<int*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    int& Vol_Sputters() const
    {
        int* value = static_cast<int*>(GetAttributePointer(ATTR_KEY_VOL_SPUTTERS, 0));
        if (!value)
            value = static_cast<int*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    engineaudio(const Collection* collection, unsigned int msgPort, UTL::COM::IUnknown* owner) : Instance(collection, msgPort, owner)
    {
        if (!mLayoutPtr)
            mLayoutPtr = DefaultDataArea(168);
    }

    engineaudio(const RefSpec& reference, unsigned int msgPort, UTL::COM::IUnknown* owner) : Instance(reference, msgPort, owner)
    {
        if (!mLayoutPtr)
            mLayoutPtr = DefaultDataArea(168);
    }

    engineaudio(unsigned int collectionKey, unsigned int msgPort, UTL::COM::IUnknown* owner) : Instance(FindCollection(ClassKey(), collectionKey), msgPort, owner)
    {
        if (!mLayoutPtr)
            mLayoutPtr = DefaultDataArea(168);
    }

    ~engineaudio() {}

    unsigned int Num_SweetBank() const { return Get(ATTR_KEY_SWEET_BANK).GetLength(); }

    RefSpec& acceltrans() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->acceltrans; }

    float& AEMSMix_L_RPM() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->AEMSMix_L_RPM; }

    unsigned int& AEMSVol() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->AEMSVol; }

    StringKey& BankName_mainRAM() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->BankName_mainRAM; }

    unsigned int& DECEL_AEMSVol() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->DECEL_AEMSVol; }

    eENGINE_GROUP& EngType() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->EngType; }

    StringKey& Filename_GinsuAccel() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->Filename_GinsuAccel; }

    StringKey& Filename_GinsuDecel() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->Filename_GinsuDecel; }

    float& GINSU_DECEL_FADE_IN() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->GINSU_DECEL_FADE_IN; }

    float& GINSU_DECEL_FADE_OUT() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->GINSU_DECEL_FADE_OUT; }

    bool& MaybeV8() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->MaybeV8; }

    float& Priority() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->Priority; }

};

} }

inline float& Attrib::Gen::engineaudio::AccelDeltaRPMThreshold() const
{
    return static_cast<_LayoutStruct*>(mLayoutPtr)->AccelDeltaRPMThreshold;
}

inline float& Attrib::Gen::engineaudio::AEMSMix_S_RPM() const
{
    return static_cast<_LayoutStruct*>(mLayoutPtr)->AEMSMix_S_RPM;
}

inline float& Attrib::Gen::engineaudio::DECEL_AEMSMix_L_RPM() const
{
    return static_cast<_LayoutStruct*>(mLayoutPtr)->DECEL_AEMSMix_L_RPM;
}

inline float& Attrib::Gen::engineaudio::DECEL_AEMSMix_S_RPM() const
{
    return static_cast<_LayoutStruct*>(mLayoutPtr)->DECEL_AEMSMix_S_RPM;
}

inline float& Attrib::Gen::engineaudio::DECEL_GINSUMix_L_RPM() const
{
    return static_cast<_LayoutStruct*>(mLayoutPtr)->DECEL_GINSUMix_L_RPM;
}

inline float& Attrib::Gen::engineaudio::DECEL_GINSUMix_S_RPM() const
{
    return static_cast<_LayoutStruct*>(mLayoutPtr)->DECEL_GINSUMix_S_RPM;
}

inline float& Attrib::Gen::engineaudio::DecelDeltaRPMThreshold() const
{
    return static_cast<_LayoutStruct*>(mLayoutPtr)->DecelDeltaRPMThreshold;
}

inline float& Attrib::Gen::engineaudio::GinsuNegativeAccelerationMixRpm() const
{
    return static_cast<_LayoutStruct*>(mLayoutPtr)->GinsuNegativeAccelerationMixRpm;
}

inline unsigned int& Attrib::Gen::engineaudio::GINSU_Decel_MaxRPM() const
{
    return static_cast<_LayoutStruct*>(mLayoutPtr)->GINSU_Decel_MaxRPM;
}

inline unsigned int& Attrib::Gen::engineaudio::GINSU_Decel_MinRPM() const
{
    return static_cast<_LayoutStruct*>(mLayoutPtr)->GINSU_Decel_MinRPM;
}

inline unsigned int& Attrib::Gen::engineaudio::GINSUAccelVol() const
{
    return static_cast<_LayoutStruct*>(mLayoutPtr)->GINSUAccelVol;
}

inline unsigned int& Attrib::Gen::engineaudio::GinsuDecelVol() const
{
    return static_cast<_LayoutStruct*>(mLayoutPtr)->GinsuDecelVol;
}

inline float& Attrib::Gen::engineaudio::GINSUMix_L_RPM() const
{
    return static_cast<_LayoutStruct*>(mLayoutPtr)->GINSUMix_L_RPM;
}

inline float& Attrib::Gen::engineaudio::GINSUMix_S_RPM() const
{
    return static_cast<_LayoutStruct*>(mLayoutPtr)->GINSUMix_S_RPM;
}

inline unsigned short& Attrib::Gen::engineaudio::Master_Vol() const
{
    return static_cast<_LayoutStruct*>(mLayoutPtr)->Master_Vol;
}

inline float& Attrib::Gen::engineaudio::MaxRPM() const
{
    return static_cast<_LayoutStruct*>(mLayoutPtr)->MaxRPM;
}

inline float& Attrib::Gen::engineaudio::MinRPM() const
{
    return static_cast<_LayoutStruct*>(mLayoutPtr)->MinRPM;
}

inline unsigned int& Attrib::Gen::engineaudio::CarID() const
{
    return static_cast<_LayoutStruct*>(mLayoutPtr)->CarID;
}

inline const char*& Attrib::Gen::engineaudio::CollectionName() const
{
    return static_cast<_LayoutStruct*>(mLayoutPtr)->CollectionName;
}

inline bool& Attrib::Gen::engineaudio::Tranny() const
{
    return static_cast<_LayoutStruct*>(mLayoutPtr)->Tranny;
}
