#include "PostProcessing.h"
#include "Renderer.h"
#include <iostream>

namespace OsmosEngine {

PostProcessing::PostProcessing(Renderer* renderer)
    : m_Renderer(renderer)
    , m_BloomEnabled(true)
    , m_Width(0)
    , m_Height(0)
{
}

PostProcessing::~PostProcessing() {
}

bool PostProcessing::Initialize(int width, int height) {
    m_Width = width;
    m_Height = height;

    // Create render targets (half resolution for bloom)
    int halfWidth = width / 2;
    int halfHeight = height / 2;

    m_BrightPassRT = std::make_unique<RenderTarget>(m_Renderer);
    if (!m_BrightPassRT->Create(halfWidth, halfHeight)) {
        std::cerr << "Failed to create bright pass render target" << std::endl;
        return false;
    }

    m_BlurTempRT1 = std::make_unique<RenderTarget>(m_Renderer);
    if (!m_BlurTempRT1->Create(halfWidth, halfHeight)) {
        std::cerr << "Failed to create blur temp 1 render target" << std::endl;
        return false;
    }

    m_BlurTempRT2 = std::make_unique<RenderTarget>(m_Renderer);
    if (!m_BlurTempRT2->Create(halfWidth, halfHeight)) {
        std::cerr << "Failed to create blur temp 2 render target" << std::endl;
        return false;
    }

    // Load shaders
    std::string vsSource = R"(
        struct VS_INPUT {
            float3 position : POSITION;
            float2 texCoord : TEXCOORD0;
            float4 color : COLOR;
        };
        struct PS_INPUT {
            float4 position : SV_POSITION;
            float2 texCoord : TEXCOORD0;
        };
        PS_INPUT VSMain(VS_INPUT input) {
            PS_INPUT output;
            output.position = float4(input.position, 1.0);
            output.texCoord = input.texCoord;
            return output;
        }
    )";

    std::string brightPassPS = R"(
        Texture2D sceneTexture : register(t0);
        SamplerState samplerState : register(s0);
        cbuffer BrightPassParams : register(b0) {
            float threshold;
            float softThreshold;
            float2 padding1;
        };
        struct PS_INPUT {
            float4 position : SV_POSITION;
            float2 texCoord : TEXCOORD0;
        };
        float4 PSMain(PS_INPUT input) : SV_TARGET {
            float4 color = sceneTexture.Sample(samplerState, input.texCoord);
            float luminance = dot(color.rgb, float3(0.2126, 0.7152, 0.0722));
            float brightness = smoothstep(threshold - softThreshold, threshold + softThreshold, luminance);
            return color * brightness;
        }
    )";

    std::string blurPS = R"(
        Texture2D sceneTexture : register(t0);
        SamplerState samplerState : register(s0);
        cbuffer BlurParams : register(b0) {
            float2 texelSize;
            float2 direction;
        };
        struct PS_INPUT {
            float4 position : SV_POSITION;
            float2 texCoord : TEXCOORD0;
        };
        float4 PSMain(PS_INPUT input) : SV_TARGET {
            float weights[5] = { 0.227027, 0.1945946, 0.1216216, 0.054054, 0.016216 };
            float3 result = sceneTexture.Sample(samplerState, input.texCoord).rgb * weights[0];
            for (int i = 1; i < 5; i++) {
                float2 offset = direction * texelSize * float(i);
                result += sceneTexture.Sample(samplerState, input.texCoord + offset).rgb * weights[i];
                result += sceneTexture.Sample(samplerState, input.texCoord - offset).rgb * weights[i];
            }
            return float4(result, 1.0);
        }
    )";

    std::string compositePS = R"(
        Texture2D sceneTexture : register(t0);
        Texture2D bloomTexture : register(t1);
        SamplerState samplerState : register(s0);
        cbuffer CompositeParams : register(b0) {
            float bloomIntensity;
            float exposure;
            float2 padding2;
        };
        struct PS_INPUT {
            float4 position : SV_POSITION;
            float2 texCoord : TEXCOORD0;
        };
        float4 PSMain(PS_INPUT input) : SV_TARGET {
            float3 scene = sceneTexture.Sample(samplerState, input.texCoord).rgb;
            float3 bloom = bloomTexture.Sample(samplerState, input.texCoord).rgb;
            float3 result = scene + bloom * bloomIntensity;
            result *= exposure;
            result = result / (result + 1.0);
            result = pow(result, 1.0 / 2.2);
            return float4(result, 1.0);
        }
    )";

    m_BrightPassShader = std::make_unique<Shader>(m_Renderer);
    if (!m_BrightPassShader->LoadFromSource(vsSource, brightPassPS)) {
        std::cerr << "Failed to load bright pass shader" << std::endl;
        return false;
    }

    m_BlurShader = std::make_unique<Shader>(m_Renderer);
    if (!m_BlurShader->LoadFromSource(vsSource, blurPS)) {
        std::cerr << "Failed to load blur shader" << std::endl;
        return false;
    }

    m_CompositeShader = std::make_unique<Shader>(m_Renderer);
    if (!m_CompositeShader->LoadFromSource(vsSource, compositePS)) {
        std::cerr << "Failed to load composite shader" << std::endl;
        return false;
    }

    // Create constant buffers
    m_BrightPassParamsCB = std::make_unique<ConstantBuffer<BrightPassParams>>(m_Renderer);
    if (!m_BrightPassParamsCB->Create()) return false;

    m_BlurParamsCB = std::make_unique<ConstantBuffer<BlurParams>>(m_Renderer);
    if (!m_BlurParamsCB->Create()) return false;

    m_CompositeParamsCB = std::make_unique<ConstantBuffer<CompositeParams>>(m_Renderer);
    if (!m_CompositeParamsCB->Create()) return false;

    // Create fullscreen quad
    if (!CreateFullscreenQuad()) return false;

    // Create sampler state
    if (!CreateSamplerState()) return false;

    std::cout << "Post-processing initialized (Bloom enabled)" << std::endl;
    return true;
}

void PostProcessing::OnResize(int width, int height) {
    m_Width = width;
    m_Height = height;

    int halfWidth = width / 2;
    int halfHeight = height / 2;

    m_BrightPassRT->Release();
    m_BrightPassRT->Create(halfWidth, halfHeight);

    m_BlurTempRT1->Release();
    m_BlurTempRT1->Create(halfWidth, halfHeight);

    m_BlurTempRT2->Release();
    m_BlurTempRT2->Create(halfWidth, halfHeight);
}

void PostProcessing::ApplyBloom(ID3D11ShaderResourceView* sceneTexture) {
    if (!m_BloomEnabled) {
        // Just return scene without bloom (would need passthrough shader)
        return;
    }

    auto context = m_Renderer->GetContext();

    // Set sampler state
    context->PSSetSamplers(0, 1, m_SamplerState.GetAddressOf());

    // 1. Bright pass
    m_BrightPassRT->Bind();
    m_BrightPassRT->Clear(0, 0, 0, 0);

    BrightPassParams brightParams;
    brightParams.threshold = m_BloomSettings.threshold;
    brightParams.softThreshold = m_BloomSettings.softThreshold;
    m_BrightPassParamsCB->Update(brightParams);
    m_BrightPassParamsCB->BindPS(0);

    context->PSSetShaderResources(0, 1, &sceneTexture);
    m_BrightPassShader->Bind();
    RenderFullscreenQuad();

    // 2. Blur passes
    ID3D11ShaderResourceView* blurInput = m_BrightPassRT->GetSRV();

    for (int i = 0; i < m_BloomSettings.blurPasses; i++) {
        // Horizontal blur
        m_BlurTempRT1->Bind();
        m_BlurTempRT1->Clear(0, 0, 0, 0);

        BlurParams blurParams;
        blurParams.texelSize[0] = 1.0f / m_BlurTempRT1->GetWidth();
        blurParams.texelSize[1] = 1.0f / m_BlurTempRT1->GetHeight();
        blurParams.direction[0] = 1.0f;
        blurParams.direction[1] = 0.0f;
        m_BlurParamsCB->Update(blurParams);
        m_BlurParamsCB->BindPS(0);

        context->PSSetShaderResources(0, 1, &blurInput);
        m_BlurShader->Bind();
        RenderFullscreenQuad();

        // Vertical blur
        m_BlurTempRT2->Bind();
        m_BlurTempRT2->Clear(0, 0, 0, 0);

        blurParams.direction[0] = 0.0f;
        blurParams.direction[1] = 1.0f;
        m_BlurParamsCB->Update(blurParams);
        m_BlurParamsCB->BindPS(0);

        ID3D11ShaderResourceView* horizontalBlur = m_BlurTempRT1->GetSRV();
        context->PSSetShaderResources(0, 1, &horizontalBlur);
        m_BlurShader->Bind();
        RenderFullscreenQuad();

        blurInput = m_BlurTempRT2->GetSRV();
    }

    // 3. Composite to backbuffer
    context->OMSetRenderTargets(1, m_Renderer->GetBackBufferRTV().GetAddressOf(), nullptr);

    D3D11_VIEWPORT viewport = {};
    viewport.Width = static_cast<float>(m_Width);
    viewport.Height = static_cast<float>(m_Height);
    viewport.MinDepth = 0.0f;
    viewport.MaxDepth = 1.0f;
    context->RSSetViewports(1, &viewport);

    CompositeParams compositeParams;
    compositeParams.bloomIntensity = m_BloomSettings.intensity;
    compositeParams.exposure = m_BloomSettings.exposure;
    m_CompositeParamsCB->Update(compositeParams);
    m_CompositeParamsCB->BindPS(0);

    ID3D11ShaderResourceView* srvs[2] = { sceneTexture, m_BlurTempRT2->GetSRV() };
    context->PSSetShaderResources(0, 2, srvs);
    m_CompositeShader->Bind();
    RenderFullscreenQuad();

    // Cleanup
    ID3D11ShaderResourceView* nullSRVs[2] = { nullptr, nullptr };
    context->PSSetShaderResources(0, 2, nullSRVs);
}

bool PostProcessing::CreateFullscreenQuad() {
    struct Vertex {
        float position[3];
        float texCoord[2];
        float color[4];
    };

    // Fullscreen quad (NDC coordinates)
    Vertex vertices[] = {
        { {-1.0f,  1.0f, 0.0f}, {0.0f, 0.0f}, {1.0f, 1.0f, 1.0f, 1.0f} },
        { { 1.0f,  1.0f, 0.0f}, {1.0f, 0.0f}, {1.0f, 1.0f, 1.0f, 1.0f} },
        { { 1.0f, -1.0f, 0.0f}, {1.0f, 1.0f}, {1.0f, 1.0f, 1.0f, 1.0f} },
        { {-1.0f, -1.0f, 0.0f}, {0.0f, 1.0f}, {1.0f, 1.0f, 1.0f, 1.0f} }
    };

    D3D11_BUFFER_DESC vbDesc = {};
    vbDesc.ByteWidth = sizeof(vertices);
    vbDesc.Usage = D3D11_USAGE_DEFAULT;
    vbDesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;

    D3D11_SUBRESOURCE_DATA vbData = {};
    vbData.pSysMem = vertices;

    HRESULT hr = m_Renderer->GetDevice()->CreateBuffer(&vbDesc, &vbData, &m_FullscreenQuadVB);
    if (FAILED(hr)) return false;

    uint16_t indices[] = { 0, 1, 2, 0, 2, 3 };

    D3D11_BUFFER_DESC ibDesc = {};
    ibDesc.ByteWidth = sizeof(indices);
    ibDesc.Usage = D3D11_USAGE_DEFAULT;
    ibDesc.BindFlags = D3D11_BIND_INDEX_BUFFER;

    D3D11_SUBRESOURCE_DATA ibData = {};
    ibData.pSysMem = indices;

    hr = m_Renderer->GetDevice()->CreateBuffer(&ibDesc, &ibData, &m_FullscreenQuadIB);
    return SUCCEEDED(hr);
}

bool PostProcessing::CreateSamplerState() {
    D3D11_SAMPLER_DESC samplerDesc = {};
    samplerDesc.Filter = D3D11_FILTER_MIN_MAG_MIP_LINEAR;
    samplerDesc.AddressU = D3D11_TEXTURE_ADDRESS_CLAMP;
    samplerDesc.AddressV = D3D11_TEXTURE_ADDRESS_CLAMP;
    samplerDesc.AddressW = D3D11_TEXTURE_ADDRESS_CLAMP;
    samplerDesc.ComparisonFunc = D3D11_COMPARISON_NEVER;
    samplerDesc.MinLOD = 0;
    samplerDesc.MaxLOD = D3D11_FLOAT32_MAX;

    HRESULT hr = m_Renderer->GetDevice()->CreateSamplerState(&samplerDesc, &m_SamplerState);
    return SUCCEEDED(hr);
}

void PostProcessing::RenderFullscreenQuad() {
    UINT stride = sizeof(float) * 9;  // 3 pos + 2 tex + 4 color
    UINT offset = 0;

    auto context = m_Renderer->GetContext();
    context->IASetVertexBuffers(0, 1, m_FullscreenQuadVB.GetAddressOf(), &stride, &offset);
    context->IASetIndexBuffer(m_FullscreenQuadIB.Get(), DXGI_FORMAT_R16_UINT, 0);
    context->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

    context->DrawIndexed(6, 0, 0);
}

} // namespace OsmosEngine
