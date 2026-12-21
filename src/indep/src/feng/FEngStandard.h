#pragma once
#include <cstring>

extern int FEngMemoryPoolNumber;
extern void* pFEngMemoryPoolMemory;
extern int FEngMemoryPoolSize;
extern int FEngMemoryPoolHighwaterWarning;
extern int FEngMemoryPoolTracingEnabled;
void InitFEngMemoryPool();
void CloseFEngMemoryPool();
void* FEngMalloc(unsigned int size);
void* FEngMalloc(unsigned int size, const char* file, int line);
void FEngFree(void* memory);
void FEngMemCpy(void* destination, const void* source, int length);
void FEngMemSet(void* destination, int value, int length);
void FEngMemMove(void* destination, const void* source, int length);
void FEngStrCpy(char* destination, const char* source);
int FEngStrLen(const char* source);
int FEngStrCmp(const char* first, const char* second);
int FEngStrICmp(const char* first, const char* second);
float FEngAbs(float value);
float FEngSqrt(float value);
float FEngSin(float value);
float FEngACos(float value);

inline void FEngMemCpy(void* destination, const void* source, int length)
{ std::memcpy(destination, source, static_cast<unsigned int>(length)); }

inline void FEngMemSet(void* destination, int value, int length)
{ std::memset(destination, value, static_cast<unsigned int>(length)); }
