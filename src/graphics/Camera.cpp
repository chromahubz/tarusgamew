#include "Camera.h"

using namespace DirectX;

namespace OsmosEngine {

Camera::Camera(float width, float height)
    : m_Position(0, 0)
    , m_Zoom(1.0f)
    , m_Width(width)
    , m_Height(height)
    , m_MatricesDirty(true)
{
    UpdateMatrices();
}

void Camera::SetPosition(const Vector2& position) {
    m_Position = position;
    m_MatricesDirty = true;
}

void Camera::Move(const Vector2& delta) {
    m_Position += delta;
    m_MatricesDirty = true;
}

void Camera::SetZoom(float zoom) {
    m_Zoom = std::max(0.1f, std::min(10.0f, zoom)); // Clamp zoom
    m_MatricesDirty = true;
}

void Camera::Zoom(float delta) {
    SetZoom(m_Zoom + delta);
}

void Camera::SetViewportSize(float width, float height) {
    m_Width = width;
    m_Height = height;
    m_MatricesDirty = true;
}

void Camera::UpdateMatrices() {
    if (!m_MatricesDirty) return;

    // Create orthographic projection matrix
    // In world units (not pixels)
    float halfWidth = (m_Width / 2.0f) / m_Zoom;
    float halfHeight = (m_Height / 2.0f) / m_Zoom;

    m_ProjectionMatrix = XMMatrixOrthographicOffCenterLH(
        -halfWidth, halfWidth,   // left, right
        -halfHeight, halfHeight,  // bottom, top
        -1.0f, 1.0f              // near, far
    );

    // Create view matrix (camera transform)
    XMVECTOR eye = XMVectorSet(m_Position.x, m_Position.y, 0.0f, 1.0f);
    XMVECTOR at = XMVectorSet(m_Position.x, m_Position.y, -1.0f, 1.0f);
    XMVECTOR up = XMVectorSet(0.0f, 1.0f, 0.0f, 0.0f);

    m_ViewMatrix = XMMatrixLookAtLH(eye, at, up);

    // Combined view-projection matrix
    m_ViewProjectionMatrix = XMMatrixMultiply(m_ViewMatrix, m_ProjectionMatrix);

    m_MatricesDirty = false;
}

XMMATRIX Camera::GetViewMatrix() const {
    const_cast<Camera*>(this)->UpdateMatrices();
    return m_ViewMatrix;
}

XMMATRIX Camera::GetProjectionMatrix() const {
    const_cast<Camera*>(this)->UpdateMatrices();
    return m_ProjectionMatrix;
}

XMMATRIX Camera::GetViewProjectionMatrix() const {
    const_cast<Camera*>(this)->UpdateMatrices();
    return m_ViewProjectionMatrix;
}

Vector2 Camera::ScreenToWorld(const Vector2& screenPos) const {
    // Convert from screen coordinates to world coordinates
    float halfWidth = (m_Width / 2.0f) / m_Zoom;
    float halfHeight = (m_Height / 2.0f) / m_Zoom;

    float x = ((screenPos.x / m_Width) * 2.0f - 1.0f) * halfWidth + m_Position.x;
    float y = (1.0f - (screenPos.y / m_Height) * 2.0f) * halfHeight + m_Position.y;

    return Vector2(x, y);
}

Vector2 Camera::WorldToScreen(const Vector2& worldPos) const {
    // Convert from world coordinates to screen coordinates
    float halfWidth = (m_Width / 2.0f) / m_Zoom;
    float halfHeight = (m_Height / 2.0f) / m_Zoom;

    float x = ((worldPos.x - m_Position.x) / halfWidth * 0.5f + 0.5f) * m_Width;
    float y = (1.0f - (worldPos.y - m_Position.y) / halfHeight * 0.5f - 0.5f) * m_Height;

    return Vector2(x, y);
}

void Camera::GetBounds(float& left, float& right, float& bottom, float& top) const {
    float halfWidth = (m_Width / 2.0f) / m_Zoom;
    float halfHeight = (m_Height / 2.0f) / m_Zoom;

    left = m_Position.x - halfWidth;
    right = m_Position.x + halfWidth;
    bottom = m_Position.y - halfHeight;
    top = m_Position.y + halfHeight;
}

} // namespace OsmosEngine
