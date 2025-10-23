// Fullscreen quad shaders for post-processing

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
};

// Simple fullscreen quad vertex shader
PS_INPUT VSMain(VS_INPUT input)
{
    PS_INPUT output;
    output.position = float4(input.position, 1.0);
    output.texCoord = input.texCoord;
    return output;
}

// Bright pass extraction
Texture2D sceneTexture : register(t0);
SamplerState samplerState : register(s0);

cbuffer BrightPassParams : register(b0)
{
    float threshold;
    float softThreshold;
    float2 padding1;
};

float4 PSBrightPass(PS_INPUT input) : SV_TARGET
{
    float4 color = sceneTexture.Sample(samplerState, input.texCoord);

    // Calculate luminance
    float luminance = dot(color.rgb, float3(0.2126, 0.7152, 0.0722));

    // Soft threshold
    float brightness = smoothstep(threshold - softThreshold,
                                  threshold + softThreshold,
                                  luminance);

    return color * brightness;
}

// Gaussian blur (separable)
cbuffer BlurParams : register(b0)
{
    float2 texelSize;
    float2 direction;  // (1,0) for horizontal, (0,1) for vertical
};

float4 PSBlur(PS_INPUT input) : SV_TARGET
{
    // 9-tap Gaussian blur
    float weights[5] = { 0.227027, 0.1945946, 0.1216216, 0.054054, 0.016216 };

    float3 result = sceneTexture.Sample(samplerState, input.texCoord).rgb * weights[0];

    for (int i = 1; i < 5; i++)
    {
        float2 offset = direction * texelSize * float(i);
        result += sceneTexture.Sample(samplerState, input.texCoord + offset).rgb * weights[i];
        result += sceneTexture.Sample(samplerState, input.texCoord - offset).rgb * weights[i];
    }

    return float4(result, 1.0);
}

// Bloom composite
Texture2D bloomTexture : register(t1);

cbuffer CompositeParams : register(b0)
{
    float bloomIntensity;
    float exposure;
    float2 padding2;
};

float4 PSComposite(PS_INPUT input) : SV_TARGET
{
    float3 scene = sceneTexture.Sample(samplerState, input.texCoord).rgb;
    float3 bloom = bloomTexture.Sample(samplerState, input.texCoord).rgb;

    // Additive bloom
    float3 result = scene + bloom * bloomIntensity;

    // Exposure
    result *= exposure;

    // Reinhard tone mapping
    result = result / (result + 1.0);

    // Gamma correction
    result = pow(result, 1.0 / 2.2);

    return float4(result, 1.0);
}

// Simple passthrough for debugging
float4 PSPassthrough(PS_INPUT input) : SV_TARGET
{
    return sceneTexture.Sample(samplerState, input.texCoord);
}
