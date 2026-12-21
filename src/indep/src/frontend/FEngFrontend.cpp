#include "fenginterfaces/FEngInterface.hpp"
#include "FEManager.hpp"
extern const char* FEngPleaseRenderSinglePackage;
#include "../../bware/inc/bware.hpp"
#include <cstdarg>

// PC 00573140 | PS2 FEngHashString__FPCce
unsigned int FEngHashString(const char* format, ...)
{
    char buffer[256];
    va_list arguments;
    va_start(arguments, format);
    bVSPrintf(buffer, format, arguments);
    va_end(arguments);
    return bStringHash(buffer);
}

// PC 00572FF0 | PS2 FEngMapJoyParamToJoyport__Fi
int FEngMapJoyParamToJoyport(int feng_param)
{
    if (feng_param & 1) return 0;
    if (feng_param & 2) return 1;
    if (feng_param & 4) return 2;
    if (feng_param & 8) return 3;
    return -1;
}

// PC 00573020 | PS2 FEngMapJoyportToJoyParam__Fi
int FEngMapJoyportToJoyParam(int joyport)
{
    if (joyport == 0) return 1;
    if (joyport == 1) return 2;
    if (joyport == 2) return 4;
    if (joyport == 3) return 8;
    return 0;
}

// PC 00573060 | PS2 FEngSNMakeHidden__FPciPCc
void FEngSNMakeHidden(char* output, int size, const char* input)
{
    int length = bStrLen(input);
    int i = 0;
    while (i < length) {
        if (i == size - 1) break;
        output[i] = '*';
        ++i;
    }
    output[i] = '\0';
}

// PC 005730E0 | PS2 FEngTickSinglePackage__FPCcUi
void FEngTickSinglePackage(const char* name, unsigned int ticks)
{
    FEPackage* package = cFEng::Get()->FindPackage(name);
    if (!package) return;
    FEObject* object = package->GetFirstObject();
    package->SetTickIncrement(static_cast<int>(ticks));
    while (object) {
        package->UpdateObject(object, static_cast<int>(ticks));
        object = object->GetNext();
    }
}


void FEngRenderSinglePackage(const char* pkg_name)
{
    FEngPleaseRenderSinglePackage=pkg_name;
    FEManager::Get()->Render();
    FEngPleaseRenderSinglePackage=0;
}
