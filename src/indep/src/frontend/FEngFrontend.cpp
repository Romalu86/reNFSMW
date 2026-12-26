#include "fenginterfaces/FEngInterface.hpp"
#include "FEManager.hpp"
extern const char* FEngPleaseRenderSinglePackage;
#include "../../bware/inc/bware.hpp"
#include <cstdarg>

unsigned int FEngHashString(const char* fmt, ...)
{
    char buffer[256];
    va_list arguments;
    va_start(arguments, fmt);
    bVSPrintf(buffer, fmt, arguments);
    va_end(arguments);
    return bStringHash(buffer);
}

int FEngMapJoyParamToJoyport(int feng_param)
{
    if (feng_param & 1) return 0;
    if (feng_param & 2) return 1;
    if (feng_param & 4) return 2;
    if (feng_param & 8) return 3;
    return -1;
}

int FEngMapJoyportToJoyParam(int joyport)
{
    if (joyport == 0) return 1;
    if (joyport == 1) return 2;
    if (joyport == 2) return 4;
    if (joyport == 3) return 8;
    return 0;
}

void FEngSNMakeHidden(char* outBuffer, int out_buf_size, const char* strInput)
{
    int length = bStrLen(strInput);
    int i = 0;
    while (i < length) {
        if (i == out_buf_size - 1) break;
        outBuffer[i] = '*';
        ++i;
    }
    outBuffer[i] = '\0';
}

void FEngTickSinglePackage(const char* pkg_name, unsigned int ticks)
{
    FEPackage* package = cFEng::Get()->FindPackage(pkg_name);
    if (!package) return;
    FEObject* feObject = package->GetFirstObject();
    package->SetTickIncrement(static_cast<int>(ticks));
    while (feObject) {
        package->UpdateObject(feObject, static_cast<int>(ticks));
        feObject = feObject->GetNext();
    }
}

void FEngRenderSinglePackage(const char* pkg_name)
{
    FEngPleaseRenderSinglePackage=pkg_name;
    FEManager::Get()->Render();
    FEngPleaseRenderSinglePackage=0;
}
