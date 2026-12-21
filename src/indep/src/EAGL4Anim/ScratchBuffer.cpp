#include "../eagl4anim/ScratchBuffer.h"
#include "../eagl4anim/eagl4supportdef.h"
namespace EAGL4Anim {
ScratchBuffer ScratchBufferHelper::mScratchBuffers[3];
void ScratchBuffer::AllocateBuffer(unsigned int bufferSize)
{
    ++mRefCount;
    if(bufferSize>mSize) {
        if(mBuffer) EAGL4Internal::EAGL4Free(mBuffer,mSize);
        mSize=bufferSize;
        mBuffer=EAGL4Internal::EAGL4Malloc(bufferSize,"ScratchBuffer::mBuffer");
    }
}
void ScratchBuffer::FreeBuffer()
{
    --mRefCount;
    if(mBuffer && mRefCount<=0) {
        EAGL4Internal::EAGL4Free(mBuffer,mSize);
        mBuffer=0;
    }
}
ScratchBuffer& ScratchBuffer::GetScratchBuffer(int i) { return ScratchBufferHelper::mScratchBuffers[i]; }
void ScratchBuffer::FreeScratchBuffers()
{
    for(int i=0;i<3;++i) {
        ScratchBuffer& buffer=ScratchBufferHelper::mScratchBuffers[i];
        if(buffer.mBuffer) EAGL4Internal::EAGL4Free(buffer.mBuffer,buffer.mSize);
    }
}
}
