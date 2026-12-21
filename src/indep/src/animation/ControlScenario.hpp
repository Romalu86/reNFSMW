#pragma once
class CWorldAnimEntityTree;
#if defined(_MSC_VER)
// Host base construction only. Complete native GenericNIS constructor44B9C0
// stores its final vptr and has no observable base-construction effect.
class __declspec(novtable) IControlScenario {
#else
class IControlScenario {
#endif
public:
    virtual ~IControlScenario() {}
    IControlScenario() {}
    virtual void HandleEventMessage(CWorldAnimEntityTree*,unsigned int,void*) = 0;
};
void InitAnimControlScenarios(IControlScenario**);
void CleanControlScenarios(IControlScenario**);
