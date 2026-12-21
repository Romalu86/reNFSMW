#include "../../../indep/src/ecstasy/Texture.hpp"

// Original source owner is preserved from the PS2 debug file; these bodies
// come from the PC executable.
// PC 006BEDC0 | PS2 LockPalette__24TextureInfoPlatInterface15TextureLockType
void* TextureInfoPlatInterface::LockPalette(TextureLockType)
{
    return static_cast<TextureInfo*>(this)->PaletteData;
}
// PC 006BEDD0 | PS2 UnlockPalette__24TextureInfoPlatInterfacePv
void TextureInfoPlatInterface::UnlockPalette(void*) {}

extern SlotPool* eAnimTextureSlotPool; // PC00982ADC, names-only original PS2 ReleaseAnimData reference.

// PC 006BED70..006BED79; PS2 SetPlatInfo__24TextureInfoPlatInterfaceP19TextureInfoPlatInfo.
void TextureInfoPlatInterface::SetPlatInfo(TextureInfoPlatInfo* info)
{
    PlatInfo=info;
}

// PC 006BEE00..006BEE17; PS2 ReleaseAnimData__24TextureInfoPlatInterfacePv.
void TextureInfoPlatInterface::ReleaseAnimData(void* anim_data)
{
    bFree(eAnimTextureSlotPool,anim_data);
}

#include "../../../pc/src/ecstasy/GraphicsResources.hpp"
#include <cstring>
#include <new>

extern bPList<IUnknown> postFrameGraphicsReleases;
extern bool retainPostFrameGraphicsResources;
bList texturePlatformResources; //00987EC0, actual platform-record link sentinel
int textureMipmapDiscardCount;  //00982AE0

// PC006BED80..006BEDA3; original LockImage method. Lock mode is unused.
void* TextureInfoPlatInterface::LockImage(TextureLockType)
{
    IDirect3DTexture9* texture = *reinterpret_cast<IDirect3DTexture9**>(
        reinterpret_cast<unsigned char*>(PlatInfo) + 0x18);
    D3DLOCKED_RECT locked;
    texture->LockRect(0, &locked, 0, 0);
    return locked.pBits;
}

// PC006BEDB0..006BEDC0; original UnlockImage method, pointer argument unused.
void TextureInfoPlatInterface::UnlockImage(void*)
{
    IDirect3DTexture9* texture = *reinterpret_cast<IDirect3DTexture9**>(
        reinterpret_cast<unsigned char*>(PlatInfo) + 0x18);
    texture->UnlockRect(0);
}

// PC006BEDE0..006BEDF8. The stored pointer gains no COM reference.
void* TextureInfoPlatInterface::CreateAnimData()
{
    TextureInfoPlatInfo* platform = PlatInfo;
    void* data = bOMalloc(eAnimTextureSlotPool);
    std::memcpy(data, reinterpret_cast<unsigned char*>(platform) + 0x18, 4);
    return data;
}

// PC006BEE20..006BEE37.
void TextureInfoPlatInterface::SetAnimData(void* anim_data)
{
    if (pcVideoSettingsWords[14])
        std::memcpy(reinterpret_cast<unsigned char*>(PlatInfo) + 0x18, anim_data, 4);
}

// PC006DADF0..006DAE18. The platform node is unlinked only for a live texture.
#pragma optimize("s", on)
#pragma inline_depth(1)
void TextureInfoPlatInterface::Close()
{
    unsigned char* platform = reinterpret_cast<unsigned char*>(PlatInfo);
    IDirect3DTexture9** texture = reinterpret_cast<IDirect3DTexture9**>(platform + 0x18);
    if (*texture)
    {
        postFrameGraphicsReleases.AddTail(*texture);
        *texture = 0;
        reinterpret_cast<bNode*>(platform)->Remove();
    }
}
#pragma inline_depth()
#pragma optimize("", on)

// PC006DDD90..006DE03E. Keep the native palette expansion, divisor2*skip,
// ignored HRESULT/pitch, resource-slot reloads and observed failure leaks.
void TextureInfoPlatInterface::Init()
{
    TextureInfo* info = static_cast<TextureInfo*>(this);
    unsigned char* platform = reinterpret_cast<unsigned char*>(PlatInfo);
    IDirect3DTexture9** texture = reinterpret_cast<IDirect3DTexture9**>(platform + 0x18);
    if (*texture)
    {
        postFrameGraphicsReleases.AddTail(*texture);
        *texture = 0;
        reinterpret_cast<bNode*>(platform)->Remove();
    }
    if (bStrNCmp(info->DebugName, "SFX_TRACKBARRIER", 16) == 0 && info->ApplyAlphaSorting)
        info->ApplyAlphaSorting = 2;
    unsigned char* source = static_cast<unsigned char*>(info->ImageData);
    if (!source)
        return;
    D3DFORMAT format;
    std::memcpy(&format, platform + 0x14, 4);
    int baseBytes = info->BaseImageSize;
    unsigned char* image = source;
    bool expanded = false;
    if (format == D3DFMT_P8)
    {
        const unsigned int* palette = static_cast<const unsigned int*>(info->PaletteData);
        image = static_cast<unsigned char*>(::operator new[](static_cast<unsigned int>(info->ImageSize) * 4u));
        unsigned int* destination = reinterpret_cast<unsigned int*>(image);
        expanded = true;
        for (int level = 0; level < info->NumMipMapLevels; ++level)
        {
            const int width = static_cast<int>(info->Width) >> (level & 31);
            const int height = static_cast<int>(info->Height) >> (level & 31);
            const int pixels = width * height;
            for (int pixel = 0; pixel < pixels; ++pixel)
                *destination++ = palette[*source++];
        }
        baseBytes = static_cast<int>(static_cast<unsigned int>(baseBytes) * 4u);
        format = D3DFMT_A8R8G8B8;
        info->ImageCompressionType = 32;
    }
    if (retainPostFrameGraphicsResources)
    {
        *texture = 0;
        return;
    }
    int skip = 0;
    const bool keepAllLevels = info->pTexturePack && info->pTexturePack->NameHash == 0x03E871F1u;
    if (textureMipmapDiscardCount > 0 && !keepAllLevels)
    {
        if (info->NumMipMapLevels > textureMipmapDiscardCount)
            skip = textureMipmapDiscardCount;
        else if (info->NumMipMapLevels > 1)
            skip = info->NumMipMapLevels - 1;
        if (skip)
        {
            info->Width = static_cast<short>(info->Width / (skip * 2));
            info->Height = static_cast<short>(info->Height / (skip * 2));
        }
    }
    graphicsDevice->CreateTexture(info->Width, info->Height,
        info->NumMipMapLevels - skip, 0, format, D3DPOOL_MANAGED, texture, 0);
    if (!*texture)
        return;
    texturePlatformResources.AddTail(reinterpret_cast<bNode*>(platform));
    source = image;
    const int levels = info->NumMipMapLevels - skip;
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

// PC006DE040..006DE0F2. Native drains each COM reference count, then re-reads
// the queued head after Release before returning the pointer-node to its pool.
void ReleaseAllTextureResources()
{
    while (!texturePlatformResources.IsEmpty())
    {
        bNode* node = texturePlatformResources.RemoveHead();
        IDirect3DTexture9** texture = reinterpret_cast<IDirect3DTexture9**>(
            reinterpret_cast<unsigned char*>(node) + 0x18);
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
