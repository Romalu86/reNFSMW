#include "../eagl4anim/eagl4supportconspool.h"
namespace EAGL4 {
ConstructorPool::~ConstructorPool()
{
    FreeMemory();
}

void ConstructorPool::RemoveType(const char* type)
{
    conspool.RemoveSymbol(type);
    despool.RemoveSymbol(type);
}

void ConstructorPool::AddType(const char* type,Constructor c,Destructor d)
{
    conspool.AddSymbol(type,reinterpret_cast<void*>(c));
    despool.AddSymbol(type,reinterpret_cast<void*>(d));
}

Constructor ConstructorPool::FindConstructor(const char* type)
{
    bool valid;
    Constructor c=reinterpret_cast<Constructor>(conspool.Search(type,valid));
    return valid ? c : 0;
}

Destructor ConstructorPool::FindDestructor(const char* type)
{
    bool valid;
    Destructor d=reinterpret_cast<Destructor>(despool.Search(type,valid));
    return valid ? d : 0;
}

void ConstructorPool::Empty()
{
    conspool.Empty();
    despool.Empty();
}

void ConstructorPool::FreeMemory()
{
    conspool.FreeMemory();
    despool.FreeMemory();
}

RuntimeAllocConstructorPool::~RuntimeAllocConstructorPool()
{
    FreeMemory();
}

void RuntimeAllocConstructorPool::RemoveType(const char* type)
{
    conspool.RemoveSymbol(type);
    despool.RemoveSymbol(type);
}

void RuntimeAllocConstructorPool::AddType(const char* type,RuntimeAllocConstructor c,RuntimeAllocDestructor d)
{
    conspool.AddSymbol(type,reinterpret_cast<void*>(c));
    despool.AddSymbol(type,reinterpret_cast<void*>(d));
}

RuntimeAllocConstructor RuntimeAllocConstructorPool::FindConstructor(const char* type)
{
    bool valid;
    RuntimeAllocConstructor c=reinterpret_cast<RuntimeAllocConstructor>(conspool.Search(type,valid));
    return valid ? c : 0;
}

RuntimeAllocDestructor RuntimeAllocConstructorPool::FindDestructor(const char* type)
{
    bool valid;
    RuntimeAllocDestructor d=reinterpret_cast<RuntimeAllocDestructor>(despool.Search(type,valid));
    return valid ? d : 0;
}

void RuntimeAllocConstructorPool::Empty()
{
    conspool.Empty();
    despool.Empty();
}

void RuntimeAllocConstructorPool::FreeMemory()
{
    conspool.FreeMemory();
    despool.FreeMemory();
}

}
