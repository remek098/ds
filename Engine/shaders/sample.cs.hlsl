#include "common.hlsli"

#ifdef __spirv__
[[vk::binding(3, 0)]]
#endif
RWTexture2D<float4> gOutputTex : register(u3, space0);

[numthreads(8, 8, 1)]
void main(uint3 dispatchThreadID : SV_DispatchThreadID)
{
    uint width = 0;
    uint height = 0;
    gOutputTex.GetDimensions(width, height);

    if (dispatchThreadID.x >= width || dispatchThreadID.y >= height)
    {
        return;
    }

    float2 uv = (float2(dispatchThreadID.xy) + 0.5) / float2(width, height);
    float4 sampleColor = gAlbedoTex.SampleLevel(gLinearSampler, uv, 0.0);
    float3 tinted = ComputeTint(sampleColor.rgb, 1.5);

    gOutputTex[dispatchThreadID.xy] = float4(tinted, sampleColor.a);
}