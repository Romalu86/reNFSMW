#include "../../../indep/src/Identifiers/RenderingFlags.hpp"
#include "../../../indep/src/Identifiers/MenuObjects.hpp"
#include "../../../indep/src/ecstasy/Texture.hpp"

void* TextureInfoPlatInterface::LockPalette(TextureLockType lock_type)
{
    return static_cast<TextureInfo*>(this)->PaletteData;
}

void TextureInfoPlatInterface::UnlockPalette(void* palette_lock) {}

extern SlotPool* eAnimTextureSlotPool;

void TextureInfoPlatInterface::SetPlatInfo(TextureInfoPlatInfo* info)
{
    PlatInfo=info;
}

void TextureInfoPlatInterface::ReleaseAnimData(void* anim_data)
{
    bFree(eAnimTextureSlotPool,anim_data);
}

#include "../../../pc/src/ecstasy/GraphicsResources.hpp"
#include <cstring>
#include <new>

extern bPList<IUnknown> postFrameGraphicsReleases;
extern bool retainPostFrameGraphicsResources;
bList texturePlatformResources;
int textureMipmapDiscardCount;

void* TextureInfoPlatInterface::LockImage(TextureLockType lock_type)
{
    IDirect3DTexture9* texture = *reinterpret_cast<IDirect3DTexture9**>(
        reinterpret_cast<unsigned char*>(PlatInfo) + TEXTURE_PLATFORM_OFFSET_RESOURCE);
    D3DLOCKED_RECT locked;
    texture->LockRect(0, &locked, 0, 0);
    return locked.pBits;
}

void TextureInfoPlatInterface::UnlockImage(void* image_lock)
{
    IDirect3DTexture9* texture = *reinterpret_cast<IDirect3DTexture9**>(
        reinterpret_cast<unsigned char*>(PlatInfo) + TEXTURE_PLATFORM_OFFSET_RESOURCE);
    texture->UnlockRect(0);
}

void* TextureInfoPlatInterface::CreateAnimData()
{
    TextureInfoPlatInfo* platform = PlatInfo;
    void* data = bOMalloc(eAnimTextureSlotPool);
    std::memcpy(data, reinterpret_cast<unsigned char*>(platform) + TEXTURE_PLATFORM_OFFSET_RESOURCE, 4);
    return data;
}

void TextureInfoPlatInterface::SetAnimData(void* anim_data)
{
    if (pcVideoSettingsWords[14])
        std::memcpy(reinterpret_cast<unsigned char*>(PlatInfo) + TEXTURE_PLATFORM_OFFSET_RESOURCE, anim_data, 4);
}

#pragma optimize("s", on)
#pragma inline_depth(1)
void TextureInfoPlatInterface::Close()
{
    unsigned char* platform = reinterpret_cast<unsigned char*>(PlatInfo);
    IDirect3DTexture9** texture = reinterpret_cast<IDirect3DTexture9**>(platform + TEXTURE_PLATFORM_OFFSET_RESOURCE);
    if (*texture)
    {
        postFrameGraphicsReleases.AddTail(*texture);
        *texture = 0;
        reinterpret_cast<bNode*>(platform)->Remove();
    }
}
#pragma inline_depth()
#pragma optimize("", on)

void TextureInfoPlatInterface::Init()
{
    TextureInfo* textureInfo = static_cast<TextureInfo*>(this);
    unsigned char* platform = reinterpret_cast<unsigned char*>(PlatInfo);
    IDirect3DTexture9** texture = reinterpret_cast<IDirect3DTexture9**>(platform + TEXTURE_PLATFORM_OFFSET_RESOURCE);
    if (*texture)
    {
        postFrameGraphicsReleases.AddTail(*texture);
        *texture = 0;
        reinterpret_cast<bNode*>(platform)->Remove();
    }
    if (bStrNCmp(textureInfo->DebugName, "SFX_TRACKBARRIER", 16) == 0 && textureInfo->ApplyAlphaSorting)
        textureInfo->ApplyAlphaSorting = 2;
    unsigned char* source = static_cast<unsigned char*>(textureInfo->ImageData);
    if (!source)
        return;
    D3DFORMAT format;
    std::memcpy(&format, platform + TEXTURE_PLATFORM_OFFSET_FORMAT, 4);
    int baseBytes = textureInfo->BaseImageSize;
    unsigned char* image = source;
    bool expanded = false;
    if (format == D3DFMT_P8)
    {
        const unsigned int* palette = static_cast<const unsigned int*>(textureInfo->PaletteData);
        image = static_cast<unsigned char*>(::operator new[](static_cast<unsigned int>(textureInfo->ImageSize) * 4u));
        unsigned int* destination = reinterpret_cast<unsigned int*>(image);
        expanded = true;
        for (int level = 0; level < textureInfo->NumMipMapLevels; ++level)
        {
            const int width = static_cast<int>(textureInfo->Width) >> (level & 31);
            const int height = static_cast<int>(textureInfo->Height) >> (level & 31);
            const int pixels = width * height;
            for (int pixel = 0; pixel < pixels; ++pixel)
                *destination++ = palette[*source++];
        }
        baseBytes = static_cast<int>(static_cast<unsigned int>(baseBytes) * 4u);
        format = D3DFMT_A8R8G8B8;
        textureInfo->ImageCompressionType = 32;
    }
    if (retainPostFrameGraphicsResources)
    {
        *texture = 0;
        return;
    }
    int skip = 0;
    const bool keepAllLevels = textureInfo->pTexturePack && textureInfo->pTexturePack->NameHash == FE_KEY_VINYL;
    if (textureMipmapDiscardCount > 0 && !keepAllLevels)
    {
        if (textureInfo->NumMipMapLevels > textureMipmapDiscardCount)
            skip = textureMipmapDiscardCount;
        else if (textureInfo->NumMipMapLevels > 1)
            skip = textureInfo->NumMipMapLevels - 1;
        if (skip)
        {
            textureInfo->Width = static_cast<short>(textureInfo->Width / (skip * 2));
            textureInfo->Height = static_cast<short>(textureInfo->Height / (skip * 2));
        }
    }
    graphicsDevice->CreateTexture(textureInfo->Width, textureInfo->Height,
        textureInfo->NumMipMapLevels - skip, 0, format, D3DPOOL_MANAGED, texture, 0);
    if (!*texture)
        return;
    texturePlatformResources.AddTail(reinterpret_cast<bNode*>(platform));
    source = image;
    const int levels = textureInfo->NumMipMapLevels - skip;
    while (skip > 0)
    {
        source += baseBytes;
        baseBytes /= 4;
        --skip;
    }
    for (int level = 0; level < levels; ++level)
    {
        D3DLOCKED_RECT locked;
        (*texture)->LockRect(level, &locked, 0, 0);
        const int bytes = baseBytes >> ((2 * level) & 31);
        std::memcpy(locked.pBits, source, static_cast<unsigned int>(bytes));
        (*texture)->UnlockRect(level);
        source += bytes;
    }
    if (expanded)
        ::operator delete[](image);
}

void ReleaseAllTextureResources()
{
    while (!texturePlatformResources.IsEmpty())
    {
        bNode* listNode = texturePlatformResources.RemoveHead();
        IDirect3DTexture9** texture = reinterpret_cast<IDirect3DTexture9**>(
            reinterpret_cast<unsigned char*>(listNode) + TEXTURE_PLATFORM_OFFSET_RESOURCE);
        if (*texture)
        {
            while ((*texture)->Release() != 0) {}
            *texture = 0;
        }
    }
    texturePlatformResources.InitList();
    while (!postFrameGraphicsReleases.IsEmpty())
    {
        IUnknown* resource = static_cast<IUnknown*>(postFrameGraphicsReleases.GetHead()->Object);
        while (resource->Release() != 0) {}
        postFrameGraphicsReleases.RemoveHead();
    }
}
