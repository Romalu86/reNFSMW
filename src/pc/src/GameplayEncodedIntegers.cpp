#include "../../indep/src/Identifiers/EncodedIntegerValues.hpp"
#include "../../indep/src/Identifiers/Gameplay.hpp"
#include "GameplayEncodedIntegers.h"
#include <cstdint>
#if defined(_MSC_VER)
#include <CpuInstructions.h>
#else
#include <x86intrin.h>
#endif

EncodedIntegerMutation gameplayIntegerMutation = {
    {ENCODED_INTEGER_MUTATION_TAG, 0u}, 2u, 22u, 23u, 24u, 0u, 5u, 1u, 0, 1u, 0u, 1u
};
#pragma data_seg(push, ".data$D12")
namespace { unsigned int initialGameplayInteger = 5u; }
#pragma data_seg(pop)
#pragma data_seg(push, ".data$534")
unsigned int* gameplayIntegerAllocation = &initialGameplayInteger;
#pragma data_seg(pop)
std::uint64_t gameplayEncodedDispatcher;
std::uint64_t gameplayEncodedDispatchContext;

namespace
{
#pragma data_seg(push, ".data$D11")
EncodedIntegerParameters gameplayEncoding = {
    {ENCODED_INTEGER_PARAMETERS_TAG, 0x184u, 1u, 0u, 0u},
    ENCODED_INTEGER_COMMON_MASK, 0xB40E16D0u, 0xAAF52235u, 0x685EA5A4u, 0x7EB34A6Bu,
    0x0345F677u, 0x54CB3EFEu, 0x727C171Au, 0x80A5CB2Bu
};
#pragma data_seg(pop)
typedef unsigned int (*EncodedPacketCallback)(std::uint64_t context,
                                             std::int64_t packet);
struct GameplayIntegerPacket
{
    unsigned int keyIdentifier;
    unsigned int operationClass;
    unsigned int valueType;
    unsigned int operation;
    unsigned int left;
    unsigned int right;
    unsigned int extraOperands[2];
    GameplayIntegerPacket() { extraOperands[0] = 0; extraOperands[1] = 0; }
};

EncodedIntegerParameters* GetGameplayEncoding()
{
    return &gameplayEncoding;
}

const unsigned int gameplayMultiplyKeys[4] = {0x88367BCFu, 0xE1396BCFu, 0xB7AACF8Fu, 0x15AC93CFu};
const unsigned int gameplayMultiplyIdentifiers[4] = {0xCCB6334Bu, 0xE511234Bu, 0xA3AEDF0Bu, 0x5D049B4Bu};
struct GameplayMultiplyPacket : GameplayIntegerPacket
{
    GameplayMultiplyPacket(const unsigned int& first, const unsigned int& second);
};

GameplayMultiplyPacket::GameplayMultiplyPacket(const unsigned int& first,
                                       const unsigned int& second)
{
    const unsigned int selector = static_cast<unsigned int>(
        reinterpret_cast<std::uintptr_t>(&first)) & 3u;
    const unsigned int key = gameplayMultiplyKeys[selector];
    keyIdentifier = gameplayMultiplyIdentifiers[selector];
    operationClass = GAMEPLAY_PACKET_ID_OPERATION_CLASS;
    valueType = GAMEPLAY_PACKET_ID_VALUE_TYPE;
    operation = GAMEPLAY_PACKET_ID_MULTIPLY;
    left = first;
    right = second;
    operationClass ^= key * key;
    valueType ^= operationClass * key;
    operation ^= valueType * key;
    left ^= operation * key;
    right ^= left * key;
    extraOperands[0] ^= right * key;
    extraOperands[1] ^= extraOperands[0] * key;
}

struct GameplayMultiplyOperation
{
    unsigned int operator()(unsigned int left, unsigned int right);
};

unsigned int GameplayMultiplyOperation::operator()(unsigned int left, unsigned int right)
{
    return left * right;
}

unsigned int EvaluateGameplayMultiply(unsigned int first, unsigned int second)
{
    EncodedIntegerParameters* parameters = GetGameplayEncoding();
    const unsigned int left = DecodeInteger(parameters, first);
    const unsigned int right = DecodeInteger(parameters, second);
    unsigned int result = GameplayMultiplyOperation()(left, right);
    result = CompleteEncodedOperation(6u, 4u, left, right, result);
    return EncodeInteger(parameters, result);
}

const unsigned int gameplayCompareKeys[4] = {0xABA0828Fu, 0x4C01FC4Fu, 0xBF25370Fu, 0x4E1246CFu};
const unsigned int gameplayCompareIdentifiers[4] = {0xB30C900Bu, 0x048DEECBu, 0xA7A1278Bu, 0x4E9A144Bu};
struct GameplayComparePacket : GameplayIntegerPacket
{
    GameplayComparePacket(const unsigned int& first, const unsigned int& second);
};

GameplayComparePacket::GameplayComparePacket(const unsigned int& first,
                                       const unsigned int& second)
{
    const unsigned int selector = static_cast<unsigned int>(
        reinterpret_cast<std::uintptr_t>(&first)) & 3u;
    const unsigned int key = gameplayCompareKeys[selector];
    keyIdentifier = gameplayCompareIdentifiers[selector];
    operationClass = GAMEPLAY_PACKET_ID_OPERATION_CLASS;
    valueType = GAMEPLAY_PACKET_ID_VALUE_TYPE;
    operation = GAMEPLAY_PACKET_ID_COMPARE;
    left = first;
    right = second;
    operationClass ^= key * key;
    valueType ^= operationClass * key;
    operation ^= valueType * key;
    left ^= operation * key;
    right ^= left * key;
    extraOperands[0] ^= right * key;
    extraOperands[1] ^= extraOperands[0] * key;
}

struct GameplayCompareOperation
{
    unsigned int operator()(unsigned int left, unsigned int right);
};

unsigned int GameplayCompareOperation::operator()(unsigned int left, unsigned int right)
{
    return left == right ? 1u : 0u;
}

unsigned int EvaluateGameplayCompare(unsigned int first, unsigned int second)
{
    EncodedIntegerParameters* parameters = GetGameplayEncoding();
    const unsigned int left = DecodeInteger(parameters, first);
    const unsigned int right = DecodeInteger(parameters, second);
    unsigned int result = GameplayCompareOperation()(left, right);
    result = CompleteEncodedOperation(6u, 16u, left, right, result);
    return EncodeInteger(parameters, result);
}

const unsigned int gameplayCommandKeys[4] = {0x0759158Fu, 0x1F6EBFCFu, 0x6E419BCFu, 0x1E08ABCFu};
const unsigned int gameplayCommandIdentifiers[4] = {0x4359050Bu, 0x5BC6AF4Bu, 0x6A41934Bu, 0x5204E34Bu};
struct GameplayCommandPacket : GameplayIntegerPacket
{
    GameplayCommandPacket(const unsigned int& first, const unsigned int& second);
};

GameplayCommandPacket::GameplayCommandPacket(const unsigned int& first,
                                       const unsigned int& second)
{
    const unsigned int selector = CpuInstructions::ReadTimestampLow() & 3u;
    const unsigned int key = gameplayCommandKeys[selector];
    keyIdentifier = gameplayCommandIdentifiers[selector];
    operationClass = GAMEPLAY_PACKET_ID_OPERATION_CLASS;
    valueType = GAMEPLAY_PACKET_ID_VALUE_TYPE;
    operation = GAMEPLAY_PACKET_ID_COMMAND;
    left = first;
    right = second;
    operationClass ^= key * key;
    valueType ^= operationClass * key;
    operation ^= valueType * key;
    left ^= operation * key;
    right ^= left * key;
    extraOperands[0] ^= right * key;
    extraOperands[1] ^= extraOperands[0] * key;
}

struct GameplayCommandOperation
{
    unsigned int operator()(unsigned int left, unsigned int right);
};

unsigned int GameplayCommandOperation::operator()(unsigned int left, unsigned int right)
{
    return left ^ right;
}

unsigned int EvaluateGameplayCommand(unsigned int first, unsigned int second)
{
    EncodedIntegerParameters* parameters = GetGameplayEncoding();
    const unsigned int left = DecodeInteger(parameters, first);
    const unsigned int right = DecodeInteger(parameters, second);
    unsigned int result = GameplayCommandOperation()(left, right);
    result = CompleteEncodedOperation(6u, 22u, left, right, result);
    if (left == 1u)
        parameters->lowerMultiplier = 0;
    return EncodeInteger(parameters, result);
}

const unsigned int gameplayCopyKeys[4] = {0xD01F8B4Fu, 0xAEBA340Fu, 0xAF4E7ECFu, 0x88367BCFu};
const unsigned int gameplayCopyIdentifiers[4] = {0xC49B83CBu, 0xA216268Bu, 0xF3E26C4Bu, 0xCCB6334Bu};
struct GameplayCopyPacket : GameplayIntegerPacket
{
    GameplayCopyPacket(const unsigned int& first, const unsigned int& second);
};

GameplayCopyPacket::GameplayCopyPacket(const unsigned int& first,
                                       const unsigned int& second)
{
#if defined(_MSC_VER)
    const unsigned int selector = static_cast<unsigned int>(
        reinterpret_cast<std::uintptr_t>(_AddressOfReturnAddress())) & 3u;
#else
    const unsigned int selector = static_cast<unsigned int>(
        reinterpret_cast<std::uintptr_t>(__builtin_frame_address(0))) & 3u;
#endif
    const unsigned int key = gameplayCopyKeys[selector];
    keyIdentifier = gameplayCopyIdentifiers[selector];
    operationClass = GAMEPLAY_PACKET_ID_OPERATION_CLASS;
    valueType = GAMEPLAY_PACKET_ID_VALUE_TYPE;
    operation = GAMEPLAY_PACKET_ID_COPY;
    left = first;
    right = second;
    operationClass ^= key * key;
    valueType ^= operationClass * key;
    operation ^= valueType * key;
    left ^= operation * key;
    right ^= left * key;
    extraOperands[0] ^= right * key;
    extraOperands[1] ^= extraOperands[0] * key;
}

struct GameplayCopyOperation
{
    unsigned int operator()(unsigned int left, unsigned int right);
};

unsigned int GameplayCopyOperation::operator()(unsigned int leftValue, unsigned int right)
{
    return right;
}

unsigned int EvaluateGameplayCopy(unsigned int first, unsigned int second)
{
    EncodedIntegerParameters* parameters = GetGameplayEncoding();
    const unsigned int left = DecodeInteger(parameters, first);
    const unsigned int right = DecodeInteger(parameters, second);
    unsigned int result = GameplayCopyOperation()(left, right);
    result = CompleteEncodedOperation(6u, 1u, left, right, result);
    result = second;
    return EncodeInteger(parameters, result);
}

const unsigned int gameplayAddKeys[4] = {0xAEBA340Fu, 0xAF4E7ECFu, 0x88367BCFu, 0xE1396BCFu};
const unsigned int gameplayAddIdentifiers[4] = {0xA216268Bu, 0xF3E26C4Bu, 0xCCB6334Bu, 0xE511234Bu};
struct GameplayAddPacket : GameplayIntegerPacket
{
    GameplayAddPacket(const unsigned int& first, const unsigned int& second);
};

GameplayAddPacket::GameplayAddPacket(const unsigned int& first,
                                       const unsigned int& second)
{
    const unsigned int selector = CpuInstructions::ReadTimestampLow() & 3u;
    const unsigned int key = gameplayAddKeys[selector];
    keyIdentifier = gameplayAddIdentifiers[selector];
    operationClass = GAMEPLAY_PACKET_ID_OPERATION_CLASS;
    valueType = GAMEPLAY_PACKET_ID_VALUE_TYPE;
    operation = GAMEPLAY_PACKET_ID_ADD;
    left = first;
    right = second;
    operationClass ^= key * key;
    valueType ^= operationClass * key;
    operation ^= valueType * key;
    left ^= operation * key;
    right ^= left * key;
    extraOperands[0] ^= right * key;
    extraOperands[1] ^= extraOperands[0] * key;
}

struct GameplayAddOperation
{
    unsigned int operator()(unsigned int left, unsigned int right);
};

unsigned int GameplayAddOperation::operator()(unsigned int left, unsigned int right)
{
    return left + right;
}

unsigned int EvaluateGameplayAdd(unsigned int first, unsigned int second)
{
    EncodedIntegerParameters* parameters = GetGameplayEncoding();
    const unsigned int left = DecodeInteger(parameters, first);
    const unsigned int right = DecodeInteger(parameters, second);
    unsigned int result = GameplayAddOperation()(left, right);
    result = CompleteEncodedOperation(6u, 2u, left, right, result);
    return EncodeInteger(parameters, result);
}

}

unsigned int MultiplyGameplayEncodedIntegers(unsigned int left, unsigned int right)
{
    const std::uint32_t callbackWord = static_cast<std::uint32_t>(gameplayEncodedDispatcher);
    if (callbackWord || static_cast<std::uint32_t>(gameplayEncodedDispatcher >> 32))
    {
        const std::uint64_t context = gameplayEncodedDispatchContext;
        GameplayMultiplyPacket packet(left, right);
        const std::int64_t packetAddress = static_cast<std::int32_t>(
            reinterpret_cast<std::uintptr_t>(&packet));
        EncodedPacketCallback callback = reinterpret_cast<EncodedPacketCallback>(
            static_cast<std::uintptr_t>(callbackWord));
        return callback(context, packetAddress);
    }
    return EvaluateGameplayMultiply(left, right);
}

unsigned int CompareGameplayEncodedIntegers(unsigned int left, unsigned int right)
{
    const std::uint32_t callbackWord = static_cast<std::uint32_t>(gameplayEncodedDispatcher);
    if (callbackWord || static_cast<std::uint32_t>(gameplayEncodedDispatcher >> 32))
    {
        const std::uint64_t context = gameplayEncodedDispatchContext;
        GameplayComparePacket packet(left, right);
        const std::int64_t packetAddress = static_cast<std::int32_t>(
            reinterpret_cast<std::uintptr_t>(&packet));
        EncodedPacketCallback callback = reinterpret_cast<EncodedPacketCallback>(
            static_cast<std::uintptr_t>(callbackWord));
        return callback(context, packetAddress);
    }
    return EvaluateGameplayCompare(left, right);
}

unsigned int ApplyGameplayEncodedCommand(unsigned int left, unsigned int right)
{
    const std::uint32_t callbackWord = static_cast<std::uint32_t>(gameplayEncodedDispatcher);
    if (callbackWord || static_cast<std::uint32_t>(gameplayEncodedDispatcher >> 32))
    {
        const std::uint64_t context = gameplayEncodedDispatchContext;
        GameplayCommandPacket packet(left, right);
        const std::int64_t packetAddress = static_cast<std::int32_t>(
            reinterpret_cast<std::uintptr_t>(&packet));
        EncodedPacketCallback callback = reinterpret_cast<EncodedPacketCallback>(
            static_cast<std::uintptr_t>(callbackWord));
        return callback(context, packetAddress);
    }
    return EvaluateGameplayCommand(left, right);
}

unsigned int EncodeGameplayInteger(unsigned int left, unsigned int right)
{
    const std::uint32_t callbackWord = static_cast<std::uint32_t>(gameplayEncodedDispatcher);
    if (callbackWord || static_cast<std::uint32_t>(gameplayEncodedDispatcher >> 32))
    {
        const std::uint64_t context = gameplayEncodedDispatchContext;
        GameplayCopyPacket packet(left, right);
        const std::int64_t packetAddress = static_cast<std::int32_t>(
            reinterpret_cast<std::uintptr_t>(&packet));
        EncodedPacketCallback callback = reinterpret_cast<EncodedPacketCallback>(
            static_cast<std::uintptr_t>(callbackWord));
        return callback(context, packetAddress);
    }
    return EvaluateGameplayCopy(left, right);
}

unsigned int AddGameplayEncodedIntegers(unsigned int left, unsigned int right)
{
    const std::uint32_t callbackWord = static_cast<std::uint32_t>(gameplayEncodedDispatcher);
    if (callbackWord || static_cast<std::uint32_t>(gameplayEncodedDispatcher >> 32))
    {
        const std::uint64_t context = gameplayEncodedDispatchContext;
        GameplayAddPacket packet(left, right);
        const std::int64_t packetAddress = static_cast<std::int32_t>(
            reinterpret_cast<std::uintptr_t>(&packet));
        EncodedPacketCallback callback = reinterpret_cast<EncodedPacketCallback>(
            static_cast<std::uintptr_t>(callbackWord));
        return callback(context, packetAddress);
    }
    return EvaluateGameplayAdd(left, right);
}
