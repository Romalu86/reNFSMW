#pragma once
#include "UTLVector.h"
#include "FastMem.h"

namespace UTL {

template<class T, int Alignment = 16>
class FastVector : public Vector<T, Alignment>
{
public:
    FastVector() {}
    virtual ~FastVector() { this->clear(); }
    FastVector(unsigned int count);
    FastVector(unsigned int count, const T& value);
    FastVector(const FastVector&);
    FastVector& operator=(const FastVector&);

protected:
    virtual T* AllocVectorSpace(unsigned int count, unsigned int)
    {
        return static_cast<T*>(gFastMem.Alloc(count * sizeof(T), "FastVector"));
    }
    virtual void FreeVectorSpace(T* memory, unsigned int count)
    {
        gFastMem.Free(memory, count * sizeof(T), "FastVector");
    }
};

}
