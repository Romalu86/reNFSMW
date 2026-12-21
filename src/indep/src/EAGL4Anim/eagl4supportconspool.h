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
    void AddType(const char*,Constructor,Destructor);
    void RemoveType(const char*);
    Constructor FindConstructor(const char*);
    Destructor FindDestructor(const char*);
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
    void AddType(const char*,RuntimeAllocConstructor,RuntimeAllocDestructor);
    void RemoveType(const char*);
    RuntimeAllocConstructor FindConstructor(const char*);
    RuntimeAllocDestructor FindDestructor(const char*);
    void Empty();
    void FreeMemory();
private:
    SymbolPool conspool;
    SymbolPool despool;
};
}
