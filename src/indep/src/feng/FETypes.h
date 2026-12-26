#pragma once
#include <new>

class FEColor
{
public:
    int b;
    int g;
    int r;
    int a;

    FEColor() {}
    FEColor(unsigned int Col);
    operator unsigned int() const;
    FEColor& operator=(const FEColor& color);
    bool operator==(const FEColor& color);
    FEColor operator+(const FEColor& color) const;
    FEColor& operator+=(const FEColor& color);
    FEColor operator-(const FEColor& color) const;
    FEColor& operator-=(const FEColor& color);
    FEColor Modulate(const FEColor& color) const;
};

class FEPoint
{
public:
    float h, v;
    FEPoint() : h(0.0f), v(0.0f) {}
    FEPoint(float value) : h(value), v(value) {}
    FEPoint(float x, float y);
    FEPoint& operator=(const FEPoint& point) { h = point.h; v = point.v; return *this; }
    FEPoint& operator-=(const FEPoint& fePoint);
    FEPoint& operator+=(const FEPoint& fePoint);
};

class FERect
{
public:
    float left, top, right, bottom;
    FERect();
    FERect(float component);
    FERect(float l, float t, float r, float b)
        : left(l),top(t),right(r),bottom(b) {}
    FERect& operator=(const FERect& rect) { left = rect.left; top = rect.top; right = rect.right; bottom = rect.bottom; return *this; }
    FERect operator+(const FEPoint& fePoint) const;
    FERect& operator+=(const FEPoint& fePoint);
    FERect operator-(const FEPoint& fePoint) const;
    FERect& operator-=(const FEPoint& fePoint);
    FERect operator*(const FEPoint& fePoint) const;
    FERect& operator*=(const FEPoint& fePoint);
    void operator()(float leftEdge, float topEdge, float rightEdge, float bottomEdge);
};

inline FEColor& FEColor::operator+=(const FEColor& color)
{
    r += color.r;
    g += color.g;
    b += color.b;
    a += color.a;
    return *this;
}
