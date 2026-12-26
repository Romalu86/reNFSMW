#include "../../indep/src/Identifiers/EncodedIntegerValues.hpp"
#include "../../indep/src/Identifiers/NetworkValues.hpp"
#include "../../indep/src/Identifiers/Gameplay.hpp"
#include "LoadingEncodedIntegers.h"
#include "EncodedIntegerRuntime.h"
#include <cstdint>
#if defined(_MSC_VER)
#include <CpuInstructions.h>
#else
#include <x86intrin.h>
#endif

std::uint64_t regionStageDispatcher;
std::uint64_t regionStageDispatchContext;
std::uint64_t trackStageDispatcher;
std::uint64_t trackStageDispatchContext;

namespace
{
EncodedIntegerParameters regionStageEncoding = {
    {ENCODED_INTEGER_PARAMETERS_TAG, 0x00000184u, 0x00000001u, 0x00000000u, 0x00000000u},
    ENCODED_INTEGER_COMMON_MASK, 0xC47CC6B0u, 0x10FD0F50u, 0x6528AC54u, 0x300983F4u, 0x80496C2Au, 0x673185C4u, 0xFC59DCC2u, 0x533F4D4Bu
};
EncodedIntegerParameters* GetRegionStageEncoding()
{
    return &regionStageEncoding;
}

EncodedIntegerParameters trackStageEncoding = {
    {ENCODED_INTEGER_PARAMETERS_TAG, 0x00000184u, 0x00000001u, 0x00000000u, 0x00000000u},
    ENCODED_INTEGER_COMMON_MASK, 0xC512E899u, 0x9741DB6Du, 0xE133A16Bu, 0x44102598u, 0xE70F7E48u, 0xBE65D7F1u, 0xC8C5728Cu, 0x00C8B5A6u
};
EncodedIntegerParameters* GetTrackStageEncoding()
{
    return &trackStageEncoding;
}

typedef unsigned int (*LoadingPacketCallback)(std::uint64_t context,
                                               std::int64_t packet);
struct LoadingIntegerPacket
{
    unsigned int keyIdentifier;
    unsigned int operationClass;
    unsigned int valueType;
    unsigned int operation;
    unsigned int left;
    unsigned int right;
    unsigned int extraOperands[2];
    LoadingIntegerPacket() { extraOperands[0] = 0; extraOperands[1] = 0; }
};

const unsigned int regionCompareKeys[4] = {0xF82F0F4Fu, 0x38E7B70Fu, 0xE300D24Fu, 0x5801FC8Fu};
const unsigned int regionCompareIdentifiers[4] = {0xB0A70D0Bu, 0x2443B54Bu, 0xB30C900Bu, 0x048DEECBu};
struct RegionComparePacket : LoadingIntegerPacket
{
    RegionComparePacket(const unsigned int& first, const unsigned int& second);
};

RegionComparePacket::RegionComparePacket(const unsigned int& first,
                         const unsigned int& second)
{
    const unsigned int selector = CpuInstructions::ReadTimestampLow() & 3u;
    const unsigned int key = regionCompareKeys[selector];
    keyIdentifier = regionCompareIdentifiers[selector];
    operationClass = REGION_STAGE_PACKET_ID_OPERATION_CLASS;
    valueType = REGION_STAGE_PACKET_ID_VALUE_TYPE;
    operation = REGION_STAGE_PACKET_ID_COMPARE;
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

struct RegionCompareOperation
{
    unsigned int operator()(unsigned int left, unsigned int right);
};

unsigned int RegionCompareOperation::operator()(unsigned int left, unsigned int right)
{
    return left == right ? 1u : 0u;
}

unsigned int EvaluateRegionCompare(unsigned int first, unsigned int second)
{
    EncodedIntegerParameters* parameters = GetRegionStageEncoding();
    const unsigned int left = DecodeInteger(parameters, first);
    const unsigned int right = DecodeInteger(parameters, second);
    unsigned int result = RegionCompareOperation()(left, right);
    result = CompleteEncodedOperation(5u, 16u, left, right, result);
    return EncodeInteger(parameters, result);
}

const unsigned int trackCompareKeys[4] = {0xE313A4CEu, 0x0AB5E30Eu, 0xE08B1FCEu, 0x78EFE78Eu};
const unsigned int trackCompareIdentifiers[4] = {0xEB9FBC0Bu, 0x4699A9CBu, 0xB0A70D0Bu, 0x2443B54Bu};
struct TrackComparePacket : LoadingIntegerPacket
{
    TrackComparePacket(const unsigned int& first, const unsigned int& second);
};

TrackComparePacket::TrackComparePacket(const unsigned int& first,
                         const unsigned int& second)
{
    const unsigned int selector = static_cast<unsigned int>(reinterpret_cast<std::uintptr_t>(&first)) & 3u;
    const unsigned int key = trackCompareKeys[selector];
    keyIdentifier = trackCompareIdentifiers[selector];
    operationClass = TRACK_STAGE_PACKET_ID_OPERATION_CLASS;
    valueType = TRACK_STAGE_PACKET_ID_VALUE_TYPE;
    operation = TRACK_STAGE_PACKET_ID_COMPARE;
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

struct TrackCompareOperation
{
    unsigned int operator()(unsigned int left, unsigned int right);
};

unsigned int TrackCompareOperation::operator()(unsigned int left, unsigned int right)
{
    return left == right ? 1u : 0u;
}

unsigned int EvaluateTrackCompare(unsigned int first, unsigned int second)
{
    EncodedIntegerParameters* parameters = GetTrackStageEncoding();
    const unsigned int left = DecodeInteger(parameters, first);
    const unsigned int right = DecodeInteger(parameters, second);
    unsigned int result = TrackCompareOperation()(left, right);
    result = CompleteEncodedOperation(5u, 16u, left, right, result);
    return EncodeInteger(parameters, result);
}

const unsigned int trackCopyKeys[4] = {0x2640220Eu, 0x899F01CEu, 0x49E79B8Eu, 0x59114C4Eu};
const unsigned int trackCopyIdentifiers[4] = {0x326072CBu, 0x893F0B0Bu, 0x0167914Bu, 0x0119148Bu};
struct TrackCopyPacket : LoadingIntegerPacket
{
    TrackCopyPacket(const unsigned int& first, const unsigned int& second);
};

TrackCopyPacket::TrackCopyPacket(const unsigned int& first,
                         const unsigned int& second)
{
#if defined(_MSC_VER)
    const unsigned int selector = static_cast<unsigned int>(
        reinterpret_cast<std::uintptr_t>(_AddressOfReturnAddress())) & 3u;
#else
    const unsigned int selector = static_cast<unsigned int>(
        reinterpret_cast<std::uintptr_t>(__builtin_frame_address(0))) & 3u;
#endif
    const unsigned int key = trackCopyKeys[selector];
    keyIdentifier = trackCopyIdentifiers[selector];
    operationClass = TRACK_STAGE_PACKET_ID_OPERATION_CLASS;
    valueType = TRACK_STAGE_PACKET_ID_VALUE_TYPE;
    operation = TRACK_STAGE_PACKET_ID_COPY;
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

struct TrackCopyOperation
{
    unsigned int operator()(unsigned int left, unsigned int right);
};

unsigned int TrackCopyOperation::operator()(unsigned int leftValue, unsigned int right)
{
    return right;
}

unsigned int EvaluateTrackCopy(unsigned int first, unsigned int second)
{
    EncodedIntegerParameters* parameters = GetTrackStageEncoding();
    const unsigned int left = DecodeInteger(parameters, first);
    const unsigned int right = DecodeInteger(parameters, second);
    unsigned int result = TrackCopyOperation()(left, right);
    result = CompleteEncodedOperation(5u, 1u, left, right, result);
    result = second;
    return EncodeInteger(parameters, result);
}

const unsigned int regionCopyKeys[4] = {0x1147C30Fu, 0x051906CFu, 0xDC3BD18Fu, 0xF6B234CFu};
const unsigned int regionCopyIdentifiers[4] = {0x0167914Bu, 0x0119148Bu, 0xC49B83CBu, 0xA216268Bu};
struct RegionCopyPacket : LoadingIntegerPacket
{
    RegionCopyPacket(const unsigned int& first, const unsigned int& second);
};

RegionCopyPacket::RegionCopyPacket(const unsigned int& first,
                         const unsigned int& second)
{
    const unsigned int selector = CpuInstructions::ReadTimestampLow() & 3u;
    const unsigned int key = regionCopyKeys[selector];
    keyIdentifier = regionCopyIdentifiers[selector];
    operationClass = REGION_STAGE_PACKET_ID_OPERATION_CLASS;
    valueType = REGION_STAGE_PACKET_ID_VALUE_TYPE;
    operation = REGION_STAGE_PACKET_ID_COPY;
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

struct RegionCopyOperation
{
    unsigned int operator()(unsigned int left, unsigned int right);
};

unsigned int RegionCopyOperation::operator()(unsigned int leftValue, unsigned int right)
{
    return right;
}

unsigned int EvaluateRegionCopy(unsigned int first, unsigned int second)
{
    EncodedIntegerParameters* parameters = GetRegionStageEncoding();
    const unsigned int left = DecodeInteger(parameters, first);
    const unsigned int right = DecodeInteger(parameters, second);
    unsigned int result = RegionCopyOperation()(left, right);
    result = CompleteEncodedOperation(5u, 1u, left, right, result);
    result = second;
    return EncodeInteger(parameters, result);
}

const unsigned int regionAddKeys[4] = {0x051906CFu, 0xDC3BD18Fu, 0xF6B234CFu, 0xFF467E0Fu};
const unsigned int regionAddIdentifiers[4] = {0x0119148Bu, 0xC49B83CBu, 0xA216268Bu, 0xF3E26C4Bu};
struct RegionAddPacket : LoadingIntegerPacket
{
    RegionAddPacket(const unsigned int& first, const unsigned int& second);
};

RegionAddPacket::RegionAddPacket(const unsigned int& first,
                         const unsigned int& second)
{
    const unsigned int selector = static_cast<unsigned int>(reinterpret_cast<std::uintptr_t>(&first)) & 3u;
    const unsigned int key = regionAddKeys[selector];
    keyIdentifier = regionAddIdentifiers[selector];
    operationClass = REGION_STAGE_PACKET_ID_OPERATION_CLASS;
    valueType = REGION_STAGE_PACKET_ID_VALUE_TYPE;
    operation = REGION_STAGE_PACKET_ID_ADD;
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

struct RegionAddOperation
{
    unsigned int operator()(unsigned int left, unsigned int right);
};

unsigned int RegionAddOperation::operator()(unsigned int left, unsigned int right)
{
    return left + right;
}

unsigned int EvaluateRegionAdd(unsigned int first, unsigned int second)
{
    EncodedIntegerParameters* parameters = GetRegionStageEncoding();
    const unsigned int left = DecodeInteger(parameters, first);
    const unsigned int right = DecodeInteger(parameters, second);
    unsigned int result = RegionAddOperation()(left, right);
    result = CompleteEncodedOperation(5u, 2u, left, right, result);
    return EncodeInteger(parameters, result);
}

const unsigned int regionDecodeKeys[4] = {0x26D9A20Fu, 0xBF9BAE4Fu, 0x4A15FB8Fu, 0xF82F0F4Fu};
const unsigned int regionDecodeIdentifiers[4] = {0x32FDE04Bu, 0xEB9FBC0Bu, 0x4699A9CBu, 0xB0A70D0Bu};
struct RegionDecodePacket : LoadingIntegerPacket
{
    RegionDecodePacket(const unsigned int& first, const unsigned int& second);
};

RegionDecodePacket::RegionDecodePacket(const unsigned int& first,
                         const unsigned int& second)
{
    const unsigned int selector = CpuInstructions::ReadTimestampLow() & 3u;
    const unsigned int key = regionDecodeKeys[selector];
    keyIdentifier = regionDecodeIdentifiers[selector];
    operationClass = REGION_STAGE_PACKET_ID_OPERATION_CLASS;
    valueType = REGION_STAGE_PACKET_ID_VALUE_TYPE;
    operation = REGION_STAGE_PACKET_ID_DECODE;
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

struct RegionDecodeOperation
{
    unsigned int operator()(unsigned int left, unsigned int right);
};

unsigned int RegionDecodeOperation::operator()(unsigned int left, unsigned int rightValue)
{
    return left;
}

unsigned int EvaluateRegionDecode(unsigned int first, unsigned int second)
{
    EncodedIntegerParameters* parameters = GetRegionStageEncoding();
    const unsigned int left = DecodeInteger(parameters, first);
    const unsigned int right = DecodeInteger(parameters, second);
    unsigned int result = RegionDecodeOperation()(left, right);
    result = CompleteEncodedOperation(5u, 13u, left, right, result);
    return left;
}

const unsigned int trackAddKeys[4] = {0x899F01CEu, 0x49E79B8Eu, 0x59114C4Eu, 0xCC3B890Eu};
const unsigned int trackAddIdentifiers[4] = {0x893F0B0Bu, 0x0167914Bu, 0x0119148Bu, 0xC49B83CBu};
struct TrackAddPacket : LoadingIntegerPacket
{
    TrackAddPacket(const unsigned int& first, const unsigned int& second);
};

TrackAddPacket::TrackAddPacket(const unsigned int& first,
                         const unsigned int& second)
{
    const unsigned int selector = CpuInstructions::ReadTimestampLow() & 3u;
    const unsigned int key = trackAddKeys[selector];
    keyIdentifier = trackAddIdentifiers[selector];
    operationClass = TRACK_STAGE_PACKET_ID_OPERATION_CLASS;
    valueType = TRACK_STAGE_PACKET_ID_VALUE_TYPE;
    operation = TRACK_STAGE_PACKET_ID_ADD;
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

struct TrackAddOperation
{
    unsigned int operator()(unsigned int left, unsigned int right);
};

unsigned int TrackAddOperation::operator()(unsigned int left, unsigned int right)
{
    return left + right;
}

unsigned int EvaluateTrackAdd(unsigned int first, unsigned int second)
{
    EncodedIntegerParameters* parameters = GetTrackStageEncoding();
    const unsigned int left = DecodeInteger(parameters, first);
    const unsigned int right = DecodeInteger(parameters, second);
    unsigned int result = TrackAddOperation()(left, right);
    result = CompleteEncodedOperation(5u, 2u, left, right, result);
    return EncodeInteger(parameters, result);
}

const unsigned int trackDecodeKeys[4] = {0x8B237C8Eu, 0xD004FFCEu, 0x2E55B08Eu, 0xE313A4CEu};
const unsigned int trackDecodeIdentifiers[4] = {0xCB03644Bu, 0xD8A8AD0Bu, 0x32FDE04Bu, 0xEB9FBC0Bu};
struct TrackDecodePacket : LoadingIntegerPacket
{
    TrackDecodePacket(const unsigned int& first, const unsigned int& second);
};

TrackDecodePacket::TrackDecodePacket(const unsigned int& first,
                         const unsigned int& second)
{
#if defined(_MSC_VER)
    const unsigned int selector = static_cast<unsigned int>(
        reinterpret_cast<std::uintptr_t>(_AddressOfReturnAddress())) & 3u;
#else
    const unsigned int selector = static_cast<unsigned int>(
        reinterpret_cast<std::uintptr_t>(__builtin_frame_address(0))) & 3u;
#endif
    const unsigned int key = trackDecodeKeys[selector];
    keyIdentifier = trackDecodeIdentifiers[selector];
    operationClass = TRACK_STAGE_PACKET_ID_OPERATION_CLASS;
    valueType = TRACK_STAGE_PACKET_ID_VALUE_TYPE;
    operation = TRACK_STAGE_PACKET_ID_DECODE;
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

struct TrackDecodeOperation
{
    unsigned int operator()(unsigned int left, unsigned int right);
};

unsigned int TrackDecodeOperation::operator()(unsigned int left, unsigned int rightValue)
{
    return left;
}

unsigned int EvaluateTrackDecode(unsigned int first, unsigned int second)
{
    EncodedIntegerParameters* parameters = GetTrackStageEncoding();
    const unsigned int left = DecodeInteger(parameters, first);
    const unsigned int right = DecodeInteger(parameters, second);
    unsigned int result = TrackDecodeOperation()(left, right);
    result = CompleteEncodedOperation(5u, 13u, left, right, result);
    return left;
}

}

unsigned int EqualEncodedRegionStages(unsigned int first, unsigned int second)
{
    const std::uint64_t callbackWord = regionStageDispatcher;
    if (callbackWord != 0) {
        const std::uint64_t context = regionStageDispatchContext;
        RegionComparePacket packet(first, second);
        const std::int64_t packetAddress = static_cast<std::int32_t>(
            reinterpret_cast<std::uintptr_t>(&packet));
        LoadingPacketCallback callback = reinterpret_cast<LoadingPacketCallback>(
            static_cast<std::uintptr_t>(static_cast<std::uint32_t>(callbackWord)));
        return callback(context, packetAddress);
    }
    return EvaluateRegionCompare(first, second);
}

EncodedIntegerParameters* GetRegionStageParameters() { return GetRegionStageEncoding(); }

unsigned int EqualEncodedTrackStages(unsigned int first, unsigned int second)
{
    const std::uint64_t callbackWord = trackStageDispatcher;
    if (callbackWord != 0) {
        const std::uint64_t context = trackStageDispatchContext;
        TrackComparePacket packet(first, second);
        const std::int64_t packetAddress = static_cast<std::int32_t>(
            reinterpret_cast<std::uintptr_t>(&packet));
        LoadingPacketCallback callback = reinterpret_cast<LoadingPacketCallback>(
            static_cast<std::uintptr_t>(static_cast<std::uint32_t>(callbackWord)));
        return callback(context, packetAddress);
    }
    return EvaluateTrackCompare(first, second);
}

unsigned int EncodeTrackStage(unsigned int first, unsigned int second)
{
    const std::uint64_t callbackWord = trackStageDispatcher;
    if (callbackWord != 0) {
        const std::uint64_t context = trackStageDispatchContext;
        TrackCopyPacket packet(first, second);
        const std::int64_t packetAddress = static_cast<std::int32_t>(
            reinterpret_cast<std::uintptr_t>(&packet));
        LoadingPacketCallback callback = reinterpret_cast<LoadingPacketCallback>(
            static_cast<std::uintptr_t>(static_cast<std::uint32_t>(callbackWord)));
        return callback(context, packetAddress);
    }
    return EvaluateTrackCopy(first, second);
}

unsigned int AddEncodedRegionStages(unsigned int first, unsigned int second)
{
    const std::uint64_t callbackWord = regionStageDispatcher;
    if (callbackWord != 0) {
        const std::uint64_t context = regionStageDispatchContext;
        RegionAddPacket packet(first, second);
        const std::int64_t packetAddress = static_cast<std::int32_t>(
            reinterpret_cast<std::uintptr_t>(&packet));
        LoadingPacketCallback callback = reinterpret_cast<LoadingPacketCallback>(
            static_cast<std::uintptr_t>(static_cast<std::uint32_t>(callbackWord)));
        return callback(context, packetAddress);
    }
    return EvaluateRegionAdd(first, second);
}

unsigned int DecodeRegionStage(unsigned int first, unsigned int second)
{
    const std::uint64_t callbackWord = regionStageDispatcher;
    if (callbackWord != 0) {
        const std::uint64_t context = regionStageDispatchContext;
        RegionDecodePacket packet(first, second);
        const std::int64_t packetAddress = static_cast<std::int32_t>(
            reinterpret_cast<std::uintptr_t>(&packet));
        LoadingPacketCallback callback = reinterpret_cast<LoadingPacketCallback>(
            static_cast<std::uintptr_t>(static_cast<std::uint32_t>(callbackWord)));
        return callback(context, packetAddress);
    }
    return EvaluateRegionDecode(first, second);
}

unsigned int AddEncodedTrackStages(unsigned int first, unsigned int second)
{
    const std::uint64_t callbackWord = trackStageDispatcher;
    if (callbackWord != 0) {
        const std::uint64_t context = trackStageDispatchContext;
        TrackAddPacket packet(first, second);
        const std::int64_t packetAddress = static_cast<std::int32_t>(
            reinterpret_cast<std::uintptr_t>(&packet));
        LoadingPacketCallback callback = reinterpret_cast<LoadingPacketCallback>(
            static_cast<std::uintptr_t>(static_cast<std::uint32_t>(callbackWord)));
        return callback(context, packetAddress);
    }
    return EvaluateTrackAdd(first, second);
}

unsigned int DecodeTrackStage(unsigned int first, unsigned int second)
{
    const std::uint64_t callbackWord = trackStageDispatcher;
    if (callbackWord != 0) {
        const std::uint64_t context = trackStageDispatchContext;
        TrackDecodePacket packet(first, second);
        const std::int64_t packetAddress = static_cast<std::int32_t>(
            reinterpret_cast<std::uintptr_t>(&packet));
        LoadingPacketCallback callback = reinterpret_cast<LoadingPacketCallback>(
            static_cast<std::uintptr_t>(static_cast<std::uint32_t>(callbackWord)));
        return callback(context, packetAddress);
    }
    return EvaluateTrackDecode(first, second);
}

unsigned int EncodeRegionStage(unsigned int first, unsigned int second)
{
    const std::uint64_t callbackWord = regionStageDispatcher;
    if (callbackWord != 0) {
        const std::uint64_t context = regionStageDispatchContext;
        RegionCopyPacket packet(first, second);
        const std::int64_t packetAddress = static_cast<std::int32_t>(
            reinterpret_cast<std::uintptr_t>(&packet));
        LoadingPacketCallback callback = reinterpret_cast<LoadingPacketCallback>(
            static_cast<std::uintptr_t>(static_cast<std::uint32_t>(callbackWord)));
        return callback(context, packetAddress);
    }
    return EvaluateRegionCopy(first, second);
}

namespace
{

void EncodeRegionBinaryPacket(LoadingIntegerPacket& packet, unsigned int key,
    unsigned int identifier, unsigned int type, unsigned int operation,
    unsigned int first, unsigned int second)
{
    packet.keyIdentifier = identifier;
    packet.operationClass = REGION_STAGE_PACKET_ID_OPERATION_CLASS ^ (key * key);
    packet.valueType = type ^ (packet.operationClass * key);
    packet.operation = operation ^ (packet.valueType * key);
    packet.left = first ^ (packet.operation * key);
    packet.right = second ^ (packet.left * key);
}
unsigned int DispatchRegionBinaryPacket(LoadingIntegerPacket& packet, std::uint64_t callbackWord)
{
    const std::uint64_t context = regionStageDispatchContext;
    const std::int64_t address = static_cast<std::int32_t>(reinterpret_cast<std::uintptr_t>(&packet));
    const LoadingPacketCallback callback = reinterpret_cast<LoadingPacketCallback>(
        static_cast<std::uintptr_t>(static_cast<std::uint32_t>(callbackWord)));
    return callback(context, address);
}
}

unsigned int LessEncodedRegionStages(unsigned int first, unsigned int second)
{
    const std::uint64_t callbackWord = regionStageDispatcher;
    if (callbackWord != 0)
    {
        LoadingIntegerPacket packet;
        EncodeRegionBinaryPacket(packet, REGION_STAGE_LESS_PACKET_KEY, REGION_STAGE_PACKET_ID_LESS_IDENTIFIER,
            REGION_STAGE_PACKET_ID_VALUE_TYPE, REGION_STAGE_PACKET_ID_LESS, first, second);
        return DispatchRegionBinaryPacket(packet, callbackWord);
    }
    EncodedIntegerParameters* parameters = GetRegionStageEncoding();
    const unsigned int left = DecodeInteger(parameters, first);
    const unsigned int right = DecodeInteger(parameters, second);
    const unsigned int result = CompleteEncodedOperation(5u, 14u, left, right,
        static_cast<int>(left) < static_cast<int>(right) ? 1u : 0u);
    return EncodeInteger(parameters, result);
}

unsigned int MultiplyEncodedRegionStages(unsigned int first, unsigned int second)
{
    const std::uint64_t callbackWord = regionStageDispatcher;
    if (callbackWord != 0)
    {
        static const unsigned int keys[4] = {0xF6B234CFu, 0xFF467E0Fu, 0x9C32610Fu, 0xA991710Fu};
        static const unsigned int identifiers[4] = {0xA216268Bu, 0xF3E26C4Bu, 0xCCB6334Bu, 0xE511234Bu};
        const unsigned int selector = CpuInstructions::ReadTimestampLow() & 3u;
        LoadingIntegerPacket packet;
        EncodeRegionBinaryPacket(packet, keys[selector], identifiers[selector],
            REGION_STAGE_PACKET_ID_VALUE_TYPE, REGION_STAGE_PACKET_ID_MULTIPLY, first, second);
        return DispatchRegionBinaryPacket(packet, callbackWord);
    }
    EncodedIntegerParameters* parameters = GetRegionStageEncoding();
    const unsigned int left = DecodeInteger(parameters, first);
    const unsigned int right = DecodeInteger(parameters, second);
    const unsigned int result = CompleteEncodedOperation(5u, 4u, left, right, left * right);
    return EncodeInteger(parameters, result);
}

unsigned int ApplyRegionStageCommand(unsigned int command, unsigned int value)
{
    const std::uint64_t callbackWord = regionStageDispatcher;
    if (callbackWord != 0)
    {
        LoadingIntegerPacket packet;
        EncodeRegionBinaryPacket(packet, REGION_STAGE_COMMAND_PACKET_KEY, REGION_STAGE_PACKET_ID_COMMAND_IDENTIFIER,
            REGION_STAGE_PACKET_ID_VALUE_TYPE, REGION_STAGE_PACKET_ID_COMMAND, command, value);
        return DispatchRegionBinaryPacket(packet, callbackWord);
    }
    EncodedIntegerParameters* parameters = GetRegionStageEncoding();
    const unsigned int left = DecodeInteger(parameters, command);
    const unsigned int right = DecodeInteger(parameters, value);
    const unsigned int result = CompleteEncodedOperation(5u, 22u, left, right, left ^ right);
    if (left == 1) parameters->lowerMultiplier = 0;
    return EncodeInteger(parameters, result);
}

unsigned int EncodeRegionStagePointer(unsigned int first, unsigned int second)
{
    const std::uint64_t callbackWord = regionStageDispatcher;
    if (callbackWord != 0)
    {
        const unsigned int selector = CpuInstructions::ReadTimestampLow() & 3u;
        LoadingIntegerPacket packet;
        EncodeRegionBinaryPacket(packet, regionCopyKeys[selector], regionCopyIdentifiers[selector],
            REGION_STAGE_PACKET_ID_POINTER_VALUE_TYPE, REGION_STAGE_PACKET_ID_COPY, first, second);
        return DispatchRegionBinaryPacket(packet, callbackWord);
    }
    EncodedIntegerParameters* parameters = GetRegionStageEncoding();
    const unsigned int left = DecodeInteger(parameters, first);
    const unsigned int right = DecodeInteger(parameters, second);
    CompleteEncodedOperation(6u, 1u, left, right, right);
    return EncodeInteger(parameters, second);
}
