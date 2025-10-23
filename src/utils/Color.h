#pragma once

#include <cstdint>
#include <algorithm>

namespace OsmosEngine {

// Color class with float components (0.0 - 1.0 range for HDR support)
struct Color {
    float r, g, b, a;

    Color() : r(0.0f), g(0.0f), b(0.0f), a(1.0f) {}
    Color(float r, float g, float b, float a = 1.0f) : r(r), g(g), b(b), a(a) {}

    // Create from 0-255 byte values
    static Color FromBytes(uint8_t r, uint8_t g, uint8_t b, uint8_t a = 255) {
        return Color(r / 255.0f, g / 255.0f, b / 255.0f, a / 255.0f);
    }

    // Create from hex color (e.g., 0xFF5733)
    static Color FromHex(uint32_t hex) {
        uint8_t r = (hex >> 16) & 0xFF;
        uint8_t g = (hex >> 8) & 0xFF;
        uint8_t b = hex & 0xFF;
        return FromBytes(r, g, b);
    }

    // Operators
    Color operator*(float scalar) const {
        return Color(r * scalar, g * scalar, b * scalar, a * scalar);
    }

    Color operator+(const Color& other) const {
        return Color(r + other.r, g + other.g, b + other.b, a + other.a);
    }

    Color operator*(const Color& other) const {
        return Color(r * other.r, g * other.g, b * other.b, a * other.a);
    }

    // Linear interpolation
    static Color Lerp(const Color& a, const Color& b, float t) {
        return Color(
            a.r + (b.r - a.r) * t,
            a.g + (b.g - a.g) * t,
            a.b + (b.b - a.b) * t,
            a.a + (b.a - a.a) * t
        );
    }

    // Calculate luminance (perceptual brightness)
    float Luminance() const {
        return 0.2126f * r + 0.7152f * g + 0.0722f * b;
    }

    // Clamp to 0-1 range (for LDR output)
    Color Clamped() const {
        return Color(
            std::max(0.0f, std::min(1.0f, r)),
            std::max(0.0f, std::min(1.0f, g)),
            std::max(0.0f, std::min(1.0f, b)),
            std::max(0.0f, std::min(1.0f, a))
        );
    }

    // Predefined colors (Osmos-style palette)
    static Color White() { return Color(1.0f, 1.0f, 1.0f); }
    static Color Black() { return Color(0.0f, 0.0f, 0.0f); }
    static Color Transparent() { return Color(0.0f, 0.0f, 0.0f, 0.0f); }

    // Osmos-inspired colors (cyan/blue theme)
    static Color PlayerCyan() { return Color(0.3f, 0.8f, 1.0f); }
    static Color EnemyRed() { return Color(1.0f, 0.3f, 0.3f); }
    static Color NeutralGreen() { return Color(0.4f, 1.0f, 0.5f); }
    static Color AttractorBlue() { return Color(0.2f, 0.4f, 1.0f); }
    static Color RepulsorYellow() { return Color(1.0f, 0.9f, 0.3f); }
    static Color AmbientPurple() { return Color(0.6f, 0.3f, 0.8f); }
};

} // namespace OsmosEngine
