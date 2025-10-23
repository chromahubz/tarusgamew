# HLSL Shader Reference - Osmos Glowing Motes

## Overview

This document explains the shader techniques used to create the signature Osmos soft glowing effect.

---

## Mote Shader - Visual Breakdown

### The Core Algorithm

```
Input: Texture coordinates [0,1] × [0,1]
       ↓
Step 1: Convert to centered space [-1,1] × [-1,1]
       ↓
Step 2: Calculate distance from center
       ↓
Step 3: Apply smooth falloff (smoothstep)
       ↓
Step 4: Shape with power curve
       ↓
Step 5: Add HDR core brightness
       ↓
Output: Soft glowing circle with overbright center
```

---

## Pixel Shader Breakdown

```hlsl
float4 PSMain(PS_INPUT input) : SV_TARGET
{
    // 1. Center texture coordinates
    float2 centered = input.texCoord * 2.0 - 1.0;
    // (0.5, 0.5) → (0, 0) center
    // (0, 0) → (-1, -1) top-left
    // (1, 1) → (1, 1) bottom-right

    // 2. Distance from center
    float dist = length(centered);
    // dist = 0.0 at center
    // dist = 1.0 at edge midpoints
    // dist = 1.414 at corners

    // 3. Smooth falloff
    float alpha = 1.0 - smoothstep(0.0, 1.0, dist);
    // Smooth transition from full opacity to transparent

    // 4. Power curve (adjusts sharpness)
    alpha = pow(alpha, 1.5);
    // Lower power = softer glow
    // Higher power = sharper glow

    // 5. HDR brightness for bloom
    float coreBrightness = 1.0 + 0.8 * (1.0 - dist * dist);
    // Center: 1.8 (overbright for bloom)
    // Edge: 1.0

    // 6. Final color
    float3 finalColor = input.color.rgb * coreBrightness;
    return float4(finalColor, alpha * input.color.a);
}
```

---

## Parameter Tuning

### Alpha Falloff Power

```hlsl
alpha = pow(alpha, POWER);
```

| Power | Visual Effect |
|-------|---------------|
| 0.5 | Very soft, cloud-like |
| 1.0 | Linear falloff |
| **1.5** | **Recommended** - soft with defined edge |
| 2.0 | Sharper, more defined |
| 3.0 | Very sharp, almost hard edge |

### Core Brightness

```hlsl
coreBrightness = 1.0 + INTENSITY * (1.0 - dist * dist);
```

| Intensity | Effect |
|-----------|--------|
| 0.0 | No glow, flat |
| 0.5 | Subtle glow |
| **0.8** | **Recommended** - noticeable |
| 1.5 | Strong bloom potential |
| 3.0 | Extreme overbright |

---

## Common Variations

### 1. Gaussian Blob
```hlsl
float gaussian = exp(-(dist * dist) / 0.5);
return float4(color.rgb * gaussian, gaussian);
```

### 2. Pulsing Effect
```hlsl
float pulse = 1.0 + 0.2 * sin(time * speed);
alpha *= pulse;
```

### 3. Rim Lighting
```hlsl
float rim = smoothstep(0.7, 1.0, dist) * smoothstep(1.0, 0.7, dist);
coreBrightness += rim * 2.0;
```

---

## Performance

**Total Cost**: ~15 ALU instructions per pixel (very efficient!)

**Optimizations:**
- Early discard: `if (alpha < 0.01) discard;`
- Use built-in functions (smoothstep, pow)
- Avoid texture samples when possible

---

**Experiment and create beautiful effects! ✨**
