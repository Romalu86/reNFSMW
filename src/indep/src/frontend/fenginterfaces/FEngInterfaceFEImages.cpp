#include "FEngInterface.hpp"
#include "FEngInterfaceFEObjects.hpp"
#include "FEngInterfaceFEImages.hpp"

// Original localization declaration; its header is absent from ORIGINAL_TREE.
enum eLanguages
{
    eLANGUAGE_NONE = -1, eLANGUAGE_FIRST = 0, eLANGUAGE_ENGLISH = 0,
    eLANGUAGE_FRENCH, eLANGUAGE_GERMAN, eLANGUAGE_ITALIAN, eLANGUAGE_SPANISH,
    eLANGUAGE_DUTCH, eLANGUAGE_SWEDISH, eLANGUAGE_DANISH, eLANGUAGE_KOREAN,
    eLANGUAGE_CHINESE, eLANGUAGE_JAPANESE, eLANGUAGE_THAI, eLANGUAGE_POLISH,
    eLANGUAGE_FINNISH, eLANGUAGE_LARGEST, eLANGUAGE_LABELS, eLANGUAGE_MAX
};
eLanguages GetCurrentLanguage();

// PC 005251A0 | PS2 FEngFindImage__FPCci
FEImage* FEngFindImage(const char* package, int hash)
{
    FEObject* object = FEngResolvePackageObject(package, static_cast<unsigned int>(hash));
    if (!object || object->Type != FE_Image) return 0;
    return static_cast<FEImage*>(object);
}

// PC 00515B90 | PS2 FEngSetTextureHash__FP7FEImageUi
void FEngSetTextureHash(FEImage* image, unsigned int hash)
{
    if (image && image->Handle != hash)
    {
        image->Handle = hash;
        image->Flags |= 0x02400000u;
    }
}

// PC 00515BB0 | PS2 FEngSetButtonTexture__FP7FEImageUi
void FEngSetButtonTexture(FEImage* image, unsigned int hash)
{
    if (image)
    {
        if (hash == 0x1BB3C514u && GetCurrentLanguage() == eLANGUAGE_FRENCH)
            hash = 0xEC617269u;
        FEngSetTextureHash(image, hash);
    }
}


