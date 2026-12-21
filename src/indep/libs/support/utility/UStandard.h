#pragma once
#include "FastMem.h"
#include <cstddef>
#include <cstring>
#include <iterator>
#include <limits>
#include <new>
#include <stdexcept>
#include <algorithm>
#include <functional>
#include <utility>
#include <vector>
#include <map>
#include <list>

struct _type_map;
struct _type_list;
struct _type_vector;
struct _type_deque;

namespace UTL { namespace Std {

// Original empty allocator. The native vector stores this object before its
// three pointers; its byte is not initialized by the native constructor.
template<class T, class Tag>
class Allocator
{
public:
    typedef T value_type;
    typedef T* pointer;
    typedef const T* const_pointer;
    typedef T& reference;
    typedef const T& const_reference;
    typedef std::size_t size_type;
    typedef std::ptrdiff_t difference_type;
    template<class U> struct rebind { typedef Allocator<U, Tag> other; };

    pointer allocate(size_type count, const void* = 0)
    {
        if (!count) return 0;
        return static_cast<pointer>(gFastMem.Alloc(
            static_cast<unsigned int>(count * sizeof(T)), 0));
    }
    void deallocate(pointer memory, size_type count)
    {
        if (memory)
            gFastMem.Free(memory, static_cast<unsigned int>(count * sizeof(T)), 0);
    }
};

// PC vector iterators are one-pointer objects. For example, the native single
// insertion stores the result pointer through its iterator return object.
template<class T, class Element = T>
class VectorIterator
{
    Element* mCurrent;
public:
    typedef std::random_access_iterator_tag iterator_category;
    typedef T value_type;
    typedef Element* pointer;
    typedef Element& reference;
    typedef std::ptrdiff_t difference_type;
    VectorIterator() : mCurrent(0) {}
    explicit VectorIterator(pointer current) : mCurrent(current) {}
    template<class U>
    VectorIterator(const VectorIterator<T, U>& other) : mCurrent(other.operator->()) {}
    reference operator*() const { return *mCurrent; }
    pointer operator->() const { return mCurrent; }
    reference operator[](difference_type count) const { return mCurrent[count]; }
    VectorIterator& operator++() { ++mCurrent; return *this; }
    VectorIterator operator++(int) { VectorIterator old(*this); ++mCurrent; return old; }
    VectorIterator& operator--() { --mCurrent; return *this; }
    VectorIterator operator--(int) { VectorIterator old(*this); --mCurrent; return old; }
    VectorIterator& operator+=(difference_type count) { mCurrent += count; return *this; }
    VectorIterator& operator-=(difference_type count) { mCurrent -= count; return *this; }
    VectorIterator operator+(difference_type count) const { return VectorIterator(mCurrent + count); }
    VectorIterator operator-(difference_type count) const { return VectorIterator(mCurrent - count); }
    template<class U>
    difference_type operator-(const VectorIterator<T, U>& other) const
    {
        return mCurrent - other.operator->();
    }
    template<class U> bool operator==(const VectorIterator<T, U>& other) const { return mCurrent == other.operator->(); }
    template<class U> bool operator!=(const VectorIterator<T, U>& other) const { return mCurrent != other.operator->(); }
    template<class U> bool operator<(const VectorIterator<T, U>& other) const { return mCurrent < other.operator->(); }
    template<class U> bool operator>(const VectorIterator<T, U>& other) const { return mCurrent > other.operator->(); }
    template<class U> bool operator<=(const VectorIterator<T, U>& other) const { return mCurrent <= other.operator->(); }
    template<class U> bool operator>=(const VectorIterator<T, U>& other) const { return mCurrent >= other.operator->(); }
};

template<class T, class E>
VectorIterator<T, E> operator+(typename VectorIterator<T, E>::difference_type count,
                            const VectorIterator<T, E>& position)
{
    return position + count;
}

// Recovered native runtime dependency, shared by the tagged UTL wrapper and
// the default-STL StringStoreBlockPtr vector. This is not a new game-source
// family. Evidence includes pointer, eight-byte pair and nontrivial refcount
// payloads, with their actual construction/assignment/destruction boundaries.
template<class T, class Memory = Allocator<T, ::_type_vector> >
class NativeVector
{
    Memory mAllocator; // actual allocator object; native constructor leaves its byte alone
    T* mBegin;         // PC +4
    T* mEnd;           // PC +8
    T* mCapacityEnd;   // PC +C

    static T* CopyConstructRange(const T* first, const T* last, T* destination)
    {
        for (; first != last; ++first, ++destination)
            if (destination)
                ::new (static_cast<void*>(destination)) T(*first);
        return destination;
    }

    static void CopyConstructCopies(T* destination, unsigned int count, const T& value)
    {
        for (; count; --count, ++destination)
            if (destination)
                ::new (static_cast<void*>(destination)) T(value);
    }

    static void DestroyRange(T* first, T* last)
    {
        for (; first != last; ++first)
            first->~T();
    }

    static T* CopyAssignRange(const T* first, const T* last, T* destination)
    {
        return std::copy(first, last, destination);
    }

    static void CopyAssignBackward(const T* first, const T* last, T* destinationEnd)
    {
        std::copy_backward(first, last, destinationEnd);
    }

    static void AssignCopies(T* first, T* last, const T& value)
    {
        for (; first != last; ++first)
            *first = value;
    }

    static void ThrowLength()
    {
        throw std::length_error("vector<T> too long");
    }

    bool AllocateStorage(unsigned int count)
    {
        mBegin = 0;
        mEnd = 0;
        mCapacityEnd = 0;
        if (!count)
            return false;
        if (count > max_size())
            ThrowLength();
        T* memory = mAllocator.allocate(count);
        mCapacityEnd = memory + count;
        mBegin = memory;
        mEnd = memory;
        return true;
    }

public:
    // Explicit native buffer release used before ordinary member cleanup by
    // DatabasePrivate. The vector object itself remains alive.
    void ReleaseStorage()
    {
        if (mBegin)
        {
            DestroyRange(mBegin, mEnd);
            mAllocator.deallocate(mBegin, capacity());
        }
        mBegin = 0;
        mEnd = 0;
        mCapacityEnd = 0;
    }

private:
    void InsertCopies(T* position, unsigned int count, const T& value)
    {
        // Native copies even for count == 0; this is observable for refcounts.
        T saved(value);
        unsigned int newCapacity = capacity();
        if (!count)
            return;
        if (max_size() - size() < count)
            ThrowLength();

        if (newCapacity < size() + count)
        {
            const unsigned int half = newCapacity / 2;
            newCapacity = max_size() - half < newCapacity ? 0 : newCapacity + half;
            if (newCapacity < size() + count)
                newCapacity = size() + count;

            T* newBegin = mAllocator.allocate(newCapacity);
            T* constructedEnd = newBegin;
            try
            {
                constructedEnd = CopyConstructRange(mBegin, position, newBegin);
                CopyConstructCopies(constructedEnd, count, saved);
                constructedEnd += count;
                CopyConstructRange(position, mEnd, constructedEnd);
            }
            catch (...)
            {
                // Native cleanup tracks completed stages, not an invented
                // per-element rollback inside the construction helpers.
                DestroyRange(newBegin, constructedEnd);
                mAllocator.deallocate(newBegin, newCapacity);
                throw;
            }

            const unsigned int newSize = size() + count;
            if (mBegin)
            {
                DestroyRange(mBegin, mEnd);
                mAllocator.deallocate(mBegin, capacity());
            }
            mCapacityEnd = newBegin + newCapacity;
            mEnd = newBegin + newSize;
            mBegin = newBegin;
        }
        else
        {
            T* oldEnd = mEnd;
            const unsigned int tail = static_cast<unsigned int>(oldEnd - position);
            if (tail < count)
            {
                CopyConstructRange(position, oldEnd, position + count);
                try
                {
                    CopyConstructCopies(mEnd, count - tail, saved);
                    mEnd += count;
                    AssignCopies(position, oldEnd, saved);
                }
                catch (...)
                {
                    // This uses the current end exactly as the native handler.
                    DestroyRange(position + count, mEnd + count);
                    throw;
                }
            }
            else
            {
                mEnd = CopyConstructRange(oldEnd - count, oldEnd, oldEnd);
                CopyAssignBackward(position, oldEnd - count, oldEnd);
                AssignCopies(position, position + count, saved);
            }
        }
    }

public:
    typedef T value_type;
    typedef Memory allocator_type;
    typedef unsigned int size_type;
    typedef std::ptrdiff_t difference_type;
    typedef T* pointer;
    typedef const T* const_pointer;
    typedef T& reference;
    typedef const T& const_reference;
    typedef VectorIterator<T> iterator;
    typedef VectorIterator<T, const T> const_iterator;
    typedef std::reverse_iterator<iterator> reverse_iterator;
    typedef std::reverse_iterator<const_iterator> const_reverse_iterator;

    NativeVector() : mBegin(0), mEnd(0), mCapacityEnd(0) {}
    NativeVector(const NativeVector& other)
    {
        if (AllocateStorage(other.size()))
        {
            try
            {
                mEnd = CopyConstructRange(other.mBegin, other.mEnd, mBegin);
            }
            catch (...)
            {
                ReleaseStorage();
                throw;
            }
        }
    }
    NativeVector& operator=(const NativeVector& other)
    {
        if (this == &other)
            return *this;
        if (other.empty())
        {
            ReleaseStorage();
            return *this;
        }
        if (other.size() <= size())
        {
            T* newEnd = CopyAssignRange(other.mBegin, other.mEnd, mBegin);
            DestroyRange(newEnd, mEnd);
            mEnd = mBegin + other.size();
        }
        else if (other.size() <= capacity())
        {
            const T* middle = other.mBegin + size();
            CopyAssignRange(other.mBegin, middle, mBegin);
            mEnd = CopyConstructRange(middle, other.mEnd, mEnd);
        }
        else
        {
            // Native assignment releases old storage before allocation. It
            // does not use reserve's allocate-first order or copy-and-swap.
            if (mBegin)
            {
                DestroyRange(mBegin, mEnd);
                mAllocator.deallocate(mBegin, capacity());
            }
            if (AllocateStorage(other.size()))
                mEnd = CopyConstructRange(other.mBegin, other.mEnd, mBegin);
        }
        return *this;
    }

    ~NativeVector() { ReleaseStorage(); }

    iterator begin() { return iterator(mBegin); }
    const_iterator begin() const { return const_iterator(mBegin); }
    iterator end() { return iterator(mEnd); }
    const_iterator end() const { return const_iterator(mEnd); }
    pointer data() { return mBegin; }
    const_pointer data() const { return mBegin; }
    size_type size() const { return mBegin ? static_cast<size_type>(mEnd - mBegin) : 0; }
    size_type capacity() const { return mBegin ? static_cast<size_type>(mCapacityEnd - mBegin) : 0; }
    size_type max_size() const
    {
        return (std::numeric_limits<unsigned int>::max)() / sizeof(T);
    }
    bool empty() const { return size() == 0; }
    reference operator[](size_type index) { return mBegin[index]; }
    const_reference operator[](size_type index) const { return mBegin[index]; }
    reference front() { return *mBegin; }
    const_reference front() const { return *mBegin; }
    reference back() { return mEnd[-1]; }
    const_reference back() const { return mEnd[-1]; }

    void reserve(size_type count)
    {
        if (count > max_size())
            ThrowLength();
        if (capacity() < count)
        {
            T* newBegin = mAllocator.allocate(count);
            try
            {
                CopyConstructRange(mBegin, mEnd, newBegin);
            }
            catch (...)
            {
                mAllocator.deallocate(newBegin, count);
                throw;
            }
            const size_type oldSize = size();
            if (mBegin)
            {
                DestroyRange(mBegin, mEnd);
                mAllocator.deallocate(mBegin, capacity());
            }
            mCapacityEnd = newBegin + count;
            mEnd = newBegin + oldSize;
            mBegin = newBegin;
        }
    }

    void push_back(const T& value)
    {
        if (size() < capacity())
        {
            CopyConstructCopies(mEnd, 1, value);
            ++mEnd;
        }
        else
            InsertCopies(mEnd, 1, value);
    }

    void pop_back()
    {
        if (!empty())
        {
            DestroyRange(mEnd - 1, mEnd);
            --mEnd;
        }
    }

    iterator insert(iterator position, const T& value)
    {
        const size_type index = empty() ? 0 : static_cast<size_type>(position - begin());
        InsertCopies(position.operator->(), 1, value);
        return iterator(mBegin + index);
    }
    void insert(iterator position, size_type count, const T& value)
    {
        InsertCopies(position.operator->(), count, value);
    }

    iterator erase(iterator position)
    {
        T* first = position.operator->();
        CopyAssignRange(first + 1, mEnd, first);
        DestroyRange(mEnd - 1, mEnd);
        --mEnd;
        return position;
    }
    iterator erase(iterator first, iterator last)
    {
        if (first != last)
        {
            T* newEnd = CopyAssignRange(last.operator->(), mEnd, first.operator->());
            DestroyRange(newEnd, mEnd);
            mEnd = newEnd;
        }
        return first;
    }
    void clear();
    void resize(size_type count, T value = T())
    {
        const size_type oldSize = size();
        if (oldSize < count)
            InsertCopies(mEnd, count - oldSize, value);
        else if (count < oldSize)
            erase(iterator(mBegin + count), end());
    }
    // Compatibility operation used by existing empty-temporary buffer-release
    // expressions. It carries no claim of a separate native game definition.
    void swap(NativeVector& other)
    {
        T* pointer = mBegin; mBegin = other.mBegin; other.mBegin = pointer;
        pointer = mEnd; mEnd = other.mEnd; other.mEnd = pointer;
        pointer = mCapacityEnd; mCapacityEnd = other.mCapacityEnd; other.mCapacityEnd = pointer;
    }

    // Not required by the recovered callers and not assigned guessed bodies.
    reference at(size_type index);
    const_reference at(size_type index) const;
    reverse_iterator rbegin();
    const_reverse_iterator rbegin() const;
    reverse_iterator rend();
    const_reverse_iterator rend() const;
    void assign(size_type count, const T& value);
};

template<class T, class Tag = ::_type_vector>
class vector : public NativeVector<T, Allocator<T, Tag> >
{
    typedef NativeVector<T, Allocator<T, Tag> > Base;
public:
    T& operator[](unsigned int index)
    {
        return Base::operator[](index);
    }
    const T& operator[](unsigned int index) const
    {
        return Base::operator[](index);
    }
    void push_back(const T& value)
    {
        Base::push_back(value);
    }
    typename Base::iterator insert(
        typename Base::iterator position,
        const T& value)
    {
        return Base::insert(position, value);
    }
};

// Native default-STL allocation used by the SplinePointList dependency. Its
// allocation label is "STL", unlike the UTL tagged allocator's null label.
template<class T>
class StlAllocator
{
public:
    typedef T value_type;
    typedef T* pointer;
    typedef const T* const_pointer;
    typedef T& reference;
    typedef const T& const_reference;
    typedef unsigned int size_type;
    typedef int difference_type;
    template<class U> struct rebind { typedef StlAllocator<U> other; };
    StlAllocator() {}
    template<class U> StlAllocator(const StlAllocator<U>&) {}
    pointer address(reference value) const { return &value; }
    const_pointer address(const_reference value) const { return &value; }
    size_type max_size() const { return 0xffffffffu / sizeof(T); }
    void construct(pointer memory, const T& value) { ::new (static_cast<void*>(memory)) T(value); }
    void destroy(pointer memory) { memory->~T(); }
    T* allocate(unsigned int count)
    {
        return static_cast<T*>(gFastMem.Alloc(
            static_cast<unsigned int>(count * sizeof(T)), "STL"));
    }
    void deallocate(T* memory, unsigned int count)
    {
        if (memory)
            gFastMem.Free(memory,
                static_cast<unsigned int>(count * sizeof(T)), "STL");
    }
};
template<class T, class U>
bool operator==(const StlAllocator<T>&, const StlAllocator<U>&) { return true; }
template<class T, class U>
bool operator!=(const StlAllocator<T>&, const StlAllocator<U>&) { return false; }

// Historical tree runtime used by the original UTL map and Attrib set.
// The comparison and allocator are distinct stored objects. The head node has
// no constructed payload; its links, color and sentinel flag are initialized
// separately. Native map/set nodes retain their payload before the two flags.
template<class Key, class Value>
struct PairTreeKey
{
    static const Key& Get(const std::pair<const Key, Value>& value)
    {
        return value.first;
    }
};

template<class Value>
struct SetTreeKey
{
    static const Value& Get(const Value& value) { return value; }
};

template<class Key, class Value, class KeyOfValue, class Compare,
         class Memory, class Element = Value>
class NativeTree
{
    struct Node
    {
        Node* left;
        Node* parent;
        Node* right;
        Value value;
        unsigned char color;
        unsigned char isNil;
    };
    typedef typename Memory::template rebind<Node>::other NodeAllocator;
    Compare mCompare;
    NodeAllocator mAllocator;
    Node* mHead;
    unsigned int mSize;

    static Node* Minimum(Node* node)
    {
        while (!node->left->isNil)
            node = node->left;
        return node;
    }
    static Node* Maximum(Node* node)
    {
        while (!node->right->isNil)
            node = node->right;
        return node;
    }

    Node* AllocateHead()
    {
        Node* head = mAllocator.allocate(1);
        if (head)
            ::new (static_cast<void*>(&head->left)) Node*(0);
        Node** parent = reinterpret_cast<Node**>(
            reinterpret_cast<std::size_t>(head) + offsetof(Node, parent));
        if (parent)
            ::new (static_cast<void*>(parent)) Node*(0);
        Node** right = reinterpret_cast<Node**>(
            reinterpret_cast<std::size_t>(head) + offsetof(Node, right));
        if (right)
            ::new (static_cast<void*>(right)) Node*(0);
        head->color = 1;
        head->isNil = 0;
        return head;
    }

    Node* AllocateNode(Node* left, Node* parent, Node* right,
                       const Value& value, unsigned char color)
    {
        Node* node = mAllocator.allocate(1);
        try
        {
            if (node)
            {
                node->left = left;
                node->parent = parent;
                node->right = right;
                ::new (static_cast<void*>(&node->value)) Value(value);
                node->color = color;
                node->isNil = 0;
            }
        }
        catch (...)
        {
            mAllocator.deallocate(node, 1);
            throw;
        }
        return node;
    }

    void RotateLeft(Node* node)
    {
        Node* right = node->right;
        node->right = right->left;
        if (!right->left->isNil)
            right->left->parent = node;
        right->parent = node->parent;
        if (node == mHead->parent)
            mHead->parent = right;
        else if (node == node->parent->left)
            node->parent->left = right;
        else
            node->parent->right = right;
        right->left = node;
        node->parent = right;
    }

    void RotateRight(Node* node)
    {
        Node* left = node->left;
        node->left = left->right;
        if (!left->right->isNil)
            left->right->parent = node;
        left->parent = node->parent;
        if (node == mHead->parent)
            mHead->parent = left;
        else if (node == node->parent->right)
            node->parent->right = left;
        else
            node->parent->left = left;
        left->right = node;
        node->parent = left;
    }

    Node* InsertNode(bool left, Node* parent, const Value& value)
    {
        if (mSize >= max_size() - 1)
            throw std::length_error("map/set<T> too long");
        Node* inserted = AllocateNode(mHead, parent, mHead, value, 0);
        ++mSize;
        if (parent == mHead)
        {
            mHead->parent = inserted;
            mHead->left = inserted;
            mHead->right = inserted;
        }
        else if (left)
        {
            parent->left = inserted;
            if (parent == mHead->left)
                mHead->left = inserted;
        }
        else
        {
            parent->right = inserted;
            if (parent == mHead->right)
                mHead->right = inserted;
        }
        Node* node = inserted;
        while (node->parent->color == 0)
        {
            if (node->parent == node->parent->parent->left)
            {
                Node* sibling = node->parent->parent->right;
                if (sibling->color == 0)
                {
                    node->parent->color = 1;
                    sibling->color = 1;
                    node->parent->parent->color = 0;
                    node = node->parent->parent;
                }
                else
                {
                    if (node == node->parent->right)
                    {
                        node = node->parent;
                        RotateLeft(node);
                    }
                    node->parent->color = 1;
                    node->parent->parent->color = 0;
                    RotateRight(node->parent->parent);
                }
            }
            else
            {
                Node* sibling = node->parent->parent->left;
                if (sibling->color == 0)
                {
                    node->parent->color = 1;
                    sibling->color = 1;
                    node->parent->parent->color = 0;
                    node = node->parent->parent;
                }
                else
                {
                    if (node == node->parent->left)
                    {
                        node = node->parent;
                        RotateRight(node);
                    }
                    node->parent->color = 1;
                    node->parent->parent->color = 0;
                    RotateLeft(node->parent->parent);
                }
            }
        }
        mHead->parent->color = 1;
        return inserted;
    }

    void EraseTree(Node* node)
    {
        while (!node->isNil)
        {
            EraseTree(node->right);
            Node* left = node->left;
            node->value.~Value();
            mAllocator.deallocate(node, 1);
            node = left;
        }
    }

    Node* CopySubtree(Node* source, Node* parent)
    {
        Node* copied = mHead;
        if (!source->isNil)
        {
            Node* node = AllocateNode(mHead, parent, mHead,
                                      source->value, source->color);
            if (copied->isNil)
                copied = node;
            try
            {
                node->left = CopySubtree(source->left, node);
                node->right = CopySubtree(source->right, node);
            }
            catch (...)
            {
                EraseTree(copied);
                throw;
            }
        }
        return copied;
    }

    void CopyTree(const NativeTree& other)
    {
        Node* head = mHead;
        head->parent = CopySubtree(other.mHead->parent, head);
        mSize = other.mSize;
        if (!mHead->parent->isNil)
        {
            mHead->left = Minimum(mHead->parent);
            mHead->right = Maximum(mHead->parent);
        }
        else
        {
            mHead->left = mHead;
            mHead->right = mHead;
        }
    }

    void ReleaseTree()
    {
        erase(begin(), end());
        mAllocator.deallocate(mHead, 1);
        mHead = 0;
        mSize = 0;
    }

protected:
    bool CompareKeys(const Key& left, const Key& right) const
    {
        return mCompare(left, right);
    }

public:
    typedef Key key_type;
    typedef Value value_type;
    typedef Compare key_compare;
    typedef unsigned int size_type;
    typedef std::ptrdiff_t difference_type;
    typedef Element& reference;
    typedef const Value& const_reference;
    typedef Element* pointer;
    typedef const Value* const_pointer;

    template<class Item>
    class Iterator
    {
        friend class NativeTree;
        template<class> friend class Iterator;
        Node* mNode;
    public:
        typedef std::bidirectional_iterator_tag iterator_category;
        typedef Value value_type;
        typedef std::ptrdiff_t difference_type;
        typedef Item* pointer;
        typedef Item& reference;
        Iterator() : mNode(0) {}
        explicit Iterator(Node* node) : mNode(node) {}
        operator Iterator<const Value>() const { return Iterator<const Value>(mNode); }
        reference operator*() const { return mNode->value; }
        pointer operator->() const { return &mNode->value; }
        Iterator& operator++()
        {
            if (!mNode->isNil)
            {
                if (!mNode->right->isNil)
                    mNode = Minimum(mNode->right);
                else
                {
                    Node* parent = mNode->parent;
                    while (!parent->isNil && mNode == parent->right)
                    {
                        mNode = parent;
                        parent = parent->parent;
                    }
                    mNode = parent;
                }
            }
            return *this;
        }
        Iterator operator++(int) { Iterator old(*this); ++*this; return old; }
        Iterator& operator--()
        {
            if (mNode->isNil)
                mNode = mNode->right;
            else if (!mNode->left->isNil)
                mNode = Maximum(mNode->left);
            else
            {
                Node* parent = mNode->parent;
                while (!parent->isNil && mNode == parent->left)
                {
                    mNode = parent;
                    parent = parent->parent;
                }
                if (!parent->isNil)
                    mNode = parent;
            }
            return *this;
        }
        Iterator operator--(int) { Iterator old(*this); --*this; return old; }
        template<class Other> bool operator==(const Iterator<Other>& other) const
        {
            return mNode == other.mNode;
        }
        template<class Other> bool operator!=(const Iterator<Other>& other) const
        {
            return mNode != other.mNode;
        }
    };
    typedef Iterator<Element> iterator;
    typedef Iterator<const Value> const_iterator;
    typedef std::reverse_iterator<iterator> reverse_iterator;
    typedef std::reverse_iterator<const_iterator> const_reverse_iterator;

    NativeTree() : mHead(AllocateHead())
    {
        mHead->isNil = 1;
        mHead->parent = mHead;
        mHead->left = mHead;
        mHead->right = mHead;
        mSize = 0;
    }
    NativeTree(const NativeTree& other) : mHead(AllocateHead())
    {
        mHead->isNil = 1;
        mHead->parent = mHead;
        mHead->left = mHead;
        mHead->right = mHead;
        mSize = 0;
        try
        {
            CopyTree(other);
        }
        catch (...)
        {
            ReleaseTree();
            throw;
        }
    }
    NativeTree& operator=(const NativeTree&);
    ~NativeTree() { ReleaseTree(); }
    iterator begin() { return iterator(mHead->left); }
    const_iterator begin() const { return const_iterator(mHead->left); }
    iterator end() { return iterator(mHead); }
    const_iterator end() const { return const_iterator(mHead); }
    size_type size() const { return mSize; }
    bool empty() const { return mSize == 0; }
    size_type max_size() const
    {
        return (std::numeric_limits<unsigned int>::max)() / sizeof(Value);
    }
    key_compare key_comp() const { return mCompare; }

    iterator lower_bound(const Key& key)
    {
        Node* candidate = mHead;
        Node* node = mHead->parent;
        while (!node->isNil)
        {
            if (mCompare(KeyOfValue::Get(node->value), key))
                node = node->right;
            else
            {
                candidate = node;
                node = node->left;
            }
        }
        return iterator(candidate);
    }
    const_iterator lower_bound(const Key& key) const
    {
        Node* candidate = mHead;
        Node* node = mHead->parent;
        while (!node->isNil)
        {
            if (mCompare(KeyOfValue::Get(node->value), key))
                node = node->right;
            else
            {
                candidate = node;
                node = node->left;
            }
        }
        return const_iterator(candidate);
    }
    iterator find(const Key& key)
    {
        iterator found = lower_bound(key);
        return found == end() || mCompare(key, KeyOfValue::Get(*found))
            ? end() : found;
    }
    const_iterator find(const Key& key) const
    {
        const_iterator found = lower_bound(key);
        return found == end() || mCompare(key, KeyOfValue::Get(*found))
            ? end() : found;
    }
    std::pair<iterator, bool> insert(const Value& value)
    {
        Node* parent = mHead;
        Node* node = mHead->parent;
        bool left = true;
        while (!node->isNil)
        {
            parent = node;
            left = mCompare(KeyOfValue::Get(value), KeyOfValue::Get(node->value));
            node = left ? node->left : node->right;
        }
        iterator previous(parent);
        if (left)
        {
            if (previous == begin())
                return std::pair<iterator, bool>(
                    iterator(InsertNode(true, parent, value)), true);
            --previous;
        }
        if (mCompare(KeyOfValue::Get(*previous), KeyOfValue::Get(value)))
            return std::pair<iterator, bool>(
                iterator(InsertNode(left, parent, value)), true);
        return std::pair<iterator, bool>(previous, false);
    }
    iterator insert(iterator position, const Value& value)
    {
        if (mSize == 0)
            return iterator(InsertNode(true, mHead, value));
        if (position == begin())
        {
            if (mCompare(KeyOfValue::Get(value), KeyOfValue::Get(*position)))
                return iterator(InsertNode(true, position.mNode, value));
        }
        else if (position == end())
        {
            if (mCompare(KeyOfValue::Get(mHead->right->value), KeyOfValue::Get(value)))
                return iterator(InsertNode(false, mHead->right, value));
        }
        else
        {
            if (mCompare(KeyOfValue::Get(value), KeyOfValue::Get(*position)))
            {
                iterator previous(position);
                --previous;
                if (mCompare(KeyOfValue::Get(*previous), KeyOfValue::Get(value)))
                {
                    if (previous.mNode->right->isNil)
                        return iterator(InsertNode(false, previous.mNode, value));
                    return iterator(InsertNode(true, position.mNode, value));
                }
            }
            if (mCompare(KeyOfValue::Get(*position), KeyOfValue::Get(value)))
            {
                iterator next(position);
                ++next;
                if (next == end() ||
                    mCompare(KeyOfValue::Get(value), KeyOfValue::Get(*next)))
                {
                    if (position.mNode->right->isNil)
                        return iterator(InsertNode(false, position.mNode, value));
                    return iterator(InsertNode(true, next.mNode, value));
                }
            }
        }
        return insert(value).first;
    }
    iterator erase(iterator position)
    {
        Node* erased = position.mNode;
        if (erased->isNil)
            throw std::out_of_range("invalid map/set<T> iterator");
        ++position;
        Node* replacement;
        Node* parent;
        Node* successor = erased;
        if (erased->left->isNil)
            replacement = erased->right;
        else if (erased->right->isNil)
            replacement = erased->left;
        else
        {
            successor = position.mNode;
            replacement = successor->right;
        }
        if (successor == erased)
        {
            parent = erased->parent;
            if (!replacement->isNil)
                replacement->parent = parent;
            if (mHead->parent == erased)
                mHead->parent = replacement;
            else if (parent->left == erased)
                parent->left = replacement;
            else
                parent->right = replacement;
            if (mHead->left == erased)
                mHead->left = replacement->isNil ? parent : Minimum(replacement);
            if (mHead->right == erased)
                mHead->right = replacement->isNil ? parent : Maximum(replacement);
        }
        else
        {
            erased->left->parent = successor;
            successor->left = erased->left;
            if (successor == erased->right)
                parent = successor;
            else
            {
                parent = successor->parent;
                if (!replacement->isNil)
                    replacement->parent = parent;
                parent->left = replacement;
                successor->right = erased->right;
                erased->right->parent = successor;
            }
            if (mHead->parent == erased)
                mHead->parent = successor;
            else if (erased->parent->left == erased)
                erased->parent->left = successor;
            else
                erased->parent->right = successor;
            successor->parent = erased->parent;
            unsigned char color = successor->color;
            successor->color = erased->color;
            erased->color = color;
        }
        if (erased->color == 1)
        {
            while (replacement != mHead->parent && replacement->color == 1)
            {
                if (replacement == parent->left)
                {
                    Node* sibling = parent->right;
                    if (sibling->color == 0)
                    {
                        sibling->color = 1;
                        parent->color = 0;
                        RotateLeft(parent);
                        sibling = parent->right;
                    }
                    if (sibling->isNil)
                    {
                        replacement = parent;
                        parent = parent->parent;
                    }
                    else if (sibling->left->color == 1 && sibling->right->color == 1)
                    {
                        sibling->color = 0;
                        replacement = parent;
                        parent = parent->parent;
                    }
                    else
                    {
                        if (sibling->right->color == 1)
                        {
                            sibling->left->color = 1;
                            sibling->color = 0;
                            RotateRight(sibling);
                            sibling = parent->right;
                        }
                        sibling->color = parent->color;
                        parent->color = 1;
                        sibling->right->color = 1;
                        RotateLeft(parent);
                        break;
                    }
                }
                else
                {
                    Node* sibling = parent->left;
                    if (sibling->color == 0)
                    {
                        sibling->color = 1;
                        parent->color = 0;
                        RotateRight(parent);
                        sibling = parent->left;
                    }
                    if (sibling->isNil)
                    {
                        replacement = parent;
                        parent = parent->parent;
                    }
                    else if (sibling->right->color == 1 && sibling->left->color == 1)
                    {
                        sibling->color = 0;
                        replacement = parent;
                        parent = parent->parent;
                    }
                    else
                    {
                        if (sibling->left->color == 1)
                        {
                            sibling->right->color = 1;
                            sibling->color = 0;
                            RotateLeft(sibling);
                            sibling = parent->left;
                        }
                        sibling->color = parent->color;
                        parent->color = 1;
                        sibling->left->color = 1;
                        RotateRight(parent);
                        break;
                    }
                }
            }
            replacement->color = 1;
        }
        erased->value.~Value();
        mAllocator.deallocate(erased, 1);
        if (mSize)
            --mSize;
        return position;
    }
    iterator erase(iterator first, iterator last)
    {
        if (first == begin() && last == end())
        {
            clear();
            return begin();
        }
        while (first != last)
            erase(first++);
        return first;
    }
    void clear()
    {
        EraseTree(mHead->parent);
        mHead->parent = mHead;
        mSize = 0;
        mHead->left = mHead;
        mHead->right = mHead;
    }

    // Unobserved operations retain declarations until their native callers
    // and full library bodies are bound; they are not modern STL substitutes.
    iterator upper_bound(const Key& key);
    const_iterator upper_bound(const Key& key) const;
    std::pair<iterator, iterator> equal_range(const Key& key);
    std::pair<const_iterator, const_iterator> equal_range(const Key& key) const;
    size_type erase(const Key& key);
    size_type count(const Key& key) const;
    void swap(NativeTree& other);
};

template<class Key, class Value, class Tag = ::_type_map>
class map : public NativeTree<Key, std::pair<const Key, Value>,
    PairTreeKey<Key, Value>, std::less<Key>,
    Allocator<std::pair<const Key, Value>, Tag> >
{
    typedef NativeTree<Key, std::pair<const Key, Value>,
        PairTreeKey<Key, Value>, std::less<Key>,
        Allocator<std::pair<const Key, Value>, Tag> > Base;
public:
    Value& operator[](const Key& key)
    {
        typename Base::iterator position = Base::lower_bound(key);
        if (position == Base::end() || Base::CompareKeys(key, position->first))
            position = Base::insert(position, typename Base::value_type(key, Value()));
        return position->second;
    }
};

template<class Value, class Memory = StlAllocator<Value> >
class NativeSet : public NativeTree<Value, Value, SetTreeKey<Value>,
    std::less<Value>, Memory, const Value>
{
};

template<class Value, class Tag>
class set : public NativeSet<Value, Allocator<Value, Tag> >
{
};

// Recovered native list dependency shared by spline, Lua and attributed-data
// callers. Allocator labels are retained by the actual rebound allocator.
// Unobserved copy/assignment and remaining list API are declarations.
template<class Value, class Memory = StlAllocator<Value> >
class NativeList
{
    struct Node
    {
        Node* next;
        Node* previous;
        Value value;
    };

    typedef typename Memory::template rebind<Node>::other NodeAllocator;
    NodeAllocator mAllocator;     // actual empty allocator subobject
    Node* mHead;                  // PC +4
    unsigned int mSize;           // PC +8

    Node* AllocateHead()
    {
        Node* head = mAllocator.allocate(1);
        if (head)
            ::new (static_cast<void*>(&head->next)) Node*(head);
        // The native placement-construction guard checks this field address,
        // separately from the returned allocation pointer.
        Node** previous = reinterpret_cast<Node**>(
            reinterpret_cast<std::size_t>(head) + offsetof(Node, previous));
        if (previous)
            ::new (static_cast<void*>(previous)) Node*(head);
        return head;
    }

    Node* AllocateNode(Node* next, Node* previous, const Value& value)
    {
        Node* node = mAllocator.allocate(1);
        if (node)
        {
            node->next = next;
            node->previous = previous;
            ::new (static_cast<void*>(&node->value)) Value(value);
        }
        return node;
    }

    void IncreaseSize(unsigned int count)
    {
        const unsigned int maximum =
            (std::numeric_limits<unsigned int>::max)() / sizeof(Value);
        if (maximum - mSize < count)
            throw std::length_error("list<T> too long");
        mSize += count;
    }

public:
    typedef unsigned int size_type;
    typedef Value value_type;
    typedef Value& reference;
    typedef const Value& const_reference;

    template<class Element>
    class Iterator
    {
        friend class NativeList;
        template<class> friend class Iterator;
        Node* mNode;
    public:
        typedef std::bidirectional_iterator_tag iterator_category;
        typedef Value value_type;
        typedef std::ptrdiff_t difference_type;
        typedef Element* pointer;
        typedef Element& reference;

        Iterator() : mNode(0) {}
        explicit Iterator(Node* node) : mNode(node) {}
        Iterator(const Iterator<Value>& other) : mNode(other.mNode) {}
        reference operator*() const { return mNode->value; }
        pointer operator->() const { return &mNode->value; }
        Iterator& operator++() { mNode = mNode->next; return *this; }
        Iterator operator++(int) { Iterator old(*this); mNode = mNode->next; return old; }
        Iterator& operator--() { mNode = mNode->previous; return *this; }
        Iterator operator--(int) { Iterator old(*this); mNode = mNode->previous; return old; }
        template<class Other> bool operator==(const Iterator<Other>& other) const { return mNode == other.mNode; }
        template<class Other> bool operator!=(const Iterator<Other>& other) const { return mNode != other.mNode; }
    };
    typedef Iterator<Value> iterator;
    typedef Iterator<const Value> const_iterator;

    NativeList() : mHead(AllocateHead()), mSize(0) {}
    NativeList(const NativeList&);
    NativeList& operator=(const NativeList&);

    ~NativeList()
    {
        clear();
        mAllocator.deallocate(mHead, 1);
        mHead = 0;
    }

    iterator begin() { return iterator(mHead->next); }
    const_iterator begin() const { return const_iterator(mHead->next); }
    iterator end() { return iterator(mHead); }
    const_iterator end() const { return const_iterator(mHead); }
    size_type size() const { return mSize; }
    bool empty() const { return mSize == 0; }
    reference front() { return mHead->next->value; }
    const_reference front() const { return mHead->next->value; }
    reference back() { return mHead->previous->value; }
    const_reference back() const { return mHead->previous->value; }

    void clear()
    {
        Node* node = mHead->next;
        mHead->next = mHead;
        mHead->previous = mHead;
        mSize = 0;
        while (node != mHead)
        {
            Node* next = node->next;
            node->value.~Value();
            mAllocator.deallocate(node, 1);
            node = next;
        }
    }

    void push_back(const Value& value)
    {
        Node* head = mHead;
        Node* node = AllocateNode(head, head->previous, value);
        IncreaseSize(1);
        head->previous = node;
        node->previous->next = node;
    }

    void insert(iterator position, const Value& value)
    {
        Node* next = position.mNode;
        Node* node = AllocateNode(next, next->previous, value);
        IncreaseSize(1);
        next->previous = node;
        node->previous->next = node;
    }

    void push_front(const Value& value) { insert(begin(), value); }

    iterator erase(iterator position)
    {
        Node* node = position.mNode;
        Node* next = node->next;
        if (node != mHead)
        {
            node->previous->next = node->next;
            node->next->previous = node->previous;
            node->value.~Value();
            mAllocator.deallocate(node, 1);
            --mSize;
        }
        // Native reads next even for the sentinel; erase(end()) returns the
        // current first node without removing anything.
        return iterator(next);
    }
    void pop_front() { erase(begin()); }
    void pop_back() { erase(iterator(mHead->previous)); }

    iterator erase(iterator first, iterator last)
    {
        if (first==begin() && last==end()) clear();
        else while (first!=last) first=erase(first);
        return last;
    }
    void remove(const Value& value)
    {
        Node* head = mHead;
        Node* node = head->next;
        while (node != head)
        {
            if (node->value == value)
                node = erase(iterator(node)).mNode;
            else
                node = node->next;
        }
    }
};

template<class Value, class Tag = ::_type_list>
class list : public NativeList<Value, Allocator<Value, Tag> >
{
};

// Native deque lifetime used by EAXAemsManager::mWaitList. Two real empty
// allocator objects replace the PS2 deque's node/map allocators. The PC object
// is24 bytes: allocator0, aligned map-storage at4; its cleanup receiver is the
//20-byte storage subobject (EAXAemsManager+C8), with map/size/offset/count at
//+4/+8/+C/+10. No fields represent padding or an unobserved element payload.
template<class Value, class Memory = Allocator<Value, ::_type_deque> >
class NativeDeque;

template<class Object, class Memory>
class NativeDeque<Object*, Memory>
{
    typedef Object* Value;
    typedef typename Memory::template rebind<Value*>::other MapMemory;
    Memory mValueAllocator;
    struct MapStorage
    {
        MapMemory mMapAllocator;
        Value** mMap;
        unsigned int mMapSize;
        unsigned int mOffset;
        unsigned int mSize;
        MapStorage() : mMap(0), mMapSize(0), mOffset(0), mSize(0) {}
    } mStorage;
public:
    typedef Value value_type;
    typedef unsigned int size_type;
    NativeDeque() {}
    NativeDeque(const NativeDeque&);
    NativeDeque& operator=(const NativeDeque&);
    ~NativeDeque() { ReleaseStorage(); }

    // PC004C68D0..004C6942: pointer elements have no destruction operation;
    // the count decrement and last-element offset reset are nevertheless real.
    // Every allocated four-pointer block is freed in reverse map order.
    void ReleaseStorage()
    {
        while (mStorage.mSize)
        {
            --mStorage.mSize;
            if (!mStorage.mSize)
                mStorage.mOffset = 0;
        }
        for (unsigned int block = mStorage.mMapSize; block; )
        {
            Value* memory = mStorage.mMap[--block];
            if (memory)
                mValueAllocator.deallocate(memory, 4);
        }
        if (mStorage.mMap)
            mStorage.mMapAllocator.deallocate(mStorage.mMap, mStorage.mMapSize);
        mStorage.mMapSize = 0;
        mStorage.mMap = 0;
    }

    // No unobserved PS2 enqueue, map growth or iterator algorithm is imported.
    bool empty() const;
    size_type size() const;
    Value& front();
    const Value& front() const;
    Value& back();
    const Value& back() const;
    void push_back(const Value&);
    void push_front(const Value&);
    void pop_back();
    void pop_front();
    void clear();
};

template<class Value, class Tag = ::_type_deque>
class deque : public NativeDeque<Value, Allocator<Value, Tag> >
{
public:
    deque() {}
};

// The default-STL deque in Speech is a distinct20-byte object. Its actual
// four-value blocks and map allocations use the "STL" FastMem label. It has
// one stored allocator object, not the two-allocator24-byte tagged wrapper.
// PC00712430 push,007103E0 map growth,00708A50 tidy and the complete
// front/pop_front emissions0070CDD0/0070D0F0 establish this whole SDK family.
template<class Value, class Memory = StlAllocator<Value> >
class NativeStlDeque;

template<class Memory>
class NativeStlDeque<int, Memory>
{
    typedef int Value;
    static_assert(sizeof(Value) == 4, "Speech queue word size");
    typedef typename Memory::template rebind<Value*>::other MapMemory;
    Memory mValueAllocator;
    Value** mMap;
    unsigned int mMapSize;
    unsigned int mOffset;
    unsigned int mSize;

    void GrowMap(unsigned int count)
    {
        const unsigned int maximumMapSize = 0x0FFFFFFFu;
        if (maximumMapSize - mMapSize < count)
            throw std::length_error("deque<T> too long");
        unsigned int growth = mMapSize / 2;
        if (growth < 8)
            growth = 8;
        if (count < growth && mMapSize <= maximumMapSize - growth)
            count = growth;
        const unsigned int firstBlock = mOffset / 4;
        MapMemory mapAllocator;
        Value** newMap = mapAllocator.allocate(mMapSize + count);
        // Native copies the tail to its unchanged map indices, then moves
        // the wrapped prefix around the newly inserted empty map entries.
        // Zero-byte copies are omitted only to avoid null-pointer arithmetic.
        if (mMapSize != firstBlock)
            std::memcpy(newMap + firstBlock, mMap + firstBlock,
                (mMapSize - firstBlock) * sizeof(Value*));
        if (firstBlock <= count)
        {
            if (firstBlock)
                std::memcpy(newMap + mMapSize, mMap, firstBlock * sizeof(Value*));
            for (unsigned int i = mMapSize + firstBlock; i < mMapSize + count; ++i)
                newMap[i] = 0;
            for (unsigned int i = 0; i < firstBlock; ++i)
                newMap[i] = 0;
        }
        else
        {
            if (count)
                std::memcpy(newMap + mMapSize, mMap, count * sizeof(Value*));
            std::memcpy(newMap, mMap + count, (firstBlock - count) * sizeof(Value*));
            for (unsigned int i = firstBlock - count; i < firstBlock; ++i)
                newMap[i] = 0;
        }
        if (mMap)
            mapAllocator.deallocate(mMap, mMapSize);
        mMap = newMap;
        mMapSize += count;
    }
public:
    typedef Value value_type;
    typedef unsigned int size_type;
    NativeStlDeque() : mMap(0), mMapSize(0), mOffset(0), mSize(0) {}
    NativeStlDeque(const NativeStlDeque&);
    NativeStlDeque& operator=(const NativeStlDeque&);
    ~NativeStlDeque() { ReleaseStorage(); }

    bool empty() const { return mSize == 0; }
    size_type size() const { return mSize; }
    Value& front()
    {
        unsigned int block = mOffset / 4;
        const unsigned int position = mOffset - block * 4;
        if (block >= mMapSize)
            block -= mMapSize;
        return mMap[block][position];
    }
    const Value& front() const
    {
        unsigned int block = mOffset / 4;
        const unsigned int position = mOffset - block * 4;
        if (block >= mMapSize)
            block -= mMapSize;
        return mMap[block][position];
    }
    void push_back(const Value& value)
    {
        if (((mOffset + mSize) & 3u) == 0 && mMapSize <= ((mSize + 4u) >> 2))
            GrowMap(1);
        const unsigned int position = mOffset + mSize;
        unsigned int block = position / 4;
        if (block >= mMapSize)
            block -= mMapSize;
        if (!mMap[block])
            mMap[block] = mValueAllocator.allocate(4);
        Value* destination = mMap[block] + (position & 3u);
        if (destination)
            new (destination) Value(value);
        ++mSize;
    }
    void pop_front()
    {
        if (mSize)
        {
            ++mOffset;
            if (mMapSize * 4 <= mOffset)
                mOffset = 0;
            --mSize;
            if (!mSize)
                mOffset = 0;
        }
    }
    void clear() { ReleaseStorage(); }
    void ReleaseStorage()
    {
        while (mSize)
        {
            --mSize;
            if (!mSize)
                mOffset = 0;
        }
        for (unsigned int block = mMapSize; block; )
        {
            Value* memory = mMap[--block];
            if (memory)
                mValueAllocator.deallocate(memory, 4);
        }
        if (mMap)
        {
            MapMemory mapAllocator;
            mapAllocator.deallocate(mMap, mMapSize);
        }
        mMapSize = 0;
        mMap = 0;
    }
};

#if defined(_M_IX86) || defined(__i386__)
static_assert(sizeof(NativeStlDeque<int>) == 20, "native default-STL Speech deque size");
#endif

// Actual old-MSVC algorithm family used by PVehicle::MakeRoom. The native
// comparator call order and equal-value partition rotations are retained;
// modern std::sort would not establish the same selected vehicle order.
// These library emissions have zero authored game-function credit.
template<class Iterator>
void NativeIterSwap(Iterator first, Iterator second)
{
    typedef typename std::iterator_traits<Iterator>::value_type Value;
    Value saved(*first);
    *first = *second;
    *second = saved;
}

template<class Iterator, class Compare>
void NativeMedianThree(Iterator first, Iterator middle, Iterator last, Compare compare)
{
    if (compare(*middle, *first))
        NativeIterSwap(middle, first);
    if (compare(*last, *middle))
        NativeIterSwap(last, middle);
    if (compare(*middle, *first))
        NativeIterSwap(middle, first);
}

template<class Iterator, class Compare>
void NativeMedianGuess(Iterator first, Iterator middle, Iterator last, Compare compare)
{
    typedef typename std::iterator_traits<Iterator>::difference_type Difference;
    // last is the last element, not the past-the-end iterator.
    if (last - first > 40)
    {
        const Difference step = (last - first + 1) / 8;
        NativeMedianThree(first, first + step, first + step * 2, compare);
        NativeMedianThree(middle - step, middle, middle + step, compare);
        NativeMedianThree(last - step * 2, last - step, last, compare);
        NativeMedianThree(first + step, middle, last - step, compare);
    }
    else
        NativeMedianThree(first, middle, last, compare);
}

template<class Iterator, class Compare>
std::pair<Iterator, Iterator> NativePartition(Iterator first, Iterator last, Compare compare)
{
    Iterator middle = first + (last - first) / 2;
    NativeMedianGuess(first, middle, last - 1, compare);
    Iterator pivotFirst = middle;
    Iterator pivotLast = middle + 1;
    while (first < pivotFirst &&
           !compare(*(pivotFirst - 1), *pivotFirst) &&
           !compare(*pivotFirst, *(pivotFirst - 1)))
        --pivotFirst;
    while (pivotLast < last &&
           !compare(*pivotLast, *pivotFirst) &&
           !compare(*pivotFirst, *pivotLast))
        ++pivotLast;
    Iterator scanFirst = pivotLast;
    Iterator scanLast = pivotFirst;
    for (;;)
    {
        for (; scanFirst < last; ++scanFirst)
        {
            if (compare(*pivotFirst, *scanFirst))
                continue;
            if (compare(*scanFirst, *pivotFirst))
                break;
            NativeIterSwap(pivotLast, scanFirst);
            ++pivotLast;
        }
        while (first < scanLast)
        {
            Iterator previous = scanLast - 1;
            if (compare(*previous, *pivotFirst))
            {
                --scanLast;
                continue;
            }
            if (compare(*pivotFirst, *previous))
                break;
            --pivotFirst;
            NativeIterSwap(pivotFirst, previous);
            --scanLast;
        }
        if (scanLast == first)
        {
            if (scanFirst == last)
                return std::pair<Iterator, Iterator>(pivotFirst, pivotLast);
            if (pivotLast != scanFirst)
                NativeIterSwap(pivotFirst, pivotLast);
            NativeIterSwap(pivotFirst, scanFirst);
            ++pivotLast;
            ++pivotFirst;
            ++scanFirst;
        }
        else
        {
            --scanLast;
            if (scanFirst == last)
            {
                --pivotFirst;
                if (scanLast != pivotFirst)
                    NativeIterSwap(scanLast, pivotFirst);
                --pivotLast;
                NativeIterSwap(pivotFirst, pivotLast);
            }
            else
            {
                NativeIterSwap(scanFirst, scanLast);
                ++scanFirst;
            }
        }
    }
}

template<class Iterator>
void NativeRotate(Iterator first, Iterator middle, Iterator last)
{
    typedef typename std::iterator_traits<Iterator>::value_type Value;
    typedef typename std::iterator_traits<Iterator>::difference_type Difference;
    const Difference left = middle - first;
    const Difference count = last - first;
    Difference divisor = left;
    Difference cycles = count;
    while (divisor)
    {
        Difference remainder = cycles % divisor;
        cycles = divisor;
        divisor = remainder;
    }
    if (cycles >= count || cycles <= 0)
        return;
    Iterator start = first + cycles;
    do
    {
        Value saved(*start);
        Iterator destination = start;
        Iterator source = start + left;
        if (source == last)
            source = first;
        while (source != start)
        {
            *destination = *source;
            destination = source;
            const Difference remaining = last - source;
            if (left < remaining)
                source += left;
            else
                source = first + (left - remaining);
        }
        *destination = saved;
        --start;
    } while (--cycles);
}

template<class Iterator, class Compare>
void NativeInsertionSort(Iterator first, Iterator last, Compare compare)
{
    if (first == last)
        return;
    for (Iterator current = first + 1; current != last; ++current)
    {
        Iterator next = current + 1;
        if (compare(*current, *first))
        {
            if (first != current && current != next)
                NativeRotate(first, current, next);
        }
        else
        {
            Iterator previous = current - 1;
            if (compare(*current, *previous))
            {
                Iterator position;
                do
                {
                    position = previous;
                    --previous;
                } while (compare(*current, *previous));
                if (position != current && current != next)
                    NativeRotate(position, current, next);
            }
        }
    }
}

template<class Iterator, class Value, class Compare>
void NativeHeapSiftUp(Iterator first, int hole, int top, Value value, Compare compare)
{
    int parent = (hole - 1) / 2;
    while (top < hole && compare(first[parent], value))
    {
        first[hole] = first[parent];
        hole = parent;
        parent = (parent - 1) / 2;
    }
    first[hole] = value;
}

template<class Iterator, class Value, class Compare>
void NativeHeapSiftDown(Iterator first, int hole, int count, Value value, Compare compare)
{
    const int top = hole;
    int child = hole * 2 + 2;
    while (child < count)
    {
        if (compare(first[child], first[child - 1]))
            --child;
        first[hole] = first[child];
        hole = child;
        child = child * 2 + 2;
    }
    if (child == count)
    {
        first[hole] = first[count - 1];
        hole = count - 1;
    }
    NativeHeapSiftUp(first, hole, top, value, compare);
}

template<class Iterator, class Compare>
void NativeMakeHeap(Iterator first, Iterator last, Compare compare)
{
    typedef typename std::iterator_traits<Iterator>::value_type Value;
    const int count = static_cast<int>(last - first);
    for (int parent = count / 2; parent > 0; )
    {
        --parent;
        Value value(first[parent]);
        NativeHeapSiftDown(first, parent, count, value, compare);
    }
}

template<class Iterator, class Compare>
void NativeSortHeap(Iterator first, Iterator last, Compare compare)
{
    typedef typename std::iterator_traits<Iterator>::value_type Value;
    while (last - first > 1)
    {
        --last;
        Value value(*last);
        *last = *first;
        NativeHeapSiftDown(first, 0, static_cast<int>(last - first), value, compare);
    }
}

template<class Iterator, class Compare>
void NativeSort(Iterator first, Iterator last, int budget, Compare compare)
{
    typedef typename std::iterator_traits<Iterator>::value_type Value;
    // Only the measured PC word, key, management, start and collision records.
    // Movement in this algorithm uses the actual typed copy operations.
    static_assert(sizeof(Value) == 4 || sizeof(Value) == 8 || sizeof(Value) == 24 ||
                  sizeof(Value) == 32 || sizeof(Value) == 48, "Native sorted record size");
    while (last - first > 32 && budget > 0)
    {
        const std::pair<Iterator, Iterator> partition = NativePartition(first, last, compare);
        budget = budget / 2 + (budget / 2) / 2;
        if (partition.first - first < last - partition.second)
        {
            NativeSort(first, partition.first, budget, compare);
            first = partition.second;
        }
        else
        {
            NativeSort(partition.second, last, budget, compare);
            last = partition.first;
        }
    }
    if (last - first <= 32)
    {
        if (last - first > 1)
            NativeInsertionSort(first, last, compare);
    }
    else
    {
        NativeMakeHeap(first, last, compare);
        NativeSortHeap(first, last, compare);
    }
}

template<class Iterator, class Compare>
void NativeSort(Iterator first, Iterator last, Compare compare)
{
    NativeSort(first, last, static_cast<int>(last - first), compare);
}

template<class Iterator, class Predicate>
Iterator NativeRemoveCopyIf(Iterator first, Iterator last, Iterator output, Predicate predicate)
{
    for (; first != last; ++first)
        if (!predicate(*first))
            *output++ = *first;
    return output;
}

template<class Iterator, class Predicate>
Iterator NativeRemoveIf(Iterator first, Iterator last, Predicate predicate)
{
    while (first != last && !predicate(*first))
        ++first;
    if (first == last)
        return first;
    return NativeRemoveCopyIf(first + 1, last, first, predicate);
}

#if defined(_M_IX86) || defined(__i386__)
static_assert(sizeof(deque<void*>) == 24,
              "native pointer deque retains two allocators and20-byte map storage");
static_assert(sizeof(vector<unsigned int>) == 16,
              "native vector retains its allocator and three pointers");
static_assert(sizeof(VectorIterator<unsigned int>) == 4,
              "native vector iterator stores one pointer");
typedef map<unsigned int, void*> CheckedPointerMap;
static_assert(sizeof(CheckedPointerMap) == 12,
              "native map retains comparison, allocator, head and size");
static_assert(sizeof(CheckedPointerMap::iterator) == 4,
              "native tree iterator stores one node pointer");
static_assert(sizeof(NativeSet<unsigned int>) == 12,
              "native set retains comparison, allocator, head and size");
#endif

} }
