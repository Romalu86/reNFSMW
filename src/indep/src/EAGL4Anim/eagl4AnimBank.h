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
    static void Constructor(void*,EAGL4::DynamicLoader*,const char*);
    static void Destructor(void*);
    int GetSize() const;
    int GetNumAnims() const { return mNumAnims; }
    const AttributeDictionary* GetAttributeDictionary() const { return mAttributeDictionary; }
    CsisDictionary* GetCsisDictionary() const;
    void SetBankStat(BankStat*);
    AnimMemoryMap* GetAnim(int i) const { return mAnims[i]; }
    const char* GetAnimName(int i) const { return mNames[i]; }
    AnimMemoryMap* GetAnim(const char* name)
    {
        const int index=GetAnimIndex(name);
        return index==-1?0:mAnims[index];
    }
    int GetAnimIndex(const char*);
    const AttributeBlock* GetAnimAttributes(int) const;
    FnAnimMemoryMap* NewFnAnim(int) const;
    static FnAnimMemoryMap* NewFnAnim(AnimMemoryMap*);
    static FnAnim* NewFnAnimByType(AnimTypeId::Type);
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
