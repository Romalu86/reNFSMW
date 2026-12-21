#include "UCOM.h"
#include <algorithm>

namespace UTL { namespace Std {

template<>
__declspec(noinline) void NativeVector<COM::Object::_IPair, Allocator<COM::Object::_IPair, ::_type_UComObject> >::ReleaseStorage()
{
    if (mBegin)
    {
        DestroyRange(mBegin, mEnd);
        const unsigned int bytes = static_cast<unsigned int>(mCapacityEnd - mBegin) * sizeof(COM::Object::_IPair);
        if (bytes > 1024)
            bFree(mBegin);
        else
        {
            const unsigned int index = (bytes - 1) >> 4;
            FastMem::FreeBlock* block = ::new (mBegin) FastMem::FreeBlock;
            block->mNext = gFastMem.mFreeLists[index];
            gFastMem.mFreeLists[index] = block;
        }
    }
    mBegin = 0;
    mEnd = 0;
    mCapacityEnd = 0;
}

} }

namespace UTL { namespace COM {

Object::_IList::_IList(unsigned int count)
{
    reserve(count);
}

void Object::_IList::Add(void* handle, IUnknown* object)
{
    _IPair pair(handle, object);
    insert(std::upper_bound(begin(), end(), pair), pair);
}

IUnknown* Object::_IList::Find(void* handle)
{
    _IPair pair(handle, 0);
    iterator found = std::lower_bound(begin(), end(), pair);
    if (found != end() && found->handle == handle)
        return found->ref;
    return 0;
}

void* Object::_IList::Find(const IUnknown* pUnk) const
{
    const_iterator found = std::find_if(begin(), end(), _IPair::_Finder(pUnk));
    if (found != end())
        return found->handle;
    return 0;
}

void Object::_IList::Remove(IUnknown* object)
{
    iterator found = std::remove_if(begin(), end(), _IPair::_Finder(object));
    erase(found);
}

} }
