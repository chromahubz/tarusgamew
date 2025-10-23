#include "Shader.h"
#include "Renderer.h"
#include <iostream>
#include <fstream>
#include <sstream>

#pragma comment(lib, "d3dcompiler.lib")

namespace OsmosEngine {

Shader::Shader(Renderer* renderer)
    : m_Renderer(renderer)
{
}

Shader::~Shader() {
}

bool Shader::LoadFromFile(const std::string& vertexPath, const std::string& pixelPath) {
    // Read vertex shader
    std::ifstream vsFile(vertexPath);
    if (!vsFile.is_open()) {
        std::cerr << "Failed to open vertex shader: " << vertexPath << std::endl;
        return false;
    }
    std::stringstream vsStream;
    vsStream << vsFile.rdbuf();
    std::string vsSource = vsStream.str();

    // Read pixel shader
    std::ifstream psFile(pixelPath);
    if (!psFile.is_open()) {
        std::cerr << "Failed to open pixel shader: " << pixelPath << std::endl;
        return false;
    }
    std::stringstream psStream;
    psStream << psFile.rdbuf();
    std::string psSource = psStream.str();

    return LoadFromSource(vsSource, psSource);
}

bool Shader::LoadFromSource(const std::string& vertexSource, const std::string& pixelSource,
                            const std::string& vsEntryPoint, const std::string& psEntryPoint) {
    // Compile vertex shader
    ComPtr<ID3DBlob> vsBlob;
    if (!CompileShader(vertexSource, vsEntryPoint, "vs_5_0", &vsBlob)) {
        std::cerr << "Failed to compile vertex shader" << std::endl;
        return false;
    }

    HRESULT hr = m_Renderer->GetDevice()->CreateVertexShader(
        vsBlob->GetBufferPointer(),
        vsBlob->GetBufferSize(),
        nullptr,
        &m_VertexShader
    );

    if (FAILED(hr)) {
        std::cerr << "Failed to create vertex shader" << std::endl;
        return false;
    }

    // Create input layout from vertex shader reflection
    if (!CreateInputLayout(vsBlob.Get())) {
        std::cerr << "Failed to create input layout" << std::endl;
        return false;
    }

    // Compile pixel shader
    ComPtr<ID3DBlob> psBlob;
    if (!CompileShader(pixelSource, psEntryPoint, "ps_5_0", &psBlob)) {
        std::cerr << "Failed to compile pixel shader" << std::endl;
        return false;
    }

    hr = m_Renderer->GetDevice()->CreatePixelShader(
        psBlob->GetBufferPointer(),
        psBlob->GetBufferSize(),
        nullptr,
        &m_PixelShader
    );

    if (FAILED(hr)) {
        std::cerr << "Failed to create pixel shader" << std::endl;
        return false;
    }

    std::cout << "Shaders compiled and created successfully" << std::endl;
    return true;
}

bool Shader::CompileShader(const std::string& source, const std::string& entryPoint,
                          const std::string& target, ID3DBlob** outBlob) {
    UINT flags = D3DCOMPILE_ENABLE_STRICTNESS;
#ifdef _DEBUG
    flags |= D3DCOMPILE_DEBUG | D3DCOMPILE_SKIP_OPTIMIZATION;
#endif

    ComPtr<ID3DBlob> errorBlob;
    HRESULT hr = D3DCompile(
        source.c_str(),
        source.length(),
        nullptr,            // Source name (optional)
        nullptr,            // Defines
        nullptr,            // Include handler
        entryPoint.c_str(),
        target.c_str(),
        flags,
        0,
        outBlob,
        &errorBlob
    );

    if (FAILED(hr)) {
        if (errorBlob) {
            std::cerr << "Shader compilation error: "
                      << static_cast<const char*>(errorBlob->GetBufferPointer())
                      << std::endl;
        }
        return false;
    }

    return true;
}

bool Shader::CreateInputLayout(ID3DBlob* vertexShaderBlob) {
    // Define standard input layout for our 2D sprites
    D3D11_INPUT_ELEMENT_DESC layout[] = {
        { "POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0 },
        { "TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT, 0, 12, D3D11_INPUT_PER_VERTEX_DATA, 0 },
        { "COLOR", 0, DXGI_FORMAT_R32G32B32A32_FLOAT, 0, 20, D3D11_INPUT_PER_VERTEX_DATA, 0 },
    };

    HRESULT hr = m_Renderer->GetDevice()->CreateInputLayout(
        layout,
        _countof(layout),
        vertexShaderBlob->GetBufferPointer(),
        vertexShaderBlob->GetBufferSize(),
        &m_InputLayout
    );

    return SUCCEEDED(hr);
}

void Shader::Bind() {
    auto context = m_Renderer->GetContext();
    context->VSSetShader(m_VertexShader.Get(), nullptr, 0);
    context->PSSetShader(m_PixelShader.Get(), nullptr, 0);
    context->IASetInputLayout(m_InputLayout.Get());
}

void Shader::Unbind() {
    auto context = m_Renderer->GetContext();
    context->VSSetShader(nullptr, nullptr, 0);
    context->PSSetShader(nullptr, nullptr, 0);
    context->IASetInputLayout(nullptr);
}

} // namespace OsmosEngine
