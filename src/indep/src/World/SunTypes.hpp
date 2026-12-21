#pragma once

// Original type identities and members: PS2 FDR30 017EEEB4..017EEED8.
// This shared declaration path is a recovery placement, not a proven header.
enum SUN_TEXTURE { SUNTEX_CENTER=0, SUNTEX_HALO=1, SUNTEX_MAJORRAYS=2, SUNTEX_MINORRAYS=3, SUNTEX_RING=4, NUM_SUN_TEXTURES=5 };
enum SUN_ALPHA { SUNALPHA_BLEND=0, SUNALPHA_ADD=1 };
class SunLayer
{
public:
    SUN_TEXTURE Texture;
    SUN_ALPHA AlphaType;
    float IntensityScale, Size, OffsetX, OffsetY;
    unsigned char Colour[4];
    int Angle;
    float SweepAngleAmount;
};
class SunChunkInfo
{
public:
    int Version;
    unsigned int NameHash;
    char Name[24];
    float PositionX, PositionY, PositionZ;
    float CarShadowPositionX, CarShadowPositionY, CarShadowPositionZ;
    SunLayer SunLayers[6];
};
static_assert(sizeof(SunLayer)==36,"Native sun layer geometry");
static_assert(sizeof(SunChunkInfo)==272,"Native sun information geometry");
extern SunChunkInfo* SunInfo;
struct TextureInfo;
extern TextureInfo* SunTextures[5];
