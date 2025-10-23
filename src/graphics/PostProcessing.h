#pragma once

#include "RenderTarget.h"
#include "Shader.h"
#include <memory>
#include <d3d11.h>

namespace OsmosEngine {

class Renderer;

struct BloomSettings {
    float threshold = 0.8f;
    float softThreshold = 0.2f;
    float intensity = 0.8f;
    float exposure = 1.0f;
    int blurPasses = 2;
};

class PostProcessing {
public:
    PostProcessing(Renderer* renderer);
    ~PostProcessing();

    bool Initialize(int width, int height);
    void OnResize(int width, int height);

    // Apply bloom to input texture and output to backbuffer
    void ApplyBloom(ID3D11ShaderResourceView* sceneTexture);

    // Getters/Setters
    BloomSettings& GetBloomSettings() { return m_BloomSettings; }
    void SetBloomEnabled(bool enabled) { m_BloomEnabled = enabled; }
    bool IsBloomEnabled() const { return m_BloomEnabled; }

private:
    void RenderFullscreenQuad();
    bool CreateFullscreenQuad();
    bool CreateSamplerState();

    Renderer* m_Renderer;

    // Render targets
    std::unique_ptr<RenderTarget> m_BrightPassRT;
    std::unique_ptr<RenderTarget> m_BlurTempRT1;
    std::unique_ptr<RenderTarget> m_BlurTempRT2;

    // Shaders
    std::unique_ptr<Shader> m_BrightPassShader;
    std::unique_ptr<Shader> m_BlurShader;
    std::unique_ptr<Shader> m_CompositeShader;

    // Fullscreen quad
    ComPtr<ID3D11Buffer> m_FullscreenQuadVB;
    ComPtr<ID3D11Buffer> m_FullscreenQuadIB;

    // Sampler state
    ComPtr<ID3D11SamplerState> m_SamplerState;

    // Constant buffers
    struct BrightPassParams {
        float threshold;
        float softThreshold;
        float padding[2];
    };

    struct BlurParams {
        float texelSize[2];
        float direction[2];
    };

    struct CompositeParams {
        float bloomIntensity;
        float exposure;
        float padding[2];
    };

    std::unique_ptr<ConstantBuffer<BrightPassParams>> m_BrightPassParamsCB;
    std::unique_ptr<ConstantBuffer<BlurParams>> m_BlurParamsCB;
    std::unique_ptr<ConstantBuffer<CompositeParams>> m_CompositeParamsCB;

    // Settings
    BloomSettings m_BloomSettings;
    bool m_BloomEnabled;

    int m_Width;
    int m_Height;
};

} // namespace OsmosEngine
