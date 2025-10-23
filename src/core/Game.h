#pragma once

#include <memory>
#include "Window.h"
#include "Time.h"
#include "../graphics/Renderer.h"
#include "../graphics/Camera.h"
#include "../graphics/Shader.h"
#include "../graphics/RenderTarget.h"
#include "../graphics/PostProcessing.h"
#include "../physics/PhysicsWorld.h"

namespace OsmosEngine {

class Game {
public:
    Game();
    ~Game();

    bool Initialize();
    void Run();
    void Shutdown();

private:
    void Update(float deltaTime);
    void Render();
    void RenderMote(const Mote* mote);

    void HandleInput();
    void HandleMouseInput();
    void SpawnInitialMotes();

    // Core systems
    std::unique_ptr<Window> m_Window;
    std::unique_ptr<Renderer> m_Renderer;
    std::unique_ptr<Camera> m_Camera;
    std::unique_ptr<Time> m_Time;
    std::unique_ptr<PhysicsWorld> m_PhysicsWorld;

    // Rendering resources
    std::unique_ptr<Shader> m_MoteShader;
    std::unique_ptr<RenderTarget> m_SceneRT;  // HDR scene buffer
    std::unique_ptr<PostProcessing> m_PostProcessing;

    // Simple test data
    struct Vertex {
        float position[3];
        float texCoord[2];
        float color[4];
    };

    ComPtr<ID3D11Buffer> m_QuadVertexBuffer;
    ComPtr<ID3D11Buffer> m_QuadIndexBuffer;

    struct TransformData {
        DirectX::XMMATRIX viewProjection;
        float worldPosition[2];
        float radius;
        float padding;
    };

    struct ColorData {
        float color[4];  // RGBA
    };

    std::unique_ptr<ConstantBuffer<TransformData>> m_TransformBuffer;
    std::unique_ptr<ConstantBuffer<ColorData>> m_ColorBuffer;

    // Input state
    Vector2 m_MouseWorldPos;
    bool m_MouseButtonDown;

    bool m_Running;
};

} // namespace OsmosEngine
