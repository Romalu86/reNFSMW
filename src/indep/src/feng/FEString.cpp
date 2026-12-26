#include "../Identifiers/FrontEndFlags.hpp"
#include "../Identifiers/FrontEnd.hpp"
#include "FEString.h"
#include <cstring>

extern "C" int Utf8StrLen(const char* string);
extern "C" int Utf8DecodeToUCS2(unsigned short* destination, int length, const char* source);

#pragma bss_seg(".bss$259")
FELabelCallback* FEString::pLabelCallback;
#pragma bss_seg(MW_ZERO_SECTION)

FEString::FEString()
    : FEObject(),pLabelName(0),LabelHash(DIALOG_MESSAGE_NOTHING),string(),Format(0),Leading(0),MaxWidth(0)
{
    Type=FE_String;
}

FEString::FEString(const FEString& String, bool bReference)
    : FEObject(String, bReference), pLabelName(0), string(String.string),
      Format(String.Format), Leading(String.Leading), MaxWidth(String.MaxWidth)
{
    SetLabel(String.pLabelName);
    string.SetLength(String.string.mulBufferLength);
}

void FEString::SetStringFromUTF8(const char* pUTF8String)
{
    const int length = Utf8StrLen(pUTF8String);
    string.SetLength(length + 1);
    Utf8DecodeToUCS2(reinterpret_cast<unsigned short*>(string.mpsString), length + 1, pUTF8String);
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
    Flags |= FF_DIRTY_CODE_INT;
    if (pLabelCallback)
        pLabelCallback->Callback(*this);
}
