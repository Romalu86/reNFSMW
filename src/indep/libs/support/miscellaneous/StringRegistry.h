#pragma once
#include "../../../tools/attribsys/runtime/attribsys.h"
#include "../../../tools/attribsys/runtime/attribhash.h"
#include "../utility/UCrc.h"

// Original declarations FDR15/0108DBF8 and0108DC04. PC StringPool is20 bytes.
class StringPool
{
    class StringStore;
    Attrib::StringKey* mStrings;
    unsigned int mHashMask;
    unsigned int mNumStrings;
    unsigned int mNumCollisions;
    StringStore* mStorage;
    unsigned int Find(const Attrib::StringKey& str);
public:
    StringPool();
    ~StringPool();
    void Startup(unsigned int maxPoolSize);
    void Shutdown();
    void RegisterStaticStrings(unsigned int count, const Attrib::StringKey* strings);
    const char* Search(UCrc32 hash);
    const char* Search(unsigned long long hash);
    const Attrib::StringKey& GetStringKey(const Attrib::StringKey& str);
    const Attrib::StringKey& GetStringKey(const char* str)
    { return GetStringKey(Attrib::StringKey(str)); }
    const Attrib::StringKey& GetLowerCaseKey(const char* str);
    void GetMetrics(unsigned int& stringStoreSize, unsigned int& freeStringStore,
                    unsigned int& numStrings, unsigned int& totalStringSize);
};

class StringRegistry : public StringPool
{
    static StringRegistry fgThis;
public:
    StringRegistry();
    ~StringRegistry();
};
