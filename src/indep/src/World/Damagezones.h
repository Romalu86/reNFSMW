#pragma once
#include "../../libs/support/utility/UCrc.h"
#include "../../tools/attribsys/runtime/attribsys.h"
namespace DamageZone {
enum ID { DZ_FRONT=0,DZ_REAR=1,DZ_LEFT=2,DZ_RIGHT=3,DZ_LFRONT=4,DZ_RFRONT=5,DZ_LREAR=6,DZ_RREAR=7,DZ_TOP=8,DZ_BOTTOM=9,DZ_MAX=10 };
struct Info
{
    Info() : Value(0) {} Info(const Info& from) : Value(from.Value) {} Info(unsigned int);
    
    void Clear(); void Clear(ID); void Set(ID id,unsigned int level)
    {
        const unsigned int shift=static_cast<unsigned int>(id)*3u;
        Value=(Value&~(7u<<shift))|((level&7u)<<shift);
    }
    unsigned int Get(ID id) const { return (Value>>(static_cast<int>(id)*3))&7; }
    unsigned int Value;
};
Attrib::StringKey GetSystemName(ID);
UCrc32 GetDamageStimulus(unsigned int); UCrc32 GetImpactStimulus(unsigned int);
}
