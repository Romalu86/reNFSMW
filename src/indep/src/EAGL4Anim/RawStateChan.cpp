#include "../eagl4anim/RawStateChan.h"
#include <cstring>
#include <cstdint>
namespace EAGL4Anim {
void FnRawStateChan::Decode(unsigned char* src,unsigned char* dest) const
{
    RawStateChan* c=static_cast<RawStateChan*>(mpAnim);
    unsigned char* k=src;
    unsigned int r=0;
    unsigned char bits=0;
    for(int j=0;j<c->GetNumFields();++j) {
        unsigned char storedNumBitsInPowersOf2,destNumBytes,destByteOffset;
        c->GetDecodeData(j,storedNumBitsInPowersOf2,destNumBytes,destByteOffset);
        switch(storedNumBitsInPowersOf2) {
        case 0: ++bits; r=(*k>>((8u-bits)&31u))&1; break;
        case 1: bits=static_cast<unsigned char>(bits+2); r=(*k>>((8u-bits)&31u))&3; break;
        case 2: bits=static_cast<unsigned char>(bits+4); r=(*k>>((8u-bits)&31u))&15; break;
        case 3: r=*k++; break;
        case 4: { unsigned short value; std::memcpy(&value,k,2); r=value; k+=2; break; }
        case 5: std::memcpy(&r,k,4); k+=4; break;
        }
        if(bits>=8) { ++k; bits=0; }
        switch(destNumBytes) {
        case 1: dest[destByteOffset]=static_cast<unsigned char>(r); break;
        case 2: { const unsigned short value=static_cast<unsigned short>(r); std::memcpy(dest+destByteOffset,&value,2); break; }
        case 4: std::memcpy(dest+destByteOffset,&r,4); break;
        }
    }
}
bool FnRawStateChan::EvalState(float time,State* s)
{
    RawStateChan* c=static_cast<RawStateChan*>(mpAnim);
    int i=mKeyIdx;
    unsigned char* k=c->GetKeyData(i);
    float keyTime;
    std::memcpy(&keyTime,k,4);
    if(!(time>=keyTime)) {
        for(--i;i>=0;--i) {
            k=c->GetKeyData(i);
            // Native49E11B..128 compares the pointer's bit pattern as float here.
            const std::uint32_t keyAddress=static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(k));
            float keyAddressValue;
            std::memcpy(&keyAddressValue,&keyAddress,4);
            if(time>=keyAddressValue) {
                Decode(k+4,reinterpret_cast<unsigned char*>(s));
                mKeyIdx=i;
                return true;
            }
        }
        Decode(c->GetKeyData(0)+4,reinterpret_cast<unsigned char*>(s));
        mKeyIdx=0;
        return true;
    }
    for(;i<c->GetNumKeys();++i) {
        k=c->GetKeyData(i);
        std::memcpy(&keyTime,k+c->GetKeySize(),4);
        if(time<keyTime) {
            Decode(k+4,reinterpret_cast<unsigned char*>(s));
            mKeyIdx=i;
            return true;
        }
    }
    Decode(c->GetKeyData(c->GetNumKeys()-1)+4,reinterpret_cast<unsigned char*>(s));
    mKeyIdx=c->GetNumKeys()-1;
    return true;
}
bool FnRawStateChan::FindTime(const StateTest& test,float startTime,float& resultTime)
{
    RawStateChan* c=static_cast<RawStateChan*>(mpAnim);
    for(int i=0;i<c->GetNumKeys();++i) {
        unsigned char* k=c->GetKeyData(i);
        unsigned char state[80];
        float keyTime;
        std::memcpy(&keyTime,k,4);
        if(!(keyTime<=startTime)) {
            Decode(k+4,state);
            if(test.Pass(reinterpret_cast<const State*>(state))) {
                resultTime=keyTime;
                return true;
            }
        }
    }
    return false;
}
}
