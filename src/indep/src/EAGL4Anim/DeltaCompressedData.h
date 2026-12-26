#pragma once
namespace EAGL4Anim {
class DeltaCompressedData {
public:
    struct DofInfo { float mQuantMin,mQuantRange,mStartValue; };
    DeltaCompressedData();
    unsigned short GetNumDofs() const { return mNumDofs; }
    void SetNumDofs(unsigned short numDofs);
    unsigned char GetNumQuantBits() const;
    void SetNumQuantBits(unsigned char numQuantBits);
    const unsigned char* GetDataBlock() const { return reinterpret_cast<const unsigned char*>(this+1); }
    unsigned char* GetDataBlock();
    int GetDeltaDataOffset() const { return mNumDofs*static_cast<int>(sizeof(DofInfo)); }
    int GetFrameStride() const;
    void DecompressValues(int startDof,int numDofs,int prevFrame,int currFrame,const float* prevValues,float* currValues) const;
    void DecompressValuesIndexed(int startDof,int numDofs,int prevFrame,int currFrame,const float* prevValues,float* currValues,int valuesPerIndex,unsigned short* indices,float scale) const;
    float DecompressValue(int dofIndex,int prevFrame,int currFrame,float prevValue) const;
    void DecompressValues(int valuesPerIndex,int prevFrame,int currFrame,const float* prevValues,float* currValues,int numDofMask,const unsigned short* dofMask) const;
    void DecompressValuesIndexed(int prevFrame,int currFrame,const float* prevValues,float* currValues,int valuesPerIndex,unsigned short* indices,float scale,int numDofMask,const unsigned short* dofMask) const;
    int GetSize(int valueCount) const;
private:
    unsigned short mNumDofs;
    unsigned char mNumQuantBits;
    unsigned char mPadding[1];
};
}
