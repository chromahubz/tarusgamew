#pragma once

#include "../utils/Math.h"
#include <DirectXMath.h>

namespace OsmosEngine {

class Camera {
public:
    Camera(float width, float height);

    void SetPosition(const Vector2& position);
    void Move(const Vector2& delta);

    void SetZoom(float zoom);
    void Zoom(float delta);

    void SetViewportSize(float width, float height);

    // Get matrices
    DirectX::XMMATRIX GetViewMatrix() const;
    DirectX::XMMATRIX GetProjectionMatrix() const;
    DirectX::XMMATRIX GetViewProjectionMatrix() const;

    // Screen/world conversion
    Vector2 ScreenToWorld(const Vector2& screenPos) const;
    Vector2 WorldToScreen(const Vector2& worldPos) const;

    // Getters
    const Vector2& GetPosition() const { return m_Position; }
    float GetZoom() const { return m_Zoom; }
    float GetWidth() const { return m_Width; }
    float GetHeight() const { return m_Height; }

    // Get visible bounds in world space
    void GetBounds(float& left, float& right, float& bottom, float& top) const;

private:
    void UpdateMatrices();

    Vector2 m_Position;
    float m_Zoom;

    float m_Width;
    float m_Height;

    DirectX::XMMATRIX m_ViewMatrix;
    DirectX::XMMATRIX m_ProjectionMatrix;
    DirectX::XMMATRIX m_ViewProjectionMatrix;

    bool m_MatricesDirty;
};

} // namespace OsmosEngine
