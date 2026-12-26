#pragma once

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
    StringToNumber(StringToNumberEntry* null_terminated_table);
    ~StringToNumber();
    int ConvertStringToNumber(const char* string);
    const char* ConvertNumberToString(int number);
};
