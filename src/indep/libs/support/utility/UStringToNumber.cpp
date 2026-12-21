#include "UStringToNumber.h"
#include "FastMem.h"
#include "../../../bware/inc/bware.hpp"
#include <stdlib.h>
#include <string.h>

// PC 005CA570..005CA5B1; original compare_entry_string__FPCvT0.
int compare_entry_string(const void* first, const void* second)
{
    return strcmp(static_cast<const StringToNumberEntry*>(first)->string,
                  static_cast<const StringToNumberEntry*>(second)->string);
}

// PC 005CA5C0..005CA5CD; original compare_entry_number__FPCvT0.
int compare_entry_number(const void* first, const void* second)
{
    return static_cast<const StringToNumberEntry*>(first)->number -
           static_cast<const StringToNumberEntry*>(second)->number;
}

// PC 005D2AC0..005D2B83. PC allocation label at 008A354C.
StringToNumber::StringToNumber(StringToNumberEntry* table)
{
    int count = 0;
    while (table[count].string) ++count;
    numItems = count;
    unsorted_table = table;
    if (count > 30)
    {
        StringToNumberEntry* memory = static_cast<StringToNumberEntry*>(gFastMem.Alloc(count * sizeof(StringToNumberEntry) * 2, "StringToNumber"));
        number_sorted_table = memory + count;
        string_sorted_table = memory;
        for (int i = 0; i < numItems; ++i)
        {
            string_sorted_table[i] = table[i];
            number_sorted_table[i] = table[i];
        }
        qsort(string_sorted_table, numItems, sizeof(StringToNumberEntry), compare_entry_string);
        qsort(number_sorted_table, numItems, sizeof(StringToNumberEntry), compare_entry_number);
    }
    else
    {
        string_sorted_table = 0;
        number_sorted_table = 0;
    }
}

// PC 005D0560..005D0592. The PC body contains the inlined FastMem free-list update.
StringToNumber::~StringToNumber()
{
    if (string_sorted_table)
    {
        unsigned int size = numItems * sizeof(StringToNumberEntry) * 2;
        if (size > 1024) bFree(string_sorted_table);
        else
        {
            unsigned int index = (size - 1) >> 4;
            FastMem::FreeBlock* memory = reinterpret_cast<FastMem::FreeBlock*>(string_sorted_table);
            memory->mNext = gFastMem.mFreeLists[index];
            gFastMem.mFreeLists[index] = memory;
        }
    }
}

// PC 005CA5D0..005CA69A. The original probes the final midpoint again on failure.
int StringToNumber::BinarySearch(const char* string)
{
    int low = 0;
    int high = numItems - 1;
    int mid = -1;
    while (high >= low)
    {
        mid = (low + high) >> 1;
        int compare = strcmp(string, string_sorted_table[mid].string);
        if (compare > 0) low = mid + 1;
        else if (compare < 0) high = mid - 1;
        else return mid;
    }
    if (strcmp(string, string_sorted_table[mid].string) == 0) {
        return mid;
    } else {
        return -1;
    }
}

// PC 005CA6A0..005CA6E4.
int StringToNumber::BinarySearch(int number)
{
    int low = 0;
    int high = numItems - 1;
    int mid = -1;
    while (high >= low)
    {
        mid = (low + high) >> 1;
        int candidate = number_sorted_table[mid].number;
        if (number > candidate) low = mid + 1;
        else if (number < candidate) high = mid - 1;
        else return mid;
    }
    return number == number_sorted_table[mid].number ? mid : -1;
}

// PC 005D05A0..005D0635.
int StringToNumber::ConvertStringToNumber(const char* string)
{
    StringToNumberEntry* sorted = string_sorted_table;
    if (sorted)
    {
        int index = BinarySearch(string);
        return index == -1 ? -1 : sorted[index].number;
    }
    for (int i = 0; i < numItems; ++i)
        if (strcmp(string, unsorted_table[i].string) == 0) return unsorted_table[i].number;
    return -1;
}

// PC 005D0640..005D0693.
const char* StringToNumber::ConvertNumberToString(int number)
{
    StringToNumberEntry* sorted = number_sorted_table;
    if (sorted)
    {
        int index = BinarySearch(number);
        return index == -1 ? 0 : sorted[index].string;
    }
    for (int i = 0; i < numItems; ++i)
        if (unsorted_table[i].number == number) return unsorted_table[i].string;
    return 0;
}
