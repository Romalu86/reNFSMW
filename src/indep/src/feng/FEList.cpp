#include "../Identifiers/MenuFlags.hpp"
#include <new>
#include "FEList.h"
#include <cstring>

char FEUpperCase(char character)
{
    if (character >= 'a' && character <= 'z')
        character += 'A' - 'a';
    return character;
}

char FELowerCase(char character)
{
    return character >= 'A' && character <= 'Z' ? static_cast<char>(character + 32) : character;
}

int FEStricmp(const char* first, const char* second)
{
    char a, b;
    do
    {
        a = FEUpperCase(*first++);
        b = FEUpperCase(*second++);
    }
    while (a && a == b);
    return static_cast<signed char>(a) - static_cast<signed char>(b);
}

#pragma optimize("s", on)
#pragma inline_depth(1)
bool FEStrInStr(const char* pString, const char* pSubString)
{
    for (; *pString; ++pString)
    {
        if (*pString != *pSubString)
            continue;
        const char* first = pString + 1;
        const char* second = pSubString + 1;
        while (*first && *second && *first == *second)
        {
            ++first;
            ++second;
        }
        if (!*first || !*second)
            return true;
    }
    return false;
}
#pragma inline_depth()
#pragma optimize("", on)

unsigned int FEHash(const char* string)
{
    unsigned int hash = FE_HASH_SEED;
    if (string)
        while (*string)
            hash = hash * 33 + static_cast<unsigned char>(*string++);
    return hash;
}

unsigned int FEHashUpper(const char* string)
{
    unsigned int hash = FE_HASH_SEED;
    if (string)
    {
        while (*string)
        {
            hash *= 33;
            hash += static_cast<unsigned char>(FEUpperCase(*string++));
        }
    }
    return hash;
}

FENode::~FENode() { if (name) delete[] name; }

bool FENode::SetName(const char* theName)
{
    bool result = false;
    if (name)
    {
        delete[] name;
        name = 0;
    }
    if (theName)
    {
        name = new char[std::strlen(theName) + 1];
        if (name)
        {
            std::strcpy(name, theName);
            result = true;
        }
    }
    nameHash = FEHashUpper(name);
    return result;
}

void FEMinList::AddNode(FEMinNode* insertpoint, FEMinNode* node)
{
    InsertAfter(insertpoint, node);
}

bool FEMinList::IsInList(FEMinNode* node) const
{
    for (FEMinNode* item = head; item; item = item->next)
        if (item == node)
            return true;
    return false;
}

int FEMinList::ElementNumber(FEMinNode* node)
{
    int index = 0;
    for (FEMinNode* item = head; item; item = item->next, ++index)
        if (item == node)
            return index;
    return -1;
}

FEMinNode* FEMinList::RemNode(FEMinNode* node)
{
    return Unlink(node);
}

FEMinNode* FEMinList::RemTail()
{
    FEMinNode* node = tail;
    if (node)
        RemNode(node);
    return node;
}

FEMinNode* FEMinList::FindNode(unsigned int ordinalnumber) const
{
    unsigned int current = 0;
    FEMinNode* node = head;
    while (node)
    {
        if (current == ordinalnumber)
            break;
        node = node->next;
        ++current;
    }
    return node;
}

void FEMinList::Swap(FEMinNode* first, FEMinNode* second)
{
    if (!first)
    {
        RemNode(second);
        AddHead(second);
        return;
    }
    if (!second)
    {
        RemNode(first);
        AddHead(first);
        return;
    }
    {
        FEMinNode* second_next = second->next;
        FEMinNode* second_prev = second->prev;
        FEMinNode* first_prev = first->prev;
        FEMinNode* first_next = first->next;
        first->next = second_next;
        first->prev = second_prev;
        second->next = first_prev;
        if (head == second) head = first;
        if (head == first) head = second;
        if (tail == second) tail = first;
        if (tail == first) tail = second;
        if (second_next) second_next->prev = first;
        if (second_prev) second_prev->next = first;
        if (first_next) first_next->prev = second;
        if (first_prev) first_prev->next = second;
    }
}

FENode* FEList::FindNode(const char* name, FENode* start) const
{
    FENode* result = 0;
    unsigned int hash = FEHashUpper(name);
    for (FENode* node = start; node; node = node->GetNext())
    {
        if (node->GetName())
        {
            if (hash == node->GetNameHash() && !FEStricmp(node->GetName(), name))
                { result = node; break; }
        }
        else if (!name)
            { result = node; break; }
    }
    return result;
}

FENode* FEList::FindNode(const char* name) const
{
    return FindNode(name, static_cast<FENode*>(head));
}

void FEMinList::Sort(bool (*CheckFlip)(FEMinNode*, FEMinNode*))
{
    FEMinNode* n = head;
    bool running = n != 0;
    FEMinNode* nn;
    FEMinNode* first = 0;
    FEMinNode* last = 0;
    bool did_sort = true;
    while (running && did_sort)
    {
        did_sort = false;
        running = true;
        while (running)
        {
            nn = n->next;
            if (nn == last || !nn) running = false;
            else if (CheckFlip(n, nn))
            {
                RemNode(n);
                AddNode(nn, n);
                did_sort = true;
            }
            else
                n = nn;
        }
        last = n;
        if (!did_sort) break;
        did_sort = false;
        running = true;
        while (running)
        {
            nn = n->prev;
            if (nn == first || !nn) running = false;
            else if (CheckFlip(nn, n))
            {
                RemNode(nn);
                AddNode(n, nn);
                did_sort = true;
            }
            else
                n = nn;
        }
        first = n;
        running = did_sort;
    }
}

static bool CheckAlpha(FENode* first, FENode* second)
{
    if (!first->GetName())
        return false;
    if (!second->GetName())
        return true;
    return FEStricmp(first->GetName(), second->GetName()) > 0;
}

void FEList::SortAlpha()
{
    Sort(reinterpret_cast<bool (*)(FEMinNode*, FEMinNode*)>(CheckAlpha));
}

FEHashNode::FEHashNode() { Name=0; myPtr=0; Hash=0; }
FEHashNode::FEHashNode(FEHashNode& hashnode) : FEMinNode()
{
    Name=0; myPtr=0; Hash=0;
    SetName(hashnode.Name);
}
#pragma inline_depth(0)
FEHashNode::~FEHashNode()
{
    delete[] Name;
    delete myPtr;
}
#pragma inline_depth()

bool FEHashNode::SetName(const char* newName)
{
    bool success = false;
    if (Name)
    {
        delete[] Name;
        Name = 0;
        Hash = 0;
    }
    if (newName)
    {
        unsigned int length = static_cast<unsigned int>(std::strlen(newName));
        if (length)
            Name = new char[length + 1];
        if (Name)
        {
            std::strcpy(Name, newName);
            Hash = FEHashUpper(Name);
            success = true;
        }
    }
    return success;
}

FEHashList::FEHashList() { TableSize=0; HashTable=0; }
FEHashList::FEHashList(unsigned int NewTableSize)
    : TableSize(static_cast<int>(NewTableSize)), HashTable(new FEMinList[NewTableSize]) {}

#pragma inline_depth(0)
FEHashList::~FEHashList()
{
    FEHashNode* node;
    while ((node = GetHead()) != 0)
    {
        RemNode(node);
        delete node;
    }
    delete[] HashTable;
    HashTable = 0;
}
#pragma inline_depth()

#pragma inline_depth(0)
void FEHashList::Purge()
{
    FEHashNode* node;
    while ((node = GetHead()) != 0)
    {
        RemNode(node);
        delete node;
    }
    delete[] HashTable;
    HashTable = TableSize ? new FEMinList[TableSize] : 0;
}
#pragma inline_depth()

void FEHashList::SetTableSize(int NewTableSize)
{
    delete[] HashTable;
    TableSize = NewTableSize;
    HashTable = NewTableSize ? new FEMinList[NewTableSize] : 0;
}

void FEHashList::AddHashEntry(FEHashNode* node)
{
    node->myPtr = new FEHashNodePtr(node);
    HashTable[node->Hash % TableSize].AddTail(node->myPtr);
}

void FEHashList::AddHead(FEHashNode* node)
{
    NodeList.AddHead(node);
    AddHashEntry(node);
}

void FEHashList::AddTail(FEHashNode* node)
{
    NodeList.AddTail(node);
    AddHashEntry(node);
}

void FEHashList::AddNode(FEHashNode* insertPoint, FEHashNode* node)
{
    NodeList.AddNode(insertPoint, node);
    AddHashEntry(node);
}

void FEHashList::RemHashEntry(FEHashNode* node)
{
    if (node->myPtr)
    {
        HashTable[node->Hash % TableSize].RemNode(node->myPtr);
        delete node->myPtr;
        node->myPtr = 0;
    }
}

void FEHashList::RemNode(FEHashNode* node)
{
    if (node)
    {
        NodeList.RemNode(node);
        RemHashEntry(node);
    }
}

FEHashNode* FEHashList::Find(const char* FindName)
{
    if (!HashTable)
        return 0;
    unsigned int bucket = FEHashUpper(FindName) % TableSize;
    for (FEHashNodePtr* item = static_cast<FEHashNodePtr*>(HashTable[bucket].GetHead());
         item; item = static_cast<FEHashNodePtr*>(item->GetNext()))
    {
        FEHashNode* node = item->GetNodePtr();
        if (!std::strcmp(node->Name, FindName))
            return node;
    }
    return 0;
}

void FEHashList::Rename(FEHashNode* node, const char* NewName)
{
    if (node->myPtr)
    {
        RemHashEntry(node);
        node->SetName(NewName);
        AddHashEntry(node);
    }
    else
        node->SetName(NewName);
}
