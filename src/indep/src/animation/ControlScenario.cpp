#include "GenericNISControlScenario.hpp"
#include "AnimWorldTypes.hpp"
#include <new>

#include "ControlScenario.hpp"

void CleanControlScenarios(IControlScenario** arr_ptrs)
{
    for(int i=0;i<3;++i) {
        if(arr_ptrs[i]) delete arr_ptrs[i];
        arr_ptrs[i]=0;
    }
}

#pragma optimize("s", on)
void InitAnimControlScenarios(IControlScenario** arr_ptrs)
{
    if (arr_ptrs[eCST_FwdRevTrack]) CleanControlScenarios(arr_ptrs);
    for (int i=0;i<eCST_NUM_TYPES;++i) arr_ptrs[i]=0;
    for (int i=0;i<eCST_NUM_TYPES;++i) {
        if (i==eCST_NIS_Generic) {
            void* memory=::operator new[](sizeof(GenericNISControlScenario));
            arr_ptrs[eCST_NIS_Generic]=memory ? ::new(memory) GenericNISControlScenario : 0;
        }
    }
}
#pragma optimize("", on)
