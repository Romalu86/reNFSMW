#include "GenericNISControlScenario.hpp"
#include "AnimWorldTypes.hpp"
#include <new>
static_assert(sizeof(GenericNISControlScenario)==4,"Native scenario allocation");
#include "ControlScenario.hpp"


void CleanControlScenarios(IControlScenario** scenarios)
{
    for(int i=0;i<3;++i) {
        if(scenarios[i]) delete scenarios[i];
        scenarios[i]=0;
    }
}

// Whole PC0044D2B0..0044D31A. The initial cleanup condition reads slot2
// alone. Retain the three-slot loops and the single GenericNIS allocation.
#pragma optimize("s", on)
void InitAnimControlScenarios(IControlScenario** scenarios)
{
    if (scenarios[eCST_FwdRevTrack]) CleanControlScenarios(scenarios);
    for (int i=0;i<eCST_NUM_TYPES;++i) scenarios[i]=0;
    for (int i=0;i<eCST_NUM_TYPES;++i) {
        if (i==eCST_NIS_Generic) {
            void* memory=::operator new[](sizeof(GenericNISControlScenario));
            scenarios[eCST_NIS_Generic]=memory ? ::new(memory) GenericNISControlScenario : 0;
        }
    }
}
#pragma optimize("", on)
