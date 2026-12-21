#pragma once
#include "EncodedIntegerRuntime.h"

extern EncodedIntegerMutation graphicsDeviceMutation;
extern EncodedIntegerMutation graphicsIntegerMutation;
extern unsigned int* graphicsDeviceAllocation;
extern unsigned int* graphicsIntegerAllocation;

unsigned int GreaterEncodedGraphicsShorts(unsigned int left, unsigned int right);
unsigned int MultiplyEncodedGraphicsIntegers(unsigned int left, unsigned int right);
unsigned int EncodeGraphicsShort(unsigned int left, unsigned int right);
unsigned int ApplyGraphicsDeviceCommand(unsigned int left, unsigned int right);
unsigned int EncodeGraphicsDeviceInteger(unsigned int left, unsigned int right);
unsigned int ApplyGraphicsIntegerCommand(unsigned int left, unsigned int right);
unsigned int EncodeGraphicsInteger(unsigned int left, unsigned int right);
unsigned int DecodeGraphicsShort(unsigned int left, unsigned int right);
unsigned int AddEncodedGraphicsDeviceIntegers(unsigned int left, unsigned int right);
unsigned int DecodeGraphicsInteger(unsigned int left, unsigned int right);
