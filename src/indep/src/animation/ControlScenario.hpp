#pragma once
class CWorldAnimEntityTree;
#if defined(_MSC_VER)

class __declspec(novtable) IControlScenario {
#else
class IControlScenario {
#endif
public:
    virtual ~IControlScenario() {}
    IControlScenario() {}
    virtual void HandleEventMessage(CWorldAnimEntityTree* entity_tree,unsigned int wa_msg,void* data) = 0;
};
void InitAnimControlScenarios(IControlScenario** arr_ptrs);
void CleanControlScenarios(IControlScenario** arr_ptrs);
