#pragma once

#include <d3d11.h>
#include <dxgi.h>
#include <wrl/client.h>
#include <string>
#include "../utils/Color.h"

// For convenience
using Microsoft::WRL::ComPtr;

namespace OsmosEngine {

class Window;

struct RendererConfig {
    bool vsync = true;
    bool msaa = false;
    int msaaSamples = 4;
    bool hdr = true; // Use HDR render targets for bloom
};

class Renderer {
public:
    Renderer(Window* window, const RendererConfig& config);
    ~Renderer();

    // Prevent copying
    Renderer(const Renderer&) = delete;
    Renderer& operator=(const Renderer&) = delete;

    bool Initialize();
    void Shutdown();

    void BeginFrame(const Color& clearColor);
    void EndFrame();

    void OnResize(int width, int height);

    // Getters for DirectX objects
    ID3D11Device* GetDevice() const { return m_Device.Get(); }
    ID3D11DeviceContext* GetContext() const { return m_Context.Get(); }
    ID3D11RenderTargetView* GetBackBufferRTV() const { return m_BackBufferRTV.Get(); }

    int GetWidth() const { return m_Width; }
    int GetHeight() const { return m_Height; }

private:
    bool CreateDeviceAndSwapChain();
    bool CreateRenderTargets();
    void ReleaseRenderTargets();

    Window* m_Window;
    RendererConfig m_Config;

    int m_Width;
    int m_Height;

    // Core DirectX 11 objects
    ComPtr<ID3D11Device> m_Device;
    ComPtr<ID3D11DeviceContext> m_Context;
    ComPtr<IDXGISwapChain> m_SwapChain;

    // Render targets
    ComPtr<ID3D11Texture2D> m_BackBuffer;
    ComPtr<ID3D11RenderTargetView> m_BackBufferRTV;

    // Depth stencil (not used for 2D, but good to have)
    ComPtr<ID3D11Texture2D> m_DepthStencilBuffer;
    ComPtr<ID3D11DepthStencilView> m_DepthStencilView;

    // Blend states
    ComPtr<ID3D11BlendState> m_AlphaBlendState;
    ComPtr<ID3D11BlendState> m_AdditiveBlendState;

    // Rasterizer state
    ComPtr<ID3D11RasterizerState> m_RasterizerState;
};

} // namespace OsmosEngine
