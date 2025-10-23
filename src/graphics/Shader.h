#pragma once

#include <d3d11.h>
#include <d3dcompiler.h>
#include <wrl/client.h>
#include <string>
#include <unordered_map>

using Microsoft::WRL::ComPtr;

namespace OsmosEngine {

class Renderer;

// Shader types
enum class ShaderType {
    Vertex,
    Pixel
};

class Shader {
public:
    Shader(Renderer* renderer);
    ~Shader();

    // Load and compile shader from file
    bool LoadFromFile(const std::string& vertexPath, const std::string& pixelPath);

    // Load from source code strings
    bool LoadFromSource(const std::string& vertexSource, const std::string& pixelSource,
                       const std::string& vsEntryPoint = "VSMain",
                       const std::string& psEntryPoint = "PSMain");

    // Bind shader for rendering
    void Bind();
    void Unbind();

    // Get input layout (for vertex attributes)
    ID3D11InputLayout* GetInputLayout() const { return m_InputLayout.Get(); }

private:
    bool CompileShader(const std::string& source, const std::string& entryPoint,
                      const std::string& target, ID3DBlob** outBlob);

    bool CreateInputLayout(ID3DBlob* vertexShaderBlob);

    Renderer* m_Renderer;

    ComPtr<ID3D11VertexShader> m_VertexShader;
    ComPtr<ID3D11PixelShader> m_PixelShader;
    ComPtr<ID3D11InputLayout> m_InputLayout;
};

// Constant buffer helper
template<typename T>
class ConstantBuffer {
public:
    ConstantBuffer(Renderer* renderer) : m_Renderer(renderer), m_Buffer(nullptr) {}

    bool Create() {
        D3D11_BUFFER_DESC desc = {};
        desc.ByteWidth = sizeof(T);
        desc.Usage = D3D11_USAGE_DYNAMIC;
        desc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
        desc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;

        HRESULT hr = m_Renderer->GetDevice()->CreateBuffer(&desc, nullptr, &m_Buffer);
        return SUCCEEDED(hr);
    }

    void Update(const T& data) {
        if (!m_Buffer) return;

        D3D11_MAPPED_SUBRESOURCE mappedResource;
        HRESULT hr = m_Renderer->GetContext()->Map(m_Buffer.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &mappedResource);
        if (SUCCEEDED(hr)) {
            memcpy(mappedResource.pData, &data, sizeof(T));
            m_Renderer->GetContext()->Unmap(m_Buffer.Get(), 0);
        }
    }

    void BindVS(UINT slot) {
        m_Renderer->GetContext()->VSSetConstantBuffers(slot, 1, m_Buffer.GetAddressOf());
    }

    void BindPS(UINT slot) {
        m_Renderer->GetContext()->PSSetConstantBuffers(slot, 1, m_Buffer.GetAddressOf());
    }

    ID3D11Buffer* Get() const { return m_Buffer.Get(); }

private:
    Renderer* m_Renderer;
    ComPtr<ID3D11Buffer> m_Buffer;
};

} // namespace OsmosEngine
