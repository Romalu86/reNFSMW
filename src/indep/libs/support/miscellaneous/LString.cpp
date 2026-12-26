#include <string.h>
#include "FixedText.h"

class LString
{
    const char* fPtr;
    unsigned int fLen;
public:
    const char* SplitAtFirstOccurence(int character, LString* first, LString* last, int idxToStart) const;
    const char* SplitAtLastOccurence(int character, LString* first, LString* last) const;
    const char* SplitAtIndex(int index, LString* first, LString* last) const;
    const char* AsString() const;
};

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

const char* LString::AsString() const
{
    static char stringBuffer[256];
    const unsigned int length = fLen < sizeof(stringBuffer) ? fLen : sizeof(stringBuffer) - 1;
    CopyFixedText(stringBuffer, fPtr, length);
    stringBuffer[length] = 0;
    return stringBuffer;
}
