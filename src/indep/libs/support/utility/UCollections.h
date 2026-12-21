#pragma once
#include "UTLVector.h"
#include <algorithm>

namespace UTL { namespace Collections {

struct _KeyedNode
{
    unsigned int Handle;
    void* Ref;
    _KeyedNode(unsigned int handle, void* ref) : Handle(handle), Ref(ref) {}
    bool operator<(const _KeyedNode& other) const { return Handle < other.Handle; }
    static _KeyedNode* Search(_KeyedNode* begin, _KeyedNode* end,
                              unsigned int handle);
};

template<class T, int Capacity>
class _Storage : public UTL::FixedVector<T, Capacity>
{
};

template <class HANDLE, class INSTANCE, int MAX_INSTANCES>
class Instanceable
{
public:
    Instanceable() : _mHandle(++_mHNext)
    {
        _mList.push_back(_KeyedNode(_mHandle, static_cast<INSTANCE*>(this)));
    }
    ~Instanceable()
    {
        _mList.erase(_KeyedNode::Search(_mList.begin(), _mList.end(), _mHandle));
    }
    static INSTANCE* FindInstance(HANDLE handle)
    {
        if (handle)
        {
            _KeyedNode* node = _KeyedNode::Search(_mList.begin(), _mList.end(),
                reinterpret_cast<unsigned int>(handle));
            if (node)
                return static_cast<INSTANCE*>(node->Ref);
        }
        return 0;
    }
    HANDLE GetInstanceHandle() const
    {
        return reinterpret_cast<HANDLE>(_mHandle);
    }
    static unsigned int InstanceCount() { return _mList.size(); }

private:
    class _List : public _Storage<_KeyedNode, MAX_INSTANCES>
    {
    public:
        // R26 native67F9B0, reached by the static HSIMABLE list initializer.
        _List() { this->reserve(MAX_INSTANCES); }
    };
    unsigned int _mHandle;
    static unsigned int _mHNext;
    static _List _mList;
};

template<class HANDLE, class INSTANCE, int MAX_INSTANCES>
unsigned int Instanceable<HANDLE, INSTANCE, MAX_INSTANCES>::_mHNext = 0;

template<class HANDLE, class INSTANCE, int MAX_INSTANCES>
typename Instanceable<HANDLE, INSTANCE, MAX_INSTANCES>::_List
    Instanceable<HANDLE, INSTANCE, MAX_INSTANCES>::_mList;

template<class INSTANCE, int Capacity>
class GarbageNode
{
public:
    class Collector
    {
        friend class GarbageNode;
        struct _Node
        {
            INSTANCE* myptr;
            int refcount;
            _Node(INSTANCE* instance) : myptr(instance), refcount(1) {}
            bool operator==(const _Node& other) const { return other.myptr == myptr; }
            static bool is_dead(const _Node& node) { return node.refcount == 0; }
        };

        _Storage<_Node, Capacity> _mDirty;
        _Storage<_Node, Capacity> _mClean;
        unsigned int _mCount;

        void _Add(INSTANCE* instance)
        {
            _mClean.push_back(_Node(instance));
            ++_mCount;
        }
        void _Remove(INSTANCE* instance)
        {
            _Node* end = std::remove(_mClean.begin(), _mClean.end(), _Node(instance));
            if (end != _mClean.end())
                _mClean.erase(end, _mClean.end());
            end = std::remove(_mDirty.begin(), _mDirty.end(), _Node(instance));
            if (end != _mDirty.end())
                _mDirty.erase(end, _mDirty.end());
            --_mCount;
        }
        bool _Release(INSTANCE* instance)
        {
            for (_Node* node = _mClean.begin(); node != _mClean.end(); ++node)
                if (node->refcount && node->myptr == instance)
                {
                    node->refcount = 0;
                    _mDirty.push_back(_Node(instance));
                    return true;
                }
            return false;
        }

    public:
        Collector()
        {
            // PC initializes both stores and reserves them here. The original
            // body does not assign _mCount; static collector zero-init precedes it.
            _mDirty.reserve(Capacity);
            _mClean.reserve(Capacity);
        }
        unsigned int Size();
        void Collect()
        {
            _mClean.erase(std::remove_if(_mClean.begin(), _mClean.end(), _Node::is_dead),
                          _mClean.end());
            while (_mDirty.size())
            {
                INSTANCE* instance = _mDirty.begin()->myptr;
                _mDirty.erase(_mDirty.begin());
                delete instance;
            }
            _mClean.erase(std::remove_if(_mClean.begin(), _mClean.end(), _Node::is_dead),
                          _mClean.end());
        }
        void Shutdown()
        {
            Collect();
            for (_Node* node = _mClean.begin(); node != _mClean.end(); ++node)
                if (node->refcount)
                    _mDirty.push_back(*node);
            _mClean.clear();
            Collect();
        }
    };

    bool ReleaseGC()
    {
        _mDirty = true;
        return _mCollector._Release(_This());
    }
    bool IsDirty();
    static Collector& GetGC() { return _mCollector; }

protected:
    // Complete PC constructors/destructors; exact original own definition
    // scope remains provisional. Each generic definition is counted once.
    GarbageNode() : _mDirty(false) { _mCollector._Add(_This()); }
    ~GarbageNode() { _mCollector._Remove(_This()); }

private:
    INSTANCE* _This() { return static_cast<INSTANCE*>(this); }
    bool _mDirty;
    static Collector _mCollector;
};

template<class INSTANCE, int Capacity>
typename GarbageNode<INSTANCE, Capacity>::Collector
    GarbageNode<INSTANCE, Capacity>::_mCollector;

} }

#include "UStandard.h"
struct _type_UContainer;
namespace UTL { namespace Collections {
// Original container declaration with the restored native list member.
template<class T,class Tag> class Container {
protected:
    class Elements : public UTL::Std::list<T*,Tag> {
    public:
        Elements() {}
        // Complete PC00682760..00682832. The original Elements destructor
        // owns the pointed-to objects and explicitly clears their list; the
        // base destructor then performs its own clear and sentinel release.
        ~Elements()
        {
            typename UTL::Std::list<T*,Tag>::iterator current = this->begin();
            const typename UTL::Std::list<T*,Tag>::iterator end = this->end();
            while (current != end)
            {
                T::Destroy(*current);
                ++current;
            }
            this->clear();
        }
    };
    Container() {}
    ~Container() {}
    // Native006846A0: the element factory is called before list insertion.
    template<class SIGNATURE, class PARAMS>
    T* BuildElement(SIGNATURE sig, const PARAMS& params)
    {
        T* e = T::CreateInstance(sig, params);
        if (e)
            _mElements.push_back(e);
        return e;
    }
    // Native0067DCE0: only an element found in this owner may be destroyed.
    bool DestroyElement(T& b)
    {
        typename Elements::iterator iter =
            std::find(_mElements.begin(), _mElements.end(), &b);
        if (iter == _mElements.end())
            return false;
        _mElements.erase(iter);
        T::Destroy(&b);
        return true;
    }
    const Elements& GetElements() const;
private:
    Elements _mElements;
};
} }


template<class INSTANCE,int Capacity>
inline bool UTL::Collections::GarbageNode<INSTANCE,Capacity>::IsDirty() { return _mDirty; }
