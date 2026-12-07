#include "vec.hpp"
#include <cmath>

Vec2::Vec2(float x_val, float y_val) : x(x_val), y(y_val) {}

Vec2::Vec2(const raylib::Vector2& v) : x(v.x), y(v.y) {}

Vec2::operator raylib::Vector2() const {

    return raylib::Vector2(x,y);

}

Vec2 Vec2::operator+(const Vec2& rhs) const { 
    
    return { x + rhs.x, y + rhs.y };
}

Vec2 Vec2::operator-(const Vec2& rhs) const {
    
    return { x - rhs.x, y - rhs.y }; 

}

Vec2 Vec2::operator-() const { 

    return { -x, -y }; 

}
Vec2 Vec2::operator*(float s) const {

    return { x * s, y * s }; 
    
}

Vec2 Vec2::operator/(float s) const {
    
    return (s != 0.0f) ? Vec2{ x / s, y / s } : Vec2{ 0.0f, 0.0f }; 

}

Vec2& Vec2::operator+=(const Vec2& rhs) { 
    
    x += rhs.x; y += rhs.y; return *this; 

}

Vec2& Vec2::operator-=(const Vec2& rhs) { 
    
    x -= rhs.x; y -= rhs.y; return *this; 

}

Vec2& Vec2::operator*=(float s) {
    
    x *= s; y *= s; return *this; 

}

bool Vec2::operator==(const Vec2& rhs) const { 
    
    return x == rhs.x && y == rhs.y; 

}

float Vec2::Dot(const Vec2& rhs) const {
    
    return x * rhs.x + y * rhs.y;

}

float Vec2::Cross(const Vec2& rhs) const {
    
    return x * rhs.y - y * rhs.x; 

}

float Vec2::LenSq() const {
    
    return x * x + y * y; 

}
float Vec2::Len() const {
    
    return std::sqrt(LenSq()); 

}

Vec2 Vec2::Norm() const {

    float l = Len();
    return (l > 0.00001f) ? (*this / l) : Vec2{ 0.0f, 0.0f };
}

Vec2 Vec2::Rotate(float rad) const {

    float c = std::cos(rad);
    float s = std::sin(rad);

    return { x * c - y * s, x * s + y * c };
}