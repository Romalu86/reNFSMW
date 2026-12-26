#pragma once

class MD5
{
public:
    MD5();
    virtual ~MD5();
    void Update(const void* buffer, int length);
    void* GetRaw();
    const char* GetString();
    unsigned char operator[](int index);
    operator const char*();
    operator const unsigned char*();
    int GetRawLength();
    int GetStringLength();
    void Reset();
private:
    void _Transform();
    void _Final();
    unsigned int uCount, uRegs[4];
    unsigned char strData[64];
    bool computed;
    unsigned char rawMD5[16], strMD5[33];
};

inline MD5::MD5() { Reset(); }

inline void MD5::Reset()
{
    uCount = 0;
    uRegs[0] = 0x67452301u;
    uRegs[1] = 0xEFCDAB89u;
    uRegs[2] = 0x98BADCFEu;
    uRegs[3] = 0x10325476u;
    computed = false;
}

inline MD5::~MD5()
{}

inline int MD5::GetRawLength()
{
    GetRaw();
    return computed ? 16 : 0;
}
