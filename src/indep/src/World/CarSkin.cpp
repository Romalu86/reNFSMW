#include "CarInfo.hpp"
#include "../ecstasy/Texture.hpp"
#include "../../bware/inc/bware.hpp"
#include <cstring>

struct VinylLayerInfo
{
    unsigned int m_LayerHash;
    TextureInfo* m_LayerTexture;
    TextureInfo* m_LayerMaskTexture;
    unsigned char* m_LayerImageData;
    unsigned int* m_LayerImagePaletteData;
    unsigned char* m_LayerMaskData;
    unsigned int* m_LayerMaskPaletteData;
    int m_NumColours,m_RemapPalette;
    unsigned int m_RemapColours[4];
};
struct SkinCompositeParams
{
    TextureInfo* DestTexture;
    unsigned int BaseColour;
    unsigned int SwatchColours[4];
    VinylLayerInfo VinylLayerInfos[1];
    int NumLayers;
};
SkinCompositeParams SkinCompositeParameterCache[4];
static_assert(sizeof(VinylLayerInfo)==52,"PC compare layer stride");
static_assert(sizeof(SkinCompositeParams)==80,"PC cache copy extent");

// PC 0073AB50 | PS2 GetSkinCompositeParams__FUi
#pragma optimize("s", on)
#pragma inline_depth(1)
SkinCompositeParams* GetSkinCompositeParams(unsigned int dest_name_hash)
{
    switch(dest_name_hash)
    {
    case 0x530B82B0u: return &SkinCompositeParameterCache[0];
    case 0x530B82B1u: return &SkinCompositeParameterCache[1];
    case 0x530B82B2u: return &SkinCompositeParameterCache[2];
    case 0x530B82B3u: return &SkinCompositeParameterCache[3];
    default: return 0;
    }
}
#pragma inline_depth()
#pragma optimize("", on)
// PC 0073AB90 | PS2 CompareCompositeParams__FP19SkinCompositeParamsT0
#pragma optimize("s", on)
#pragma inline_depth(1)
bool CompareCompositeParams(SkinCompositeParams* first,SkinCompositeParams* second)
{
    if(first->DestTexture!=second->DestTexture || first->BaseColour!=second->BaseColour) return false;
    for(int n=0;n<4;++n) if(first->SwatchColours[n]!=second->SwatchColours[n]) return false;
    for(int n=0;n<1;++n)
    {
        VinylLayerInfo& a=first->VinylLayerInfos[n];
        VinylLayerInfo& b=second->VinylLayerInfos[n];
        if(a.m_LayerHash!=b.m_LayerHash || a.m_LayerTexture!=b.m_LayerTexture ||
           a.m_LayerMaskTexture!=b.m_LayerMaskTexture || a.m_NumColours!=b.m_NumColours ||
           a.m_RemapPalette!=b.m_RemapPalette) return false;
        for(int colour=0;colour<4;++colour) if(a.m_RemapColours[colour]!=b.m_RemapColours[colour]) return false;
    }
    return true;
}
#pragma inline_depth()
#pragma optimize("", on)
// PC 0073AC30 | PS2 IsInSkinCompositeCache__FP19SkinCompositeParams
int IsInSkinCompositeCache(SkinCompositeParams* skin_composite_params)
{
    SkinCompositeParams* cached=GetSkinCompositeParams(skin_composite_params->DestTexture->NameHash);
    if (cached) return CompareCompositeParams(cached,skin_composite_params);
    return 0;
}
// PC 0073ACB0 | PS2 UpdateSkinCompositeCache__FP19SkinCompositeParams
void UpdateSkinCompositeCache(SkinCompositeParams* skin_composite_params)
{
    SkinCompositeParams* cached=GetSkinCompositeParams(skin_composite_params->DestTexture->NameHash);
    if(cached) std::memcpy(cached,skin_composite_params,sizeof(SkinCompositeParams));
}
// PC 0073AD20 | PS2 FlushFromSkinCompositeCache__FUi
void FlushFromSkinCompositeCache(unsigned int texture_name_hash)
{
    SkinCompositeParams* cached=GetSkinCompositeParams(texture_name_hash);
    if(cached) std::memset(cached,0,sizeof(SkinCompositeParams));
}
// PC 0073AD90 | PS2 ScaleColours__FUiUi
unsigned int ScaleColours(unsigned int a,unsigned int b)
{
    unsigned int result=0;
    for(int shift=0;shift<32;shift+=8)
    {
        const int channel=static_cast<int>(static_cast<float>((b>>shift)&255)*(1.0f/255.0f)*
                                           static_cast<float>((a>>shift)&255));
        result|=static_cast<unsigned int>(static_cast<unsigned char>(channel))<<shift;
    }
    return result;
}
// PC 0073AE60 | PS2 GetBlendColour__FPUiPfib
unsigned int GetBlendColour(unsigned int* colours,float* weights,int num_colours,bool max_alpha_blend)
{
    int red=0,green=0,blue=0,alpha=0;
    for(int n=0;n<num_colours;++n)
    {
        if(weights[n]>(1.0f/255.0f))
        {
            red+=static_cast<int>(static_cast<float>((colours[n]>>16)&255)*weights[n]);
            green+=static_cast<int>(static_cast<float>((colours[n]>>8)&255)*weights[n]);
            blue+=static_cast<int>(static_cast<float>(colours[n]&255)*weights[n]);
            int weighted=static_cast<int>(static_cast<float>(colours[n]>>24)*weights[n]);
            if(max_alpha_blend)
            {
                weighted=static_cast<unsigned char>(weighted);
                if(weighted>alpha) alpha=weighted;
            }
            else alpha+=weighted;
        }
    }
    if(red>255) red=255;
    if(green>255) green=255;
    if(blue>255) blue=255;
    if(alpha>255) alpha=255;
    return static_cast<unsigned int>(static_cast<unsigned char>(blue)) |
        (static_cast<unsigned int>(static_cast<unsigned char>(green))<<8) |
        (static_cast<unsigned int>(static_cast<unsigned char>(red))<<16) |
        (static_cast<unsigned int>(static_cast<unsigned char>(alpha))<<24);
}
// PC 0073AFA0 | PS2 RemapColour__FUiPUi
#pragma optimize("s", on)
#pragma inline_depth(1)
unsigned int RemapColour(unsigned int colour,unsigned int* colour_map)
{
    float weights[4]={static_cast<float>(colour&255)*(1.0f/255.0f),
        static_cast<float>((colour>>8)&255)*(1.0f/255.0f),
        static_cast<float>((colour>>16)&255)*(1.0f/255.0f),0.0f};
    return GetBlendColour(colour_map,weights,3,true);
}
#pragma inline_depth()
#pragma optimize("", on)
// PC 00749310 | PS2 GetSpinnerTextureHash__FP8RideInfo
unsigned int GetSpinnerTextureHash(RideInfo* ride_info)
{
    CarPart* part=ride_info->GetInstalledPart(66);
    if (!(!part)) return part->GetAppliedAttributeUParam(bStringHash("SPINNER_TEXTURE"),0);
    return 0;
}
// PC 00749350 | PS2 GetSpinnerTextureMaskHash__FP8RideInfo
unsigned int GetSpinnerTextureMaskHash(RideInfo* ride_info)
{
    CarPart* part=ride_info->GetInstalledPart(66);
    if(!part) return 0;
    unsigned int hash=part->GetAppliedAttributeUParam(bStringHash("SPINNER_TEXTURE"),0);
    return hash ? bStringHash("_MASK",hash) : 0;
}

// PC 007532C0 | PS2 GetWheelTextureHash__FP8RideInfo
unsigned int GetWheelTextureHash(RideInfo* ride_info)
{
    CarPart* part=ride_info->GetInstalledPart(66);
    if (!part) return 0;
    return bStringHash("_WHEEL",part->GetTextureNameHash());
}
// PC 007532F0 | PS2 GetWheelTextureMaskHash__FP8RideInfo
unsigned int GetWheelTextureMaskHash(RideInfo* ride_info)
{
    CarPart* part=ride_info->GetInstalledPart(66);
    if (!part) return 0;
    return bStringHash("_WHEEL_INNER_MASK",part->GetTextureNameHash());
}
// PC 00749460 | PS2 GetVinylLayerMaskHash__FP8RideInfoi
unsigned int GetVinylLayerMaskHash(RideInfo* ride_info,int layer)
{
    CarPart* part=ride_info->GetInstalledPart(77+layer);
    if(!part)return 0;
    const char* texture=part->GetAppliedAttributeString(bStringHash("TEXTURE"),0);
    if(!texture)return 0;
    char name[64];
    bStrCpy(name,CarTypeInfoArray[static_cast<int>(ride_info->Type)].BaseModelName);
    bStrCat(name,name,"_");
    bStrCat(name,name,texture);
    bStrCat(name,name,"_MASK");
    return bStringHash(name);
}
int CompositeWheel(RideInfo* ride,unsigned int destination,unsigned int texture,unsigned int mask,CAR_SLOT_ID slot);
// PC 007535E0 | PS2 CompositeRim__FP8RideInfo
int CompositeRim(RideInfo* ride_info)
{
    const unsigned int destination=ride_info->GetCompositeWheelNameHash();
    const unsigned int texture=GetWheelTextureHash(ride_info);
    const unsigned int mask=GetWheelTextureMaskHash(ride_info);
    return CompositeWheel(ride_info,destination,texture,mask,static_cast<CAR_SLOT_ID>(78));
}

extern int UsePrecompositeVinyls;
// PC 007493A0 | PS2 GetVinylLayerHash__FP8RideInfoi
// The PC body takes the selected part, car type and skin type separately.
unsigned int GetVinylLayerHash(CarPart* part,CarType carType,int skinType)
{
    const char* texture=part->GetAppliedAttributeString(bStringHash("TEXTURE"),0);
    if(!texture)return 0;
    char name[64];
    bStrCpy(name,CarTypeInfoArray[static_cast<int>(carType)].BaseModelName);
    bStrCat(name,name,(UsePrecompositeVinyls||skinType==2)?"_PRECOM_":"_");
    bStrCat(name,name,texture);
    return bStringHash(name);
}
// PC 00753320 | PS2 GetTempCarSkinTextures__FPUiiiP8RideInfo
int GetTempCarSkinTextures(unsigned int* hashes,int count,int maximum,RideInfo* ride)
{
    CarPart* vinyl=ride->GetPart(77);
    if(vinyl)
    {
        const unsigned int texture=GetVinylLayerHash(vinyl,ride->Type,static_cast<signed char>(ride->SkinType));
        const unsigned int mask=GetVinylLayerMaskHash(ride,0);
        count+=UsedCarTextureAddToTable(hashes,count,maximum,texture);
        count+=UsedCarTextureAddToTable(hashes,count,maximum,mask);
    }
    unsigned int texture=GetWheelTextureHash(ride);
    unsigned int mask=GetWheelTextureMaskHash(ride);
    if(texture&&mask)
    {
        count+=UsedCarTextureAddToTable(hashes,count,maximum,texture);
        count+=UsedCarTextureAddToTable(hashes,count,maximum,mask);
    }
    texture=GetSpinnerTextureHash(ride);
    mask=GetSpinnerTextureMaskHash(ride);
    if(texture&&mask)
    {
        count+=UsedCarTextureAddToTable(hashes,count,maximum,texture);
        count+=UsedCarTextureAddToTable(hashes,count,maximum,mask);
    }
    return count;
}

void eSwizzle8bitPalette(unsigned int* palette);
void eUnSwizzle8bitPalette(unsigned int* palette);
// PC 0073B470 | PS2 CompositeWheel8__FP11TextureInfoT0T0Ui
int CompositeWheel8(TextureInfo* destination,TextureInfo* source,TextureInfo* mask,unsigned int colour)
{
    unsigned char* destImage=static_cast<unsigned char*>(destination->LockImage(TEXLOCK_WRITE));
    unsigned int* destPalette=static_cast<unsigned int*>(destination->LockPalette(TEXLOCK_WRITE));
    unsigned char* sourceImage=static_cast<unsigned char*>(source->LockImage(TEXLOCK_READ));
    unsigned int* sourcePalette=static_cast<unsigned int*>(source->LockPalette(TEXLOCK_READ));
    unsigned char* maskImage=static_cast<unsigned char*>(mask->LockImage(TEXLOCK_READ));
    unsigned int* maskPalette=static_cast<unsigned int*>(mask->LockPalette(TEXLOCK_READ));
    eUnSwizzle8bitPalette(destPalette);
    eUnSwizzle8bitPalette(sourcePalette);
    eUnSwizzle8bitPalette(maskPalette);
    for(int row=0;row<16;++row)
    {
        const float amount=static_cast<float>(row)*(1.0f/15.0f);
        float weights[2]={1.0f-amount,amount};
        for(int i=0;i<16;++i)
        {
            const unsigned int original=sourcePalette[i];
            unsigned int colours[2]={original,ScaleColours(original,colour)};
            destPalette[row*16+i]=(GetBlendColour(colours,weights,2,false)&0xFFFFFFu)|(original&0xFF000000u);
        }
    }
    eUnSwizzle8bitPalette(destPalette);
    eUnSwizzle8bitPalette(sourcePalette);
    destination->UnlockPalette(destPalette);
    source->UnlockPalette(sourcePalette);
    unsigned char* end=destImage+destination->Width*destination->Height;
    for(unsigned char* pixel=destImage;pixel<end;++pixel)
    {
        const int index=static_cast<int>(pixel-destImage);
        *pixel=static_cast<unsigned char>((maskPalette[maskImage[index]]&0xF0u)+sourceImage[index]);
    }
    eSwizzle8bitPalette(maskPalette);
    mask->UnlockPalette(maskPalette);
    mask->UnlockImage(maskImage);
    source->UnlockImage(sourceImage);
    destination->UnlockImage(destImage);
    return 1;
}
// PC 0073B640 | PS2 CompositeWheel32__FP11TextureInfoT0T0Ui
int CompositeWheel32(TextureInfo* dest_texture,TextureInfo* src_texture,TextureInfo* src_mask,unsigned int remap_colour)
{
    remap_colour=(remap_colour&0xFF00FF00u)|((remap_colour&0xFFu)<<16)|((remap_colour>>16)&0xFFu);
    unsigned int* destImage=static_cast<unsigned int*>(dest_texture->LockImage(TEXLOCK_WRITE));
    unsigned int* sourceImage=static_cast<unsigned int*>(src_texture->LockImage(TEXLOCK_READ));
    unsigned int* maskImage=static_cast<unsigned int*>(src_mask->LockImage(TEXLOCK_READ));
    unsigned int* end=destImage+dest_texture->Width*dest_texture->Height;
    for(unsigned int* pixel=destImage;pixel<end;++pixel)
    {
        const int index=static_cast<int>(pixel-destImage);
        const float amount=static_cast<float>((maskImage[index]>>8)&255u)*(1.0f/255.0f);
        const unsigned int original=sourceImage[index];
        *pixel=original;
        unsigned int colours[2]={original,ScaleColours(original,remap_colour)};
        *pixel=colours[1];
        float weights[2]={1.0f-amount,amount};
        *pixel=(GetBlendColour(colours,weights,2,false)&0xFFFFFFu)|(original&0xFF000000u);
    }
    src_mask->UnlockImage(maskImage);
    src_texture->UnlockImage(sourceImage);
    dest_texture->UnlockImage(destImage);
    return 1;
}
// PC 00749A00 | PS2 CompositeWheel__FP8RideInfoUiUiUi11CAR_SLOT_ID
int CompositeWheel(RideInfo* ride_info,unsigned int dest_namehash,unsigned int src_namehash,unsigned int mask_namehash,CAR_SLOT_ID paint_slot)
{
    TextureInfo* destination=GetTextureInfo(dest_namehash,0,0);
    if(!destination)return 1;
    const bool image32=destination->ImageCompressionType==32;
    TextureInfo* source=GetTextureInfo(src_namehash,0,0);
    TextureInfo* mask=GetTextureInfo(mask_namehash,0,0);
    if(!source||!mask)return 0;
    unsigned int colour=0xFFFFFFFFu;
    CarPart* part=ride_info->GetInstalledPart(static_cast<int>(paint_slot));
    if(part)
    {
        const unsigned int red=part->GetAppliedAttributeUParam(bStringHash("RED"),0);
        const unsigned int green=part->GetAppliedAttributeUParam(bStringHash("GREEN"),0);
        const unsigned int blue=part->GetAppliedAttributeUParam(bStringHash("BLUE"),0);
        const unsigned int gloss=part->GetAppliedAttributeUParam(bStringHash("GLOSS"),0);
        colour=((((gloss<<8)|blue)<<8)|green)<<8|red;
    }
    if(image32)
    {
        if(source->ImageCompressionType!=32||mask->ImageCompressionType!=32)return 0;
    }
    else if(source->ImageCompressionType==32||mask->ImageCompressionType==32)return 0;
    if(destination->Width!=source->Width||destination->Width!=mask->Width||
       destination->Height!=source->Height||destination->Height!=mask->Height)return 0;
    if (image32) return CompositeWheel32(destination,source,mask,colour);
    return CompositeWheel8(destination,source,mask,colour);
}

#include "TrackStreamer.hpp"
extern int CarLoaderMemoryPoolNumber;
void initnet(unsigned char*,int,int,int);
void learn();
void inxbuild();
int inxsearch(int,int,int,int);
void eWaitUntilRenderingDone();
int swatch_offset_init;
int swatch_offset_count[4];
unsigned int swatch_offset_cache[4][16];
static_assert(sizeof(swatch_offset_cache)==256,"Native swatch offset cache extent");
int CompositeSkin32(SkinCompositeParams*);
int CompositeSkin(SkinCompositeParams*);
int DumpPreComp(VinylLayerInfo*,TextureInfo*);
int CompositeSkin(RideInfo*);

static unsigned int SwapSkinRedBlue(const unsigned int* colour)
{
    const unsigned int value=*colour;
    return (value&0xFF00FF00u)|((value&0xFFu)<<16)|((value>>16)&0xFFu);
}

int CompositeSkin32(SkinCompositeParams* composite_params)
{
    TextureInfo* dest_texture=composite_params->DestTexture;
    const unsigned int base_colour=composite_params->BaseColour;
    unsigned int* swatch_colours=composite_params->SwatchColours;
    VinylLayerInfo* layer_infos=composite_params->VinylLayerInfos;
    const int num_layers=composite_params->NumLayers;
    if(!dest_texture || dest_texture->ImageCompressionType!=32) return 0;

    unsigned int* dest_image_data=static_cast<unsigned int*>(dest_texture->LockImage(TEXLOCK_WRITE));
    const int dest_width=dest_texture->Width;
    const int dest_height=dest_texture->Height;
    const int num_pixels=dest_width*dest_height;
    if(!swatch_offset_init)
    {
        std::memset(swatch_offset_cache,0,sizeof(swatch_offset_cache));
        const unsigned int swatch_lookup_colours[4]={
            0xBF0000FFu,0xBF00FF00u,0xBFFF0000u,0xBFFF00FFu
        };
        for(int pixel=0;pixel<num_pixels;++pixel)
        {
            for(int swatch=0;swatch<4;++swatch)
            {
                if(dest_image_data[pixel]==swatch_lookup_colours[swatch])
                {
                    swatch_offset_cache[swatch][swatch_offset_count[swatch]++]=pixel;
                    break;
                }
            }
        }
        swatch_offset_init=1;
    }

    const unsigned int base=SwapSkinRedBlue(&base_colour);
    for(int pixel=0;pixel<num_pixels;++pixel)
        dest_image_data[pixel]=base;

    for(int layer=0;layer<num_layers;++layer)
    {
        VinylLayerInfo* info=&layer_infos[layer];
        if(!info->m_LayerHash) continue;
        if(info->m_RemapPalette)
        {
            for(unsigned j=0;j<sizeof(info->m_RemapColours)/sizeof(info->m_RemapColours[0]);++j) {
                unsigned int& colour=info->m_RemapColours[j];
                colour=SwapSkinRedBlue(&colour);
            }
        }

        const unsigned int* image_src=reinterpret_cast<const unsigned int*>(info->m_LayerImageData);
        const unsigned int* mask_src=reinterpret_cast<const unsigned int*>(info->m_LayerMaskData);
        for(int pixel=0;pixel<num_pixels;++pixel)
        {
            unsigned int src_pixel=image_src[pixel];
            const unsigned int src_mask=(mask_src[pixel]>>8)&0xFFu;
            if(info->m_RemapPalette && src_mask)
            {
                float weights[4]={
                    static_cast<float>((src_pixel>>16)&0xFFu)*(1.0f/255.0f),
                    static_cast<float>((src_pixel>>8)&0xFFu)*(1.0f/255.0f),
                    static_cast<float>(src_pixel&0xFFu)*(1.0f/255.0f),
                    0.0f
                };
                src_pixel=GetBlendColour(info->m_RemapColours,weights,3,true);
            }
            if(src_mask>127)
                dest_image_data[pixel]=src_pixel;
            else if(src_mask)
            {
                unsigned int colours[2]={src_pixel,dest_image_data[pixel]};
                const float amount=static_cast<float>(src_mask)*(1.0f/128.0f);
                float weights[2]={amount,1.0f-amount};
                if(weights[0]>1.0f) weights[0]=1.0f;
                if(weights[1]<0.0f) weights[1]=0.0f;
                dest_image_data[pixel]=GetBlendColour(colours,weights,2,false);
            }
        }
    }

    for(int swatch=0;swatch<4;++swatch)
    {
        swatch_colours[swatch]=SwapSkinRedBlue(&swatch_colours[swatch]);
        for(int i=0;i<swatch_offset_count[swatch];++i)
            dest_image_data[swatch_offset_cache[swatch][i]]=swatch_colours[swatch];
    }
    dest_texture->UnlockImage(dest_image_data);
    return 1;
}

int DumpPreComp(VinylLayerInfo* info,TextureInfo* dest_texture)
{
    unsigned char* dest_image_data=static_cast<unsigned char*>(dest_texture->LockImage(TEXLOCK_WRITE));
    const int bpp=dest_texture->ImageCompressionType==32 ? 4 : 1;
    const unsigned int bytes=static_cast<unsigned int>(bpp*dest_texture->Height)*dest_texture->Width;
    std::memcpy(dest_image_data,info->m_LayerImageData,bytes);
    if(dest_texture->ImageCompressionType==8)
    {
        unsigned int* dest_palette_data=static_cast<unsigned int*>(dest_texture->LockPalette(TEXLOCK_WRITE));
        eUnSwizzle8bitPalette(dest_palette_data);
        eUnSwizzle8bitPalette(info->m_LayerImagePaletteData);
        std::memcpy(dest_palette_data,info->m_LayerImagePaletteData,info->m_NumColours*sizeof(unsigned int));
        eSwizzle8bitPalette(info->m_LayerImagePaletteData);
        eSwizzle8bitPalette(dest_palette_data);
        dest_texture->UnlockPalette(dest_palette_data);
    }
    dest_texture->UnlockImage(dest_image_data);
    return 1;
}

struct CompColour
{
    unsigned char b,g,r,a;
    CompColour() {}
    explicit CompColour(unsigned int colour)
        : b(static_cast<unsigned char>(colour)),
          g(static_cast<unsigned char>(colour>>8)),
          r(static_cast<unsigned char>(colour>>16)),
          a(static_cast<unsigned char>(colour>>24)) {}
};

struct SemiTransPixel
{
    short x,y;
};

static_assert(sizeof(CompColour)==4 && sizeof(SemiTransPixel)==4,"Skin colour and coordinate extents");

void unbiasnet();
void nqGetPaletteEntry(int i,unsigned char& r,unsigned char& g,unsigned char& b,unsigned char& a);

int CompositeSkin(SkinCompositeParams* composite_params)
{
    TextureInfo* dest_texture=composite_params->DestTexture;
    const unsigned int base_colour=composite_params->BaseColour;
    unsigned int* swatch_colours=composite_params->SwatchColours;
    VinylLayerInfo* layer_infos=composite_params->VinylLayerInfos;
    const int num_layers=composite_params->NumLayers;
    if (!dest_texture || dest_texture->ImageCompressionType!=8) return 0;

    unsigned char* dest_image_data=static_cast<unsigned char*>(dest_texture->LockImage(TEXLOCK_WRITE));
    unsigned int* dest_palette_data=static_cast<unsigned int*>(dest_texture->LockPalette(TEXLOCK_WRITE));
    eUnSwizzle8bitPalette(dest_palette_data);
    const int dest_width=dest_texture->Width;
    const int dest_height=dest_texture->Height;

    const int pixel_capacity=49152;
    const int pixel_bytes=pixel_capacity*sizeof(SemiTransPixel);
    const int colour_bytes=pixel_capacity*sizeof(unsigned int);
    const int required_space=pixel_bytes+colour_bytes+384;
    SemiTransPixel* semi_trans_pixels;
    unsigned int* semi_trans_colours;
    if (bLargestMalloc(CarLoaderMemoryPoolNumber)>required_space)
    {
        semi_trans_pixels=static_cast<SemiTransPixel*>(bMalloc(pixel_bytes,(CarLoaderMemoryPoolNumber&15)|0x40));
        semi_trans_colours=static_cast<unsigned int*>(bMalloc(colour_bytes,(CarLoaderMemoryPoolNumber&15)|0x40));
    }
    else if (bLargestMalloc(0)>required_space)
    {
        semi_trans_pixels=static_cast<SemiTransPixel*>(bMalloc(pixel_bytes,0x40));
        semi_trans_colours=static_cast<unsigned int*>(bMalloc(colour_bytes,0x40));
    }
    else
    {
        if (bLargestMalloc(7)<=required_space)
        {
            if (bCountFreeMemory(7)<=required_space)
            {
                dest_texture->UnlockImage(dest_image_data);
                dest_texture->UnlockPalette(dest_palette_data);
                return 0;
            }
            TheTrackStreamer.IsLoadingInProgress();
            TheTrackStreamer.MakeSpaceInPool(required_space,true);
        }
        semi_trans_pixels=static_cast<SemiTransPixel*>(bMalloc(pixel_bytes,7));
        semi_trans_colours=static_cast<unsigned int*>(bMalloc(colour_bytes,7));
    }

    int cur_semi_trans_pixel=0;
    unsigned char* dest=dest_image_data;
    unsigned char* dest_end=dest_image_data+dest_texture->Width*dest_texture->Height;
    unsigned char* image_src[1]={};
    unsigned char* mask_src[1]={};
    for (int i=0;i<num_layers;++i)
    {
        VinylLayerInfo* info=&layer_infos[i];
        if (info->m_LayerHash)
        {
            eUnSwizzle8bitPalette(info->m_LayerImagePaletteData);
            eUnSwizzle8bitPalette(info->m_LayerMaskPaletteData);
            image_src[i]=info->m_LayerImageData;
            mask_src[i]=info->m_LayerMaskData;
        }
    }

    if (!swatch_offset_init)
    {
        const unsigned int swatch_lookup_colours[4]={0xBF0000FFu,0xBF00FF00u,0xBFFF0000u,0xBFFF00FFu};
        int swatch_indices[4]={-1,-1,-1,-1};
        for (int i=0;i<4;++i)
        {
            for (int j=0;j<256;++j)
            {
                if (dest_palette_data[j]==swatch_lookup_colours[i])
                {
                    swatch_indices[i]=j;
                    break;
                }
            }
        }
        std::memset(swatch_offset_cache,0,sizeof(swatch_offset_cache));
        for (;dest<dest_end;++dest)
        {
            int i=0;
            for (;i<4;++i)
            {
                if (*dest==swatch_indices[i])
                {
                    *dest=static_cast<unsigned char>(i+1);
                    swatch_offset_cache[i][swatch_offset_count[i]++]=static_cast<unsigned int>(dest-dest_image_data);
                    break;
                }
            }
            if (i==4) *dest=0;
        }
        dest=dest_image_data;
        swatch_offset_init=1;
    }
    else
    {
        std::memset(dest_image_data,0,dest_width*dest_height);
    }

    dest_palette_data[0]=base_colour;
    for (int i=0;i<4;++i) dest_palette_data[i+1]=swatch_colours[i];
    int current_palette_base=5;
    for (;dest<dest_end;++dest)
    {
        unsigned int dest_pixel=dest_palette_data[*dest];
        for (int i=0;i<num_layers;++i)
        {
            VinylLayerInfo* info=&layer_infos[i];
            if (!info->m_LayerHash) continue;
            unsigned int src_pixel=info->m_LayerImagePaletteData[*image_src[i]];
            const unsigned int src_mask=(info->m_LayerMaskPaletteData[*mask_src[i]]>>16)&255u;
            if (info->m_RemapPalette && src_mask>0)
                src_pixel=RemapColour(src_pixel,info->m_RemapColours);
            if (src_mask>127)
            {
                *dest=static_cast<unsigned char>(*image_src[i]+current_palette_base);
                dest_pixel=src_pixel;
            }
            else if (src_mask>0)
            {
                float weights[2];
                weights[0]=static_cast<float>(src_mask)*(1.0f/128.0f);
                if (weights[0]>1.0f) weights[0]=1.0f;
                weights[1]=1.0f-weights[0];
                unsigned int colours[2]={src_pixel,dest_pixel};
                const int offset=static_cast<int>(image_src[i]-info->m_LayerImageData);
                const int width=dest_texture->Width;
                semi_trans_colours[cur_semi_trans_pixel]=GetBlendColour(colours,weights,2,false);
                semi_trans_pixels[cur_semi_trans_pixel].x=static_cast<short>(offset%width);
                semi_trans_pixels[cur_semi_trans_pixel].y=static_cast<short>(offset/width);
                ++cur_semi_trans_pixel;
                if (cur_semi_trans_pixel>=pixel_capacity) --cur_semi_trans_pixel;
                *dest=255;
            }
            ++mask_src[i];
            ++image_src[i];
        }
    }

    for (int i=0;i<num_layers;++i)
    {
        VinylLayerInfo* info=&layer_infos[i];
        if (!info->m_RemapPalette)
        {
            for (int j=0;j<info->m_NumColours;++j)
                dest_palette_data[current_palette_base+j]=info->m_LayerImagePaletteData[j];
        }
        else
        {
            for (int j=0;j<info->m_NumColours;++j)
            {
                const CompColour colour(info->m_LayerImagePaletteData[j]);
                float weights[4]={colour.b*(1.0f/255.0f),colour.g*(1.0f/255.0f),colour.r*(1.0f/255.0f),0.0f};
                dest_palette_data[current_palette_base+j]=GetBlendColour(info->m_RemapColours,weights,3,true);
            }
        }
        eSwizzle8bitPalette(info->m_LayerImagePaletteData);
        eSwizzle8bitPalette(info->m_LayerMaskPaletteData);
        current_palette_base+=info->m_NumColours;
    }

    if (cur_semi_trans_pixel)
    {
        const int max_remap_colours=255-current_palette_base;
        if (cur_semi_trans_pixel<max_remap_colours)
        {
            for (int i=0;i<cur_semi_trans_pixel;++i)
            {
                unsigned char* pixel=dest_image_data+semi_trans_pixels[i].y*dest_texture->Width+semi_trans_pixels[i].x;
                *pixel=static_cast<unsigned char>(current_palette_base+i);
                dest_palette_data[current_palette_base+i]=semi_trans_colours[i];
            }
        }
        else
        {
            initnet(reinterpret_cast<unsigned char*>(semi_trans_colours),
                    cur_semi_trans_pixel*4,max_remap_colours,20);
            learn();
            unbiasnet();
            unsigned char r,g,b,a;
            for (int i=0;i<max_remap_colours;++i)
            {
                nqGetPaletteEntry(i,r,g,b,a);
                dest_palette_data[current_palette_base+i]=(static_cast<unsigned int>(a)<<24) |
                    (static_cast<unsigned int>(r)<<16) | (static_cast<unsigned int>(g)<<8) | b;
            }
            inxbuild();
            for (int i=0;i<cur_semi_trans_pixel;++i)
            {
                unsigned char* pixel=dest_image_data+semi_trans_pixels[i].y*dest_texture->Width+semi_trans_pixels[i].x;
                if (*pixel!=255) continue;
                const unsigned int colour=semi_trans_colours[i];
                const int index=inxsearch(colour&255,(colour>>8)&255,(colour>>16)&255,colour>>24);
                *pixel=index<max_remap_colours ? static_cast<unsigned char>(current_palette_base+index) : 0;
            }
        }
    }

    bFree(semi_trans_pixels);
    bFree(semi_trans_colours);
    for (int i=0;i<4;++i)
        for (int j=0;j<swatch_offset_count[i];++j)
            dest_image_data[swatch_offset_cache[i][j]]=static_cast<unsigned char>(i+1);

    eSwizzle8bitPalette(dest_palette_data);
    dest_texture->UnlockImage(dest_image_data);
    dest_texture->UnlockPalette(dest_palette_data);
    return 1;
}

int CompositeSkin(RideInfo* ride)
{
    const unsigned int hash = ride->GetCompositeSkinNameHash();
    if (!hash) return 1;
    TextureInfo* dest_texture = GetTextureInfo(hash,0,0);
    if (!dest_texture) return 1;
    const bool do_32bit_composite = dest_texture->ImageCompressionType == 32;
    CarPart* base_paint_part = ride->GetPart(76);
    if (!base_paint_part) return 1;
    const unsigned int red = base_paint_part->GetAppliedAttributeUParam(bStringHash("RED"),0);
    const unsigned int green = base_paint_part->GetAppliedAttributeUParam(bStringHash("GREEN"),0);
    const unsigned int blue = base_paint_part->GetAppliedAttributeUParam(bStringHash("BLUE"),0);
    const unsigned int gloss = base_paint_part->GetAppliedAttributeUParam(bStringHash("GLOSS"),0);
    const unsigned int base_paint_colour = (((((gloss<<8)|blue)<<8)|green)<<8)|red;

    VinylLayerInfo layer={};
    int cur_layer = 0;
    CarPart* vinyl = ride->GetPart(77);
    if (vinyl)
    {
        layer.m_LayerHash = GetVinylLayerHash(vinyl,ride->Type,static_cast<signed char>(ride->SkinType));
        layer.m_NumColours = vinyl->GetAppliedAttributeIParam(bStringHash("NUMCOLOURS"),0);
        if (!layer.m_NumColours) return 0;
    }
    if (layer.m_LayerHash)
    {
        layer.m_LayerTexture = GetTextureInfo(layer.m_LayerHash,0,0);
        if (layer.m_LayerTexture)
        {
            layer.m_LayerImageData = static_cast<unsigned char*>(layer.m_LayerTexture->LockImage(TEXLOCK_READ));
            if (!do_32bit_composite)
                layer.m_LayerImagePaletteData = static_cast<unsigned int*>(layer.m_LayerTexture->LockPalette(TEXLOCK_READ));
        }
        if (!layer.m_LayerImageData) layer.m_LayerHash = 0;
        else
        {
            if (UsePrecompositeVinyls || ride->SkinType == 2)
            {
                DumpPreComp(&layer,dest_texture);
                return 1;
            }
            layer.m_LayerMaskTexture = GetTextureInfo(bStringHash("_MASK",layer.m_LayerHash),0,0);
            if (layer.m_LayerMaskTexture)
            {
                layer.m_LayerMaskData = static_cast<unsigned char*>(layer.m_LayerMaskTexture->LockImage(TEXLOCK_READ));
                if (!do_32bit_composite)
                    layer.m_LayerMaskPaletteData = static_cast<unsigned int*>(layer.m_LayerMaskTexture->LockPalette(TEXLOCK_READ));
            }
            if (!layer.m_LayerMaskData) layer.m_LayerHash = 0;
            else
            {
                vinyl = ride->GetPart(77);
                if (vinyl && vinyl->HasAppliedAttribute(bStringHash("REMAP")))
                    layer.m_RemapPalette = vinyl->GetAppliedAttributeIParam(bStringHash("REMAP"),0);
                if (layer.m_RemapPalette)
                {
                    for (int i=0; i<4; ++i)
                    {
                        CarPart* colour_part = ride->GetPart(79+i);
                        if (colour_part)
                        {
                            const unsigned int r = colour_part->GetAppliedAttributeIParam(bStringHash("RED"),0);
                            const unsigned int g = colour_part->GetAppliedAttributeIParam(bStringHash("GREEN"),0);
                            const unsigned int b = colour_part->GetAppliedAttributeIParam(bStringHash("BLUE"),0);
                            const unsigned int a = colour_part->GetAppliedAttributeIParam(bStringHash("GLOSS"),0);
                            layer.m_RemapColours[i] = (((((a<<8)|b)<<8)|g)<<8)|r;
                        }
                        else layer.m_RemapColours[i] = 255u << (i*8);
                    }
                }
                ++cur_layer;
            }
        }
    }

    eWaitUntilRenderingDone();
    CompositeRim(ride);
    SkinCompositeParams composite_params;
    composite_params.DestTexture = dest_texture;
    composite_params.BaseColour = base_paint_colour;
    for (unsigned index=0;index<sizeof(composite_params.SwatchColours)/sizeof(composite_params.SwatchColours[0]);++index) composite_params.SwatchColours[index]=base_paint_colour;
    composite_params.VinylLayerInfos[0] = layer;
    composite_params.NumLayers = cur_layer;
    int success = 1;
    if (!IsInSkinCompositeCache(&composite_params))
    {
        UpdateSkinCompositeCache(&composite_params);
        success = dest_texture->ImageCompressionType == 8 ?
            CompositeSkin(&composite_params) : CompositeSkin32(&composite_params);
    }
    if (layer.m_LayerImageData) layer.m_LayerTexture->UnlockImage(layer.m_LayerImageData);
    if (layer.m_LayerImagePaletteData) layer.m_LayerTexture->UnlockPalette(layer.m_LayerImagePaletteData);
    if (layer.m_LayerMaskData) layer.m_LayerMaskTexture->UnlockImage(layer.m_LayerMaskData);
    if (layer.m_LayerMaskPaletteData) layer.m_LayerMaskTexture->UnlockPalette(layer.m_LayerMaskPaletteData);
    return success;
}
