#pragma once
#include "eagl4supportdef.h"
namespace EAGL4Internal {
struct SymbolEntry { void* Address; };
struct FunctionEntry {
    void* (*Address)(const char*,bool&);
    FunctionEntry* Prev;
    FunctionEntry* Next;
};
}
namespace EAGL4 {
typedef void* (*DynamicUserCallback)(const char*,bool&);
extern unsigned int INIT_TABLE_SIZE;
void SetSymbolPoolDefaultSize(int);
class SymbolPool {
public:
    SymbolPool();
    ~SymbolPool();
    const char* AddSymbol(const char*,void*);
    void RemoveSymbol(const char*);
    void AddFunction(DynamicUserCallback);
    void RemoveFunction(DynamicUserCallback);
    void* Search(const char*,bool&);
    void Empty();
    int GetSize() const;
    bool IsSymbolTableValid() const;
    unsigned int GetFirstPosition() const;
    void GetNextPosition(unsigned int&) const;
    bool IsPositionAtEnd(unsigned int) const;
    const char* GetSymbolName(unsigned int) const;
    void* GetSymbolAddr(unsigned int) const;
    void FreeMemory();
private:
    unsigned int HashFunction(const char*);
    void Insert(const char*,void*);
    unsigned int GenerateCRC() const;
    unsigned int mTableSize;
    unsigned int mTableLength;
    EAGL4Internal::SymbolEntry** mpSymbolTable;
    unsigned int mSymbolTableCRC32;
    EAGL4Internal::FunctionEntry* mpFunctions;
};
}
