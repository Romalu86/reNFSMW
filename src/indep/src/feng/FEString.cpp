#include "FEString.h"
#include <cstring>

extern "C" int Utf8StrLen(const char* string);
extern "C" int Utf8DecodeToUCS2(unsigned short* destination, int length, const char* source);

#pragma bss_seg(".bss$259")
FELabelCallback* FEString::pLabelCallback;
#pragma bss_seg(MW_ZERO_SECTION)

FEString::FEString()
    : FEObject(),pLabelName(0),LabelHash(0xFFFFFFFFu),string(),Format(0),Leading(0),MaxWidth(0)
{
    Type=FE_String;
}
#if defined(_M_IX86) || defined(__i386__)
static_assert(sizeof(FEObject)==92,"Native FEString base extent");
static_assert(sizeof(FEString)==120,"Native parser string allocation");
#endif

FEString::FEString(const FEString& other, bool copyData)
    : FEObject(other, copyData), pLabelName(0), string(other.string),
      Format(other.Format), Leading(other.Leading), MaxWidth(other.MaxWidth)
{
    SetLabel(other.pLabelName);
    string.SetLength(other.string.mulBufferLength);
}

void FEString::SetStringFromUTF8(const char* value)
{
    int length = Utf8StrLen(value) + 1;
    string.SetLength(length);
    Utf8DecodeToUCS2(reinterpret_cast<unsigned short*>(string.mpsString), length, value);
    Flags |= 2;
}

void FEString::SetLabel(const char* pString)
{
    delete[] pLabelName;
    pLabelName = 0;
    if (pString)
    {
        pLabelName = new char[std::strlen(pString) + 1];
        std::strcpy(pLabelName, pString);
    }
    LabelHash = FEHashUpper(pLabelName);
    Flags |= 0x400000;
    if (pLabelCallback)
        pLabelCallback->Callback(*this);
}
