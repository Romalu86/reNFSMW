#pragma once
#include "eagl4AnimBank.h"
namespace EAGL4Anim {
// Original FnAnimBank dependency declaration in this proven consumer header.
// No original FnAnimBank owner path is inferred from the supplementary repo.
#if defined(_MSC_VER)
// PC constructors retain only the derived vptr. Avoid emitting an unused
// host base vtable during construction of the concrete bank.
class __declspec(novtable) FnAnimBank {
#else
class FnAnimBank {
#endif
public:
    virtual void Init(AnimBank*) = 0;
    virtual int GetNumAnims() const = 0;
    virtual AnimMemoryMap* GetAnim(int) = 0;
    virtual const char* GetAnimName(int) const = 0;
    virtual AnimMemoryMap* GetAnim(const char*) = 0;
    virtual int GetAnimIndex(const char*) = 0;
    virtual const AttributeDictionary* GetAttributeDictionary() const = 0;
};
class FnDefaultAnimBank : public FnAnimBank {
public:
    FnDefaultAnimBank() : mpAnimBank(0) {}
    virtual ~FnDefaultAnimBank() {}
    virtual void Init(AnimBank* bank) { mpAnimBank=bank; }
    virtual int GetNumAnims() const { return mpAnimBank->GetNumAnims(); }
    virtual AnimMemoryMap* GetAnim(int i) { return mpAnimBank->GetAnim(i); }
    virtual const char* GetAnimName(int i) const { return mpAnimBank->GetAnimName(i); }
    virtual AnimMemoryMap* GetAnim(const char* name) { return mpAnimBank->GetAnim(name); }
    virtual int GetAnimIndex(const char* name) { return mpAnimBank->GetAnimIndex(name); }
    virtual const AttributeDictionary* GetAttributeDictionary() const { return mpAnimBank->GetAttributeDictionary(); }
private:
    AnimBank* mpAnimBank;
};
}
