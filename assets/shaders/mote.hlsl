// Constant buffer for transformation matrices
cbuffer TransformBuffer : register(b0)
{
    matrix viewProjection;
    float2 worldPosition;
    float radius;
    float padding;
};

// Constant buffer for mote color
cbuffer ColorBuffer : register(b1)
{
    float4 moteColor;
};

// Vertex input structure
struct VS_INPUT
{
    float3 position : POSITION;
    float2 texCoord : TEXCOORD0;
    float4 color : COLOR;
};

// Vertex output / Pixel input structure
struct PS_INPUT
{
    float4 position : SV_POSITION;
    float2 texCoord : TEXCOORD0;
    float4 color : COLOR;
};

// Vertex Shader
PS_INPUT VSMain(VS_INPUT input)
{
    PS_INPUT output;

    // Scale vertex by radius and translate to world position
    float3 worldPos = input.position * float3(radius, radius, 1.0);
    worldPos.xy += worldPosition;

    // Transform to clip space
    output.position = mul(float4(worldPos, 1.0), viewProjection);
    output.texCoord = input.texCoord;
    output.color = input.color;

    return output;
}

// Pixel Shader - Creates soft glowing circle
float4 PSMain(PS_INPUT input) : SV_TARGET
{
    // Convert tex coords from [0,1] to [-1,1] (center at origin)
    float2 centered = input.texCoord * 2.0 - 1.0;
    float dist = length(centered);

    // Create soft circle with smooth falloff
    // smoothstep creates a smooth transition from 1 to 0
    float alpha = 1.0 - smoothstep(0.0, 1.0, dist);

    // Apply power to make the glow more pronounced
    // Higher power = sharper falloff, more concentrated glow
    alpha = pow(alpha, 1.5);

    // Core glow effect - make center brighter for HDR bloom
    // This creates the "overbright" values that bloom will pick up
    float coreBrightness = 1.0 + 0.8 * (1.0 - dist * dist);

    // Use mote color from constant buffer instead of vertex color
    float3 finalColor = moteColor.rgb * coreBrightness;

    return float4(finalColor, alpha * moteColor.a);
}

// Alternative pixel shader for additive particles
float4 PSMainAdditive(PS_INPUT input) : SV_TARGET
{
    float2 centered = input.texCoord * 2.0 - 1.0;
    float dist = length(centered);

    // Sharper falloff for particles
    float alpha = 1.0 - dist;
    alpha = saturate(alpha);
    alpha = pow(alpha, 3.0);

    // Bright core for additive blending
    float3 color = input.color.rgb * (2.0 - dist);

    return float4(color * alpha, 1.0);
}
