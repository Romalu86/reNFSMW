#pragma once
#include <new>
// The original arrays are specialized by the owning body type: 64 complex
// bodies and 96 simple bodies. Both native emissions use this allocation loop.
template<class T> class ScratchPtr {
public:
    ScratchPtr();
    ~ScratchPtr();
    const T& operator*() const;
    T& operator*();
    const T* operator->() const;
    T* operator->();
    operator const T*() const;
    operator T*();
    static void Push(void*);
    static void Pop();
private:
    T** _Alloc();
    T** mRef;
    static void* mWorkSpace;
    static T* mPointer[];
    static T mRAMBuffer[];
};


template<class T> const T& ScratchPtr<T>::operator*() const { return **mRef; }


template<class T> T& ScratchPtr<T>::operator*() { return **mRef; }


template<class T> const T* ScratchPtr<T>::operator->() const { return *mRef; }


template<class T> T* ScratchPtr<T>::operator->() { return *mRef; }


template<class T> ScratchPtr<T>::ScratchPtr() : mRef(0)
{
    mRef=_Alloc();
    if (*mRef)
        ::new (static_cast<void*>(*mRef)) T;
}

// Native006A6450..006A64A0 and006A64C0..006A64FE.
template<class T> T** ScratchPtr<T>::_Alloc()
{
    for (unsigned int index=0; index<sizeof(mPointer)/sizeof(mPointer[0]); ++index)
    {
        if (!mPointer[index])
        {
            mPointer[index]=mWorkSpace ? static_cast<T*>(mWorkSpace)+index : mRAMBuffer+index;
            return &mPointer[index];
        }
    }
    return 0;
}


template<class T> ScratchPtr<T>::~ScratchPtr() { *mRef=0; }
