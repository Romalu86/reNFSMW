#include "../Identifiers/AnimationFlags.hpp"
#include "../eagl4anim/eagl4supportsympool.h"
#include <cstring>
namespace EAGL4 {
unsigned int INIT_TABLE_SIZE=256;
void SetSymbolPoolDefaultSize(int poolSize) { INIT_TABLE_SIZE=static_cast<unsigned int>(poolSize); }

SymbolPool::SymbolPool()
{
    mTableSize=0;
    mTableLength=INIT_TABLE_SIZE;
    mpSymbolTable=0;
    mpFunctions=0;
}

void SymbolPool::FreeMemory()
{
    Empty();
    if (mpSymbolTable) {
        EAGL4Internal::EAGL4Free(mpSymbolTable,mTableLength*4u);
        mpSymbolTable=0;
    }
}

SymbolPool::~SymbolPool()
{
    Empty();
    if (mpSymbolTable) {
        EAGL4Internal::EAGL4Free(mpSymbolTable,mTableLength*4u);
        mpSymbolTable=0;
    }
}

unsigned int SymbolPool::HashFunction(const char* Name)
{
    unsigned int val1=0;
    while (*Name) {
        const unsigned int c=static_cast<unsigned int>(static_cast<int>(static_cast<signed char>(*Name)));
        val1^=(val1<<5)^c;
        ++Name;
    }
    return val1%mTableLength;
}

void SymbolPool::Insert(const char* Name,void* value)
{
    if (!mpSymbolTable) {
        mTableLength=INIT_TABLE_SIZE;
        mpSymbolTable=static_cast<EAGL4Internal::SymbolEntry**>(EAGL4Internal::EAGL4Malloc(mTableLength*4u,"EAGL4::SymbolPool::mpSymbolTable"));
        for (unsigned int i=0;i<mTableLength;++i) mpSymbolTable[i]=0;
    }
    unsigned int index=HashFunction(Name);
    EAGL4Internal::SymbolEntry** table=mpSymbolTable;
    const unsigned int length=mTableLength;
    while (table[index]) {
        ++index;
        if (index>=length) index=0;
    }
    table[index]=static_cast<EAGL4Internal::SymbolEntry*>(value);
    const unsigned int oldLength=mTableLength;
    ++mTableSize;
    if (mTableSize>=oldLength) {
        EAGL4Internal::SymbolEntry** oldTable=mpSymbolTable;
        mTableLength=oldLength*2u;
        mpSymbolTable=static_cast<EAGL4Internal::SymbolEntry**>(EAGL4Internal::EAGL4Malloc(mTableLength*4u,"EAGL4::SymbolPool::mpSymbolTable"));
        for (unsigned int i=0;i<mTableLength;++i) mpSymbolTable[i]=0;
        mTableSize=0;
        for (int i=0;i<static_cast<int>(oldLength);++i) {
            EAGL4Internal::SymbolEntry* symbolEntry=oldTable[i];
            Insert(reinterpret_cast<const char*>(symbolEntry+1),symbolEntry);
        }
        if (oldTable) EAGL4Internal::EAGL4Free(oldTable,oldLength);
    }
}

#pragma optimize("a", on)
const char* SymbolPool::AddSymbol(const char* Name,void* Address)
{
    EAGL4Internal::SymbolEntry* p=static_cast<EAGL4Internal::SymbolEntry*>(EAGL4Internal::EAGL4Malloc(static_cast<unsigned int>(std::strlen(Name))+5u,"EAGL4::SymbolEntry"));
    p->Address=Address;
    char* symbolText=reinterpret_cast<char*>(p+1);
    const char* src=Name;
    char* dst=symbolText;
    do { *dst++=*src; } while (*src++);
    Insert(Name,p);
    return symbolText;
}
#pragma optimize("", on)

void SymbolPool::RemoveSymbol(const char* Name)
{
    EAGL4Internal::SymbolEntry** table=mpSymbolTable;
    if (!table) return;
    unsigned int index=HashFunction(Name);
    unsigned int count=0;
    for (;;) {
        EAGL4Internal::SymbolEntry* pSymbol=table[index];
        if (pSymbol && std::strcmp(Name,reinterpret_cast<const char*>(pSymbol+1))==0) break;
        if (count>mTableLength) return;
        ++index;
        if (index>=mTableLength) index=0;
        ++count;
    }
    EAGL4Internal::SymbolEntry* pSymbol=table[index];
    if (pSymbol) {
        EAGL4Internal::EAGL4Free(pSymbol,static_cast<unsigned int>(std::strlen(reinterpret_cast<const char*>(pSymbol+1)))+5u);
        mpSymbolTable[index]=0;
        --mTableSize;
    }
}

void SymbolPool::AddFunction(DynamicUserCallback Address)
{
    EAGL4Internal::FunctionEntry* n=static_cast<EAGL4Internal::FunctionEntry*>(EAGL4Internal::EAGL4Malloc(12,0));
    n->Address=Address;
    n->Next=mpFunctions;
    n->Prev=0;
    if (mpFunctions) mpFunctions->Prev=n;
    mpFunctions=n;
}

void SymbolPool::RemoveFunction(DynamicUserCallback Address)
{
    EAGL4Internal::FunctionEntry* pFunction=mpFunctions;
    while (pFunction) {
        if (pFunction->Address==Address) {
            if (pFunction->Prev) pFunction->Prev->Next=pFunction->Next;
            else mpFunctions=pFunction->Next;
            if (pFunction->Next) pFunction->Next->Prev=pFunction->Prev;
            EAGL4Internal::EAGL4Free(pFunction,12);
            return;
        }
        pFunction=pFunction->Next;
    }
}

void* SymbolPool::Search(const char* Name,bool& Valid)
{
    EAGL4Internal::SymbolEntry** table=mpSymbolTable;
    if (!table) { Valid=false; return 0; }
    unsigned int index=HashFunction(Name);
    unsigned int count=0;
    for (;;) {
        EAGL4Internal::SymbolEntry* pSymbol=table[index];
        if (pSymbol && std::strcmp(Name,reinterpret_cast<const char*>(pSymbol+1))==0) break;
        if (count>mTableLength) { Valid=false; return 0; }
        ++index;
        if (index>=mTableLength) index=0;
        ++count;
    }
    EAGL4Internal::SymbolEntry* pSymbol=table[index];
    if (pSymbol) { Valid=true; return pSymbol->Address; }
    Valid=false;
    EAGL4Internal::FunctionEntry* pFunction=mpFunctions;
    void* result=0;
    while (pFunction && !result) {
        result=pFunction->Address(Name,Valid);
        pFunction=pFunction->Next;
    }
    return result;
}

void SymbolPool::Empty()
{
    if (mpSymbolTable) {
        for (unsigned int i=0;i<mTableLength;++i) {
            EAGL4Internal::SymbolEntry* pSymbol=mpSymbolTable[i];
            if (pSymbol) EAGL4Internal::EAGL4Free(pSymbol,static_cast<unsigned int>(std::strlen(reinterpret_cast<const char*>(pSymbol+1)))+5u);
            mpSymbolTable[i]=0;
        }
    }
    mTableSize=0;
    while (mpFunctions) {
        EAGL4Internal::FunctionEntry* functionEntry=mpFunctions;
        mpFunctions=functionEntry->Next;
        EAGL4Internal::EAGL4Free(functionEntry,12);
    }
    mpFunctions=0;
}

unsigned int SymbolPool::GenerateCRC() const
{
    return EAGL_SYMBOL_POOL_EMPTY_CRC;
}

bool SymbolPool::IsSymbolTableValid() const
{
    return true;
}

unsigned int SymbolPool::GetFirstPosition() const
{
    unsigned int pos;
    for (pos = 0; pos < mTableLength; ++pos)
    {
        if (mpSymbolTable[pos])
            break;
    }
    return pos;
}

void SymbolPool::GetNextPosition(unsigned int& pos) const
{
    ++pos;
    while (pos<mTableLength && !mpSymbolTable[pos]) ++pos;
}

bool SymbolPool::IsPositionAtEnd(unsigned int pos) const
{
    return pos>=mTableLength;
}

const char* SymbolPool::GetSymbolName(unsigned int pos) const
{
    return reinterpret_cast<const char*>(mpSymbolTable[pos]+1);
}

void* SymbolPool::GetSymbolAddr(unsigned int pos) const
{
    return mpSymbolTable[pos]->Address;
}

}
