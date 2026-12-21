#pragma once
#include <stdint.h>
unsigned int stringhash32(const char* text);
unsigned int stringhash32(const void* data, unsigned int size);
unsigned int stringhash32(const void* data, unsigned int size, unsigned int seed);
uint64_t stringhash64(const char* text);
uint64_t stringhash64(const void* data, unsigned int size);
uint64_t stringhash64(const void* data, unsigned int size, uint64_t seed);
