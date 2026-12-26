#include "../../indep/src/Identifiers/EncodedIntegerValues.hpp"
#include "../../indep/src/Identifiers/Graphics.hpp"
#include "GraphicsEncodedIntegers.h"
#include <cstdint>
#if defined(_MSC_VER)
#include <CpuInstructions.h>
#else
#include <x86intrin.h>
#endif

unsigned int initialGraphicsDeviceIntegers[4];
unsigned int initialGraphicsIntegers[4] = {
    GRAPHICS_INTEGER_INITIAL_VALUE, GRAPHICS_INTEGER_INITIAL_VALUE, GRAPHICS_INTEGER_INITIAL_VALUE, GRAPHICS_INTEGER_INITIAL_VALUE
};
unsigned int* graphicsDeviceAllocation = initialGraphicsDeviceIntegers;
unsigned int* graphicsIntegerAllocation = initialGraphicsIntegers;
EncodedIntegerMutation graphicsDeviceMutation = {
    {ENCODED_INTEGER_MUTATION_TAG, 0u}, 4u, 42u, 43u, 44u, 0u, 0u, GRAPHICS_DEVICE_UPDATE_VALUE,
    0, 4u, 3u, 1u
};
EncodedIntegerMutation graphicsIntegerMutation = {
    {ENCODED_INTEGER_MUTATION_TAG, 0u}, 1u, 12u, 13u, 14u, 0u, GRAPHICS_INTEGER_INITIAL_VALUE, 1u,
    0, 4u, 2u, 1u
};

std::uint64_t graphicsShortEncodedDispatcher;
std::uint64_t graphicsShortEncodedDispatchContext;
std::uint64_t graphicsIntegerEncodedDispatcher;
std::uint64_t graphicsIntegerEncodedDispatchContext;
std::uint64_t graphicsDeviceEncodedDispatcher;
std::uint64_t graphicsDeviceEncodedDispatchContext;

namespace
{
EncodedIntegerParameters graphicsShortEncoding = {
    {ENCODED_INTEGER_PARAMETERS_TAG, 0x00000184u, 0x00000001u, 0x00000000u, 0x00000000u},
    ENCODED_INTEGER_COMMON_MASK, 0xC4945D7Bu, 0x4AA1FF15u, 0x5D0A50CEu, 0x2C47140Eu, 0xA7291AEEu, 0x828ED911u, 0x3EE49164u, 0xF602BB00u
};
EncodedIntegerParameters* GetGraphicsShortEncoding()
{
    return &graphicsShortEncoding;
}

EncodedIntegerParameters graphicsIntegerEncoding = {
    {ENCODED_INTEGER_PARAMETERS_TAG, 0x00000184u, 0x00000001u, 0x00000000u, 0x00000000u},
    ENCODED_INTEGER_COMMON_MASK, 0xE9028932u, 0x0EE1928Cu, 0x21E02A2Cu, 0xFE09F4EBu, 0xBD3A24C9u, 0x44D98AE6u, 0x952EE9BEu, 0xE27B5F96u
};
EncodedIntegerParameters* GetGraphicsIntegerEncoding()
{
    return &graphicsIntegerEncoding;
}

EncodedIntegerParameters graphicsDeviceEncoding = {
    {ENCODED_INTEGER_PARAMETERS_TAG, 0x00000184u, 0x00000001u, 0x00000000u, 0x00000000u},
    ENCODED_INTEGER_COMMON_MASK, 0x66FBCBC8u, 0x327EF991u, 0xF1661A16u, 0x75088A23u, 0x49DAB0FEu, 0xCA0F62E5u, 0x720B5914u, 0x3B7E1FF4u
};
EncodedIntegerParameters* GetGraphicsDeviceEncoding()
{
    return &graphicsDeviceEncoding;
}

typedef unsigned int (*EncodedPacketCallback)(std::uint64_t context,
                                             std::int64_t packet);
struct GraphicsIntegerPacket
{
    unsigned int keyIdentifier;
    unsigned int operationClass;
    unsigned int valueType;
    unsigned int operation;
    unsigned int left;
    unsigned int right;
    unsigned int extraOperands[2];
    GraphicsIntegerPacket() { extraOperands[0] = 0; extraOperands[1] = 0; }
};

const unsigned int graphicsShortGreaterKeys[4] = {0x06B1FBCAu, 0xAC2F0F0Au, 0x6CEFB74Au, 0xA708DA0Au};
const unsigned int graphicsShortGreaterIdentifiers[4] = {0x4699A9CBu, 0xB0A70D0Bu, 0x2443B54Bu, 0xB30C900Bu};
struct GraphicsShortGreaterPacket : GraphicsIntegerPacket
{
    GraphicsShortGreaterPacket(const unsigned int& first, const unsigned int& second);
};

GraphicsShortGreaterPacket::GraphicsShortGreaterPacket(const unsigned int& first,
                                      const unsigned int& second)
{
#if defined(_MSC_VER)
    const unsigned int selector = static_cast<unsigned int>(
        reinterpret_cast<std::uintptr_t>(_AddressOfReturnAddress())) & 3u;
#else
    const unsigned int selector = static_cast<unsigned int>(
        reinterpret_cast<std::uintptr_t>(__builtin_frame_address(0))) & 3u;
#endif
    const unsigned int key = graphicsShortGreaterKeys[selector];
    keyIdentifier = graphicsShortGreaterIdentifiers[selector];
    operationClass = GRAPHICS_SHORT_PACKET_ID_OPERATION_CLASS;
    valueType = GRAPHICS_SHORT_PACKET_ID_VALUE_TYPE;
    operation = GRAPHICS_SHORT_PACKET_ID_GREATER;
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

struct GraphicsShortGreaterOperation
{
    short operator()(short left, short right);
};

short GraphicsShortGreaterOperation::operator()(short left, short right)
{
    return left > right ? 1 : 0;
}

unsigned int EvaluateGraphicsShortGreater(unsigned int first, unsigned int second)
{
    EncodedIntegerParameters* parameters = GetGraphicsShortEncoding();
    const unsigned int left = DecodeInteger(parameters, first);
    const unsigned int right = DecodeInteger(parameters, second);
    unsigned int result = static_cast<unsigned int>(static_cast<int>(
        GraphicsShortGreaterOperation()(static_cast<short>(left), static_cast<short>(right))));
    result = CompleteEncodedOperation(3u, 18u, left, right, result);
    return EncodeInteger(parameters, result);
}

const unsigned int graphicsIntegerMultiplyKeys[4] = {0xBB6A644Bu, 0x88B2214Bu, 0xFD15314Bu, 0xAB02C50Bu};
const unsigned int graphicsIntegerMultiplyIdentifiers[4] = {0xF3E26C4Bu, 0xCCB6334Bu, 0xE511234Bu, 0xA3AEDF0Bu};
struct GraphicsIntegerMultiplyPacket : GraphicsIntegerPacket
{
    GraphicsIntegerMultiplyPacket(const unsigned int& first, const unsigned int& second);
};

GraphicsIntegerMultiplyPacket::GraphicsIntegerMultiplyPacket(const unsigned int& first,
                                      const unsigned int& second)
{
    const unsigned int selector = CpuInstructions::ReadTimestampLow() & 3u;
    const unsigned int key = graphicsIntegerMultiplyKeys[selector];
    keyIdentifier = graphicsIntegerMultiplyIdentifiers[selector];
    operationClass = GRAPHICS_INTEGER_PACKET_ID_OPERATION_CLASS;
    valueType = GRAPHICS_INTEGER_PACKET_ID_VALUE_TYPE;
    operation = GRAPHICS_INTEGER_PACKET_ID_MULTIPLY;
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

struct GraphicsIntegerMultiplyOperation
{
    unsigned int operator()(unsigned int left, unsigned int right);
};

unsigned int GraphicsIntegerMultiplyOperation::operator()(unsigned int left, unsigned int right)
{
    return left * right;
}

unsigned int EvaluateGraphicsIntegerMultiply(unsigned int first, unsigned int second)
{
    EncodedIntegerParameters* parameters = GetGraphicsIntegerEncoding();
    const unsigned int left = DecodeInteger(parameters, first);
    const unsigned int right = DecodeInteger(parameters, second);
    unsigned int result = GraphicsIntegerMultiplyOperation()(left, right);
    result = CompleteEncodedOperation(6u, 4u, left, right, result);
    return EncodeInteger(parameters, result);
}

const unsigned int graphicsShortCopyKeys[4] = {0x95E7DF8Au, 0x2A6838CAu, 0x9133590Au, 0x496BC34Au};
const unsigned int graphicsShortCopyIdentifiers[4] = {0xC94FDD8Bu, 0x326072CBu, 0x893F0B0Bu, 0x0167914Bu};
struct GraphicsShortCopyPacket : GraphicsIntegerPacket
{
    GraphicsShortCopyPacket(const unsigned int& first, const unsigned int& second);
};

GraphicsShortCopyPacket::GraphicsShortCopyPacket(const unsigned int& first,
                                      const unsigned int& second)
{
    const unsigned int selector = static_cast<unsigned int>(
        reinterpret_cast<std::uintptr_t>(&first)) & 3u;
    const unsigned int key = graphicsShortCopyKeys[selector];
    keyIdentifier = graphicsShortCopyIdentifiers[selector];
    operationClass = GRAPHICS_SHORT_PACKET_ID_OPERATION_CLASS;
    valueType = GRAPHICS_SHORT_PACKET_ID_VALUE_TYPE;
    operation = GRAPHICS_SHORT_PACKET_ID_COPY;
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

struct GraphicsShortCopyOperation
{
    short operator()(short left, short right);
};

short GraphicsShortCopyOperation::operator()(short leftValue, short right)
{
    return right;
}

unsigned int EvaluateGraphicsShortCopy(unsigned int first, unsigned int second)
{
    EncodedIntegerParameters* parameters = GetGraphicsShortEncoding();
    const unsigned int left = DecodeInteger(parameters, first);
    const unsigned int right = DecodeInteger(parameters, second);
    unsigned int result = static_cast<unsigned int>(static_cast<int>(
        GraphicsShortCopyOperation()(static_cast<short>(left), static_cast<short>(right))));
    result = CompleteEncodedOperation(3u, 1u, left, right, result);
    result = static_cast<unsigned int>(static_cast<int>(static_cast<short>(second)));
    return EncodeInteger(parameters, result);
}

const unsigned int graphicsDeviceCommandKeys[4] = {0x3E69814Fu, 0x5E2CF14Fu, 0xF6B3354Fu, 0x633EEB4Fu};
const unsigned int graphicsDeviceCommandIdentifiers[4] = {0x6A41934Bu, 0x5204E34Bu, 0xAABB7F4Bu, 0x631AF94Bu};
struct GraphicsDeviceCommandPacket : GraphicsIntegerPacket
{
    GraphicsDeviceCommandPacket(const unsigned int& first, const unsigned int& second);
};

GraphicsDeviceCommandPacket::GraphicsDeviceCommandPacket(const unsigned int& first,
                                      const unsigned int& second)
{
    const unsigned int selector = static_cast<unsigned int>(
        reinterpret_cast<std::uintptr_t>(&first)) & 3u;
    const unsigned int key = graphicsDeviceCommandKeys[selector];
    keyIdentifier = graphicsDeviceCommandIdentifiers[selector];
    operationClass = GRAPHICS_DEVICE_PACKET_ID_OPERATION_CLASS;
    valueType = GRAPHICS_DEVICE_PACKET_ID_VALUE_TYPE;
    operation = GRAPHICS_DEVICE_PACKET_ID_COMMAND;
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

struct GraphicsDeviceCommandOperation
{
    unsigned int operator()(unsigned int left, unsigned int right);
};

unsigned int GraphicsDeviceCommandOperation::operator()(unsigned int left, unsigned int right)
{
    return left ^ right;
}

unsigned int EvaluateGraphicsDeviceCommand(unsigned int first, unsigned int second)
{
    EncodedIntegerParameters* parameters = GetGraphicsDeviceEncoding();
    const unsigned int left = DecodeInteger(parameters, first);
    const unsigned int right = DecodeInteger(parameters, second);
    unsigned int result = GraphicsDeviceCommandOperation()(left, right);
    result = CompleteEncodedOperation(6u, 22u, left, right, result);
    if (left == 1u)
        parameters->lowerMultiplier = 0;
    return EncodeInteger(parameters, result);
}

const unsigned int graphicsDeviceCopyKeys[4] = {0xEF4E364Fu, 0x989A214Fu, 0xB911314Fu, 0xAF2A950Fu};
const unsigned int graphicsDeviceCopyIdentifiers[4] = {0xF3E26C4Bu, 0xCCB6334Bu, 0xE511234Bu, 0xA3AEDF0Bu};
struct GraphicsDeviceCopyPacket : GraphicsIntegerPacket
{
    GraphicsDeviceCopyPacket(const unsigned int& first, const unsigned int& second);
};

GraphicsDeviceCopyPacket::GraphicsDeviceCopyPacket(const unsigned int& first,
                                      const unsigned int& second)
{
    const unsigned int selector = CpuInstructions::ReadTimestampLow() & 3u;
    const unsigned int key = graphicsDeviceCopyKeys[selector];
    keyIdentifier = graphicsDeviceCopyIdentifiers[selector];
    operationClass = GRAPHICS_DEVICE_PACKET_ID_OPERATION_CLASS;
    valueType = GRAPHICS_DEVICE_PACKET_ID_VALUE_TYPE;
    operation = GRAPHICS_DEVICE_PACKET_ID_COPY;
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

struct GraphicsDeviceCopyOperation
{
    unsigned int operator()(unsigned int left, unsigned int right);
};

unsigned int GraphicsDeviceCopyOperation::operator()(unsigned int leftValue, unsigned int right)
{
    return right;
}

unsigned int EvaluateGraphicsDeviceCopy(unsigned int first, unsigned int second)
{
    EncodedIntegerParameters* parameters = GetGraphicsDeviceEncoding();
    const unsigned int left = DecodeInteger(parameters, first);
    const unsigned int right = DecodeInteger(parameters, second);
    unsigned int result = GraphicsDeviceCopyOperation()(left, right);
    result = CompleteEncodedOperation(6u, 1u, left, right, result);
    result = second;
    return EncodeInteger(parameters, result);
}

const unsigned int graphicsIntegerCommandKeys[4] = {0xA4405E4Bu, 0x03D91F0Bu, 0x5F62F54Bu, 0x62C5C14Bu};
const unsigned int graphicsIntegerCommandIdentifiers[4] = {0xA068164Bu, 0x4359050Bu, 0x5BC6AF4Bu, 0x6A41934Bu};
struct GraphicsIntegerCommandPacket : GraphicsIntegerPacket
{
    GraphicsIntegerCommandPacket(const unsigned int& first, const unsigned int& second);
};

GraphicsIntegerCommandPacket::GraphicsIntegerCommandPacket(const unsigned int& first,
                                      const unsigned int& second)
{
#if defined(_MSC_VER)
    const unsigned int selector = static_cast<unsigned int>(
        reinterpret_cast<std::uintptr_t>(_AddressOfReturnAddress())) & 3u;
#else
    const unsigned int selector = static_cast<unsigned int>(
        reinterpret_cast<std::uintptr_t>(__builtin_frame_address(0))) & 3u;
#endif
    const unsigned int key = graphicsIntegerCommandKeys[selector];
    keyIdentifier = graphicsIntegerCommandIdentifiers[selector];
    operationClass = GRAPHICS_INTEGER_PACKET_ID_OPERATION_CLASS;
    valueType = GRAPHICS_INTEGER_PACKET_ID_VALUE_TYPE;
    operation = GRAPHICS_INTEGER_PACKET_ID_COMMAND;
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

struct GraphicsIntegerCommandOperation
{
    unsigned int operator()(unsigned int left, unsigned int right);
};

unsigned int GraphicsIntegerCommandOperation::operator()(unsigned int left, unsigned int right)
{
    return left ^ right;
}

unsigned int EvaluateGraphicsIntegerCommand(unsigned int first, unsigned int second)
{
    EncodedIntegerParameters* parameters = GetGraphicsIntegerEncoding();
    const unsigned int left = DecodeInteger(parameters, first);
    const unsigned int right = DecodeInteger(parameters, second);
    unsigned int result = GraphicsIntegerCommandOperation()(left, right);
    result = CompleteEncodedOperation(6u, 22u, left, right, result);
    if (left == 1u)
        parameters->lowerMultiplier = 0;
    return EncodeInteger(parameters, result);
}

const unsigned int graphicsIntegerCopyKeys[4] = {0x01B55C8Bu, 0x8C93D1CBu, 0xE23E2E8Bu, 0xBB6A644Bu};
const unsigned int graphicsIntegerCopyIdentifiers[4] = {0x0119148Bu, 0xC49B83CBu, 0xA216268Bu, 0xF3E26C4Bu};
struct GraphicsIntegerCopyPacket : GraphicsIntegerPacket
{
    GraphicsIntegerCopyPacket(const unsigned int& first, const unsigned int& second);
};

GraphicsIntegerCopyPacket::GraphicsIntegerCopyPacket(const unsigned int& first,
                                      const unsigned int& second)
{
    const unsigned int selector = static_cast<unsigned int>(
        reinterpret_cast<std::uintptr_t>(&first)) & 3u;
    const unsigned int key = graphicsIntegerCopyKeys[selector];
    keyIdentifier = graphicsIntegerCopyIdentifiers[selector];
    operationClass = GRAPHICS_INTEGER_PACKET_ID_OPERATION_CLASS;
    valueType = GRAPHICS_INTEGER_PACKET_ID_VALUE_TYPE;
    operation = GRAPHICS_INTEGER_PACKET_ID_COPY;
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

struct GraphicsIntegerCopyOperation
{
    unsigned int operator()(unsigned int left, unsigned int right);
};

unsigned int GraphicsIntegerCopyOperation::operator()(unsigned int leftValue, unsigned int right)
{
    return right;
}

unsigned int EvaluateGraphicsIntegerCopy(unsigned int first, unsigned int second)
{
    EncodedIntegerParameters* parameters = GetGraphicsIntegerEncoding();
    const unsigned int left = DecodeInteger(parameters, first);
    const unsigned int right = DecodeInteger(parameters, second);
    unsigned int result = GraphicsIntegerCopyOperation()(left, right);
    result = CompleteEncodedOperation(6u, 1u, left, right, result);
    result = second;
    return EncodeInteger(parameters, result);
}

const unsigned int graphicsShortDecodeKeys[4] = {0x990839CAu, 0x97873E4Au, 0x9428AF0Au, 0x3E71AA4Au};
const unsigned int graphicsShortDecodeIdentifiers[4] = {0x99AC6BCBu, 0xCB03644Bu, 0xD8A8AD0Bu, 0x32FDE04Bu};
struct GraphicsShortDecodePacket : GraphicsIntegerPacket
{
    GraphicsShortDecodePacket(const unsigned int& first, const unsigned int& second);
};

GraphicsShortDecodePacket::GraphicsShortDecodePacket(const unsigned int& first,
                                      const unsigned int& second)
{
    const unsigned int selector = static_cast<unsigned int>(
        reinterpret_cast<std::uintptr_t>(&first)) & 3u;
    const unsigned int key = graphicsShortDecodeKeys[selector];
    keyIdentifier = graphicsShortDecodeIdentifiers[selector];
    operationClass = GRAPHICS_SHORT_PACKET_ID_OPERATION_CLASS;
    valueType = GRAPHICS_SHORT_PACKET_ID_VALUE_TYPE;
    operation = GRAPHICS_SHORT_PACKET_ID_DECODE;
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

struct GraphicsShortDecodeOperation
{
    short operator()(short left, short right);
};

short GraphicsShortDecodeOperation::operator()(short left, short rightValue)
{
    return left;
}

unsigned int EvaluateGraphicsShortDecode(unsigned int first, unsigned int second)
{
    EncodedIntegerParameters* parameters = GetGraphicsShortEncoding();
    const unsigned int left = DecodeInteger(parameters, first);
    const unsigned int right = DecodeInteger(parameters, second);
    unsigned int result = static_cast<unsigned int>(static_cast<int>(
        GraphicsShortDecodeOperation()(static_cast<short>(left), static_cast<short>(right))));
    result = CompleteEncodedOperation(3u, 13u, left, right, result);
    return left;
}

const unsigned int graphicsDeviceAddKeys[4] = {0x989A214Fu, 0xB911314Fu, 0xAF2A950Fu, 0x5988894Fu};
const unsigned int graphicsDeviceAddIdentifiers[4] = {0xCCB6334Bu, 0xE511234Bu, 0xA3AEDF0Bu, 0x5D049B4Bu};
struct GraphicsDeviceAddPacket : GraphicsIntegerPacket
{
    GraphicsDeviceAddPacket(const unsigned int& first, const unsigned int& second);
};

GraphicsDeviceAddPacket::GraphicsDeviceAddPacket(const unsigned int& first,
                                      const unsigned int& second)
{
    const unsigned int selector = static_cast<unsigned int>(
        reinterpret_cast<std::uintptr_t>(&first)) & 3u;
    const unsigned int key = graphicsDeviceAddKeys[selector];
    keyIdentifier = graphicsDeviceAddIdentifiers[selector];
    operationClass = GRAPHICS_DEVICE_PACKET_ID_OPERATION_CLASS;
    valueType = GRAPHICS_DEVICE_PACKET_ID_VALUE_TYPE;
    operation = GRAPHICS_DEVICE_PACKET_ID_ADD;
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

struct GraphicsDeviceAddOperation
{
    unsigned int operator()(unsigned int left, unsigned int right);
};

unsigned int GraphicsDeviceAddOperation::operator()(unsigned int left, unsigned int right)
{
    return left + right;
}

unsigned int EvaluateGraphicsDeviceAdd(unsigned int first, unsigned int second)
{
    EncodedIntegerParameters* parameters = GetGraphicsDeviceEncoding();
    const unsigned int left = DecodeInteger(parameters, first);
    const unsigned int right = DecodeInteger(parameters, second);
    unsigned int result = GraphicsDeviceAddOperation()(left, right);
    result = CompleteEncodedOperation(6u, 2u, left, right, result);
    return EncodeInteger(parameters, result);
}

const unsigned int graphicsIntegerDecodeKeys[4] = {0xE33BB40Bu, 0x5EB5BBCBu, 0xB423170Bu, 0x30EBEF4Bu};
const unsigned int graphicsIntegerDecodeIdentifiers[4] = {0xEB9FBC0Bu, 0x4699A9CBu, 0xB0A70D0Bu, 0x2443B54Bu};
struct GraphicsIntegerDecodePacket : GraphicsIntegerPacket
{
    GraphicsIntegerDecodePacket(const unsigned int& first, const unsigned int& second);
};

GraphicsIntegerDecodePacket::GraphicsIntegerDecodePacket(const unsigned int& first,
                                      const unsigned int& second)
{
    const unsigned int selector = static_cast<unsigned int>(
        reinterpret_cast<std::uintptr_t>(&first)) & 3u;
    const unsigned int key = graphicsIntegerDecodeKeys[selector];
    keyIdentifier = graphicsIntegerDecodeIdentifiers[selector];
    operationClass = GRAPHICS_INTEGER_PACKET_ID_OPERATION_CLASS;
    valueType = GRAPHICS_INTEGER_PACKET_ID_VALUE_TYPE;
    operation = GRAPHICS_INTEGER_PACKET_ID_DECODE;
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

struct GraphicsIntegerDecodeOperation
{
    unsigned int operator()(unsigned int left, unsigned int right);
};

unsigned int GraphicsIntegerDecodeOperation::operator()(unsigned int left, unsigned int rightValue)
{
    return left;
}

unsigned int EvaluateGraphicsIntegerDecode(unsigned int first, unsigned int second)
{
    EncodedIntegerParameters* parameters = GetGraphicsIntegerEncoding();
    const unsigned int left = DecodeInteger(parameters, first);
    const unsigned int right = DecodeInteger(parameters, second);
    unsigned int result = GraphicsIntegerDecodeOperation()(left, right);
    result = CompleteEncodedOperation(6u, 13u, left, right, result);
    return left;
}

}

unsigned int GreaterEncodedGraphicsShorts(unsigned int left, unsigned int right)
{
    const std::uint32_t callbackWord = static_cast<std::uint32_t>(graphicsShortEncodedDispatcher);
    if (callbackWord || static_cast<std::uint32_t>(graphicsShortEncodedDispatcher >> 32))
    {
        const std::uint64_t context = graphicsShortEncodedDispatchContext;
        GraphicsShortGreaterPacket packet(left, right);
        const std::int64_t packetAddress = static_cast<std::int32_t>(
            reinterpret_cast<std::uintptr_t>(&packet));
        EncodedPacketCallback callback = reinterpret_cast<EncodedPacketCallback>(
            static_cast<std::uintptr_t>(callbackWord));
        return callback(context, packetAddress);
    }
    return EvaluateGraphicsShortGreater(left, right);
}

unsigned int MultiplyEncodedGraphicsIntegers(unsigned int left, unsigned int right)
{
    const std::uint32_t callbackWord = static_cast<std::uint32_t>(graphicsIntegerEncodedDispatcher);
    if (callbackWord || static_cast<std::uint32_t>(graphicsIntegerEncodedDispatcher >> 32))
    {
        const std::uint64_t context = graphicsIntegerEncodedDispatchContext;
        GraphicsIntegerMultiplyPacket packet(left, right);
        const std::int64_t packetAddress = static_cast<std::int32_t>(
            reinterpret_cast<std::uintptr_t>(&packet));
        EncodedPacketCallback callback = reinterpret_cast<EncodedPacketCallback>(
            static_cast<std::uintptr_t>(callbackWord));
        return callback(context, packetAddress);
    }
    return EvaluateGraphicsIntegerMultiply(left, right);
}

unsigned int EncodeGraphicsShort(unsigned int left, unsigned int right)
{
    const std::uint32_t callbackWord = static_cast<std::uint32_t>(graphicsShortEncodedDispatcher);
    if (callbackWord || static_cast<std::uint32_t>(graphicsShortEncodedDispatcher >> 32))
    {
        const std::uint64_t context = graphicsShortEncodedDispatchContext;
        GraphicsShortCopyPacket packet(left, right);
        const std::int64_t packetAddress = static_cast<std::int32_t>(
            reinterpret_cast<std::uintptr_t>(&packet));
        EncodedPacketCallback callback = reinterpret_cast<EncodedPacketCallback>(
            static_cast<std::uintptr_t>(callbackWord));
        return callback(context, packetAddress);
    }
    return EvaluateGraphicsShortCopy(left, right);
}

unsigned int ApplyGraphicsDeviceCommand(unsigned int left, unsigned int right)
{
    const std::uint32_t callbackWord = static_cast<std::uint32_t>(graphicsDeviceEncodedDispatcher);
    if (callbackWord || static_cast<std::uint32_t>(graphicsDeviceEncodedDispatcher >> 32))
    {
        const std::uint64_t context = graphicsDeviceEncodedDispatchContext;
        GraphicsDeviceCommandPacket packet(left, right);
        const std::int64_t packetAddress = static_cast<std::int32_t>(
            reinterpret_cast<std::uintptr_t>(&packet));
        EncodedPacketCallback callback = reinterpret_cast<EncodedPacketCallback>(
            static_cast<std::uintptr_t>(callbackWord));
        return callback(context, packetAddress);
    }
    return EvaluateGraphicsDeviceCommand(left, right);
}

unsigned int EncodeGraphicsDeviceInteger(unsigned int left, unsigned int right)
{
    const std::uint32_t callbackWord = static_cast<std::uint32_t>(graphicsDeviceEncodedDispatcher);
    if (callbackWord || static_cast<std::uint32_t>(graphicsDeviceEncodedDispatcher >> 32))
    {
        const std::uint64_t context = graphicsDeviceEncodedDispatchContext;
        GraphicsDeviceCopyPacket packet(left, right);
        const std::int64_t packetAddress = static_cast<std::int32_t>(
            reinterpret_cast<std::uintptr_t>(&packet));
        EncodedPacketCallback callback = reinterpret_cast<EncodedPacketCallback>(
            static_cast<std::uintptr_t>(callbackWord));
        return callback(context, packetAddress);
    }
    return EvaluateGraphicsDeviceCopy(left, right);
}

unsigned int ApplyGraphicsIntegerCommand(unsigned int left, unsigned int right)
{
    const std::uint32_t callbackWord = static_cast<std::uint32_t>(graphicsIntegerEncodedDispatcher);
    if (callbackWord || static_cast<std::uint32_t>(graphicsIntegerEncodedDispatcher >> 32))
    {
        const std::uint64_t context = graphicsIntegerEncodedDispatchContext;
        GraphicsIntegerCommandPacket packet(left, right);
        const std::int64_t packetAddress = static_cast<std::int32_t>(
            reinterpret_cast<std::uintptr_t>(&packet));
        EncodedPacketCallback callback = reinterpret_cast<EncodedPacketCallback>(
            static_cast<std::uintptr_t>(callbackWord));
        return callback(context, packetAddress);
    }
    return EvaluateGraphicsIntegerCommand(left, right);
}

unsigned int EncodeGraphicsInteger(unsigned int left, unsigned int right)
{
    const std::uint32_t callbackWord = static_cast<std::uint32_t>(graphicsIntegerEncodedDispatcher);
    if (callbackWord || static_cast<std::uint32_t>(graphicsIntegerEncodedDispatcher >> 32))
    {
        const std::uint64_t context = graphicsIntegerEncodedDispatchContext;
        GraphicsIntegerCopyPacket packet(left, right);
        const std::int64_t packetAddress = static_cast<std::int32_t>(
            reinterpret_cast<std::uintptr_t>(&packet));
        EncodedPacketCallback callback = reinterpret_cast<EncodedPacketCallback>(
            static_cast<std::uintptr_t>(callbackWord));
        return callback(context, packetAddress);
    }
    return EvaluateGraphicsIntegerCopy(left, right);
}

unsigned int DecodeGraphicsShort(unsigned int left, unsigned int right)
{
    const std::uint32_t callbackWord = static_cast<std::uint32_t>(graphicsShortEncodedDispatcher);
    if (callbackWord || static_cast<std::uint32_t>(graphicsShortEncodedDispatcher >> 32))
    {
        const std::uint64_t context = graphicsShortEncodedDispatchContext;
        GraphicsShortDecodePacket packet(left, right);
        const std::int64_t packetAddress = static_cast<std::int32_t>(
            reinterpret_cast<std::uintptr_t>(&packet));
        EncodedPacketCallback callback = reinterpret_cast<EncodedPacketCallback>(
            static_cast<std::uintptr_t>(callbackWord));
        return callback(context, packetAddress);
    }
    return EvaluateGraphicsShortDecode(left, right);
}

unsigned int AddEncodedGraphicsDeviceIntegers(unsigned int left, unsigned int right)
{
    const std::uint32_t callbackWord = static_cast<std::uint32_t>(graphicsDeviceEncodedDispatcher);
    if (callbackWord || static_cast<std::uint32_t>(graphicsDeviceEncodedDispatcher >> 32))
    {
        const std::uint64_t context = graphicsDeviceEncodedDispatchContext;
        GraphicsDeviceAddPacket packet(left, right);
        const std::int64_t packetAddress = static_cast<std::int32_t>(
            reinterpret_cast<std::uintptr_t>(&packet));
        EncodedPacketCallback callback = reinterpret_cast<EncodedPacketCallback>(
            static_cast<std::uintptr_t>(callbackWord));
        return callback(context, packetAddress);
    }
    return EvaluateGraphicsDeviceAdd(left, right);
}

unsigned int DecodeGraphicsInteger(unsigned int left, unsigned int right)
{
    const std::uint32_t callbackWord = static_cast<std::uint32_t>(graphicsIntegerEncodedDispatcher);
    if (callbackWord || static_cast<std::uint32_t>(graphicsIntegerEncodedDispatcher >> 32))
    {
        const std::uint64_t context = graphicsIntegerEncodedDispatchContext;
        GraphicsIntegerDecodePacket packet(left, right);
        const std::int64_t packetAddress = static_cast<std::int32_t>(
            reinterpret_cast<std::uintptr_t>(&packet));
        EncodedPacketCallback callback = reinterpret_cast<EncodedPacketCallback>(
            static_cast<std::uintptr_t>(callbackWord));
        return callback(context, packetAddress);
    }
    return EvaluateGraphicsIntegerDecode(left, right);
}
