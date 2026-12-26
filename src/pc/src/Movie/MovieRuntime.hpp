#pragma once
#include "../../../indep/libs/rcmp/4.00.11/include/rcmp/rcmp.h"
#include "../../../indep/libs/rcmp/4.00.11/include/rcmp/av/avplayer.h"
#include "../../../indep/libs/realgraph/6.09.01/include/common/realgraph/shape.h"
struct TextureInfo;
namespace MovieRuntime {
extern RealShape::Shape* MovieNativeShape;
extern TextureInfo* MovieNativeTextureInfo;
extern int MovieConversionFormat;
RealShape::Shape* CreateMovieShape(int width,int height);
RealShape::Shape* CreateYuvMovieShape(int width,int height,bool externalPixels=false);
void ReportCodecError(const char* text);
void InitializeProcessorInfo();
void InitializeYuvTables();
int ConvertYuv420(const unsigned char* luma,const unsigned char* firstChroma,
    const unsigned char* secondChroma,int inputStride,int width,int height,
    unsigned char* destination,int outputStride,unsigned int format);
RCMP::AV_PLAYER* CreatePlayer(const char* filename,int bufferSize,int loadMode,int soundMode);
RCMP::CODEC* CreateMadMovieCodec();
RCMP::CODEC* CreateMotionVideoCodec();
}
void InitializeMovieTexture(TextureInfo* info,RealShape::Shape* source,bool textureOption);
void FreeMovieShape(RealShape::Shape* shape);
