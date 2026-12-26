#include "../../../indep/src/Identifiers/GraphicsValues.hpp"
#include <C99Format.h>
#include "MovieRuntime.hpp"
#include "../../../indep/libs/allocator/1.5.0/include/allocator/iallocator.h"
#include <algorithm>
#include <cstring>
#include <utility>
#include <cstdio>
#include <new>

namespace {
EA::Allocator::IAllocator* shapeAllocator;
const unsigned char shapeTextureFormats[256]={
    0,4,8,16,24,32,16,0,1,1,1,1,2,2,2,2,4,8,8,16,16,16,32,0,4,8,16,0,12,0,4,0,
    16,32,24,0,0,0,0,0,0,16,32,0,32,16,32,24,16,16,16,32,0,0,0,0,32,16,0,0,0,0,0,0,
    32,8,16,24,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,4,8,16,16,16,24,32,0,
    4,8,8,0,8,16,24,16,16,0,32,0,12,16,0,0,0,0,0,0,0,0,0,0,16,4,4,8,0,32,16,24,
    1,1,1,1,1,1,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
};
struct MovieColor { unsigned char components[4]; };
short lumaContributions[256][4]={
    {-19,-19,-19,255},{-17,-17,-17,255},{-16,-16,-16,255},{-15,-15,-15,255},{-14,-14,-14,255},{-13,-13,-13,255},{-12,-12,-12,255},{-10,-10,-10,255},
    {-9,-9,-9,255},{-8,-8,-8,255},{-7,-7,-7,255},{-6,-6,-6,255},{-5,-5,-5,255},{-3,-3,-3,255},{-2,-2,-2,255},{-1,-1,-1,255},
    {0,0,0,255},{1,1,1,255},{2,2,2,255},{3,3,3,255},{5,5,5,255},{6,6,6,255},{7,7,7,255},{8,8,8,255},
    {9,9,9,255},{10,10,10,255},{12,12,12,255},{13,13,13,255},{14,14,14,255},{15,15,15,255},{16,16,16,255},{17,17,17,255},
    {19,19,19,255},{20,20,20,255},{21,21,21,255},{22,22,22,255},{23,23,23,255},{24,24,24,255},{26,26,26,255},{27,27,27,255},
    {28,28,28,255},{29,29,29,255},{30,30,30,255},{31,31,31,255},{33,33,33,255},{34,34,34,255},{35,35,35,255},{36,36,36,255},
    {37,37,37,255},{38,38,38,255},{40,40,40,255},{41,41,41,255},{42,42,42,255},{43,43,43,255},{44,44,44,255},{45,45,45,255},
    {47,47,47,255},{48,48,48,255},{49,49,49,255},{50,50,50,255},{51,51,51,255},{52,52,52,255},{54,54,54,255},{55,55,55,255},
    {56,56,56,255},{57,57,57,255},{58,58,58,255},{59,59,59,255},{61,61,61,255},{62,62,62,255},{63,63,63,255},{64,64,64,255},
    {65,65,65,255},{66,66,66,255},{68,68,68,255},{69,69,69,255},{70,70,70,255},{71,71,71,255},{72,72,72,255},{73,73,73,255},
    {74,74,74,255},{76,76,76,255},{77,77,77,255},{78,78,78,255},{79,79,79,255},{80,80,80,255},{81,81,81,255},{83,83,83,255},
    {84,84,84,255},{85,85,85,255},{86,86,86,255},{87,87,87,255},{88,88,88,255},{90,90,90,255},{91,91,91,255},{92,92,92,255},
    {93,93,93,255},{94,94,94,255},{95,95,95,255},{97,97,97,255},{98,98,98,255},{99,99,99,255},{100,100,100,255},{101,101,101,255},
    {102,102,102,255},{104,104,104,255},{105,105,105,255},{106,106,106,255},{107,107,107,255},{108,108,108,255},{109,109,109,255},{111,111,111,255},
    {112,112,112,255},{113,113,113,255},{114,114,114,255},{115,115,115,255},{116,116,116,255},{118,118,118,255},{119,119,119,255},{120,120,120,255},
    {121,121,121,255},{122,122,122,255},{123,123,123,255},{125,125,125,255},{126,126,126,255},{127,127,127,255},{128,128,128,255},{129,129,129,255},
    {130,130,130,255},{132,132,132,255},{133,133,133,255},{134,134,134,255},{135,135,135,255},{136,136,136,255},{137,137,137,255},{139,139,139,255},
    {140,140,140,255},{141,141,141,255},{142,142,142,255},{143,143,143,255},{144,144,144,255},{146,146,146,255},{147,147,147,255},{148,148,148,255},
    {149,149,149,255},{150,150,150,255},{151,151,151,255},{152,152,152,255},{154,154,154,255},{155,155,155,255},{156,156,156,255},{157,157,157,255},
    {158,158,158,255},{159,159,159,255},{161,161,161,255},{162,162,162,255},{163,163,163,255},{164,164,164,255},{165,165,165,255},{166,166,166,255},
    {168,168,168,255},{169,169,169,255},{170,170,170,255},{171,171,171,255},{172,172,172,255},{173,173,173,255},{175,175,175,255},{176,176,176,255},
    {177,177,177,255},{178,178,178,255},{179,179,179,255},{180,180,180,255},{182,182,182,255},{183,183,183,255},{184,184,184,255},{185,185,185,255},
    {186,186,186,255},{187,187,187,255},{189,189,189,255},{190,190,190,255},{191,191,191,255},{192,192,192,255},{193,193,193,255},{194,194,194,255},
    {196,196,196,255},{197,197,197,255},{198,198,198,255},{199,199,199,255},{200,200,200,255},{201,201,201,255},{203,203,203,255},{204,204,204,255},
    {205,205,205,255},{206,206,206,255},{207,207,207,255},{208,208,208,255},{210,210,210,255},{211,211,211,255},{212,212,212,255},{213,213,213,255},
    {214,214,214,255},{215,215,215,255},{217,217,217,255},{218,218,218,255},{219,219,219,255},{220,220,220,255},{221,221,221,255},{222,222,222,255},
    {223,223,223,255},{225,225,225,255},{226,226,226,255},{227,227,227,255},{228,228,228,255},{229,229,229,255},{230,230,230,255},{232,232,232,255},
    {233,233,233,255},{234,234,234,255},{235,235,235,255},{236,236,236,255},{237,237,237,255},{239,239,239,255},{240,240,240,255},{241,241,241,255},
    {242,242,242,255},{243,243,243,255},{244,244,244,255},{246,246,246,255},{247,247,247,255},{248,248,248,255},{249,249,249,255},{250,250,250,255},
    {251,251,251,255},{253,253,253,255},{254,254,254,255},{255,255,255,255},{256,256,256,255},{257,257,257,255},{258,258,258,255},{260,260,260,255},
    {261,261,261,255},{262,262,262,255},{263,263,263,255},{264,264,264,255},{265,265,265,255},{267,267,267,255},{268,268,268,255},{269,269,269,255},
    {270,270,270,255},{271,271,271,255},{272,272,272,255},{274,274,274,255},{275,275,275,255},{276,276,276,255},{277,277,277,255},{278,278,278,255},
};
short firstChromaContributions[256][4]={
    {-258,50,0,0},{-256,50,0,0},{-254,49,0,0},{-252,49,0,0},{-250,48,0,0},{-248,48,0,0},{-246,48,0,0},{-244,47,0,0},
    {-242,47,0,0},{-240,47,0,0},{-238,46,0,0},{-236,46,0,0},{-234,45,0,0},{-232,45,0,0},{-230,45,0,0},{-228,44,0,0},
    {-226,44,0,0},{-224,43,0,0},{-222,43,0,0},{-220,43,0,0},{-218,42,0,0},{-216,42,0,0},{-214,41,0,0},{-212,41,0,0},
    {-210,41,0,0},{-208,40,0,0},{-206,40,0,0},{-204,39,0,0},{-202,39,0,0},{-200,39,0,0},{-198,38,0,0},{-196,38,0,0},
    {-194,38,0,0},{-192,37,0,0},{-190,37,0,0},{-188,36,0,0},{-186,36,0,0},{-184,36,0,0},{-182,35,0,0},{-180,35,0,0},
    {-178,34,0,0},{-176,34,0,0},{-174,34,0,0},{-172,33,0,0},{-170,33,0,0},{-167,32,0,0},{-165,32,0,0},{-163,32,0,0},
    {-161,31,0,0},{-159,31,0,0},{-157,30,0,0},{-155,30,0,0},{-153,30,0,0},{-151,29,0,0},{-149,29,0,0},{-147,29,0,0},
    {-145,28,0,0},{-143,28,0,0},{-141,27,0,0},{-139,27,0,0},{-137,27,0,0},{-135,26,0,0},{-133,26,0,0},{-131,25,0,0},
    {-129,25,0,0},{-127,25,0,0},{-125,24,0,0},{-123,24,0,0},{-121,23,0,0},{-119,23,0,0},{-117,23,0,0},{-115,22,0,0},
    {-113,22,0,0},{-111,22,0,0},{-109,21,0,0},{-107,21,0,0},{-105,20,0,0},{-103,20,0,0},{-101,20,0,0},{-99,19,0,0},
    {-97,19,0,0},{-95,18,0,0},{-93,18,0,0},{-91,18,0,0},{-89,17,0,0},{-87,17,0,0},{-85,16,0,0},{-83,16,0,0},
    {-81,16,0,0},{-79,15,0,0},{-77,15,0,0},{-75,14,0,0},{-73,14,0,0},{-71,14,0,0},{-69,13,0,0},{-67,13,0,0},
    {-65,13,0,0},{-63,12,0,0},{-61,12,0,0},{-59,11,0,0},{-57,11,0,0},{-54,11,0,0},{-52,10,0,0},{-50,10,0,0},
    {-48,9,0,0},{-46,9,0,0},{-44,9,0,0},{-42,8,0,0},{-40,8,0,0},{-38,7,0,0},{-36,7,0,0},{-34,7,0,0},
    {-32,6,0,0},{-30,6,0,0},{-28,5,0,0},{-26,5,0,0},{-24,5,0,0},{-22,4,0,0},{-20,4,0,0},{-18,4,0,0},
    {-16,3,0,0},{-14,3,0,0},{-12,2,0,0},{-10,2,0,0},{-8,2,0,0},{-6,1,0,0},{-4,1,0,0},{-2,0,0,0},
    {0,0,0,0},{2,0,0,0},{4,-1,0,0},{6,-1,0,0},{8,-2,0,0},{10,-2,0,0},{12,-2,0,0},{14,-3,0,0},
    {16,-3,0,0},{18,-4,0,0},{20,-4,0,0},{22,-4,0,0},{24,-5,0,0},{26,-5,0,0},{28,-5,0,0},{30,-6,0,0},
    {32,-6,0,0},{34,-7,0,0},{36,-7,0,0},{38,-7,0,0},{40,-8,0,0},{42,-8,0,0},{44,-9,0,0},{46,-9,0,0},
    {48,-9,0,0},{50,-10,0,0},{52,-10,0,0},{54,-11,0,0},{57,-11,0,0},{59,-11,0,0},{61,-12,0,0},{63,-12,0,0},
    {65,-13,0,0},{67,-13,0,0},{69,-13,0,0},{71,-14,0,0},{73,-14,0,0},{75,-14,0,0},{77,-15,0,0},{79,-15,0,0},
    {81,-16,0,0},{83,-16,0,0},{85,-16,0,0},{87,-17,0,0},{89,-17,0,0},{91,-18,0,0},{93,-18,0,0},{95,-18,0,0},
    {97,-19,0,0},{99,-19,0,0},{101,-20,0,0},{103,-20,0,0},{105,-20,0,0},{107,-21,0,0},{109,-21,0,0},{111,-22,0,0},
    {113,-22,0,0},{115,-22,0,0},{117,-23,0,0},{119,-23,0,0},{121,-23,0,0},{123,-24,0,0},{125,-24,0,0},{127,-25,0,0},
    {129,-25,0,0},{131,-25,0,0},{133,-26,0,0},{135,-26,0,0},{137,-27,0,0},{139,-27,0,0},{141,-27,0,0},{143,-28,0,0},
    {145,-28,0,0},{147,-29,0,0},{149,-29,0,0},{151,-29,0,0},{153,-30,0,0},{155,-30,0,0},{157,-30,0,0},{159,-31,0,0},
    {161,-31,0,0},{163,-32,0,0},{165,-32,0,0},{167,-32,0,0},{170,-33,0,0},{172,-33,0,0},{174,-34,0,0},{176,-34,0,0},
    {178,-34,0,0},{180,-35,0,0},{182,-35,0,0},{184,-36,0,0},{186,-36,0,0},{188,-36,0,0},{190,-37,0,0},{192,-37,0,0},
    {194,-38,0,0},{196,-38,0,0},{198,-38,0,0},{200,-39,0,0},{202,-39,0,0},{204,-39,0,0},{206,-40,0,0},{208,-40,0,0},
    {210,-41,0,0},{212,-41,0,0},{214,-41,0,0},{216,-42,0,0},{218,-42,0,0},{220,-43,0,0},{222,-43,0,0},{224,-43,0,0},
    {226,-44,0,0},{228,-44,0,0},{230,-45,0,0},{232,-45,0,0},{234,-45,0,0},{236,-46,0,0},{238,-46,0,0},{240,-47,0,0},
    {242,-47,0,0},{244,-47,0,0},{246,-48,0,0},{248,-48,0,0},{250,-48,0,0},{252,-49,0,0},{254,-49,0,0},{256,-50,0,0},
};
short secondChromaContributions[256][4]={
    {0,104,-204,0},{0,103,-203,0},{0,102,-201,0},{0,102,-200,0},{0,101,-198,0},{0,100,-196,0},{0,99,-195,0},{0,98,-193,0},
    {0,98,-192,0},{0,97,-190,0},{0,96,-188,0},{0,95,-187,0},{0,94,-185,0},{0,93,-184,0},{0,93,-182,0},{0,92,-180,0},
    {0,91,-179,0},{0,90,-177,0},{0,89,-176,0},{0,89,-174,0},{0,88,-172,0},{0,87,-171,0},{0,86,-169,0},{0,85,-168,0},
    {0,85,-166,0},{0,84,-164,0},{0,83,-163,0},{0,82,-161,0},{0,81,-160,0},{0,80,-158,0},{0,80,-156,0},{0,79,-155,0},
    {0,78,-153,0},{0,77,-152,0},{0,76,-150,0},{0,76,-148,0},{0,75,-147,0},{0,74,-145,0},{0,73,-144,0},{0,72,-142,0},
    {0,72,-140,0},{0,71,-139,0},{0,70,-137,0},{0,69,-136,0},{0,68,-134,0},{0,67,-132,0},{0,67,-131,0},{0,66,-129,0},
    {0,65,-128,0},{0,64,-126,0},{0,63,-124,0},{0,63,-123,0},{0,62,-121,0},{0,61,-120,0},{0,60,-118,0},{0,59,-117,0},
    {0,59,-115,0},{0,58,-113,0},{0,57,-112,0},{0,56,-110,0},{0,55,-109,0},{0,54,-107,0},{0,54,-105,0},{0,53,-104,0},
    {0,52,-102,0},{0,51,-101,0},{0,50,-99,0},{0,50,-97,0},{0,49,-96,0},{0,48,-94,0},{0,47,-93,0},{0,46,-91,0},
    {0,46,-89,0},{0,45,-88,0},{0,44,-86,0},{0,43,-85,0},{0,42,-83,0},{0,41,-81,0},{0,41,-80,0},{0,40,-78,0},
    {0,39,-77,0},{0,38,-75,0},{0,37,-73,0},{0,37,-72,0},{0,36,-70,0},{0,35,-69,0},{0,34,-67,0},{0,33,-65,0},
    {0,33,-64,0},{0,32,-62,0},{0,31,-61,0},{0,30,-59,0},{0,29,-57,0},{0,28,-56,0},{0,28,-54,0},{0,27,-53,0},
    {0,26,-51,0},{0,25,-49,0},{0,24,-48,0},{0,24,-46,0},{0,23,-45,0},{0,22,-43,0},{0,21,-41,0},{0,20,-40,0},
    {0,20,-38,0},{0,19,-37,0},{0,18,-35,0},{0,17,-34,0},{0,16,-32,0},{0,15,-30,0},{0,15,-29,0},{0,14,-27,0},
    {0,13,-26,0},{0,12,-24,0},{0,11,-22,0},{0,11,-21,0},{0,10,-19,0},{0,9,-18,0},{0,8,-16,0},{0,7,-14,0},
    {0,7,-13,0},{0,6,-11,0},{0,5,-10,0},{0,4,-8,0},{0,3,-6,0},{0,2,-5,0},{0,2,-3,0},{0,1,-2,0},
    {0,0,0,0},{0,-1,2,0},{0,-2,3,0},{0,-2,5,0},{0,-3,6,0},{0,-4,8,0},{0,-5,10,0},{0,-6,11,0},
    {0,-7,13,0},{0,-7,14,0},{0,-8,16,0},{0,-9,18,0},{0,-10,19,0},{0,-11,21,0},{0,-11,22,0},{0,-12,24,0},
    {0,-13,26,0},{0,-14,27,0},{0,-15,29,0},{0,-15,30,0},{0,-16,32,0},{0,-17,34,0},{0,-18,35,0},{0,-19,37,0},
    {0,-20,38,0},{0,-20,40,0},{0,-21,41,0},{0,-22,43,0},{0,-23,45,0},{0,-24,46,0},{0,-24,48,0},{0,-25,49,0},
    {0,-26,51,0},{0,-27,53,0},{0,-28,54,0},{0,-28,56,0},{0,-29,57,0},{0,-30,59,0},{0,-31,61,0},{0,-32,62,0},
    {0,-33,64,0},{0,-33,65,0},{0,-34,67,0},{0,-35,69,0},{0,-36,70,0},{0,-37,72,0},{0,-37,73,0},{0,-38,75,0},
    {0,-39,77,0},{0,-40,78,0},{0,-41,80,0},{0,-41,81,0},{0,-42,83,0},{0,-43,85,0},{0,-44,86,0},{0,-45,88,0},
    {0,-46,89,0},{0,-46,91,0},{0,-47,93,0},{0,-48,94,0},{0,-49,96,0},{0,-50,97,0},{0,-50,99,0},{0,-51,101,0},
    {0,-52,102,0},{0,-53,104,0},{0,-54,105,0},{0,-54,107,0},{0,-55,109,0},{0,-56,110,0},{0,-57,112,0},{0,-58,113,0},
    {0,-59,115,0},{0,-59,117,0},{0,-60,118,0},{0,-61,120,0},{0,-62,121,0},{0,-63,123,0},{0,-63,124,0},{0,-64,126,0},
    {0,-65,128,0},{0,-66,129,0},{0,-67,131,0},{0,-67,132,0},{0,-68,134,0},{0,-69,136,0},{0,-70,137,0},{0,-71,139,0},
    {0,-72,140,0},{0,-72,142,0},{0,-73,144,0},{0,-74,145,0},{0,-75,147,0},{0,-76,148,0},{0,-76,150,0},{0,-77,152,0},
    {0,-78,153,0},{0,-79,155,0},{0,-80,156,0},{0,-80,158,0},{0,-81,160,0},{0,-82,161,0},{0,-83,163,0},{0,-84,164,0},
    {0,-85,166,0},{0,-85,168,0},{0,-86,169,0},{0,-87,171,0},{0,-88,172,0},{0,-89,174,0},{0,-89,176,0},{0,-90,177,0},
    {0,-91,179,0},{0,-92,180,0},{0,-93,182,0},{0,-93,184,0},{0,-94,185,0},{0,-95,187,0},{0,-96,188,0},{0,-97,190,0},
    {0,-98,192,0},{0,-98,193,0},{0,-99,195,0},{0,-100,196,0},{0,-101,198,0},{0,-102,200,0},{0,-102,201,0},{0,-103,203,0},
};
int colorTableOrder;
#pragma section(".data$902", read, write)
__declspec(allocate(".data$902")) MovieColor scaledRows[2][1024] = {0};

void SetMovieColorTableOrder(int order) {
    if (colorTableOrder==order) return;
    for (int i=0;i<255;++i) {
        std::swap(lumaContributions[i][0],lumaContributions[i][1]);
        std::swap(firstChromaContributions[i][0],firstChromaContributions[i][1]);
        std::swap(secondChromaContributions[i][0],secondChromaContributions[i][1]);
    }
    colorTableOrder=order;
}
unsigned char ClampMovieComponent(int value) {
    return static_cast<unsigned char>(value<0 ? 0 : value>255 ? 255 : value);
}
MovieColor ReadYuvColor(unsigned char y,unsigned char u,unsigned char v) {
    MovieColor color;
    for (int component=0;component<4;++component)
        color.components[component]=ClampMovieComponent(lumaContributions[y][component]
            +firstChromaContributions[u][component]+secondChromaContributions[v][component]);
    return color;
}
void ConvertMovieColorRow(const unsigned char* y,const unsigned char* u,const unsigned char* v,MovieColor* pixels,int width) {
    for (int x=0;x<width;x+=2) {
        pixels[x]=ReadYuvColor(y[x],u[x/2],v[x/2]);
        pixels[x+1]=ReadYuvColor(y[x+1],u[x/2],v[x/2]);
    }
}
MovieColor HalfMovieColor(const MovieColor& color) {
    MovieColor result;
    for (int component=0;component<4;++component) result.components[component]=color.components[component]/2;
    return result;
}
MovieColor AddMovieColors(const MovieColor& first,const MovieColor& second) {
    MovieColor result;
    for (int component=0;component<4;++component)
        result.components[component]=static_cast<unsigned char>(first.components[component]+second.components[component]);
    return result;
}
unsigned short PackMovieColor(const MovieColor& color,bool rgb565,bool alternateRow,bool secondPixel) {
    int dither[3];
    if (rgb565) {
        dither[0]=secondPixel ? (alternateRow ? 3 : 0) : (alternateRow ? 1 : 2);
        dither[1]=dither[2]=secondPixel ? (alternateRow ? 6 : 0) : (alternateRow ? 2 : 4);
    } else {
        dither[0]=dither[1]=dither[2]=secondPixel ? (alternateRow ? 6 : 0) : (alternateRow ? 2 : 4);
    }
    const unsigned int green=ClampMovieComponent(color.components[0]+dither[0]);
    const unsigned int blue=ClampMovieComponent(color.components[1]+dither[1]);
    const unsigned int red=ClampMovieComponent(color.components[2]+dither[2]);
    const unsigned int alpha=color.components[3];
    return static_cast<unsigned short>(rgb565
        ? ((green & MOVIE_SIX_BIT_COMPONENT_MASK)<<3) | ((red & MOVIE_FIVE_BIT_COMPONENT_MASK)<<8) | (blue>>3)
        : ((green & MOVIE_FIVE_BIT_COMPONENT_MASK)<<2) | ((red & MOVIE_FIVE_BIT_COMPONENT_MASK)<<7) | (blue>>3) | ((alpha & 1u)<<15));
}
void WriteMovieColor(unsigned char* destination,const MovieColor& color,bool rgb565,bool alternateRow,bool secondPixel) {
    const unsigned short packed=PackMovieColor(color,rgb565,alternateRow,secondPixel);
    std::memcpy(destination,&packed,sizeof(packed));
}
void WriteHorizontalMovieRow(const MovieColor* pixels,unsigned char* destination,int width,bool rgb565) {
    MovieColor previous=HalfMovieColor(pixels[0]);
    for (int x=0;x<width;++x) {
        const MovieColor half=HalfMovieColor(pixels[x]);
        WriteMovieColor(destination+x*4,AddMovieColors(previous,half),rgb565,false,false);
        WriteMovieColor(destination+x*4+2,pixels[x],rgb565,false,true);
        previous=half;
    }
}
void WriteVerticalMovieRow(const MovieColor* previous,const MovieColor* current,unsigned char* destination,int width,bool rgb565) {
    MovieColor left=AddMovieColors(HalfMovieColor(previous[0]),HalfMovieColor(current[0]));
    for (int x=0;x<width;++x) {
        const MovieColor vertical=AddMovieColors(HalfMovieColor(previous[x]),HalfMovieColor(current[x]));
        const MovieColor half=HalfMovieColor(vertical);
        WriteMovieColor(destination+x*4,AddMovieColors(left,half),rgb565,true,false);
        WriteMovieColor(destination+x*4+2,vertical,rgb565,true,true);
        left=half;
    }
}
int RoundMovieCoefficient(float value) {
    return value>0.0f ? static_cast<int>(static_cast<double>(value)+0.5)
         : value<0.0f ? static_cast<int>(static_cast<double>(value)-0.5) : 0;
}
}

void RealShape::GraphObject::SetAllocator(EA::Allocator::IAllocator* allocator) { shapeAllocator=allocator; }
EA::Allocator::IAllocator* RealShape::GraphObject::GetAllocator() { return shapeAllocator; }
int RealShape::ShapeElement::GetElementType() const {
    const unsigned int type=static_cast<unsigned int>(GetType());
    switch (type) {
    case 129:return 1;
    case 124:return 16;
    case 111:return 32;
    case 105:return 128;
    case 41:case 42:case 45:case 47:case 50:return 4;
    default:return shapeTextureFormats[type & 255] ? 2 : 0;
    }
}
RealShape::ShapeElement* RealShape::Shape::GetElement(int type) const {
    ShapeElement* element=reinterpret_cast<ShapeElement*>(const_cast<Shape*>(this));
    while (element) {
        if (element->GetElementType()==type) return element;
        element=element->GetNext();
    }
    return 0;
}
RealShape::TextureElement* RealShape::Shape::GetTexture() const {
    return static_cast<TextureElement*>(GetElement(2));
}
void RealShape::ShapeElement::Destroy(ShapeElement* element) {
    ShapeElement* next=element->GetNext();
    if (next) Destroy(next);
    if (element->GetOwnedDataFlag()) GraphObject::GetAllocator()->Free(element->GetData(),0);
    if (element->GetOwnedFlag()) GraphObject::GetAllocator()->Free(element,0);
}
void FreeMovieShape(RealShape::Shape* shape) {
    RealShape::ShapeElement::Destroy(reinterpret_cast<RealShape::ShapeElement*>(shape));
}
namespace RealShape {
struct MovieShapeBuilder
{
    static Shape* Create(int width,int height,TexelType format,bool externalPixels,int memoryFlags)
    {
        const unsigned int textureAlignment = 128;
        const unsigned int userBytes = 64;
        const bool includeUserData = format == XSH_ARGB_8888;
        const unsigned int bits = shapeTextureFormats[format];
        const unsigned int rowBytes = (static_cast<unsigned int>(width)*bits+7u)>>3;
        const unsigned int pixels = externalPixels ? 0u : rowBytes*static_cast<unsigned int>(height);
        const unsigned int textureBytes = sizeof(TextureElement) + pixels;
        const unsigned int next = includeUserData ? (textureBytes+15u)&~15u : 0u;
        const unsigned int bytes = includeUserData ? next+sizeof(ShapeElement)+userBytes : textureBytes;

        EA::TagValuePair description={},alignment={},offset={},flags={},file={},line={};
        description.mTag = 1;
        description.mValue.mPointer = "Created Shape";
        alignment.mTag = 2;
        alignment.mValue.mInt = textureAlignment;
        alignment.mNext = &description;
        offset.mTag = 3;
        offset.mValue.mInt = sizeof(TextureElement);
        offset.mNext = &alignment;
        flags.mTag = 4;
        flags.mValue.mInt = memoryFlags;
        flags.mNext = &offset;
        file.mTag = 5;
        file.mValue.mPointer = "D:\\env\\egami\\realgraph\\6\\source\\shape\\cmn\\shpcreate.cpp";
        file.mNext = &flags;
        line.mTag = 6;
        line.mValue.mInt = 722;
        line.mNext = &file;

        unsigned char* allocation = static_cast<unsigned char*>(GraphObject::GetAllocator()->Alloc(bytes,line));
        TextureElement* texture = ::new (allocation) TextureElement();
        texture->mElementInfo.mType = format;
        texture->mElementInfo.mFlags = 1u | 4u;
        texture->mWidth = static_cast<unsigned short>(width);
        texture->mHeight = static_cast<unsigned short>(height);
        texture->mNextOffset = static_cast<int>(next);
        texture->SetData(texture+1,static_cast<int>(pixels));

        if (!includeUserData) return reinterpret_cast<Shape*>(texture);
        ShapeElement* eagl = ::new (allocation+next) ShapeElement();
        eagl->mElementInfo.mType = SHP_EAGL;
        eagl->mElementInfo.mFlags = 1;
        eagl->SetData(eagl+1,userBytes);
        C99Format::Print(static_cast<char*>(eagl->GetData()),userBytes,"EAGL%u",userBytes);
        return reinterpret_cast<Shape*>(texture);
    }
};
}

RealShape::Shape* MovieRuntime::CreateMovieShape(int width,int height)
{
    return RealShape::MovieShapeBuilder::Create(width,height,RealShape::XSH_ARGB_8888,false,1024);
}

RealShape::Shape* MovieRuntime::CreateYuvMovieShape(int width,int height,bool externalPixels)
{
    return RealShape::MovieShapeBuilder::Create(width,height,RealShape::SSH_YV12,externalPixels,
                                               RCMP::rcmp_sys.m_DefaultMemDir);
}

void MovieRuntime::InitializeYuvTables() {
    for (int value=0;value<256;++value) {
        lumaContributions[value][0]=lumaContributions[value][1]=lumaContributions[value][2]=static_cast<short>(value);
        lumaContributions[value][3]=255;
        const float centered=static_cast<float>(value-128);
        volatile float blue=centered*1.772f;
        volatile float firstGreen=centered*-0.3441f;
        volatile float secondGreen=centered*-0.7141f;
        volatile float red=centered*1.402f;
        firstChromaContributions[value][0]=static_cast<short>(RoundMovieCoefficient(blue));
        firstChromaContributions[value][1]=static_cast<short>(RoundMovieCoefficient(firstGreen));
        firstChromaContributions[value][2]=firstChromaContributions[value][3]=0;
        secondChromaContributions[value][0]=0;
        secondChromaContributions[value][1]=static_cast<short>(RoundMovieCoefficient(secondGreen));
        secondChromaContributions[value][2]=static_cast<short>(RoundMovieCoefficient(red));
        secondChromaContributions[value][3]=0;
    }
    colorTableOrder=0;
}
int MovieRuntime::ConvertYuv420(const unsigned char* luma,const unsigned char* firstChroma,
    const unsigned char* secondChroma,int inputStride,int width,int height,
    unsigned char* destination,int outputStride,unsigned int format) {
    if (format>7) return 1;
    if (inputStride & 1) return 2;
    const std::uintptr_t alignment=reinterpret_cast<std::uintptr_t>(destination);
    if (format==1) {
        if (outputStride & 7) return 3;
        if (alignment & 7) {
            if (alignment & 3) return 4;
            destination+=4;
            --width;
        }
    } else {
        if (outputStride & 3) return 3;
        if (alignment & 3) {
            if (alignment & 1) return 4;
            destination+=2;
            --width;
        }
    }
    width &= ~1;
    if (format==7 && width>1024) return 5;
    if (width<2 || height<1) return 0;
    if (format) SetMovieColorTableOrder(format==1 ? 0 : 1);
    const bool rgb565=(format & 1)!=0;
    if (format>=6) {
        ConvertMovieColorRow(luma,firstChroma,secondChroma,scaledRows[0],width);
        int previous=0,current=1;
        for (int row=0;row<height;++row) {
            ConvertMovieColorRow(luma,firstChroma,secondChroma,scaledRows[current],width);
            WriteHorizontalMovieRow(scaledRows[previous],destination,width,rgb565);
            destination+=outputStride;
            WriteVerticalMovieRow(scaledRows[previous],scaledRows[current],destination,width,rgb565);
            destination+=outputStride;
            luma+=inputStride;
            if (row & 1) { firstChroma+=inputStride/2; secondChroma+=inputStride/2; }
            std::swap(previous,current);
        }
        return 0;
    }
    for (int row=0;row<height;++row) {
        for (int x=0;x<width;x+=2) {
            if (!format) {
                destination[x*2]=luma[x]; destination[x*2+1]=firstChroma[x/2];
                destination[x*2+2]=luma[x+1]; destination[x*2+3]=secondChroma[x/2];
            } else {
                const MovieColor first=ReadYuvColor(luma[x],firstChroma[x/2],secondChroma[x/2]);
                const MovieColor second=ReadYuvColor(luma[x+1],firstChroma[x/2],secondChroma[x/2]);
                if (format==1) {
                    std::memcpy(destination+x*4,&first,4); std::memcpy(destination+x*4+4,&second,4);
                } else if (format<4) {
                    WriteMovieColor(destination+x*2,first,rgb565,(row & 1)!=0,false);
                    WriteMovieColor(destination+x*2+2,second,rgb565,(row & 1)!=0,true);
                } else {
                    WriteMovieColor(destination+x*4,first,rgb565,(row & 1)!=0,false);
                    WriteMovieColor(destination+x*4+2,first,rgb565,(row & 1)!=0,true);
                    WriteMovieColor(destination+x*4+4,second,rgb565,(row & 1)!=0,false);
                    WriteMovieColor(destination+x*4+6,second,rgb565,(row & 1)!=0,true);
                }
            }
        }
        luma+=inputStride;
        if (row & 1) { firstChroma+=inputStride/2; secondChroma+=inputStride/2; }
        destination+=outputStride;
    }
    return 0;
}

RCMP::AV_PLAYER* MovieRuntime::CreatePlayer(const char* name,int bytes,int loadMode,int soundMode)
{
    void* memory=RCMP::rcmp_sys.AllocMemFunc("",sizeof(RCMP::AV_PLAYER),0,0,RCMP::rcmp_sys.m_DefaultMemDir);
    if(!memory) return 0;
    try { return ::new (memory) RCMP::AV_PLAYER(name,bytes,static_cast<RCMP::AV_PLAYER::LOAD_ENUM>(loadMode),static_cast<RCMP::AV_PLAYER::SOUND_ENUM>(soundMode)); }
    catch(...) { RCMP::rcmp_sys.FreeMemFunc(memory);throw; }
}
