#pragma once
#include "Attribute.h"
namespace EAGL4Anim {
class AttributeMetaData {
public:
    enum AttributeType { AT_INVALID=-1,AT_FLOAT=0,AT_INT=1,AT_UNSIGNEDINT=2,AT_SHORT=3,
        AT_UNSIGNEDSHORT=4,AT_CHAR=5,AT_UNSIGNEDCHAR=6,AT_COORD3=7,AT_COORD4=8,
        AT_MAX=9,AT_FITIN32BITS=7,AT_USER=9 };
    AttributeMetaData();
    AttributeMetaData(const char* name,unsigned short type,unsigned short size,AttributeId id)
        : mName(name),mType(type),mSize(size),mId(id) {}
    ~AttributeMetaData() {}
    const char* GetName() const { return mName; }
    unsigned short GetType() const;
    unsigned short GetSize() const;
    AttributeId GetId() const { return mId; }
    void SetName(const char* name);
    void SetType(unsigned short type);
    void SetSize(unsigned short size);
    void SetId(AttributeId attributeId);
private:
    const char* mName;
    unsigned short mPad;
    unsigned short mType;
    unsigned short mSize;
    AttributeId mId;
};
struct AttributeDictionary {
    AttributeDictionary();
    int GetNumUserAttributeMetaData() const;
    const AttributeMetaData* GetUserAttributeMetaData(int attributeIndex) const;
    const AttributeMetaData* GetAttributeMetaData(const char* name) const;
    const AttributeMetaData* GetAttributeMetaData(AttributeId id) const;
    bool GetAttributeId(const char* name,AttributeId& id) const;
    static const AttributeMetaData* GetReservedAttributeMetaData(AttributeId id);
    static const AttributeMetaData* GetReservedAttributeMetaData(const char* name);
    static AttributeMetaData mReservedAttributeMetaData[2];
    int mNumUserAttributes;
    AttributeMetaData mUserAttributes[1];
};
}
