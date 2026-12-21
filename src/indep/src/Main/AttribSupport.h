#pragma once
#include "../../tools/attribsys/runtime/attribsys.h"
// Original template declarations; no generated constructor is credited.
template<class T> class AttributeStructPtr : public T {
public:
    AttributeStructPtr(const char*);
    AttributeStructPtr(unsigned int);
    AttributeStructPtr(AttributeStructPtr&);
    
    void operator=(const char*);
    void operator=(const Attrib::Collection*);
    static unsigned int GetClassKey();
    const T& operator*() const;
    const T* operator->() const { return this; }
    operator const T*() const;
private:
    static unsigned int mAttributeClass;
};


template<class T> AttributeStructPtr<T>::AttributeStructPtr(unsigned int namekey)
    : T(namekey,0,0)
{ if(!this->mCollection)T::Change(0xEEC2271Au); }


template<class T> unsigned int AttributeStructPtr<T>::GetClassKey() { return mAttributeClass; }
