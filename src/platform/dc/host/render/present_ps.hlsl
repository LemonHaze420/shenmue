SamplerState s0 : register(s0);
Texture2D<float4> t8 : register(t8);

float4 main(float2 uv : TEXCOORD0) : SV_Target0 {
    const float4 colour = t8.Sample(s0, uv);
    const float3 targetRGB = colour.rgb <= 0.04045f ? colour.rgb / 12.92f : pow(max((colour.rgb + 0.055f) / 1.055f, 0.0f), 2.4f);
    return float4(targetRGB, colour.a);
}
