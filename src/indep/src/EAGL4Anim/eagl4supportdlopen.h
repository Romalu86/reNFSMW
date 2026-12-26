#pragma once
#include "eagl4supportconspool.h"
#include <cstddef>
#include "eagl4supportdef.h"
namespace EAGL4 {
class DynamicLoader {
public:
    struct Symbol {
        Symbol() : name(0),data(0) {}
        const char* name;
        const char* type;
        void* data;
        bool isInternalRef;
    };
    static void* operator new(std::size_t size,const char* allocationName)
    {
        return EAGL4Internal::EAGL4Malloc(size,0);
    }
    static void operator delete(void* memory,std::size_t size)
    {
        EAGL4Internal::EAGL4Free(memory,size);
    }
    static void SetVersionCheck(bool versionCheck);
    DynamicLoader(void* d,unsigned int len,DynamicUserCallback pSearchFunction);
    DynamicLoader(void* d,unsigned int len,void* r,bool delayResolve,DynamicUserCallback pSearchFunction);
    ~DynamicLoader();
    void Release();
    void Resolve();
    void ReResolve(void* pNewAddr);
    bool GetAddr(const char* type,const char* name,void*& result) const;
    int GetIndex(const char* name) const;
    Symbol GetSymbol(int i) const;
    int GetCount() const;
    void* GetElfData() const;
    bool GetNextSymbol(const char* type,int& iIndex,Symbol& result) const;
    bool GetNextAddr(const char* type,int& iIndex,void*& addr) const;
    bool IsResolved();
    static void RegisterShapes(char* libraryName);
    static void UnRegisterShapes(char* libraryName);
    static const char* RegisterVar(const char* name,void* addr);
    static void UnRegisterVar(const char* name);
    static void* GetRegisteredVar(const char* name,bool& valid);
    static SymbolPool gSymbolPool;
    static ConstructorPool gConsPool;
    static RuntimeAllocConstructorPool gRuntimeAllocConsPool;
    static char ModelType[],BBoxType[],TARType[],ShapeType[],AnimBankType[],BoneType[],SkeletonType[],MorphType[],VersionType[],AnimClipSetType[],AnimIdType[],PosePaletteBankType[];
private:
    struct DestructorEntry;
    struct RuntimeAllocDestructorEntry;
    void AddPatchAddress(void* pPatchAddress);
    void* ELFAddr(unsigned int offset);
    void Initialize(DynamicUserCallback pSearchFunction);
    void RunConstructors();
    void RunDestructors();
    bool DoVersionCheck();
    void* handle;
    int nDestructors;
    DestructorEntry* destructors;
    RuntimeAllocDestructorEntry* RuntimeAllocDestructors;
    char* mpData;
    unsigned int mDataLen;
    char* mpReloc;
    DynamicUserCallback mSearchCallback;
    int mNumPatchAddresses;
    int mMaxPatchAddresses;
    unsigned int** mpPatchAddresses32;
    static int kDefaultMaxPatchAddresses;
    static bool VersionCheck;
    bool mIsResolved;
};
}
