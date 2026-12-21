#pragma once

// Descriptive PC names. The native data and operations are documented in the
// recovery evidence; no original PS2 identity is claimed for this support code.
struct EncodedIntegerParameters
{
    unsigned int metadata[5];
    unsigned int mask;
    unsigned int lowerMultiplier;
    unsigned int lowerOffset;
    unsigned int lowerSecondMultiplier;
    unsigned int lowerSecondOffset;
    unsigned int upperOffset;
    unsigned int upperMultiplier;
    unsigned int upperSecondOffset;
    unsigned int upperSecondMultiplier;
};

unsigned int EncodeInteger(const EncodedIntegerParameters* parameters,
                           unsigned int value);
unsigned int DecodeInteger(const EncodedIntegerParameters* parameters,
                           unsigned int value);
unsigned int CompleteEncodedOperation(unsigned int valueType,
                                     unsigned int operation,
                                     unsigned int left, unsigned int right,
                                     unsigned int result);

// This is the complete52-byte descriptor accessed by the native callback.
struct EncodedIntegerMutation
{
    unsigned int metadata[2];
    unsigned int identifier;
    unsigned int operationCode;
    unsigned int resetIdentifier;
    unsigned int suppressIdentifier;
    unsigned int updateMode;
    unsigned int initialValue;
    unsigned int updateValue;
    unsigned int* destination;
    unsigned int allocationCount;
    unsigned int elementIndex;
    unsigned int applied;
};

struct EncodedIntegerRegistration
{
    EncodedIntegerMutation* definition;
    unsigned int** allocation;
};

#if defined(_M_IX86) || defined(__i386__)
static_assert(sizeof(EncodedIntegerParameters) == 56, "native encoding prefix");
static_assert(sizeof(EncodedIntegerMutation) == 52, "native mutation descriptor");
static_assert(sizeof(EncodedIntegerRegistration) == 8, "native registration pair");
#endif
