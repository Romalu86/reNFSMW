#pragma once
#include <new>
#include "UTLSequencer.h"

namespace UTL {

template<class T, int Alignment = 16>
class Vector
{
public:
    Vector() { Init(); }
    Vector(const Vector&);
    Vector& operator=(const Vector& src)
    {
        assign(src.begin(), src.end());
        return *this;
    }
    virtual ~Vector() {}

    T& at(unsigned int index) { return mBegin[index]; }
    const T& at(unsigned int index) const { return mBegin[index]; }
    T& operator[](unsigned int idx) { return mBegin[idx]; }
    const T& operator[](unsigned int idx) const { return mBegin[idx]; }
    unsigned int size() const { return mSize; }
    bool empty() const { return mSize == 0; }
    unsigned int capacity() const { return mCapacity; }
    unsigned int max_size() const;
    bool can_grow(unsigned int count);
    T& front() { return at(0); }
    const T& front() const { return at(0); }
    T& back();
    const T& back() const { return at(mSize - 1); }
    T* begin() { return mBegin; }
    const T* begin() const { return mBegin; }
    T* rbegin();
    const T* rbegin() const;
    T* end() { return mBegin + mSize; }
    const T* end() const { return mBegin + mSize; }
    T* rend();
    const T* rend() const;

    void push_back()
    {
        if (mSize >= mCapacity)
            reserve(GetGrowSize(mSize + 1));
        new (mBegin + mSize) T();
        ++mSize;
    }
    void push_back(const T& value)
    {
        if (mSize >= mCapacity)
            reserve(GetGrowSize(mSize + 1));
        new (mBegin + mSize) T(value);
        ++mSize;
    }
    void pop_back()
    {
        --mSize;
        mBegin[mSize].~T();
    }
    void reserve(unsigned int count)
    {
        if (count > mCapacity)
        {
            OnGrowRequest(count);
            T* oldBegin = mBegin;
            unsigned int oldCapacity = mCapacity;
            unsigned int oldSize = mSize;
            mBegin = AllocVectorSpace(count, Alignment);
            mCapacity = count;
            if (mBegin != oldBegin)
            {
                mSize = 0;
                for (int i = 0; i < static_cast<int>(oldSize); ++i)
                {
                    push_back(oldBegin[i]);
                    oldBegin[i].~T();
                }
                if (oldBegin)
                    FreeVectorSpace(oldBegin, oldCapacity);
            }
        }
    }
    void resize(unsigned int count)
    {
        if (count < mSize)
        {
            while (count < mSize)
                pop_back();
        }
        else if (count > mSize)
        {
            reserve(count);
            while (count > mSize)
                push_back();
        }
    }
    void resize(unsigned int count, T value);
    void make_empty()
    {
        while (static_cast<int>(mSize) > 0)
            pop_back();
    }
    void clear()
    {
        make_empty();
        if (mBegin)
        {
            FreeVectorSpace(mBegin, mCapacity);
            Init();
        }
    }
    void assign(unsigned int count, const T& value);
    // PC00480B10: preserve the source range when it aliases allocated storage.
    template<class InputIterator>
    void assign(InputIterator first, InputIterator last)
    {
        const unsigned int count = static_cast<unsigned int>(last - first);
        if (first == mBegin)
        {
            resize(count);
            return;
        }
        if (count > mCapacity)
        {
            if (!Contains(first))
                make_empty();
            reserve(count);
        }
        T* current = begin();
        while (current != end() && first != last)
            *current++ = *first++;
        while (end() != current)
            pop_back();
        while (first != last)
            push_back(*first++);
    }
    unsigned int indexof(T* position)
    {
        return static_cast<unsigned int>(position - mBegin);
    }
    // Actual PC sequenced-insertion boundary. Only independently recovered
    // concrete specializations are defined; nontrivial generic semantics remain open.
    template<class Sequencer>
    void PcInsertSequenced(T* position, unsigned int count, Sequencer& sequencer);
    void insert(T* position, unsigned int count, const T& value)
    {
        RepeatSequencer<const T> sequencer(value);
        PcInsertSequenced(position, count, sequencer);
    }
    T* insert(T* position, const T& value);
    T* erase(T* position)
    {
        return erase(position, position + 1);
    }
    T* erase(T* first, T* last)
    {
        if (first == last)
            return first;
        unsigned int index = indexof(first);
        unsigned int count = static_cast<unsigned int>(last - first);
        for (unsigned int i = 0; i < count; ++i)
            first[i].~T();
        for (unsigned int i = 0; i < mSize - count - index; ++i)
        {
            new (mBegin + index + i) T(mBegin[index + i + count]);
            mBegin[index + i + count].~T();
        }
        mSize -= count;
        return index < mSize ? mBegin + index : end();
    }
    void remove(const T& value);

protected:
    virtual T* AllocVectorSpace(unsigned int count, unsigned int alignment) = 0;
    virtual void FreeVectorSpace(T* memory, unsigned int count) = 0;
    virtual unsigned int GetGrowSize(unsigned int count) const
    {
        unsigned int grown = mCapacity + ((mCapacity + 1) >> 1);
        return count > grown ? count : grown;
    }
    virtual unsigned int GetMaxCapacity() const { return 0x7FFFFFFF; }
    virtual void OnGrowRequest(unsigned int) {}
    void Init()
    {
        mBegin = 0;
        mCapacity = 0;
        mSize = 0;
    }
    void SetBuffer(T* memory, unsigned int capacity, unsigned int size);
    bool Contains(const T* position)
    {
        const int index = static_cast<int>(position - mBegin);
        return index >= 0 && static_cast<unsigned int>(index) < mCapacity;
    }

    // Original member spellings; PC vptr is +0, fields are +4/+8/+12.
    T* mBegin;
    unsigned int mCapacity;
    unsigned int mSize;
};

template<class T, int Capacity, int Alignment = 16>
class FixedVector : public Vector<T, Alignment>
{
public:
    FixedVector() {}
    virtual ~FixedVector() { this->clear(); }
    FixedVector(unsigned int count);
    FixedVector(unsigned int count, T& value);
    // PC00485A00: the empty base is initialized before assigning the range.
    FixedVector(const FixedVector& from) : Vector<T, Alignment>()
    {
        *this = from;
    }
    FixedVector& operator=(const FixedVector& rhs)
    {
        Vector<T, Alignment>::operator=(rhs);
        return *this;
    }

protected:
    virtual unsigned int GetGrowSize(unsigned int) const { return Capacity; }
    virtual unsigned int GetMaxCapacity() const { return Capacity; }
    virtual T* AllocVectorSpace(unsigned int, unsigned int)
    {
        return reinterpret_cast<T*>(mVectorSpace);
    }
    virtual void FreeVectorSpace(T*, unsigned int) {}

private:
    int mVectorSpace[(sizeof(T) * Capacity + sizeof(int) - 1) / sizeof(int)];
};

}
