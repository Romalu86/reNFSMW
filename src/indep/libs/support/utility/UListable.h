#pragma once
#include "UCollections.h"
#include <algorithm>

// Host access bindings for the observed player-list operands in racing AI.
// These friends add no storage and make no original source-text claim.
struct RaceDrivingBindings;
struct VehicleFamilyBindings;
struct SpawnManagerBindings;
struct CopManagerBindings;
struct TrafficManagerBindings;
class AIActionRace;

namespace UTL { namespace Collections {

template<class INSTANCE, int Capacity, class LIST, unsigned int ListCount>
class ListableSet
{
    friend struct ::CopManagerBindings;
    friend struct ::TrafficManagerBindings;
    friend struct ::VehicleFamilyBindings;
    friend struct ::SpawnManagerBindings;
    friend struct ::RaceDrivingBindings;
    friend class ::AIActionRace;
public:
    class List : public _Storage<INSTANCE*, Capacity> {};

private:
    class _ListSet
    {
        friend class ListableSet;
        List _buckets[ListCount];

    public:
        _ListSet()
        {
            for (unsigned int index = 0; index < ListCount; ++index)
                _buckets[index].reserve(Capacity);
        }

    private:

        void _add(INSTANCE* instance, unsigned int index)
        {
            _buckets[index].push_back(instance);
        }
        void _remove(INSTANCE* instance, unsigned int index)
        {
            List& list = _buckets[index];
            INSTANCE** first = std::remove(list.begin(), list.end(), instance);
            if (first != list.end())
                list.erase(first, list.end());
        }
    };
    static _ListSet _mLists;

public:
    static List& GetList(LIST index)
    {
        return _mLists._buckets[static_cast<unsigned int>(index)];
    }
    static int Count(LIST index)
    {
        return static_cast<int>(GetList(index).size());
    }
    static INSTANCE* First(LIST index)
    {
        const List& list = GetList(index);
        return list.size() ? list.front() : 0;
    }
    static INSTANCE* Last(LIST index)
    {
        const List& list = GetList(index);
        return list.size() ? list.back() : 0;
    }
    INSTANCE* Next(LIST index) const
    {
        const List& list = GetList(index);
        INSTANCE* const* current = std::find(list.begin(), list.end(),
            static_cast<const INSTANCE*>(this));
        if (current != list.end() && ++current != list.end())
            return *current;
        return 0;
    }
    INSTANCE* Prev(LIST index) const;
    INSTANCE* NextCircular(LIST index) const;
    INSTANCE* PrevCircular(LIST index) const;

protected:
    void AddToList(LIST index)
    {
        _mLists._add(static_cast<INSTANCE*>(this), static_cast<unsigned int>(index));
    }
    void UnList(LIST index)
    {
        _mLists._remove(static_cast<INSTANCE*>(this), static_cast<unsigned int>(index));
    }
    void UnList()
    {
        for (unsigned int index = 0; index < ListCount; ++index)
            _mLists._remove(static_cast<INSTANCE*>(this), index);
    }
    ~ListableSet() { UnList(); }
};

template<class INSTANCE, int Capacity, class LIST, unsigned int ListCount>
typename ListableSet<INSTANCE, Capacity, LIST, ListCount>::_ListSet
    ListableSet<INSTANCE, Capacity, LIST, ListCount>::_mLists;

template<class INSTANCE, int Capacity>
class Listable
{
    friend struct ::CopManagerBindings;
    friend struct ::TrafficManagerBindings;
    friend struct ::VehicleFamilyBindings;
    friend struct ::SpawnManagerBindings;
public:
    class List : public _Storage<INSTANCE*, Capacity>
    {
    public:
        // R26 native6445E0; CameraAI instance483EE0 corroborates the generic body.
        List() { this->reserve(Capacity); }
    };
    static int Count() { return static_cast<int>(_mTable.size()); }
    static List& GetList() { return _mTable; }
    static INSTANCE* First();
    static INSTANCE* Last();
    INSTANCE* Next() const;
    INSTANCE* Prev() const;
    INSTANCE* NextCircular() const;
    INSTANCE* PrevCircular() const;
protected:
    // R26 native635650, with an additional derived-base adjustment instance46FB00.
    Listable() { _mTable.push_back(static_cast<INSTANCE*>(this)); }
    ~Listable() { Unlist(); }
    void Unlist()
    {
        INSTANCE** first = std::remove(_mTable.begin(), _mTable.end(), static_cast<INSTANCE*>(this));
        if (first != _mTable.end())
            _mTable.erase(first, _mTable.end());
    }
private:
    static List _mTable;
};

template<class INSTANCE, int Capacity>
typename Listable<INSTANCE, Capacity>::List Listable<INSTANCE, Capacity>::_mTable;

template<class INSTANCE>
class Countable
{
public:
    static int Count() { return _mCount; }
protected:
    Countable() { ++_mCount; }
    Countable(const Countable&);
    ~Countable() { --_mCount; }
private:
    static int _mCount;
};

template<class INSTANCE>
int Countable<INSTANCE>::_mCount = 0;

template<class INSTANCE>
class Singleton
{
    friend struct ::CopManagerBindings;
    friend struct ::TrafficManagerBindings;
public:
    static INSTANCE* Get() { return mInstance; }
    static bool Exists() { return mInstance != 0; }
protected:
    Singleton() { mInstance = static_cast<INSTANCE*>(this); }
    ~Singleton() { mInstance = 0; }
private:
    static INSTANCE* mInstance;
};

template<class INSTANCE>
INSTANCE* Singleton<INSTANCE>::mInstance = 0;

} }
