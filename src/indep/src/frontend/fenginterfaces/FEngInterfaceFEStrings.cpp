#include <cstdarg>
#include "../../../bware/inc/bware.hpp"
#include "../../feng/FEObjectCallback.h"
#include "../../feng/FEString.h"
#include "FEngInterfaceFEObjects.hpp"
#include "FEngInterface.hpp"

static char FEPrintf_Buffer[1024];
void FEngSetLanguageHash(FEString*, unsigned int);
static int DoFEngPrintf(FEString*, char*, int);
static int DoFEngPrintf(FEString*, const char*, va_list);

class FEngSetGroupLanguageHash : public FEObjectCallback
{
public:
    unsigned int Hash;
    bool Callback(FEObject* object) ;
};
class FEngGroupFEPrintf : public FEObjectCallback
{
public:
    char* string;
    bool Callback(FEObject* object) ;
};

// PC 005251E0 | PS2 FEngFindString__FPCci
FEString* FEngFindString(const char* name, int hash)
{
    FEObject* object = FEngResolvePackageObject(name, static_cast<unsigned int>(hash));
    if (!object || object->Type != FE_String) return 0;
    return static_cast<FEString*>(object);
}

// PC 00515C00 | PS2 FEngSetLanguageHash__FP8FEStringUi
void FEngSetLanguageHash(FEString* text, unsigned int hash)
{
    if (text)
    {
        text->SetLabelHash(hash);
        text->Flags = (text->Flags & ~2u) | 0x00400000u;
    }
}

// PC 00515C50 | PS2 Callback__24FEngSetGroupLanguageHashP8FEObject
bool FEngSetGroupLanguageHash::Callback(FEObject* object)
{
    if (object->Type == FE_String) FEngSetLanguageHash(static_cast<FEString*>(object), Hash);
    return true;
}

// PC 00525220 | PS2 FEngSetLanguageHash__FPCcUiUi
void FEngSetLanguageHash(const char* name, unsigned int objectHash, unsigned int languageHash)
{
    FEObject* object = FEngResolvePackageObject(name, objectHash);
    if (object)
    {
        if (object->Type == FE_Group)
        {
            FEngSetGroupLanguageHash callback;
            callback.Hash = languageHash;
            cFEng::Get()->FindPackage(name)->ForAllChildren(static_cast<FEGroup*>(object), callback);
        }
        else if (object->Type == FE_String)
            FEngSetLanguageHash(static_cast<FEString*>(object), languageHash);
    }
}

// PC 00515CC0 | PS2 FESetString__FP8FEStringPCs
void FESetString(FEString* text, const short* string)
{
    if (string && text)
    {
        text->SetString(const_cast<short*>(string));
        text->Flags |= 0x00400002u;
    }
}

// PC 00515CF0 | PS2 DoFEngPrintf__FP8FEStringPci
static int DoFEngPrintf(FEString* text, char* string, int length)
{
    if (text) {
        unsigned int capacity = text->string.mulBufferLength;
        if (capacity < 0x400u) string[static_cast<int>(capacity) - 1] = 0;
        text->SetString(string);
        text->Flags |= 0x00400002u;
        return length;
    }
    return 0;
}

// PC 00515D20 | PS2 DoFEngPrintf__FP8FEStringPCcPc
static int DoFEngPrintf(FEString* text, const char* format, va_list arguments)
{
    if (text) {
        int count = bVSPrintf(FEPrintf_Buffer, format, arguments);
        return DoFEngPrintf(text, FEPrintf_Buffer, count);
    }
    return 0;
}

// PC 00515D70 | PS2 FEPrintf__FP8FEStringPCce
int FEPrintf(FEString* text, const char* format, ...)
{
    if (!text || !text->string.mpsString) return 0;
    va_list arguments;
    va_start(arguments, format);
    int count = DoFEngPrintf(text, format, arguments);
    va_end(arguments);
    return count;
}

// PC 00515DB0 | PS2 Callback__17FEngGroupFEPrintfP8FEObject
bool FEngGroupFEPrintf::Callback(FEObject* object)
{
    if (object->Type == FE_String) DoFEngPrintf(static_cast<FEString*>(object), string, 0);
    return true;
}

// PC 005252D0 | PS2 FEPrintf__FPCciT0e
int FEPrintf(const char* name, int objectHash, const char* format, ...)
{
    FEObject* object = 0;
    if (name) {
        FEPackage* package = cFEng::Get()->FindPackage(name);
        if (package) object = package->FindObjectByHash(static_cast<unsigned int>(objectHash));
    }
    if (!object) return -1;
    va_list arguments;
    va_start(arguments, format);
    if (object->Type == FE_Group)
    {
        bVSPrintf(FEPrintf_Buffer, format, arguments);
        FEngGroupFEPrintf callback;
        callback.string = FEPrintf_Buffer;
        cFEng::Get()->FindPackage(name)->ForAllChildren(static_cast<FEGroup*>(object), callback);
    }
    else if (object->Type == FE_String)
        DoFEngPrintf(static_cast<FEString*>(object), format, arguments);
    va_end(arguments);
    return 0;
}

// PC 005253B0 | PS2 FEPrintf__FPCcP8FEObjectT0e
int FEPrintf(const char* name, FEObject* object, const char* format, ...)
{
    if (!object) return -1;
    va_list arguments;
    va_start(arguments, format);
    if (object->Type == FE_Group)
    {
        bVSPrintf(FEPrintf_Buffer, format, arguments);
        FEngGroupFEPrintf callback;
        callback.string = FEPrintf_Buffer;
        cFEng::Get()->FindPackage(name)->ForAllChildren(static_cast<FEGroup*>(object), callback);
    }
    else if (object->Type == FE_String)
        DoFEngPrintf(static_cast<FEString*>(object), format, arguments);
    va_end(arguments);
    return 0;
}

// PC 00515E20 | PS2 FEngSNPrintf__FPciPCce
int FEngSNPrintf(char* buffer, int bufferSize , const char* format, ...)
{
    va_list arguments;
    va_start(arguments, format);
    int count = bVSPrintf(buffer, format, arguments);
    va_end(arguments);
    return count;
}

// PC 00515E40 | PS2 FEngSetFont__FP8FEStringUi
void FEngSetFont(FEString* text, unsigned int hash)
{
    if (text && text->Handle != hash)
    {
        text->Handle = hash;
        text->Flags |= 0x02400000u;
    }
}
