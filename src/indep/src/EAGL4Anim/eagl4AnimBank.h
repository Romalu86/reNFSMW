#pragma once
#include "FnAnim.h"
#include "AnimMemoryMap.h"
#include "MemoryPoolManager.h"
namespace EAGL4 { class DynamicLoader; }
namespace EAGL4Anim {
class AttributeDictionary;
struct CsisDictionary;
class BankStat;
class AnimBank {
public:
    static void Constructor(void* ptr,EAGL4::DynamicLoader* loader,const char* pSymbolName);
    static void Destructor(void* ptr);
    int GetSize() const;
    int GetNumAnims() const { return mNumAnims; }
    const AttributeDictionary* GetAttributeDictionary() const { return mAttributeDictionary; }
    CsisDictionary* GetCsisDictionary() const;
    void SetBankStat(BankStat* bankStat);
    AnimMemoryMap* GetAnim(int i) const { return mAnims[i]; }
    const char* GetAnimName(int i) const { return mNames[i]; }
    AnimMemoryMap* GetAnim(const char* name)
    {
        const int index=GetAnimIndex(name);
        return index==-1?0:mAnims[index];
    }
    int GetAnimIndex(const char* name);
    const AttributeBlock* GetAnimAttributes(int i) const;
    FnAnimMemoryMap* NewFnAnim(int i) const;
    static FnAnimMemoryMap* NewFnAnim(AnimMemoryMap* animMem);
    static FnAnim* NewFnAnimByType(AnimTypeId::Type type);
    static void DeleteFnAnim(FnAnim* fnAnim) { MemoryPoolManager::DeleteFnAnim(fnAnim); }
private:
    int mSize;
    int mNumAnims;
    AttributeDictionary* mAttributeDictionary;
    CsisDictionary* mCsisDictionary;
    AnimMemoryMap** mAnims;
    const char** mNames;
    BankStat* mStat;
};
}
