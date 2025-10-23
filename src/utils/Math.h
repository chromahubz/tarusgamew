#pragma once

#include <cmath>
#include <algorithm>

namespace OsmosEngine {

// Constants
constexpr float PI = 3.14159265358979323846f;
constexpr float TWO_PI = 2.0f * PI;
constexpr float EPSILON = 1e-6f;

// Vector2 class for 2D math
struct Vector2 {
    float x, y;

    Vector2() : x(0.0f), y(0.0f) {}
    Vector2(float x, float y) : x(x), y(y) {}

    // Vector operations
    Vector2 operator+(const Vector2& other) const {
        return Vector2(x + other.x, y + other.y);
    }

    Vector2 operator-(const Vector2& other) const {
        return Vector2(x - other.x, y - other.y);
    }

    Vector2 operator*(float scalar) const {
        return Vector2(x * scalar, y * scalar);
    }

    Vector2 operator/(float scalar) const {
        return Vector2(x / scalar, y / scalar);
    }

    Vector2& operator+=(const Vector2& other) {
        x += other.x;
        y += other.y;
        return *this;
    }

    Vector2& operator-=(const Vector2& other) {
        x -= other.x;
        y -= other.y;
        return *this;
    }

    Vector2& operator*=(float scalar) {
        x *= scalar;
        y *= scalar;
        return *this;
    }

    Vector2& operator/=(float scalar) {
        x /= scalar;
        y /= scalar;
        return *this;
    }

    // Utility functions
    float Length() const {
        return std::sqrt(x * x + y * y);
    }

    float LengthSquared() const {
        return x * x + y * y;
    }

    Vector2 Normalized() const {
        float len = Length();
        if (len < EPSILON) return Vector2(0, 0);
        return Vector2(x / len, y / len);
    }

    void Normalize() {
        float len = Length();
        if (len > EPSILON) {
            x /= len;
            y /= len;
        }
    }

    float Dot(const Vector2& other) const {
        return x * other.x + y * other.y;
    }

    // Angle in radians
    float Angle() const {
        return std::atan2(y, x);
    }

    static float Distance(const Vector2& a, const Vector2& b) {
        return (b - a).Length();
    }

    static float DistanceSquared(const Vector2& a, const Vector2& b) {
        return (b - a).LengthSquared();
    }

    static Vector2 Zero() { return Vector2(0, 0); }
};

// Helper functions
inline float Lerp(float a, float b, float t) {
    return a + (b - a) * t;
}

inline float Clamp(float value, float min, float max) {
    return std::max(min, std::min(max, value));
}

inline float SmoothStep(float edge0, float edge1, float x) {
    float t = Clamp((x - edge0) / (edge1 - edge0), 0.0f, 1.0f);
    return t * t * (3.0f - 2.0f * t);
}

// Convert degrees to radians
inline float ToRadians(float degrees) {
    return degrees * PI / 180.0f;
}

// Convert radians to degrees
inline float ToDegrees(float radians) {
    return radians * 180.0f / PI;
}

} // namespace OsmosEngine
