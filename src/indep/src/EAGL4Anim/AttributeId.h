#pragma once
namespace EAGL4Anim {
class AttributeId {
public:
    enum ID { ID_INVALID=0, ID_FPS=1, ID_MAX=2, ID_USERBASE=128 };
    AttributeId();
    AttributeId(unsigned short);
    AttributeId(ID id) : mId(static_cast<unsigned short>(id)) {}
    AttributeId(unsigned char,unsigned char);
    AttributeId(const AttributeId& other) : mId(other.mId) {}
    ~AttributeId() {}
    ID GetId() const { return static_cast<ID>(mId); }
    AttributeId& operator=(const AttributeId& rhs) { mId=rhs.mId; return *this; }
    bool operator==(const AttributeId& rhs) const { return mId==rhs.mId; }
private:
    unsigned short mId;
};
}
