#include "../attribsys.h"
#include <string.h>
#include <stdio.h>
#include <stdlib.h>

namespace Attrib {

#pragma bss_seg(push, ".bss$A10")
static void (*gEditNotifier)(const Collection *, unsigned int);
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$A11")
static void (*gMessageSender)(const char *);
#pragma bss_seg(pop)

// PC 00452970.
void SetEditNotifier(void (*notifier)(const Collection *, unsigned int)) {
    gEditNotifier = notifier;
}

// PC 00452980.
void SetMessageSender(void (*sender)(const char *)) {
    gMessageSender = sender;
}

// PC 00452990; the PC's internal convention carries the argument in AL.
static char TextToHex(char text) {
    if (text >= '0' && text <= '9')
        return text - '0';
    if (text >= 'a' && text <= 'f')
        return text - 'a' + 10;
    if (text >= 'A' && text <= 'F')
        return text - 'A' + 10;
    return 0;
}

// PC 004529C0.
static char NibbleChar(unsigned char b) {
    return b > 9u ? b + 'a' - 10u : b + '0';
}

// PC 004529D0. The size argument is unused in the PC body.
static void ModifyMemory(unsigned char *memory, unsigned int, const char *text) {
    unsigned int length = static_cast<unsigned int>(strlen(text)) >> 1;
    while (length > 0u) {
        const char high = *text++;
        const char low = *text++;
        *memory++ = static_cast<unsigned char>((TextToHex(high) << 4) | TextToHex(low));
        --length;
    }
}

// PC 00452A60. Byte order is the PC's original memory order.
static void KeyToText(const void *data, char *output) {
    const unsigned char *bytes = static_cast<const unsigned char *>(data);
    for (unsigned int index = 0; index < 4u; ++index) {
        unsigned char byte = bytes[index];
        *output++ = NibbleChar(byte >> 4);
        *output++ = NibbleChar(byte & 15u);
    }
    *output = 0;
}


// Original local class: FDR2 raw008B63AC, public Attribute base, no extra storage.
class TweakableAttribute : public Attribute {
public:
    TweakableAttribute(Attribute& a);
    void* GetPointer(unsigned int index) const;
    using Attribute::GetElementPointer;
};

// PC 00454A30..00454A59. The implicit destructor only performs Attribute cleanup.
TweakableAttribute::TweakableAttribute(Attribute& a) : Attribute(a)
{
}

// PC 00456160..0045617D. This pointer operation has no default-data fallback.
void* TweakableAttribute::GetPointer(unsigned int index) const
{
    return GetElementPointer(index);
}

// PC 00454A70..00454B29. Native EBX carries a; all other operands are stack arguments.
static unsigned int EncodeTweakPacketPrefix(Attribute& a, unsigned int index,
                                    const char* fieldName, char* buffer)
{
    char className[17];
    unsigned int key = a.GetCollection() ? a.GetCollection()->GetClass() : 0u;
    KeyToText(&key, className);
    char collectionName[17];
    if (a.GetCollection())
        key = a.GetCollection()->GetKey();
    else
        key = 0u;
    KeyToText(&key, collectionName);
    char attributeName[17];
    key = a.GetKey();
    KeyToText(&key, attributeName);
    return sprintf(buffer, "%s\\%s\\%s\\%s\\%d\\%s\\[]:", "AttribSys.pc",
                   className, collectionName, attributeName, index, fieldName);
}

// PC 00454B30..00454B88. The original fixed buffer has no native bounds check.
void TweakAttribute(Attribute& a, unsigned int index,
                    const char* fieldName, const char* value)
{
    char buffer[1024];
    unsigned int prefixLen = EncodeTweakPacketPrefix(a, index, fieldName, buffer);
    std::strcpy(buffer + prefixLen, value);
    if (gMessageSender)
        gMessageSender(buffer);
}

// PC 00454B90..00454C22.
void TweakAttribute(Attribute& a, unsigned int index,
                    const char* fieldName, const void* data, unsigned int bytes)
{
    char buffer[1024];
    const unsigned char* dataptr = static_cast<const unsigned char*>(data);
    const unsigned int prefixLen = EncodeTweakPacketPrefix(a, index, fieldName, buffer);
    char* output = buffer + prefixLen;
    while (bytes > 0u) {
        unsigned char b = *dataptr++;
        *output++ = NibbleChar(static_cast<unsigned char>(b >> 4));
        *output++ = NibbleChar(static_cast<unsigned char>(b & 15u));
        --bytes;
    }
    void (*pcMessageSender)(const char*) = gMessageSender;
    *output = 0;
    if (pcMessageSender)
        pcMessageSender(buffer);
}

// PC 0045A8F0..0045AC4C. Incoming separators deliberately differ from the encoder.
bool DecodeLiveLinkMessage(const char* data)
{
    const char* classname = data;
    const char* colname = strstr(classname, ".");
    if (!colname++)
        return false;
    unsigned int classKey = StringToKey(classname, static_cast<unsigned int>(colname - classname - 1));
    const char* attribname = strstr(colname, ".");
    if (!attribname++)
        return false;
    unsigned int collectionKey = StringToKey(colname, static_cast<unsigned int>(attribname - colname - 1));
    const char* indexstr = strstr(attribname, ".");
    if (!indexstr++)
        return false;
    unsigned int attribKey = StringToKey(attribname, static_cast<unsigned int>(indexstr - attribname - 1));
    const char* value = strstr(indexstr, ":");
    if (!value++)
        return false;
    if (static_cast<unsigned int>(value - indexstr) > 16u)
        return false;
    char indexTemp[16];
    strncpy(indexTemp, indexstr, static_cast<unsigned int>(value - indexstr - 1));
    indexTemp[value - indexstr - 1] = 0;
    unsigned int index = static_cast<unsigned int>(atoi(indexTemp));
    const Collection* collection = FindCollection(classKey, collectionKey);
    if (collection) {
        unsigned int t;
        unsigned char* dataptr = 0;
        Instance instance(collection, 0, 0);
        const Class* c = Database::sThis->GetClass(classKey);
        Attribute attrib = instance.Get(attribKey);
        if (attrib.IsValid() && attrib.GetLength() > 0u &&
            attrib.GetLength() > index && !attrib.IsInherited()) {
            TweakableAttribute tAttrib(attrib);
            dataptr = static_cast<unsigned char*>(tAttrib.GetElementPointer(index));
            t = tAttrib.GetType();
        }
        if (!dataptr && c && collection->GetLayout()) {
            const Definition* d = c->GetDefinition(attribKey);
            t = d->GetType();
            if (d->InLayout()) {
                unsigned char* ptr = static_cast<unsigned char*>(collection->GetLayout()) + d->GetOffset();
                if (d->IsArray()) {
                    if (reinterpret_cast<Array*>(ptr)->GetCount() > 0u &&
                        reinterpret_cast<Array*>(ptr)->GetCount() > index)
                        dataptr = static_cast<unsigned char*>(reinterpret_cast<Array*>(ptr)->GetData(index));
                } else {
                    dataptr = ptr;
                }
            }
        }
        if (dataptr) {
            static unsigned int kStringType = StringToKey("EA.Reflection.Text");
            static unsigned int kStrkeyType = StringToKey("Attrib.StringKey");
            const TypeDesc* typeDesc = Database::sThis->GetTypeDesc(t);
            if (kStringType == typeDesc->GetType()) {
                *reinterpret_cast<const char**>(dataptr) = 0;
            } else if (kStrkeyType == typeDesc->GetType()) {
                reinterpret_cast<StringKey*>(dataptr)->mString = 0;
                reinterpret_cast<StringKey*>(dataptr)->mHash64 = 0;
                reinterpret_cast<StringKey*>(dataptr)->mHash32 = 0;
            } else {
                ModifyMemory(dataptr, typeDesc->GetSize(), value);
            }
            if (gEditNotifier)
                gEditNotifier(collection, attribKey);
        }
    }
    return true;
}

}
