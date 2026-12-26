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
