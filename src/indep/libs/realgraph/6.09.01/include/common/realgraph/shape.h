#pragma once
#include <cstddef>
#include <cstdint>
namespace EA { namespace Allocator { class IAllocator; } }
namespace RealShape {
enum OwnedFlag { OWNED_DISABLED=0, OWNED_ENABLED=1 };
enum OwnedDataFlag { OWNED_DATA_DISABLED=0, OWNED_DATA_ENABLED=1 };
enum TexelType {
    TEX_INVALID=0, SHP_NAME=112, SHP_HOT_SPOTS=124, SHP_COMMENT=111,
    SHP_CLIP=122, SHP_EAGL=105, SHP_USER=107, SHP_HEAD=129,
    TEX_ARGB=64, SSH_P_4=1, SSH_P_8=2, SSH_ARGB_1555=3, SSH_RGB_888=4,
    SSH_ARGB_8888=5, SSH_DXT1=96, SSH_DXT3=97, SSH_DXT5=98, SSH_YV12=108,
    SSH_GST_121=8, SSH_GST_221=9, SSH_GST_421=10, SSH_GST_821=11,
    SSH_GST_122=12, SSH_GST_222=13, SSH_GST_422=14, SSH_GST_822=15,
    SSH_CLUT_ARGB_1555=32, SSH_CLUT_ARGB_8888=33,
    GSH_P_4=24, GSH_P_8=25, GSH_5A3=21, GSH_RGB_565=20, GSH_ARGB_8888=22,
    GSH_DXT1=30, GSH_L_4=16, GSH_L_8=17, GSH_AL_44=18, GSH_AL_88=19,
    GSH_YV12=28, GSH_CLUT_5A3=50, GSH_CLUT_RGB_565=49,
    GSH_CLUT_AL_88=48, GSH_CLUT_ARGB_8888=51,
    XSH_P_4=121, XSH_P_8=123, XSH_ARGB_4444=109,
    XSH_ARGB_1555=126, XSH_RGB_565=120, XSH_ARGB_8888=125
};
class ElementInfo {
    friend struct MovieShapeBuilder;
public:
    TexelType GetType() const { return static_cast<TexelType>(mType); }
    bool HasFlag(unsigned int mask) const { return (mFlags & mask)!=0; }
private:
    unsigned int mType:8;
    unsigned int mFlags:24;
};
class ShapeElement {
    friend struct MovieShapeBuilder;
public:
    static void Destroy(ShapeElement*);
    int GetElementType() const;
    TexelType GetType() const { return mElementInfo.GetType(); }
    const ShapeElement* GetNext() const {
        return mNextOffset ? reinterpret_cast<const ShapeElement*>(reinterpret_cast<const unsigned char*>(this)+mNextOffset) : 0;
    }
    ShapeElement* GetNext() { return const_cast<ShapeElement*>(static_cast<const ShapeElement*>(this)->GetNext()); }
    const void* GetData() const { return mDataOffset ? reinterpret_cast<const unsigned char*>(this)+mDataOffset : 0; }
    void* GetData() { return const_cast<void*>(static_cast<const ShapeElement*>(this)->GetData()); }
    int GetDataSize() const { return mDataSize; }
    void SetData(void* data,int bytes) {
        if (!data) { mDataOffset=0; mDataSize=0; }
        else { mDataOffset=static_cast<int>(reinterpret_cast<std::uintptr_t>(data)-reinterpret_cast<std::uintptr_t>(this)); mDataSize=bytes; }
    }
    OwnedFlag GetOwnedFlag() const { return mElementInfo.HasFlag(4) ? OWNED_ENABLED : OWNED_DISABLED; }
    OwnedDataFlag GetOwnedDataFlag() const { return mElementInfo.HasFlag(8) ? OWNED_DATA_ENABLED : OWNED_DATA_DISABLED; }
private:
    ElementInfo mElementInfo;
    int mNextOffset;
    int mDataOffset;
    int mDataSize;
};
class TextureElement : public ShapeElement {
    friend struct MovieShapeBuilder;
public:
    void SetWidth(unsigned short width) { mWidth = width; }
    void SetHeight(unsigned short height) { mHeight = height; }
    int GetWidth() const { return mWidth; }
    int GetHeight() const { return mHeight; }
private:
    int mShapeX,mShapeY,mWidth,mHeight;
};
// Shape is a view of a linked, variable length element stream.
class Shape {
public:
    ShapeElement* GetElement(int) const;
    TextureElement* GetTexture() const;
};
class GraphObject {
public:
    static void SetAllocator(EA::Allocator::IAllocator*);
    static EA::Allocator::IAllocator* GetAllocator();
};
static_assert(sizeof(ElementInfo)==4 && sizeof(ShapeElement)==16 && sizeof(TextureElement)==32,"Shape element format");
}
