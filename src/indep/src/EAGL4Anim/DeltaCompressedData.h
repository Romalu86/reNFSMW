#pragma once
namespace EAGL4Anim {
class DeltaCompressedData {
public:
    struct DofInfo { float mQuantMin,mQuantRange,mStartValue; };
    DeltaCompressedData();
    unsigned short GetNumDofs() const { return mNumDofs; }
    void SetNumDofs(unsigned short);
    unsigned char GetNumQuantBits() const;
    void SetNumQuantBits(unsigned char);
    const unsigned char* GetDataBlock() const { return reinterpret_cast<const unsigned char*>(this+1); }
    unsigned char* GetDataBlock();
    int GetDeltaDataOffset() const { return mNumDofs*static_cast<int>(sizeof(DofInfo)); }
    int GetFrameStride() const;
    void DecompressValues(int,int,int,int,const float*,float*) const;
    void DecompressValuesIndexed(int,int,int,int,const float*,float*,int,unsigned short*,float) const;
    float DecompressValue(int,int,int,float) const;
    void DecompressValues(int,int,int,const float*,float*,int,const unsigned short*) const;
    void DecompressValuesIndexed(int,int,const float*,float*,int,unsigned short*,float,int,const unsigned short*) const;
    int GetSize(int) const;
private:
    unsigned short mNumDofs;
    unsigned char mNumQuantBits;
    unsigned char mPadding[1]; // Original named field, raw FDR8 type3258.
};
}
