#pragma once
#include "ControlScenario.hpp"
struct GenericNISControlScenarioInfo { float pos,len; unsigned int entity_hash; };
class GenericNISControlScenario : public IControlScenario {
public:
    GenericNISControlScenario();
    virtual ~GenericNISControlScenario();
    virtual void HandleEventMessage(CWorldAnimEntityTree* entity_tree,unsigned int wa_msg,void* data);
};

inline GenericNISControlScenario::~GenericNISControlScenario()
{

}
