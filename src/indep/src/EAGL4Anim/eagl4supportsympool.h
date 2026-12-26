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
void SetSymbolPoolDefaultSize(int poolSize);
class SymbolPool {
public:
    SymbolPool();
    ~SymbolPool();
    const char* AddSymbol(const char* Name,void* Address);
    void RemoveSymbol(const char* Name);
    void AddFunction(DynamicUserCallback Address);
    void RemoveFunction(DynamicUserCallback Address);
    void* Search(const char* Name,bool& Valid);
    void Empty();
    int GetSize() const;
    bool IsSymbolTableValid() const;
    unsigned int GetFirstPosition() const;
    void GetNextPosition(unsigned int& pos) const;
    bool IsPositionAtEnd(unsigned int pos) const;
    const char* GetSymbolName(unsigned int pos) const;
    void* GetSymbolAddr(unsigned int pos) const;
    void FreeMemory();
private:
    unsigned int HashFunction(const char* Name);
    void Insert(const char* Name,void* value);
    unsigned int GenerateCRC() const;
    unsigned int mTableSize;
    unsigned int mTableLength;
    EAGL4Internal::SymbolEntry** mpSymbolTable;
    unsigned int mSymbolTableCRC32;
    EAGL4Internal::FunctionEntry* mpFunctions;
};
}
