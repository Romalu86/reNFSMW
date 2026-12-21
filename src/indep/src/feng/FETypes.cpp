#include "FETypes.h"

FEColor::FEColor(unsigned int color)
{
    a = color >> 24;
    r = (color >> 16) & 255;
    g = (color >> 8) & 255;
    b = color & 255;
}

FEColor::operator unsigned int() const
{
    unsigned int red = r < 0 ? 0 : r > 255 ? 255 : static_cast<unsigned char>(r);
    unsigned int green = g < 0 ? 0 : g > 255 ? 255 : static_cast<unsigned char>(g);
    unsigned int blue = b < 0 ? 0 : b > 255 ? 255 : static_cast<unsigned char>(b);
    unsigned int alpha = a < 0 ? 0 : a > 255 ? 255 : static_cast<unsigned char>(a);
    return (((((alpha << 8) | red) << 8) | green) << 8) | blue;
}

FEColor& FEColor::operator=(const FEColor& color)
{
    a = color.a;
    r = color.r;
    g = color.g;
    b = color.b;
    return *this;
}

FEColor FEColor::operator+(const FEColor& color) const
{
    FEColor result;
    result.r = r + color.r;
    result.g = g + color.g;
    result.b = b + color.b;
    result.a = a + color.a;
    return result;
}


FEColor FEColor::operator-(const FEColor& color) const
{
    FEColor result;
    result.r = r - color.r;
    result.g = g - color.g;
    result.b = b - color.b;
    result.a = a - color.a;
    return result;
}

FEColor& FEColor::operator-=(const FEColor& color)
{
    r -= color.r;
    g -= color.g;
    b -= color.b;
    a -= color.a;
    return *this;
}

FEColor FEColor::Modulate(const FEColor& color) const
{
    FEColor result;
    int red = r < 0 ? 0 : r > 255 ? 255 : r;
    int other_red = color.r < 0 ? 0 : color.r > 255 ? 255 : color.r;
    result.r = static_cast<int>(static_cast<long long>((other_red * 0.0039215688593685626983642578125f) *
        (red * 0.0039215688593685626983642578125f) * 255.0f));
    int green = g < 0 ? 0 : g > 255 ? 255 : g;
    int other_green = color.g < 0 ? 0 : color.g > 255 ? 255 : color.g;
    result.g = static_cast<int>(static_cast<long long>((other_green * 0.0039215688593685626983642578125f) *
        (green * 0.0039215688593685626983642578125f) * 255.0f));
    int blue = b < 0 ? 0 : b > 255 ? 255 : b;
    int other_blue = color.b < 0 ? 0 : color.b > 255 ? 255 : color.b;
    result.b = static_cast<int>(static_cast<long long>((other_blue * 0.0039215688593685626983642578125f) *
        (blue * 0.0039215688593685626983642578125f) * 255.0f));
    int alpha = a < 0 ? 0 : a > 255 ? 255 : a;
    int other_alpha = color.a < 0 ? 0 : color.a > 255 ? 255 : color.a;
    result.a = static_cast<int>(static_cast<long long>((other_alpha * 0.0039215688593685626983642578125f) *
        (alpha * 0.0039215688593685626983642578125f) * 255.0f));
    return result;
}
