#include "../eagl4anim/AnimUtil.h"
#include "../eagl4anim/CompoundChannel.h"
#include "../eagl4anim/StatelessQ.h"
#include "../eagl4anim/StatelessF3.h"
#include <cstring>
#include <cstdint>
namespace EAGL4Anim {
static bool GetAttributeInternal(FnDefaultAnimBank& bank,int animIndex,AttributeId id,void*& result)
{
    AnimMemoryMap* map=bank.GetAnim(animIndex);
    const AnimTypeId type=map->GetType();
    switch (static_cast<int>(type.GetType())) {
    case AnimTypeId::ANIM_COMPOUND:
        if (static_cast<CompoundChannel*>(map)->GetAttributeBlock()) return static_cast<CompoundChannel*>(map)->GetAttributeBlock()->GetAttribute(id,result);
        break;
    case AnimTypeId::ANIM_STATELESSF3:
        if (static_cast<StatelessF3*>(map)->GetAttributeBlock()) return static_cast<StatelessF3*>(map)->GetAttributeBlock()->GetAttribute(id,result);
        break;
    case AnimTypeId::ANIM_STATELESSQ:
        if (static_cast<StatelessQ*>(map)->GetAttributeBlock()) return static_cast<StatelessQ*>(map)->GetAttributeBlock()->GetAttribute(id,result);
        break;
    }
    return false;
}
bool GetAttribute(FnDefaultAnimBank& bank,int animIndex,AttributeId id,float& result)
{
    void* r;
    if (GetAttributeInternal(bank,animIndex,id,r)) {
        result=*reinterpret_cast<const volatile float*>(&r);
        return true;
    }
    return false;
}
bool GetAttribute(FnDefaultAnimBank& bank,int animIndex,AttributeId id,unsigned short& result)
{
    void* r;
    if (GetAttributeInternal(bank,animIndex,id,r)) {
        result=static_cast<unsigned short>(reinterpret_cast<std::uintptr_t>(r));
        return true;
    }
    return false;
}
bool GetAttribute(FnDefaultAnimBank& bank,int animIndex,AttributeId id,short& result)
{
    void* r;
    if (GetAttributeInternal(bank,animIndex,id,r)) {
        result=static_cast<short>(reinterpret_cast<std::uintptr_t>(r));
        return true;
    }
    return false;
}
bool GetAttribute(FnDefaultAnimBank& bank,int animIndex,AttributeId id,int& result)
{
    void* r;
    if (GetAttributeInternal(bank,animIndex,id,r)) {
        result=static_cast<int>(reinterpret_cast<std::uintptr_t>(r));
        return true;
    }
    return false;
}
bool GetAttribute(FnDefaultAnimBank& bank,int animIndex,AttributeId id,unsigned int& result)
{
    void* r;
    if (GetAttributeInternal(bank,animIndex,id,r)) {
        result=static_cast<unsigned int>(reinterpret_cast<std::uintptr_t>(r));
        return true;
    }
    return false;
}
bool GetAttribute(FnDefaultAnimBank& bank,int animIndex,AttributeId id,char& result)
{
    void* r;
    if (GetAttributeInternal(bank,animIndex,id,r)) {
        result=static_cast<char>(reinterpret_cast<std::uintptr_t>(r));
        return true;
    }
    return false;
}
bool GetAttribute(FnDefaultAnimBank& bank,int animIndex,AttributeId id,unsigned char& result)
{
    void* r;
    if (GetAttributeInternal(bank,animIndex,id,r)) {
        result=static_cast<unsigned char>(reinterpret_cast<std::uintptr_t>(r));
        return true;
    }
    return false;
}
bool GetAttribute(FnDefaultAnimBank& bank,int animIndex,AttributeId id,char*& result)
{
    void* r;
    if (GetAttributeInternal(bank,animIndex,id,r)) {
        result=static_cast<char*>(r);
        return true;
    }
    return false;
}
bool GetAttribute(FnDefaultAnimBank& bank,int animIndex,AttributeId id,void*& result)
{
    return GetAttributeInternal(bank,animIndex,id,result);
}
}
