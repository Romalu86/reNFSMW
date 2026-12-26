#include "../../indep/src/Identifiers/EncodedIntegerValues.hpp"
#include "../../indep/src/Identifiers/Gameplay.hpp"
#include "ProfileEncodedIntegers.h"
#include "EncodedIntegerRuntime.h"
#if defined(_MSC_VER)
#include <CpuInstructions.h>
#else
#include <x86intrin.h>
#endif

std::uint64_t profileEncodedDispatcher;
std::uint64_t profileEncodedDispatchContext;

namespace {
EncodedIntegerParameters profileEncoding={
    {ENCODED_INTEGER_PARAMETERS_TAG,0x184u,1u,0u,0u},
    ENCODED_INTEGER_COMMON_MASK,0x42AA82A7u,0x2F23A42Cu,0x59A9B1A0u,0x1D878DA2u,
    0xB374A576u,0xCF312A98u,0x81B1420Bu,0x54F4F22Eu
};

EncodedIntegerParameters* GetProfileEncoding() { return &profileEncoding; }

struct ProfileIntegerPacket {
    unsigned int keyIdentifier,operationClass,valueType,operation,left,right;
    unsigned int extraOperands[2];
    ProfileIntegerPacket() { extraOperands[0] = 0; extraOperands[1] = 0; }
};

const unsigned int profileMultiplyKeys[4]={0x903FDB8Fu,0xA6BE76CFu,0xA74A3C0Fu,0xCC922B0Fu};
const unsigned int profileMultiplyIdentifiers[4]={0xC49B83CBu,0xA216268Bu,0xF3E26C4Bu,0xCCB6334Bu};
const unsigned int profileAssignKeys[4]={0xCD1F534Fu,0x45C3C90Fu,0x45BD04CFu,0x903FDB8Fu};
const unsigned int profileAssignIdentifiers[4]={0x893F0B0Bu,0x0167914Bu,0x0119148Bu,0xC49B83CBu};
const unsigned int profileReadKeys[4]={0x88A4F54Fu,0x32F5B00Fu,0xBB9BEC4Fu,0x1E39B18Fu};
const unsigned int profileReadIdentifiers[4]={0xD8A8AD0Bu,0x32FDE04Bu,0xEB9FBC0Bu,0x4699A9CBu};

struct ProfileMultiplyPacket : ProfileIntegerPacket {
    ProfileMultiplyPacket(const unsigned int& first,const unsigned int& second);
};
ProfileMultiplyPacket::ProfileMultiplyPacket(const unsigned int& first,const unsigned int& second)
{
    const unsigned int selector=0;
    const unsigned int key=profileMultiplyKeys[selector];
    keyIdentifier=profileMultiplyIdentifiers[selector];
    operationClass=PROFILE_PACKET_ID_OPERATION_CLASS;valueType=PROFILE_PACKET_ID_VALUE_TYPE;operation=PROFILE_PACKET_ID_MULTIPLY;
    left=first;right=second;
    operationClass^=key*key;
    valueType^=operationClass*key;
    operation^=valueType*key;
    left^=operation*key;
    right^=left*key;
    extraOperands[0]^=right*key;
    extraOperands[1]^=extraOperands[0]*key;
}

struct ProfileAssignPacket : ProfileIntegerPacket {
    ProfileAssignPacket(const unsigned int& first,const unsigned int& second);
};
ProfileAssignPacket::ProfileAssignPacket(const unsigned int& first,const unsigned int& second)
{
    const unsigned int selector=CpuInstructions::ReadTimestampLow()&3u;
    const unsigned int key=profileAssignKeys[selector];
    keyIdentifier=profileAssignIdentifiers[selector];
    operationClass=PROFILE_PACKET_ID_OPERATION_CLASS;valueType=PROFILE_PACKET_ID_VALUE_TYPE;operation=PROFILE_PACKET_ID_ASSIGN;
    left=first;right=second;
    operationClass^=key*key;
    valueType^=operationClass*key;
    operation^=valueType*key;
    left^=operation*key;
    right^=left*key;
    extraOperands[0]^=right*key;
    extraOperands[1]^=extraOperands[0]*key;
}

struct ProfileReadPacket : ProfileIntegerPacket {
    ProfileReadPacket(const unsigned int& first,const unsigned int& second);
};
ProfileReadPacket::ProfileReadPacket(const unsigned int& first,const unsigned int& second)
{
    const unsigned int selector=CpuInstructions::ReadTimestampLow()&3u;
    const unsigned int key=profileReadKeys[selector];
    keyIdentifier=profileReadIdentifiers[selector];
    operationClass=PROFILE_PACKET_ID_OPERATION_CLASS;valueType=PROFILE_PACKET_ID_VALUE_TYPE;operation=PROFILE_PACKET_ID_READ;
    left=first;right=second;
    operationClass^=key*key;
    valueType^=operationClass*key;
    operation^=valueType*key;
    left^=operation*key;
    right^=left*key;
    extraOperands[0]^=right*key;
    extraOperands[1]^=extraOperands[0]*key;
}

unsigned int EvaluateProfileMultiply(unsigned int first,unsigned int second)
{
    EncodedIntegerParameters* parameters=GetProfileEncoding();
    const unsigned int left=DecodeInteger(parameters,first);
    const unsigned int right=DecodeInteger(parameters,second);
    unsigned int result=left*right;
    result=CompleteEncodedOperation(5u,4u,left,right,result);
    return EncodeInteger(parameters,result);
}
unsigned int EvaluateProfileAssign(unsigned int first,unsigned int second)
{
    EncodedIntegerParameters* parameters=GetProfileEncoding();
    const unsigned int left=DecodeInteger(parameters,first);
    const unsigned int right=DecodeInteger(parameters,second);
    CompleteEncodedOperation(5u,1u,left,right,right);
    return EncodeInteger(parameters,right);
}
unsigned int EvaluateProfileRead(unsigned int first,unsigned int second)
{
    EncodedIntegerParameters* parameters=GetProfileEncoding();
    const unsigned int left=DecodeInteger(parameters,first);
    const unsigned int right=DecodeInteger(parameters,second);
    CompleteEncodedOperation(5u,13u,left,right,left);
    return left;
}
typedef unsigned int (*ProfilePacketCallback)(std::uint64_t,std::int64_t);
}

unsigned int MultiplyProfileEncodedIntegers(unsigned int first,unsigned int second)
{
    const std::uint32_t callbackWord=static_cast<std::uint32_t>(profileEncodedDispatcher);
    if(callbackWord || static_cast<std::uint32_t>(profileEncodedDispatcher>>32)) {
        const std::uint64_t context=profileEncodedDispatchContext;
        ProfileMultiplyPacket packet(first,second);
        const std::int64_t address=static_cast<std::int32_t>(reinterpret_cast<std::uintptr_t>(&packet));
        return reinterpret_cast<ProfilePacketCallback>(static_cast<std::uintptr_t>(callbackWord))(context,address);
    }
    return EvaluateProfileMultiply(first,second);
}
unsigned int AssignProfileEncodedInteger(unsigned int first,unsigned int second)
{
    const std::uint32_t callbackWord=static_cast<std::uint32_t>(profileEncodedDispatcher);
    if(callbackWord || static_cast<std::uint32_t>(profileEncodedDispatcher>>32)) {
        const std::uint64_t context=profileEncodedDispatchContext;
        ProfileAssignPacket packet(first,second);
        const std::int64_t address=static_cast<std::int32_t>(reinterpret_cast<std::uintptr_t>(&packet));
        return reinterpret_cast<ProfilePacketCallback>(static_cast<std::uintptr_t>(callbackWord))(context,address);
    }
    return EvaluateProfileAssign(first,second);
}
unsigned int ReadProfileEncodedInteger(unsigned int first,unsigned int second)
{
    const std::uint32_t callbackWord=static_cast<std::uint32_t>(profileEncodedDispatcher);
    if(callbackWord || static_cast<std::uint32_t>(profileEncodedDispatcher>>32)) {
        const std::uint64_t context=profileEncodedDispatchContext;
        ProfileReadPacket packet(first,second);
        const std::int64_t address=static_cast<std::int32_t>(reinterpret_cast<std::uintptr_t>(&packet));
        return reinterpret_cast<ProfilePacketCallback>(static_cast<std::uintptr_t>(callbackWord))(context,address);
    }
    return EvaluateProfileRead(first,second);
}
