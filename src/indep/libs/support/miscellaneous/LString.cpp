#include <string.h>
#include "FixedText.h"

// Original class declaration: PS2 FDR15 record01092638.
// Declaration is retained here because no LString header path occurs in the debug source tree.
class LString
{
    const char* fPtr;
    unsigned int fLen;
public:
    const char* SplitAtFirstOccurence(int character, LString* first, LString* last, int start) const;
    const char* SplitAtLastOccurence(int character, LString* first, LString* last) const;
    const char* SplitAtIndex(int index, LString* first, LString* last) const;
    const char* AsString() const;
};

// PC 005CBEC0..005CBF13
const char* LString::SplitAtFirstOccurence(int c, LString* l1, LString* l2, int idxToStart) const
{
    const char* cursor = fPtr + idxToStart;
    const char* end = fPtr + fLen;
    while (cursor < end && static_cast<signed char>(*cursor) != c) ++cursor;
    if (l1)
    {
        l1->fPtr = fPtr;
        l1->fLen = static_cast<unsigned int>(cursor - fPtr);
    }
    if (l2)
    {
        l2->fPtr = cursor;
        l2->fLen = static_cast<unsigned int>(fPtr + fLen - cursor);
    }
    return cursor;
}

// PC 005CBF20..005CBF6C
const char* LString::SplitAtLastOccurence(int c, LString* l1, LString* l2) const
{
    const char* cursor = fPtr + fLen;
    while (cursor > fPtr && static_cast<signed char>(cursor[-1]) != c) --cursor;
    if (l1)
    {
        l1->fPtr = fPtr;
        l1->fLen = static_cast<unsigned int>(cursor - fPtr);
    }
    if (l2)
    {
        l2->fPtr = cursor;
        l2->fLen = static_cast<unsigned int>(fPtr + fLen - cursor);
    }
    return cursor;
}

// PC 005CBF70..005CBFA8
const char* LString::SplitAtIndex(int idx, LString* l1, LString* l2) const
{
    const char* cursor = fPtr + idx;
    if (l1)
    {
        l1->fPtr = fPtr;
        l1->fLen = static_cast<unsigned int>(cursor - fPtr);
    }
    if (l2)
    {
        l2->fPtr = cursor;
        l2->fLen = static_cast<unsigned int>(fPtr + fLen - cursor);
    }
    return cursor;
}

// PC 005CBFB0..005CBFD8
const char* LString::AsString() const
{
    static char temp[256];
    const unsigned int length = fLen < sizeof(temp) ? fLen : sizeof(temp) - 1;
    CopyFixedText(temp, fPtr, length);
    temp[length] = 0;
    return temp;
}
