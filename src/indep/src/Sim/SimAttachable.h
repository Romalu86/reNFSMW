#pragma once
#include "../interfaces/IAttachable.h"
#include <cstddef>
namespace Sim {
// Original members; historic list storage remains an explicit ABI gate.
class Attachments
{
public:
    bool Attach(UTL::COM::IUnknown* object);
    bool Detach(UTL::COM::IUnknown* object);
    bool IsAttached(const UTL::COM::IUnknown* object) const;
    void DetachAll();
    virtual ~Attachments();
    Attachments(IAttachable* owner);
    const IAttachable::List& GetList() const;
    static void* operator new(std::size_t size) noexcept;
    static void operator delete(void* memory, std::size_t size);
private:
    IAttachable::List mList;
    IAttachable* mOwner;
};
}

namespace Sim {
inline Attachments::Attachments(IAttachable* pOwner)
    : mList(), mOwner(pOwner)
{
}

inline const IAttachable::List& Attachments::GetList() const
{
    return mList;
}

inline void* Attachments::operator new(std::size_t size) noexcept
{
    return gFastMem.Alloc(static_cast<unsigned int>(size), 0);
}

inline void Attachments::operator delete(void* mem, std::size_t size)
{
    if (mem)
        gFastMem.Free(mem, static_cast<unsigned int>(size), 0);
}
}
