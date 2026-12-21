#pragma once
#include "EncodedIntegerRuntime.h"

unsigned int MultiplyGameplayEncodedIntegers(unsigned int left, unsigned int right);
unsigned int CompareGameplayEncodedIntegers(unsigned int left, unsigned int right);
unsigned int ApplyGameplayEncodedCommand(unsigned int left, unsigned int right);
unsigned int EncodeGameplayInteger(unsigned int left, unsigned int right);
unsigned int AddGameplayEncodedIntegers(unsigned int left, unsigned int right);

extern EncodedIntegerMutation gameplayIntegerMutation;
extern unsigned int* gameplayIntegerAllocation;
