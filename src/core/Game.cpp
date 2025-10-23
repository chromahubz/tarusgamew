#include "Game.h"
#include <iostream>
#include <sstream>
#include <ctime>

namespace OsmosEngine {

Game::Game()
    : m_Running(false)
    , m_MouseWorldPos(0, 0)
    , m_MouseButtonDown(false)
{
}

Game::~Game() {
    Shutdown();
}

bool Game::Initialize() {
    std::cout << "=== TARUS - Initializing ===" << std::endl;

    // Create window
    WindowConfig windowConfig;
    windowConfig.title = "TARUS - Initialization";
    windowConfig.width = 1280;
    windowConfig.height = 720;
    windowConfig.vsync = true;

    m_Window = std::make_unique<Window>(windowConfig);
    if (!m_Window->Initialize()) {
        std::cerr << "Failed to initialize window" << std::endl;
        return false;
    }

    // Create renderer
    RendererConfig rendererConfig;
    rendererConfig.vsync = true;
    rendererConfig.hdr = true;

    m_Renderer = std::make_unique<Renderer>(m_Window.get(), rendererConfig);
    if (!m_Renderer->Initialize()) {
        std::cerr << "Failed to initialize renderer" << std::endl;
        return false;
    }

    // Create camera
    m_Camera = std::make_unique<Camera>(
        static_cast<float>(m_Window->GetWidth()),
        static_cast<float>(m_Window->GetHeight())
    );

    // Create time system
    m_Time = std::make_unique<Time>();

    // Create physics world
    m_PhysicsWorld = std::make_unique<PhysicsWorld>();
    m_PhysicsWorld->SetBounds(-2000, 2000, -2000, 2000);

    // Load shaders
    std::cout << "Loading shaders..." << std::endl;
    m_MoteShader = std::make_unique<Shader>(m_Renderer.get());

    // For now, use embedded shader source (in production, load from file)
    std::string vertexShaderSource = R"(
        cbuffer TransformBuffer : register(b0)
        {
            matrix viewProjection;
            float2 worldPosition;
            float radius;
            float padding;
        };

        struct VS_INPUT
        {
            float3 position : POSITION;
            float2 texCoord : TEXCOORD0;
            float4 color : COLOR;
        };

        struct PS_INPUT
        {
            float4 position : SV_POSITION;
            float2 texCoord : TEXCOORD0;
            float4 color : COLOR;
        };

        PS_INPUT VSMain(VS_INPUT input)
        {
            PS_INPUT output;
            float3 worldPos = input.position * float3(radius, radius, 1.0);
            worldPos.xy += worldPosition;
            output.position = mul(float4(worldPos, 1.0), viewProjection);
            output.texCoord = input.texCoord;
            output.color = input.color;
            return output;
        }
    )";

    std::string pixelShaderSource = R"(
        struct PS_INPUT
        {
            float4 position : SV_POSITION;
            float2 texCoord : TEXCOORD0;
            float4 color : COLOR;
        };

        float4 PSMain(PS_INPUT input) : SV_TARGET
        {
            float2 centered = input.texCoord * 2.0 - 1.0;
            float dist = length(centered);
            float alpha = 1.0 - smoothstep(0.0, 1.0, dist);
            alpha = pow(alpha, 1.5);
            float coreBrightness = 1.0 + 0.8 * (1.0 - dist * dist);
            float3 finalColor = input.color.rgb * coreBrightness;
            return float4(finalColor, alpha * input.color.a);
        }
    )";

    if (!m_MoteShader->LoadFromSource(vertexShaderSource, pixelShaderSource)) {
        std::cerr << "Failed to load shaders" << std::endl;
        return false;
    }

    // Create quad vertex buffer (for rendering a mote)
    Vertex quadVertices[] = {
        // Position              TexCoord    Color (will be overridden)
        { {-1.0f,  1.0f, 0.0f}, {0.0f, 0.0f}, {1.0f, 1.0f, 1.0f, 1.0f} },  // Top-left
        { { 1.0f,  1.0f, 0.0f}, {1.0f, 0.0f}, {1.0f, 1.0f, 1.0f, 1.0f} },  // Top-right
        { { 1.0f, -1.0f, 0.0f}, {1.0f, 1.0f}, {1.0f, 1.0f, 1.0f, 1.0f} },  // Bottom-right
        { {-1.0f, -1.0f, 0.0f}, {0.0f, 1.0f}, {1.0f, 1.0f, 1.0f, 1.0f} }   // Bottom-left
    };

    D3D11_BUFFER_DESC vbDesc = {};
    vbDesc.ByteWidth = sizeof(quadVertices);
    vbDesc.Usage = D3D11_USAGE_DEFAULT;
    vbDesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;

    D3D11_SUBRESOURCE_DATA vbData = {};
    vbData.pSysMem = quadVertices;

    HRESULT hr = m_Renderer->GetDevice()->CreateBuffer(&vbDesc, &vbData, &m_QuadVertexBuffer);
    if (FAILED(hr)) {
        std::cerr << "Failed to create vertex buffer" << std::endl;
        return false;
    }

    // Create index buffer
    uint16_t indices[] = { 0, 1, 2, 0, 2, 3 };

    D3D11_BUFFER_DESC ibDesc = {};
    ibDesc.ByteWidth = sizeof(indices);
    ibDesc.Usage = D3D11_USAGE_DEFAULT;
    ibDesc.BindFlags = D3D11_BIND_INDEX_BUFFER;

    D3D11_SUBRESOURCE_DATA ibData = {};
    ibData.pSysMem = indices;

    hr = m_Renderer->GetDevice()->CreateBuffer(&ibDesc, &ibData, &m_QuadIndexBuffer);
    if (FAILED(hr)) {
        std::cerr << "Failed to create index buffer" << std::endl;
        return false;
    }

    // Create constant buffers
    m_TransformBuffer = std::make_unique<ConstantBuffer<TransformData>>(m_Renderer.get());
    if (!m_TransformBuffer->Create()) {
        std::cerr << "Failed to create transform constant buffer" << std::endl;
        return false;
    }

    m_ColorBuffer = std::make_unique<ConstantBuffer<ColorData>>(m_Renderer.get());
    if (!m_ColorBuffer->Create()) {
        std::cerr << "Failed to create color constant buffer" << std::endl;
        return false;
    }

    // Create HDR scene render target
    m_SceneRT = std::make_unique<RenderTarget>(m_Renderer.get());
    if (!m_SceneRT->Create(m_Window->GetWidth(), m_Window->GetHeight())) {
        std::cerr << "Failed to create scene render target" << std::endl;
        return false;
    }

    // Create post-processing
    m_PostProcessing = std::make_unique<PostProcessing>(m_Renderer.get());
    if (!m_PostProcessing->Initialize(m_Window->GetWidth(), m_Window->GetHeight())) {
        std::cerr << "Failed to initialize post-processing" << std::endl;
        return false;
    }

    // Spawn initial motes
    SpawnInitialMotes();

    std::cout << "=== Initialization Complete ===" << std::endl;
    std::cout << "Controls:" << std::endl;
    std::cout << "  - LEFT MOUSE: Propel player toward cursor" << std::endl;
    std::cout << "  - Mouse Wheel / +/-: Zoom in/out" << std::endl;
    std::cout << "  - 1-4: Change time scale (slow motion)" << std::endl;
    std::cout << "  - B: Toggle bloom on/off" << std::endl;
    std::cout << "  - [ / ]: Decrease/Increase bloom intensity" << std::endl;
    std::cout << "  - ESC: Exit" << std::endl;
    std::cout << std::endl;
    std::cout << "Objective: Absorb smaller motes to grow!" << std::endl;
    std::cout << "✨ Bloom post-processing: ENABLED ✨" << std::endl;

    m_Running = true;
    return true;
}

void Game::SpawnInitialMotes() {
    // Create player mote at center
    m_PhysicsWorld->AddMote(
        Vector2(0, 0),
        80.0f,
        Color::PlayerCyan(),
        MoteType::PLAYER
    );

    // Spawn some passive motes around the player
    std::srand(static_cast<unsigned>(std::time(nullptr)));

    for (int i = 0; i < 15; ++i) {
        float angle = (i / 15.0f) * TWO_PI;
        float distance = 200.0f + (std::rand() % 400);
        float x = std::cos(angle) * distance;
        float y = std::sin(angle) * distance;

        float radius = 30.0f + (std::rand() % 70);

        // Random color
        Color color;
        int colorChoice = std::rand() % 4;
        switch (colorChoice) {
            case 0: color = Color::NeutralGreen(); break;
            case 1: color = Color::EnemyRed(); break;
            case 2: color = Color::AmbientPurple(); break;
            default: color = Color(0.5f + (std::rand() % 100) / 200.0f,
                                   0.5f + (std::rand() % 100) / 200.0f,
                                   0.5f + (std::rand() % 100) / 200.0f);
        }

        m_PhysicsWorld->AddMote(
            Vector2(x, y),
            radius,
            color,
            MoteType::PASSIVE
        );
    }

    std::cout << "Spawned " << m_PhysicsWorld->GetMoteCount() << " motes" << std::endl;
}

void Game::Run() {
    while (m_Running && !m_Window->ShouldClose()) {
        m_Time->Update();
        float deltaTime = m_Time->GetDeltaTime();

        // Update window title with FPS
        if (m_Time->GetFrameCount() % 60 == 0) {
            std::ostringstream title;
            title << "TARUS - FPS: " << static_cast<int>(m_Time->GetFPS())
                  << " | Time Scale: " << m_Time->GetTimeScale() << "x";
            m_Window->SetTitle(title.str());
        }

        m_Window->PollEvents();

        HandleInput();
        Update(deltaTime);
        Render();
    }
}

void Game::HandleInput() {
    // Get SDL keyboard state
    const Uint8* keyState = SDL_GetKeyboardState(nullptr);

    // Time scaling
    if (keyState[SDL_SCANCODE_1]) m_Time->SetTimeScale(0.25f);
    if (keyState[SDL_SCANCODE_2]) m_Time->SetTimeScale(0.5f);
    if (keyState[SDL_SCANCODE_3]) m_Time->SetTimeScale(1.0f);
    if (keyState[SDL_SCANCODE_4]) m_Time->SetTimeScale(2.0f);

    // Zoom with + and - keys
    if (keyState[SDL_SCANCODE_EQUALS]) m_Camera->Zoom(0.01f);
    if (keyState[SDL_SCANCODE_MINUS]) m_Camera->Zoom(-0.01f);

    // Bloom controls
    static bool bKeyWasPressed = false;
    if (keyState[SDL_SCANCODE_B] && !bKeyWasPressed) {
        bool bloomEnabled = m_PostProcessing->IsBloomEnabled();
        m_PostProcessing->SetBloomEnabled(!bloomEnabled);
        std::cout << "Bloom: " << (bloomEnabled ? "OFF" : "ON") << std::endl;
        bKeyWasPressed = true;
    } else if (!keyState[SDL_SCANCODE_B]) {
        bKeyWasPressed = false;
    }

    // Bloom intensity adjustment
    if (keyState[SDL_SCANCODE_LEFTBRACKET]) {
        auto& settings = m_PostProcessing->GetBloomSettings();
        settings.intensity = std::max(0.0f, settings.intensity - 0.01f);
    }
    if (keyState[SDL_SCANCODE_RIGHTBRACKET]) {
        auto& settings = m_PostProcessing->GetBloomSettings();
        settings.intensity = std::min(2.0f, settings.intensity + 0.01f);
    }

    // Handle mouse input
    HandleMouseInput();
}

void Game::HandleMouseInput() {
    // Get mouse state
    int mouseX, mouseY;
    Uint32 mouseState = SDL_GetMouseState(&mouseX, &mouseY);

    // Convert screen position to world position
    m_MouseWorldPos = m_Camera->ScreenToWorld(Vector2(
        static_cast<float>(mouseX),
        static_cast<float>(mouseY)
    ));

    // Check if left mouse button is pressed
    bool currentlyDown = (mouseState & SDL_BUTTON(SDL_BUTTON_LEFT)) != 0;

    // Detect click (button just pressed)
    if (currentlyDown && !m_MouseButtonDown) {
        // Mouse button just pressed - propel player
        Mote* player = m_PhysicsWorld->GetPlayerMote();
        if (player && player->IsAlive()) {
            // Calculate direction from player to mouse
            Vector2 direction = m_MouseWorldPos - player->GetPosition();
            float dist = direction.Length();

            if (dist > 1.0f) {
                direction = direction.Normalized();

                // Eject 5% of mass
                float massToEject = player->GetMass() * 0.05f;
                player->EjectMass(direction, massToEject);

                std::cout << "Propulsion! Player mass: " << player->GetMass()
                          << ", radius: " << player->GetRadius() << std::endl;
            }
        }
    }

    m_MouseButtonDown = currentlyDown;

    // Camera follows player
    Mote* player = m_PhysicsWorld->GetPlayerMote();
    if (player && player->IsAlive()) {
        Vector2 playerPos = player->GetPosition();
        Vector2 currentCamPos = m_Camera->GetPosition();

        // Smooth camera follow
        float smoothing = 0.1f;
        Vector2 newCamPos = currentCamPos + (playerPos - currentCamPos) * smoothing;
        m_Camera->SetPosition(newCamPos);
    }
}

void Game::Update(float deltaTime) {
    // Update physics world
    m_PhysicsWorld->Update(deltaTime);

    // Check game over
    Mote* player = m_PhysicsWorld->GetPlayerMote();
    if (!player || !player->IsAlive()) {
        std::cout << "Game Over! Player was absorbed." << std::endl;
        m_Running = false;
    }

    // Check win condition (player absorbed all others)
    if (m_PhysicsWorld->GetAliveCount() == 1 && player && player->IsAlive()) {
        std::cout << "Victory! You absorbed all motes!" << std::endl;
        std::cout << "Final size: " << player->GetRadius() << std::endl;
        // Could spawn more motes here or end game
    }
}

void Game::Render() {
    // Step 1: Render scene to HDR buffer
    m_SceneRT->Bind();
    m_SceneRT->Clear(0.02f, 0.02f, 0.08f, 1.0f);  // Dark blue background

    // Bind shader and buffers once
    m_MoteShader->Bind();

    UINT stride = sizeof(Vertex);
    UINT offset = 0;
    m_Renderer->GetContext()->IASetVertexBuffers(0, 1, m_QuadVertexBuffer.GetAddressOf(), &stride, &offset);
    m_Renderer->GetContext()->IASetIndexBuffer(m_QuadIndexBuffer.Get(), DXGI_FORMAT_R16_UINT, 0);
    m_Renderer->GetContext()->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

    // Render all motes
    for (const auto& mote : m_PhysicsWorld->GetMotes()) {
        if (mote->IsAlive()) {
            RenderMote(mote.get());
        }
    }

    // Unbind shader
    m_MoteShader->Unbind();

    // Step 2: Apply bloom post-processing to backbuffer
    m_PostProcessing->ApplyBloom(m_SceneRT->GetSRV());

    // Step 3: Present
    m_Renderer->EndFrame();
}

void Game::RenderMote(const Mote* mote) {
    // Update transform buffer for this mote
    TransformData transformData;
    transformData.viewProjection = DirectX::XMMatrixTranspose(m_Camera->GetViewProjectionMatrix());
    transformData.worldPosition[0] = mote->GetPosition().x;
    transformData.worldPosition[1] = mote->GetPosition().y;
    transformData.radius = mote->GetRadius();
    transformData.padding = 0.0f;

    m_TransformBuffer->Update(transformData);
    m_TransformBuffer->BindVS(0);

    // Update color buffer for this mote
    ColorData colorData;
    const Color& moteColor = mote->GetColor();
    colorData.color[0] = moteColor.r;
    colorData.color[1] = moteColor.g;
    colorData.color[2] = moteColor.b;
    colorData.color[3] = moteColor.a;

    m_ColorBuffer->Update(colorData);
    m_ColorBuffer->BindPS(1);  // Bind to slot 1 (pixel shader)

    // Draw the mote
    m_Renderer->GetContext()->DrawIndexed(6, 0, 0);
}

void Game::Shutdown() {
    m_PhysicsWorld.reset();
    m_PostProcessing.reset();
    m_SceneRT.reset();
    m_ColorBuffer.reset();
    m_TransformBuffer.reset();
    m_QuadIndexBuffer.Reset();
    m_QuadVertexBuffer.Reset();
    m_MoteShader.reset();
    m_Camera.reset();
    m_Time.reset();
    m_Renderer.reset();
    m_Window.reset();

    std::cout << "Game shutdown complete" << std::endl;
}

} // namespace OsmosEngine
