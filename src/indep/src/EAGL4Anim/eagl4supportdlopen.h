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
    static void* operator new(std::size_t size,const char*)
    {
        return EAGL4Internal::EAGL4Malloc(size,0);
    }
    static void operator delete(void* memory,std::size_t size)
    {
        EAGL4Internal::EAGL4Free(memory,size);
    }
    static void SetVersionCheck(bool);
    DynamicLoader(void*,unsigned int,DynamicUserCallback);
    DynamicLoader(void*,unsigned int,void*,bool,DynamicUserCallback);
    ~DynamicLoader();
    void Release();
    void Resolve();
    void ReResolve(void*);
    bool GetAddr(const char*,const char*,void*&) const;
    int GetIndex(const char*) const;
    Symbol GetSymbol(int) const;
    int GetCount() const;
    void* GetElfData() const;
    bool GetNextSymbol(const char*,int&,Symbol&) const;
    bool GetNextAddr(const char*,int&,void*&) const;
    bool IsResolved();
    static void RegisterShapes(char*);
    static void UnRegisterShapes(char*);
    static const char* RegisterVar(const char*,void*);
    static void UnRegisterVar(const char*);
    static void* GetRegisteredVar(const char*,bool&);
    static SymbolPool gSymbolPool;
    static ConstructorPool gConsPool;
    static RuntimeAllocConstructorPool gRuntimeAllocConsPool;
    static char ModelType[],BBoxType[],TARType[],ShapeType[],AnimBankType[],BoneType[],SkeletonType[],MorphType[],VersionType[],AnimClipSetType[],AnimIdType[],PosePaletteBankType[];
private:
    struct DestructorEntry;
    struct RuntimeAllocDestructorEntry;
    void AddPatchAddress(void*);
    void* ELFAddr(unsigned int);
    void Initialize(DynamicUserCallback);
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
