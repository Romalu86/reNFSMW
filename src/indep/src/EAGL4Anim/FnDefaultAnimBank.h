#pragma once
#include "eagl4AnimBank.h"
namespace EAGL4Anim {

#if defined(_MSC_VER)

class __declspec(novtable) FnAnimBank {
#else
class FnAnimBank {
#endif
public:
    virtual void Init(AnimBank* animBank) = 0;
    virtual int GetNumAnims() const = 0;
    virtual AnimMemoryMap* GetAnim(int animationIndex) = 0;
    virtual const char* GetAnimName(int i) const = 0;
    virtual AnimMemoryMap* GetAnim(const char* animationName) = 0;
    virtual int GetAnimIndex(const char* name) = 0;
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
