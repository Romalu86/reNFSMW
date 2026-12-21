#pragma once
#include "FEObject.h"
#include "FEWideString.h"

class FEString;

class FELabelCallback
{
public:
    virtual void Callback(FEString& string);
};

class FEString : public FEObject
{
    char* pLabelName;
    unsigned int LabelHash;
    static FELabelCallback* pLabelCallback;
public:
    FEWideString string;
    unsigned int Format;
    int Leading;
    unsigned int MaxWidth;

    FEString();
    FEString(const FEString& other, bool copyData);
    virtual ~FEString() { delete[] pLabelName; }
    short* GetString() { return string; }
    void SetString(short* value);
    void SetString(const char* value);
    void SetStringFromUTF8(const char* value);
    void SetLabel(const char* value);
    const char* GetLabel() const;
    unsigned int GetLabelHash();
    void SetLabelHash(unsigned int hash)
    {
        Flags |= 0x400000;
        LabelHash = hash;
        if (pLabelCallback)
            pLabelCallback->Callback(*this);
    }
    FEWideString& GetWideString();
    virtual FEObject* Clone(bool copyData) { return new FEString(*this, copyData); }
    static void SetLabelCallback(FELabelCallback* callback);
};

// Original declarations at PS2 raw007096F4; complete independent native
// boundaries50D860/50D880/50D8A0. Exact original definition scope unproved.
inline void FEString::SetString(short* value)
{ string = value; Flags |= 0x400000; }
inline void FEString::SetString(const char* value)
{ string = value; Flags |= 0x400000; }
inline unsigned int FEString::GetLabelHash()
{ return LabelHash; }
