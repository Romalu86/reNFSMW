#include "../../Identifiers/FrontEndFlags.hpp"
#include "../../Identifiers/InterfaceLimits.hpp"
#include <cstdarg>
#include "../../../bware/inc/bware.hpp"
#include "../../feng/FEObjectCallback.h"
#include "../../feng/FEString.h"
#include "FEngInterfaceFEObjects.hpp"
#include "FEngInterface.hpp"

static char FEPrintf_Buffer[1024];
void FEngSetLanguageHash(FEString* text, unsigned int hash);
static int DoFEngPrintf(FEString* text, char* format, int length);
static int DoFEngPrintf(FEString* text, const char* format, va_list arguments);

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

FEString* FEngFindString(const char* pkg_name, int name_hash)
{
    FEObject* feObject = FEngResolvePackageObject(pkg_name, static_cast<unsigned int>(name_hash));
    if (!feObject || feObject->Type != FE_String) return 0;
    return static_cast<FEString*>(feObject);
}

void FEngSetLanguageHash(FEString* text, unsigned int hash)
{
    if (text)
    {
        text->SetLabelHash(hash);
        text->Flags = (text->Flags & ~2u) | FF_DIRTY_CODE;
    }
}

bool FEngSetGroupLanguageHash::Callback(FEObject* object)
{
    if (object->Type == FE_String) FEngSetLanguageHash(static_cast<FEString*>(object), Hash);
    return true;
}

void FEngSetLanguageHash(const char* pkg_name, unsigned int obj_hash, unsigned int language)
{
    FEObject* feObject = FEngResolvePackageObject(pkg_name, obj_hash);
    if (feObject)
    {
        if (feObject->Type == FE_Group)
        {
            FEngSetGroupLanguageHash callback;
            callback.Hash = language;
            cFEng::Get()->FindPackage(pkg_name)->ForAllChildren(static_cast<FEGroup*>(feObject), callback);
        }
        else if (feObject->Type == FE_String)
            FEngSetLanguageHash(static_cast<FEString*>(feObject), language);
    }
}

void FESetString(FEString* text, const short* string)
{
    if (string && text)
    {
        text->SetString(const_cast<short*>(string));
        text->Flags |= FE_DIRTY_CUSTOM_STRING;
    }
}

static int DoFEngPrintf(FEString* text, char* string, int length)
{
    if (text) {
        unsigned int capacity = text->string.mulBufferLength;
        if (capacity < FE_STRING_COPY_LIMIT) string[static_cast<int>(capacity) - 1] = 0;
        text->SetString(string);
        text->Flags |= FE_DIRTY_CUSTOM_STRING;
        return length;
    }
    return 0;
}

static int DoFEngPrintf(FEString* text, const char* format, va_list arguments)
{
    if (text) {
        int count = bVSPrintf(FEPrintf_Buffer, format, arguments);
        return DoFEngPrintf(text, FEPrintf_Buffer, count);
    }
    return 0;
}

int FEPrintf(FEString* text, const char* fmt, ...)
{
    if (!text || !text->string.mpsString) return 0;
    va_list arguments;
    va_start(arguments, fmt);
    int count = DoFEngPrintf(text, fmt, arguments);
    va_end(arguments);
    return count;
}

bool FEngGroupFEPrintf::Callback(FEObject* object)
{
    if (object->Type == FE_String) DoFEngPrintf(static_cast<FEString*>(object), string, 0);
    return true;
}

int FEPrintf(const char* name, int objectHash, const char* format, ...)
{
    FEObject* feObject = 0;
    if (name) {
        FEPackage* package = cFEng::Get()->FindPackage(name);
        if (package) feObject = package->FindObjectByHash(static_cast<unsigned int>(objectHash));
    }
    if (!feObject) return -1;
    va_list arguments;
    va_start(arguments, format);
    if (feObject->Type == FE_Group)
    {
        bVSPrintf(FEPrintf_Buffer, format, arguments);
        FEngGroupFEPrintf callback;
        callback.string = FEPrintf_Buffer;
        cFEng::Get()->FindPackage(name)->ForAllChildren(static_cast<FEGroup*>(feObject), callback);
    }
    else if (feObject->Type == FE_String)
        DoFEngPrintf(static_cast<FEString*>(feObject), format, arguments);
    va_end(arguments);
    return 0;
}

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

int FEngSNPrintf(char* buffer, int buf_size , const char* fmt, ...)
{
    va_list arguments;
    va_start(arguments, fmt);
    int count = bVSPrintf(buffer, fmt, arguments);
    va_end(arguments);
    return count;
}

void FEngSetFont(FEString* text, unsigned int font_hash)
{
    if (text && text->Handle != font_hash)
    {
        text->Handle = font_hash;
        text->Flags |= FE_DIRTY_AND_CODE;
    }
}
