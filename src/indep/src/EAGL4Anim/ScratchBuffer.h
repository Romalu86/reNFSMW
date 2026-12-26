#pragma once
namespace AnimationRuntime { struct Bindings; }
namespace EAGL4Anim {
class ScratchBuffer {
public:

    void* GetBuffer() { return mBuffer; }
    unsigned int GetSize() const;
    void AllocateBuffer(unsigned int bufferSize);
    void FreeBuffer();
    static ScratchBuffer& GetScratchBuffer(int i);
    static void FreeScratchBuffers();
private:
    void* mBuffer;
    unsigned int mSize;
    int mRefCount;
};
class ScratchBufferHelper {
    friend struct AnimationRuntime::Bindings;
    friend class ScratchBuffer;
private:
    static ScratchBuffer mScratchBuffers[3];
};
}
