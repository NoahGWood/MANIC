#include <imgui.h>
#include <misc/cpp/imgui_stdlib.h>

inline ImVec2& operator+=(ImVec2& lhs, const ImVec2& other) {
    lhs.x += other.x;
    lhs.y += other.y;
    return lhs;
}

inline ImVec2& operator-=(ImVec2& lhs, const ImVec2& rhs)
{
    lhs.x -= rhs.x;
    lhs.y -= rhs.y;
    return lhs;
}

inline ImVec2 operator+(ImVec2 lhs, const ImVec2& rhs)
{
    lhs += rhs;
    return lhs;
}

inline ImVec2 operator-(ImVec2 lhs, const ImVec2& rhs)
{
    lhs -= rhs;
    return lhs;
}

inline ImVec2& operator*=(ImVec2& lhs, float s)
{
    lhs.x *= s;
    lhs.y *= s;
    return lhs;
}

inline ImVec2 operator*(ImVec2 lhs, float s)
{
    lhs *= s;
    return lhs;
}

inline ImVec2 operator*(float s, ImVec2 rhs) // allow scalar * vector
{
    rhs *= s;
    return rhs;
}

inline ImVec2 operator/(ImVec2 lhs, const ImVec2& rhs){
    lhs.x = lhs.x / rhs.x;
    lhs.y = lhs.y / rhs.y;
    return lhs;
}


inline ImVec2 operator/(ImVec2 lhs, float s){
    lhs.x = lhs.x / s;
    lhs.y = lhs.y / s;
    return lhs;
}