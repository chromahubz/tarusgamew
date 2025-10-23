#pragma once

#include <d3d11.h>
#include <wrl/client.h>

using Microsoft::WRL::ComPtr;

namespace OsmosEngine {

class Renderer;

class RenderTarget {
public:
    RenderTarget(Renderer* renderer);
    ~RenderTarget();

    bool Create(int width, int height, DXGI_FORMAT format = DXGI_FORMAT_R16G16B16A16_FLOAT);
    void Release();

    void Clear(float r, float g, float b, float a);
    void Bind();

    // Getters
    ID3D11Texture2D* GetTexture() const { return m_Texture.Get(); }
    ID3D11RenderTargetView* GetRTV() const { return m_RTV.Get(); }
    ID3D11ShaderResourceView* GetSRV() const { return m_SRV.Get(); }

    int GetWidth() const { return m_Width; }
    int GetHeight() const { return m_Height; }

private:
    Renderer* m_Renderer;

    ComPtr<ID3D11Texture2D> m_Texture;
    ComPtr<ID3D11RenderTargetView> m_RTV;
    ComPtr<ID3D11ShaderResourceView> m_SRV;

    int m_Width;
    int m_Height;
    DXGI_FORMAT m_Format;
};

} // namespace OsmosEngine
