#pragma once
#include <cstdint>

unsigned int MultiplyProfileEncodedIntegers(unsigned int first,unsigned int second);
unsigned int AssignProfileEncodedInteger(unsigned int first,unsigned int second);
unsigned int ReadProfileEncodedInteger(unsigned int first,unsigned int second);
extern std::uint64_t profileEncodedDispatcher;
extern std::uint64_t profileEncodedDispatchContext;
