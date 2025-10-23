#include "RenderTarget.h"
#include "Renderer.h"
#include <iostream>

namespace OsmosEngine {

RenderTarget::RenderTarget(Renderer* renderer)
    : m_Renderer(renderer)
    , m_Width(0)
    , m_Height(0)
    , m_Format(DXGI_FORMAT_R16G16B16A16_FLOAT)
{
}

RenderTarget::~RenderTarget() {
    Release();
}

bool RenderTarget::Create(int width, int height, DXGI_FORMAT format) {
    m_Width = width;
    m_Height = height;
    m_Format = format;

    // Create texture
    D3D11_TEXTURE2D_DESC textureDesc = {};
    textureDesc.Width = width;
    textureDesc.Height = height;
    textureDesc.MipLevels = 1;
    textureDesc.ArraySize = 1;
    textureDesc.Format = format;
    textureDesc.SampleDesc.Count = 1;
    textureDesc.SampleDesc.Quality = 0;
    textureDesc.Usage = D3D11_USAGE_DEFAULT;
    textureDesc.BindFlags = D3D11_BIND_RENDER_TARGET | D3D11_BIND_SHADER_RESOURCE;
    textureDesc.CPUAccessFlags = 0;
    textureDesc.MiscFlags = 0;

    HRESULT hr = m_Renderer->GetDevice()->CreateTexture2D(&textureDesc, nullptr, &m_Texture);
    if (FAILED(hr)) {
        std::cerr << "Failed to create render target texture" << std::endl;
        return false;
    }

    // Create render target view
    D3D11_RENDER_TARGET_VIEW_DESC rtvDesc = {};
    rtvDesc.Format = format;
    rtvDesc.ViewDimension = D3D11_RTV_DIMENSION_TEXTURE2D;
    rtvDesc.Texture2D.MipSlice = 0;

    hr = m_Renderer->GetDevice()->CreateRenderTargetView(m_Texture.Get(), &rtvDesc, &m_RTV);
    if (FAILED(hr)) {
        std::cerr << "Failed to create render target view" << std::endl;
        return false;
    }

    // Create shader resource view
    D3D11_SHADER_RESOURCE_VIEW_DESC srvDesc = {};
    srvDesc.Format = format;
    srvDesc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D;
    srvDesc.Texture2D.MostDetailedMip = 0;
    srvDesc.Texture2D.MipLevels = 1;

    hr = m_Renderer->GetDevice()->CreateShaderResourceView(m_Texture.Get(), &srvDesc, &m_SRV);
    if (FAILED(hr)) {
        std::cerr << "Failed to create shader resource view" << std::endl;
        return false;
    }

    return true;
}

void RenderTarget::Release() {
    m_SRV.Reset();
    m_RTV.Reset();
    m_Texture.Reset();
}

void RenderTarget::Clear(float r, float g, float b, float a) {
    float color[4] = { r, g, b, a };
    m_Renderer->GetContext()->ClearRenderTargetView(m_RTV.Get(), color);
}

void RenderTarget::Bind() {
    m_Renderer->GetContext()->OMSetRenderTargets(1, m_RTV.GetAddressOf(), nullptr);

    // Set viewport
    D3D11_VIEWPORT viewport = {};
    viewport.TopLeftX = 0;
    viewport.TopLeftY = 0;
    viewport.Width = static_cast<float>(m_Width);
    viewport.Height = static_cast<float>(m_Height);
    viewport.MinDepth = 0.0f;
    viewport.MaxDepth = 1.0f;

    m_Renderer->GetContext()->RSSetViewports(1, &viewport);
}

} // namespace OsmosEngine
