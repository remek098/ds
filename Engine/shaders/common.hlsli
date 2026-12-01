#ifndef DS_COMMON_HLSLI
#define DS_COMMON_HLSLI

cbuffer FrameData : register(b0, space0)
{
    float4x4 viewProj;
    float3   cameraPos;
    float    time;
};

// Explicit Vulkan descriptor set 0, binding 1 (matches D3D12 register t1)
[[vk::binding(1, 0)]] Texture2D<float4> gAlbedoTex     : register(t1, space0);

// Explicit Vulkan descriptor set 0, binding 2 (matches D3D12 register s2)
[[vk::binding(2, 0)]] SamplerState     gLinearSampler : register(s2, space0);

float3 ComputeTint(float3 baseColor, float pulseSpeed)
{
    float wave = 0.5 + 0.5 * sin(time * pulseSpeed);
    return baseColor * lerp(0.85, 1.15, wave);
}

#endif // DS_COMMON_HLSLI