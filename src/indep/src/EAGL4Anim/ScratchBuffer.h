#pragma once
namespace AnimationRuntime { struct Bindings; }
namespace EAGL4Anim {
class ScratchBuffer {
public:
    // Implicit value construction only. The three static native records are
    // BSS-zero; no invented heap allocation or initialization routine.
    void* GetBuffer() { return mBuffer; }
    unsigned int GetSize() const;
    void AllocateBuffer(unsigned int);
    void FreeBuffer();
    static ScratchBuffer& GetScratchBuffer(int);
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
