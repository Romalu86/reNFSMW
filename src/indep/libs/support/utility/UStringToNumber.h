#pragma once

// Original type records 01080D64 / 01080D70; storage checked against PC.
struct StringToNumberEntry
{
    int number;
    const char* string;
};

class StringToNumber
{
    int numItems;
    StringToNumberEntry* unsorted_table;
    StringToNumberEntry* string_sorted_table;
    StringToNumberEntry* number_sorted_table;
    int BinarySearch(const char* string);
    int BinarySearch(int number);
public:
    StringToNumber(StringToNumberEntry* table);
    ~StringToNumber();
    int ConvertStringToNumber(const char* string);
    const char* ConvertNumberToString(int number);
};

static_assert(sizeof(StringToNumberEntry) == 8, "Original PC entry stride");
static_assert(sizeof(StringToNumber) == 16, "Original PC table object");
