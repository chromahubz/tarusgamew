#include "Renderer.h"
#include "../core/Window.h"
#include <iostream>
#include <SDL2/SDL_syswm.h>

namespace OsmosEngine {

Renderer::Renderer(Window* window, const RendererConfig& config)
    : m_Window(window)
    , m_Config(config)
    , m_Width(window->GetWidth())
    , m_Height(window->GetHeight())
{
}

Renderer::~Renderer() {
    Shutdown();
}

bool Renderer::Initialize() {
    if (!CreateDeviceAndSwapChain()) {
        std::cerr << "Failed to create DirectX 11 device and swap chain" << std::endl;
        return false;
    }

    if (!CreateRenderTargets()) {
        std::cerr << "Failed to create render targets" << std::endl;
        return false;
    }

    // Create blend states
    D3D11_BLEND_DESC blendDesc = {};
    blendDesc.RenderTarget[0].BlendEnable = TRUE;
    blendDesc.RenderTarget[0].SrcBlend = D3D11_BLEND_SRC_ALPHA;
    blendDesc.RenderTarget[0].DestBlend = D3D11_BLEND_INV_SRC_ALPHA;
    blendDesc.RenderTarget[0].BlendOp = D3D11_BLEND_OP_ADD;
    blendDesc.RenderTarget[0].SrcBlendAlpha = D3D11_BLEND_ONE;
    blendDesc.RenderTarget[0].DestBlendAlpha = D3D11_BLEND_ZERO;
    blendDesc.RenderTarget[0].BlendOpAlpha = D3D11_BLEND_OP_ADD;
    blendDesc.RenderTarget[0].RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_ALL;

    HRESULT hr = m_Device->CreateBlendState(&blendDesc, &m_AlphaBlendState);
    if (FAILED(hr)) {
        std::cerr << "Failed to create alpha blend state" << std::endl;
        return false;
    }

    // Additive blend state (for glow effects)
    blendDesc.RenderTarget[0].DestBlend = D3D11_BLEND_ONE;
    hr = m_Device->CreateBlendState(&blendDesc, &m_AdditiveBlendState);
    if (FAILED(hr)) {
        std::cerr << "Failed to create additive blend state" << std::endl;
        return false;
    }

    // Create rasterizer state
    D3D11_RASTERIZER_DESC rasterizerDesc = {};
    rasterizerDesc.FillMode = D3D11_FILL_SOLID;
    rasterizerDesc.CullMode = D3D11_CULL_NONE; // No culling for 2D
    rasterizerDesc.FrontCounterClockwise = FALSE;
    rasterizerDesc.DepthClipEnable = TRUE;
    rasterizerDesc.ScissorEnable = FALSE;
    rasterizerDesc.MultisampleEnable = m_Config.msaa;
    rasterizerDesc.AntialiasedLineEnable = FALSE;

    hr = m_Device->CreateRasterizerState(&rasterizerDesc, &m_RasterizerState);
    if (FAILED(hr)) {
        std::cerr << "Failed to create rasterizer state" << std::endl;
        return false;
    }

    // Set initial states
    m_Context->RSSetState(m_RasterizerState.Get());

    float blendFactor[4] = { 1.0f, 1.0f, 1.0f, 1.0f };
    m_Context->OMSetBlendState(m_AlphaBlendState.Get(), blendFactor, 0xFFFFFFFF);

    std::cout << "DirectX 11 renderer initialized successfully" << std::endl;
    return true;
}

bool Renderer::CreateDeviceAndSwapChain() {
    // Get native window handle from SDL
    SDL_SysWMinfo wmInfo;
    SDL_VERSION(&wmInfo.version);
    if (!SDL_GetWindowWMInfo(m_Window->GetNativeWindow(), &wmInfo)) {
        std::cerr << "Failed to get window info: " << SDL_GetError() << std::endl;
        return false;
    }

    HWND hwnd = wmInfo.info.win.window;

    // Create swap chain description
    DXGI_SWAP_CHAIN_DESC swapChainDesc = {};
    swapChainDesc.BufferCount = 2;
    swapChainDesc.BufferDesc.Width = m_Width;
    swapChainDesc.BufferDesc.Height = m_Height;
    swapChainDesc.BufferDesc.Format = m_Config.hdr ? DXGI_FORMAT_R16G16B16A16_FLOAT : DXGI_FORMAT_R8G8B8A8_UNORM;
    swapChainDesc.BufferDesc.RefreshRate.Numerator = 60;
    swapChainDesc.BufferDesc.RefreshRate.Denominator = 1;
    swapChainDesc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
    swapChainDesc.OutputWindow = hwnd;
    swapChainDesc.SampleDesc.Count = m_Config.msaa ? m_Config.msaaSamples : 1;
    swapChainDesc.SampleDesc.Quality = 0;
    swapChainDesc.Windowed = TRUE;
    swapChainDesc.SwapEffect = DXGI_SWAP_EFFECT_FLIP_DISCARD;
    swapChainDesc.Flags = 0;

    // Feature levels to try
    D3D_FEATURE_LEVEL featureLevels[] = {
        D3D_FEATURE_LEVEL_11_1,
        D3D_FEATURE_LEVEL_11_0,
    };

    UINT createDeviceFlags = 0;
#ifdef _DEBUG
    createDeviceFlags |= D3D11_CREATE_DEVICE_DEBUG;
#endif

    D3D_FEATURE_LEVEL featureLevel;
    HRESULT hr = D3D11CreateDeviceAndSwapChain(
        nullptr,                    // Adapter
        D3D_DRIVER_TYPE_HARDWARE,
        nullptr,                    // Software
        createDeviceFlags,
        featureLevels,
        _countof(featureLevels),
        D3D11_SDK_VERSION,
        &swapChainDesc,
        &m_SwapChain,
        &m_Device,
        &featureLevel,
        &m_Context
    );

    if (FAILED(hr)) {
        std::cerr << "Failed to create D3D11 device and swap chain. HRESULT: 0x"
                  << std::hex << hr << std::dec << std::endl;
        return false;
    }

    std::cout << "D3D11 Device created with feature level: "
              << ((featureLevel == D3D_FEATURE_LEVEL_11_1) ? "11.1" : "11.0") << std::endl;

    return true;
}

bool Renderer::CreateRenderTargets() {
    // Get back buffer from swap chain
    HRESULT hr = m_SwapChain->GetBuffer(0, __uuidof(ID3D11Texture2D),
                                         reinterpret_cast<void**>(m_BackBuffer.GetAddressOf()));
    if (FAILED(hr)) {
        std::cerr << "Failed to get back buffer" << std::endl;
        return false;
    }

    // Create render target view
    hr = m_Device->CreateRenderTargetView(m_BackBuffer.Get(), nullptr, &m_BackBufferRTV);
    if (FAILED(hr)) {
        std::cerr << "Failed to create render target view" << std::endl;
        return false;
    }

    // Create depth stencil buffer
    D3D11_TEXTURE2D_DESC depthDesc = {};
    depthDesc.Width = m_Width;
    depthDesc.Height = m_Height;
    depthDesc.MipLevels = 1;
    depthDesc.ArraySize = 1;
    depthDesc.Format = DXGI_FORMAT_D24_UNORM_S8_UINT;
    depthDesc.SampleDesc.Count = m_Config.msaa ? m_Config.msaaSamples : 1;
    depthDesc.SampleDesc.Quality = 0;
    depthDesc.Usage = D3D11_USAGE_DEFAULT;
    depthDesc.BindFlags = D3D11_BIND_DEPTH_STENCIL;
    depthDesc.CPUAccessFlags = 0;
    depthDesc.MiscFlags = 0;

    hr = m_Device->CreateTexture2D(&depthDesc, nullptr, &m_DepthStencilBuffer);
    if (FAILED(hr)) {
        std::cerr << "Failed to create depth stencil buffer" << std::endl;
        return false;
    }

    hr = m_Device->CreateDepthStencilView(m_DepthStencilBuffer.Get(), nullptr, &m_DepthStencilView);
    if (FAILED(hr)) {
        std::cerr << "Failed to create depth stencil view" << std::endl;
        return false;
    }

    // Set viewport
    D3D11_VIEWPORT viewport = {};
    viewport.TopLeftX = 0;
    viewport.TopLeftY = 0;
    viewport.Width = static_cast<float>(m_Width);
    viewport.Height = static_cast<float>(m_Height);
    viewport.MinDepth = 0.0f;
    viewport.MaxDepth = 1.0f;

    m_Context->RSSetViewports(1, &viewport);

    return true;
}

void Renderer::ReleaseRenderTargets() {
    m_Context->OMSetRenderTargets(0, nullptr, nullptr);
    m_BackBufferRTV.Reset();
    m_BackBuffer.Reset();
    m_DepthStencilView.Reset();
    m_DepthStencilBuffer.Reset();
}

void Renderer::BeginFrame(const Color& clearColor) {
    // Clear render target
    float color[4] = { clearColor.r, clearColor.g, clearColor.b, clearColor.a };
    m_Context->ClearRenderTargetView(m_BackBufferRTV.Get(), color);
    m_Context->ClearDepthStencilView(m_DepthStencilView.Get(),
                                      D3D11_CLEAR_DEPTH | D3D11_CLEAR_STENCIL,
                                      1.0f, 0);

    // Set render targets
    m_Context->OMSetRenderTargets(1, m_BackBufferRTV.GetAddressOf(), m_DepthStencilView.Get());
}

void Renderer::EndFrame() {
    // Present
    UINT syncInterval = m_Config.vsync ? 1 : 0;
    m_SwapChain->Present(syncInterval, 0);
}

void Renderer::OnResize(int width, int height) {
    if (width == m_Width && height == m_Height) return;
    if (width == 0 || height == 0) return;

    m_Width = width;
    m_Height = height;

    // Release old render targets
    ReleaseRenderTargets();

    // Resize swap chain buffers
    HRESULT hr = m_SwapChain->ResizeBuffers(0, m_Width, m_Height, DXGI_FORMAT_UNKNOWN, 0);
    if (FAILED(hr)) {
        std::cerr << "Failed to resize swap chain buffers" << std::endl;
        return;
    }

    // Recreate render targets
    CreateRenderTargets();

    std::cout << "Renderer resized to: " << m_Width << "x" << m_Height << std::endl;
}

void Renderer::Shutdown() {
    ReleaseRenderTargets();

    m_AlphaBlendState.Reset();
    m_AdditiveBlendState.Reset();
    m_RasterizerState.Reset();
    m_SwapChain.Reset();
    m_Context.Reset();
    m_Device.Reset();
}

} // namespace OsmosEngine
