#pragma once
#include "../Identifiers/FrontEndFlags.hpp"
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
    FEString(const FEString& String, bool bReference);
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
        Flags |= FF_DIRTY_CODE_INT;
        LabelHash = hash;
        if (pLabelCallback)
            pLabelCallback->Callback(*this);
    }
    FEWideString& GetWideString();
    virtual FEObject* Clone(bool bReference) { return new FEString(*this, bReference); }
    static void SetLabelCallback(FELabelCallback* callback);
};

inline void FEString::SetString(short* value)
{ string = value; Flags |= FF_DIRTY_CODE_INT; }
inline void FEString::SetString(const char* value)
{ string = value; Flags |= FF_DIRTY_CODE_INT; }
inline unsigned int FEString::GetLabelHash()
{ return LabelHash; }
