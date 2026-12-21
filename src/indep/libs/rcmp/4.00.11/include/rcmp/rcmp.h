#pragma once
namespace RCMP {
class RCMP_SYSTEM {
public:
    RCMP_SYSTEM(); virtual ~RCMP_SYSTEM();
    void* (*AllocMemFunc)(const char*,int,int,int,int);
    void (*FreeMemFunc)(void*);
    int m_DefaultMemDir;
};
extern RCMP_SYSTEM rcmp_sys;
}
// Complete original system field names with leading PC virtual pointer.
// Declaration-only SDK contract; no source body credit.
