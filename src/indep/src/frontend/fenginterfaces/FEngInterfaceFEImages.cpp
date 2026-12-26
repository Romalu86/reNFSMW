#include "../../Identifiers/FrontEndFlags.hpp"
#include "../../Identifiers/MenuObjects.hpp"
#include "FEngInterface.hpp"
#include "FEngInterfaceFEObjects.hpp"
#include "FEngInterfaceFEImages.hpp"

enum eLanguages
{
    eLANGUAGE_NONE = -1, eLANGUAGE_FIRST = 0, eLANGUAGE_ENGLISH = 0,
    eLANGUAGE_FRENCH, eLANGUAGE_GERMAN, eLANGUAGE_ITALIAN, eLANGUAGE_SPANISH,
    eLANGUAGE_DUTCH, eLANGUAGE_SWEDISH, eLANGUAGE_DANISH, eLANGUAGE_KOREAN,
    eLANGUAGE_CHINESE, eLANGUAGE_JAPANESE, eLANGUAGE_THAI, eLANGUAGE_POLISH,
    eLANGUAGE_FINNISH, eLANGUAGE_LARGEST, eLANGUAGE_LABELS, eLANGUAGE_MAX
};
eLanguages GetCurrentLanguage();

FEImage* FEngFindImage(const char* pkg_name, int name_hash)
{
    FEObject* feObject = FEngResolvePackageObject(pkg_name, static_cast<unsigned int>(name_hash));
    if (!feObject || feObject->Type != FE_Image) return 0;
    return static_cast<FEImage*>(feObject);
}

void FEngSetTextureHash(FEImage* image, unsigned int texture_hash)
{
    if (image && image->Handle != texture_hash)
    {
        image->Handle = texture_hash;
        image->Flags |= FE_DIRTY_AND_CODE;
    }
}

void FEngSetButtonTexture(FEImage* image, unsigned int tex_hash)
{
    if (image)
    {
        if (tex_hash == FE_KEY_DEFAULT_LOCALIZED_IMAGE && GetCurrentLanguage() == eLANGUAGE_FRENCH)
            tex_hash = FE_KEY_ALTERNATE_LOCALIZED_IMAGE;
        FEngSetTextureHash(image, tex_hash);
    }
}
