#pragma once
#include "../Identifiers/Attributes.hpp"
#include "../../tools/attribsys/runtime/attribsys.h"

template<class T> class AttributeStructPtr : public T {
public:
    AttributeStructPtr(const char* attributeName);
    AttributeStructPtr(unsigned int attributeKey);
    AttributeStructPtr(AttributeStructPtr& attributeStructPtr);

    void operator=(const char* other);
    void operator=(const Attrib::Collection* other);
    static unsigned int GetClassKey();
    const T& operator*() const;
    const T* operator->() const { return this; }
    operator const T*() const;
private:
    static unsigned int mAttributeClass;
};

template<class T> AttributeStructPtr<T>::AttributeStructPtr(unsigned int namekey)
    : T(namekey,0,0)
{ if(!this->mCollection)T::Change(ATTR_COLLECTION_DEFAULT_COLLECTION); }

template<class T> unsigned int AttributeStructPtr<T>::GetClassKey() { return mAttributeClass; }
