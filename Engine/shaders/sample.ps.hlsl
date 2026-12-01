#include "common.hlsli"

struct PSInput
{
    float4 position : SV_Position;
    float2 uv       : TEXCOORD0;
    float3 normal   : TEXCOORD1;
};

float4 main(PSInput input) : SV_Target
{
    float4 texSample = gAlbedoTex.Sample(gLinearSampler, input.uv);

    float3 N = normalize(input.normal);
    float3 L = normalize(float3(0.5, 0.8, 0.3));
    float ndotl = saturate(dot(N, L));

    float3 lit = texSample.rgb * (0.2 + 0.8 * ndotl);
    lit = ComputeTint(lit, 2.0);

    return float4(lit, texSample.a);
}