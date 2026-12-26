#pragma once
#include "eagl4supportsympool.h"
namespace EAGL4 {
class DynamicLoader;
typedef void (*Constructor)(void*,DynamicLoader*,const char*);
typedef void (*Destructor)(void*);
typedef void* (*RuntimeAllocConstructor)(const char*,DynamicLoader*,int&,bool&,const char*);
typedef void (*RuntimeAllocDestructor)(void*,int);
class ConstructorPool {
    friend class DynamicLoader;
public:
    ConstructorPool() {}
    ~ConstructorPool();
    void AddType(const char* type,Constructor c,Destructor d);
    void RemoveType(const char* type);
    Constructor FindConstructor(const char* type);
    Destructor FindDestructor(const char* type);
    void Empty();
    void FreeMemory();
private:
    SymbolPool conspool;
    SymbolPool despool;
};
class RuntimeAllocConstructorPool {
public:
    RuntimeAllocConstructorPool() {}
    ~RuntimeAllocConstructorPool();
    void AddType(const char* type,RuntimeAllocConstructor c,RuntimeAllocDestructor d);
    void RemoveType(const char* type);
    RuntimeAllocConstructor FindConstructor(const char* type);
    RuntimeAllocDestructor FindDestructor(const char* type);
    void Empty();
    void FreeMemory();
private:
    SymbolPool conspool;
    SymbolPool despool;
};
}
