#include "../Customize/FECustomize.hpp"
#include "../../../fenginterfaces/FEngInterface.hpp"

#pragma bss_seg(".bss$247")
bool g_bCustomizeInBackRoom;
#pragma bss_seg(MW_ZERO_SECTION)
#pragma bss_seg(".bss$248")
bool g_bCustomizeInPerformance;
#pragma bss_seg(MW_ZERO_SECTION)
#pragma bss_seg(".bss$249")
bool g_bCustomizeInParts;
#pragma bss_seg(MW_ZERO_SECTION)
eCustomizeEntryPoint g_TheCustomizeEntryPoint = CEP_MAIN_MENU;
#pragma bss_seg(".bss$113")
FECarRecord* g_pCustomizeCarRecordToUse;
#pragma bss_seg(MW_ZERO_SECTION)

bool CustomizeIsInBackRoom() { return g_bCustomizeInBackRoom; }
void CustomizeSetInBackRoom(bool value) { g_bCustomizeInBackRoom = value; }
bool CustomizeIsInPerformance() { return g_bCustomizeInPerformance; }
void CustomizeSetInPerformance(bool value) { g_bCustomizeInPerformance = value; }
bool CustomizeIsInParts() { return g_bCustomizeInParts; }
void CustomizeSetInParts(bool value) { g_bCustomizeInParts = value; }

void BeginCarCustomize(eCustomizeEntryPoint entry_point, FECarRecord* theCustomCar)
{
    CustomizeSetInBackRoom(false);
    CustomizeSetInPerformance(false);
    CustomizeSetInParts(false);
    if (entry_point != CEP_GAMEPLAY)
        cFEng::Get()->QueuePackageSwitch("CustomizeMain.fng", 0, 0, false);
    g_TheCustomizeEntryPoint = entry_point;
    g_pCustomizeCarRecordToUse = theCustomCar;
}
