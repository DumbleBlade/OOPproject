#pragma once
#include <raylib-cpp.hpp>

class Vec2 {

public:

    float x = 0.0f;
    float y = 0.0f;

    Vec2() = default;
    Vec2(float x_val, float y_val);
    Vec2(const raylib::Vector2& v);

    operator raylib::Vector2() const;

    Vec2 operator+(const Vec2& rhs) const;
    Vec2 operator-(const Vec2& rhs) const;
    Vec2 operator-() const;
    Vec2 operator*(float s) const;
    Vec2 operator/(float s) const;

    Vec2& operator+=(const Vec2& rhs);
    Vec2& operator-=(const Vec2& rhs);
    Vec2& operator*=(float s);
    bool operator==(const Vec2& rhs) const;

    float Dot(const Vec2& rhs) const;
    float Cross(const Vec2& rhs) const;
    float LenSq() const;
    float Len() const;

    Vec2 Norm() const;
    Vec2 Rotate(float rad) const;

};

inline Vec2 operator*(float s, const Vec2& v) { 
    
    return { v.x * s, v.y * s }; 

}

inline Vec2 Cross(float s, const Vec2& v) {
    
    return { -s * v.y, s * v.x }; 

}