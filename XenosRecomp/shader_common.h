#ifndef SHADER_COMMON_H_INCLUDED
#define SHADER_COMMON_H_INCLUDED

#define SPEC_CONSTANT_R11G11B10_NORMAL  (1 << 0)
#define SPEC_CONSTANT_ALPHA_TEST        (1 << 1)

#ifdef UNLEASHED_RECOMP
    #define SPEC_CONSTANT_BICUBIC_GI_FILTER (1 << 2)
    #define SPEC_CONSTANT_ALPHA_TO_COVERAGE (1 << 3)
    #define SPEC_CONSTANT_REVERSE_Z         (1 << 4)
#endif

#if !defined(__cplusplus) || defined(__INTELLISENSE__)

#define FLT_MIN asfloat(0xff7fffff)
#define FLT_MAX asfloat(0x7f7fffff)

#ifdef __spirv__

struct PushConstants
{
    uint64_t VertexShaderConstants;
    uint64_t PixelShaderConstants;
    uint64_t SharedConstants;
};

[[vk::push_constant]] ConstantBuffer<PushConstants> g_PushConstants;

#define g_Booleans                 vk::RawBufferLoad<uint>(g_PushConstants.SharedConstants + 256)
#define g_SwappedTexcoords         vk::RawBufferLoad<uint>(g_PushConstants.SharedConstants + 260)
#define g_HalfPixelOffset          vk::RawBufferLoad<float2>(g_PushConstants.SharedConstants + 264)
#define g_AlphaThreshold           vk::RawBufferLoad<float>(g_PushConstants.SharedConstants + 272)

[[vk::constant_id(0)]] const uint g_SpecConstants = 0;

#define g_SpecConstants() g_SpecConstants

#else

#ifdef XENOS_RECOMP_DXBC
#define DEFINE_SHARED_CONSTANTS \
    uint g_Booleans : packoffset(c16.x); \
    uint g_SwappedTexcoords : packoffset(c16.y); \
    float2 g_HalfPixelOffset : packoffset(c16.z); \
    float g_AlphaThreshold : packoffset(c17.x);
#else
#define DEFINE_SHARED_CONSTANTS() \
    uint g_Booleans : packoffset(c16.x); \
    uint g_SwappedTexcoords : packoffset(c16.y); \
    float2 g_HalfPixelOffset : packoffset(c16.z); \
    float g_AlphaThreshold : packoffset(c17.x);
#endif

#ifdef XENOS_RECOMP_DXBC
uint g_SpecConstants() { return XENOS_RECOMP_SPEC_CONSTANTS; }
#else
uint g_SpecConstants();
#endif

#endif

Texture2D<float4> g_Texture2DDescriptorHeap[] : register(t0, space0);
Texture3D<float4> g_Texture3DDescriptorHeap[] : register(t0, space1);
TextureCube<float4> g_TextureCubeDescriptorHeap[] : register(t0, space2);
SamplerState g_SamplerDescriptorHeap[] : register(s0, space3);

#ifdef XENOS_RECOMP_DXBC
float4 sample2DWithSampler(Texture2D<float4> sampledTexture, uint samplerDescriptorIndex, float2 texCoord)
{
    if (samplerDescriptorIndex == 0) return sampledTexture.Sample(g_SamplerDescriptorHeap[0], texCoord);
    else if (samplerDescriptorIndex == 1) return sampledTexture.Sample(g_SamplerDescriptorHeap[1], texCoord);
    else if (samplerDescriptorIndex == 2) return sampledTexture.Sample(g_SamplerDescriptorHeap[2], texCoord);
    else if (samplerDescriptorIndex == 3) return sampledTexture.Sample(g_SamplerDescriptorHeap[3], texCoord);
    else if (samplerDescriptorIndex == 4) return sampledTexture.Sample(g_SamplerDescriptorHeap[4], texCoord);
    else if (samplerDescriptorIndex == 5) return sampledTexture.Sample(g_SamplerDescriptorHeap[5], texCoord);
    else if (samplerDescriptorIndex == 6) return sampledTexture.Sample(g_SamplerDescriptorHeap[6], texCoord);
    else if (samplerDescriptorIndex == 7) return sampledTexture.Sample(g_SamplerDescriptorHeap[7], texCoord);
    else if (samplerDescriptorIndex == 8) return sampledTexture.Sample(g_SamplerDescriptorHeap[8], texCoord);
    else if (samplerDescriptorIndex == 9) return sampledTexture.Sample(g_SamplerDescriptorHeap[9], texCoord);
    else if (samplerDescriptorIndex == 10) return sampledTexture.Sample(g_SamplerDescriptorHeap[10], texCoord);
    else if (samplerDescriptorIndex == 11) return sampledTexture.Sample(g_SamplerDescriptorHeap[11], texCoord);
    else if (samplerDescriptorIndex == 12) return sampledTexture.Sample(g_SamplerDescriptorHeap[12], texCoord);
    else if (samplerDescriptorIndex == 13) return sampledTexture.Sample(g_SamplerDescriptorHeap[13], texCoord);
    else if (samplerDescriptorIndex == 14) return sampledTexture.Sample(g_SamplerDescriptorHeap[14], texCoord);
    else if (samplerDescriptorIndex == 15) return sampledTexture.Sample(g_SamplerDescriptorHeap[15], texCoord);
    return sampledTexture.Sample(g_SamplerDescriptorHeap[0], texCoord);
}

float4 sample3DWithSampler(Texture3D<float4> sampledTexture, uint samplerDescriptorIndex, float3 texCoord)
{
    if (samplerDescriptorIndex == 0) return sampledTexture.Sample(g_SamplerDescriptorHeap[0], texCoord);
    else if (samplerDescriptorIndex == 1) return sampledTexture.Sample(g_SamplerDescriptorHeap[1], texCoord);
    else if (samplerDescriptorIndex == 2) return sampledTexture.Sample(g_SamplerDescriptorHeap[2], texCoord);
    else if (samplerDescriptorIndex == 3) return sampledTexture.Sample(g_SamplerDescriptorHeap[3], texCoord);
    else if (samplerDescriptorIndex == 4) return sampledTexture.Sample(g_SamplerDescriptorHeap[4], texCoord);
    else if (samplerDescriptorIndex == 5) return sampledTexture.Sample(g_SamplerDescriptorHeap[5], texCoord);
    else if (samplerDescriptorIndex == 6) return sampledTexture.Sample(g_SamplerDescriptorHeap[6], texCoord);
    else if (samplerDescriptorIndex == 7) return sampledTexture.Sample(g_SamplerDescriptorHeap[7], texCoord);
    else if (samplerDescriptorIndex == 8) return sampledTexture.Sample(g_SamplerDescriptorHeap[8], texCoord);
    else if (samplerDescriptorIndex == 9) return sampledTexture.Sample(g_SamplerDescriptorHeap[9], texCoord);
    else if (samplerDescriptorIndex == 10) return sampledTexture.Sample(g_SamplerDescriptorHeap[10], texCoord);
    else if (samplerDescriptorIndex == 11) return sampledTexture.Sample(g_SamplerDescriptorHeap[11], texCoord);
    else if (samplerDescriptorIndex == 12) return sampledTexture.Sample(g_SamplerDescriptorHeap[12], texCoord);
    else if (samplerDescriptorIndex == 13) return sampledTexture.Sample(g_SamplerDescriptorHeap[13], texCoord);
    else if (samplerDescriptorIndex == 14) return sampledTexture.Sample(g_SamplerDescriptorHeap[14], texCoord);
    else if (samplerDescriptorIndex == 15) return sampledTexture.Sample(g_SamplerDescriptorHeap[15], texCoord);
    return sampledTexture.Sample(g_SamplerDescriptorHeap[0], texCoord);
}

float4 sampleCubeWithSampler(TextureCube<float4> sampledTexture, uint samplerDescriptorIndex, float3 texCoord)
{
    if (samplerDescriptorIndex == 0) return sampledTexture.Sample(g_SamplerDescriptorHeap[0], texCoord);
    else if (samplerDescriptorIndex == 1) return sampledTexture.Sample(g_SamplerDescriptorHeap[1], texCoord);
    else if (samplerDescriptorIndex == 2) return sampledTexture.Sample(g_SamplerDescriptorHeap[2], texCoord);
    else if (samplerDescriptorIndex == 3) return sampledTexture.Sample(g_SamplerDescriptorHeap[3], texCoord);
    else if (samplerDescriptorIndex == 4) return sampledTexture.Sample(g_SamplerDescriptorHeap[4], texCoord);
    else if (samplerDescriptorIndex == 5) return sampledTexture.Sample(g_SamplerDescriptorHeap[5], texCoord);
    else if (samplerDescriptorIndex == 6) return sampledTexture.Sample(g_SamplerDescriptorHeap[6], texCoord);
    else if (samplerDescriptorIndex == 7) return sampledTexture.Sample(g_SamplerDescriptorHeap[7], texCoord);
    else if (samplerDescriptorIndex == 8) return sampledTexture.Sample(g_SamplerDescriptorHeap[8], texCoord);
    else if (samplerDescriptorIndex == 9) return sampledTexture.Sample(g_SamplerDescriptorHeap[9], texCoord);
    else if (samplerDescriptorIndex == 10) return sampledTexture.Sample(g_SamplerDescriptorHeap[10], texCoord);
    else if (samplerDescriptorIndex == 11) return sampledTexture.Sample(g_SamplerDescriptorHeap[11], texCoord);
    else if (samplerDescriptorIndex == 12) return sampledTexture.Sample(g_SamplerDescriptorHeap[12], texCoord);
    else if (samplerDescriptorIndex == 13) return sampledTexture.Sample(g_SamplerDescriptorHeap[13], texCoord);
    else if (samplerDescriptorIndex == 14) return sampledTexture.Sample(g_SamplerDescriptorHeap[14], texCoord);
    else if (samplerDescriptorIndex == 15) return sampledTexture.Sample(g_SamplerDescriptorHeap[15], texCoord);
    return sampledTexture.Sample(g_SamplerDescriptorHeap[0], texCoord);
}

#else
float4 sample2DWithSampler(Texture2D<float4> sampledTexture, uint samplerDescriptorIndex, float2 texCoord)
{
    return sampledTexture.Sample(g_SamplerDescriptorHeap[samplerDescriptorIndex], texCoord);
}

float4 sample3DWithSampler(Texture3D<float4> sampledTexture, uint samplerDescriptorIndex, float3 texCoord)
{
    return sampledTexture.Sample(g_SamplerDescriptorHeap[samplerDescriptorIndex], texCoord);
}

float4 sampleCubeWithSampler(TextureCube<float4> sampledTexture, uint samplerDescriptorIndex, float3 texCoord)
{
    return sampledTexture.Sample(g_SamplerDescriptorHeap[samplerDescriptorIndex], texCoord);
}
#endif

uint2 getTexture2DDimensions(Texture2D<float4> sampledTexture)
{
    uint2 dimensions;
    sampledTexture.GetDimensions(dimensions.x, dimensions.y);
    return dimensions;
}

#ifdef XENOS_RECOMP_DXBC
float4 tfetch2DWithTexture(Texture2D<float4> sampledTexture, uint samplerDescriptorIndex, float2 texCoord, float2 offset)
{
    return sample2DWithSampler(
        sampledTexture, samplerDescriptorIndex,
        texCoord + offset / getTexture2DDimensions(sampledTexture));
}

float4 tfetch2D(uint resourceDescriptorIndex, uint samplerDescriptorIndex, float2 texCoord, float2 offset)
{
    if (resourceDescriptorIndex == 0) return tfetch2DWithTexture(g_Texture2DDescriptorHeap[0], samplerDescriptorIndex, texCoord, offset);
    else if (resourceDescriptorIndex == 1) return tfetch2DWithTexture(g_Texture2DDescriptorHeap[1], samplerDescriptorIndex, texCoord, offset);
    else if (resourceDescriptorIndex == 2) return tfetch2DWithTexture(g_Texture2DDescriptorHeap[2], samplerDescriptorIndex, texCoord, offset);
    else if (resourceDescriptorIndex == 3) return tfetch2DWithTexture(g_Texture2DDescriptorHeap[3], samplerDescriptorIndex, texCoord, offset);
    else if (resourceDescriptorIndex == 4) return tfetch2DWithTexture(g_Texture2DDescriptorHeap[4], samplerDescriptorIndex, texCoord, offset);
    else if (resourceDescriptorIndex == 5) return tfetch2DWithTexture(g_Texture2DDescriptorHeap[5], samplerDescriptorIndex, texCoord, offset);
    else if (resourceDescriptorIndex == 6) return tfetch2DWithTexture(g_Texture2DDescriptorHeap[6], samplerDescriptorIndex, texCoord, offset);
    else if (resourceDescriptorIndex == 7) return tfetch2DWithTexture(g_Texture2DDescriptorHeap[7], samplerDescriptorIndex, texCoord, offset);
    else if (resourceDescriptorIndex == 8) return tfetch2DWithTexture(g_Texture2DDescriptorHeap[8], samplerDescriptorIndex, texCoord, offset);
    else if (resourceDescriptorIndex == 9) return tfetch2DWithTexture(g_Texture2DDescriptorHeap[9], samplerDescriptorIndex, texCoord, offset);
    else if (resourceDescriptorIndex == 10) return tfetch2DWithTexture(g_Texture2DDescriptorHeap[10], samplerDescriptorIndex, texCoord, offset);
    else if (resourceDescriptorIndex == 11) return tfetch2DWithTexture(g_Texture2DDescriptorHeap[11], samplerDescriptorIndex, texCoord, offset);
    else if (resourceDescriptorIndex == 12) return tfetch2DWithTexture(g_Texture2DDescriptorHeap[12], samplerDescriptorIndex, texCoord, offset);
    else if (resourceDescriptorIndex == 13) return tfetch2DWithTexture(g_Texture2DDescriptorHeap[13], samplerDescriptorIndex, texCoord, offset);
    else if (resourceDescriptorIndex == 14) return tfetch2DWithTexture(g_Texture2DDescriptorHeap[14], samplerDescriptorIndex, texCoord, offset);
    else if (resourceDescriptorIndex == 15) return tfetch2DWithTexture(g_Texture2DDescriptorHeap[15], samplerDescriptorIndex, texCoord, offset);
    return tfetch2DWithTexture(g_Texture2DDescriptorHeap[0], samplerDescriptorIndex, texCoord, offset);
}

float2 getWeights2DWithTexture(Texture2D<float4> sampledTexture, float2 texCoord, float2 offset)
{
    return select(isnan(texCoord), 0.0, frac(texCoord * getTexture2DDimensions(sampledTexture) + offset - 0.5));
}

float2 getWeights2D(uint resourceDescriptorIndex, uint samplerDescriptorIndex, float2 texCoord, float2 offset)
{
    if (resourceDescriptorIndex == 0) return getWeights2DWithTexture(g_Texture2DDescriptorHeap[0], texCoord, offset);
    else if (resourceDescriptorIndex == 1) return getWeights2DWithTexture(g_Texture2DDescriptorHeap[1], texCoord, offset);
    else if (resourceDescriptorIndex == 2) return getWeights2DWithTexture(g_Texture2DDescriptorHeap[2], texCoord, offset);
    else if (resourceDescriptorIndex == 3) return getWeights2DWithTexture(g_Texture2DDescriptorHeap[3], texCoord, offset);
    else if (resourceDescriptorIndex == 4) return getWeights2DWithTexture(g_Texture2DDescriptorHeap[4], texCoord, offset);
    else if (resourceDescriptorIndex == 5) return getWeights2DWithTexture(g_Texture2DDescriptorHeap[5], texCoord, offset);
    else if (resourceDescriptorIndex == 6) return getWeights2DWithTexture(g_Texture2DDescriptorHeap[6], texCoord, offset);
    else if (resourceDescriptorIndex == 7) return getWeights2DWithTexture(g_Texture2DDescriptorHeap[7], texCoord, offset);
    else if (resourceDescriptorIndex == 8) return getWeights2DWithTexture(g_Texture2DDescriptorHeap[8], texCoord, offset);
    else if (resourceDescriptorIndex == 9) return getWeights2DWithTexture(g_Texture2DDescriptorHeap[9], texCoord, offset);
    else if (resourceDescriptorIndex == 10) return getWeights2DWithTexture(g_Texture2DDescriptorHeap[10], texCoord, offset);
    else if (resourceDescriptorIndex == 11) return getWeights2DWithTexture(g_Texture2DDescriptorHeap[11], texCoord, offset);
    else if (resourceDescriptorIndex == 12) return getWeights2DWithTexture(g_Texture2DDescriptorHeap[12], texCoord, offset);
    else if (resourceDescriptorIndex == 13) return getWeights2DWithTexture(g_Texture2DDescriptorHeap[13], texCoord, offset);
    else if (resourceDescriptorIndex == 14) return getWeights2DWithTexture(g_Texture2DDescriptorHeap[14], texCoord, offset);
    else if (resourceDescriptorIndex == 15) return getWeights2DWithTexture(g_Texture2DDescriptorHeap[15], texCoord, offset);
    return getWeights2DWithTexture(g_Texture2DDescriptorHeap[0], texCoord, offset);
}

#else
float4 tfetch2D(uint resourceDescriptorIndex, uint samplerDescriptorIndex, float2 texCoord, float2 offset)
{
    Texture2D<float4> sampledTexture = g_Texture2DDescriptorHeap[resourceDescriptorIndex];
    return sample2DWithSampler(
        sampledTexture, samplerDescriptorIndex,
        texCoord + offset / getTexture2DDimensions(sampledTexture));
}

float2 getWeights2D(uint resourceDescriptorIndex, uint samplerDescriptorIndex, float2 texCoord, float2 offset)
{
    Texture2D<float4> sampledTexture = g_Texture2DDescriptorHeap[resourceDescriptorIndex];
    return select(isnan(texCoord), 0.0, frac(texCoord * getTexture2DDimensions(sampledTexture) + offset - 0.5));
}

#endif

float w0(float a)
{
    return (1.0f / 6.0f) * (a * (a * (-a + 3.0f) - 3.0f) + 1.0f);
}

float w1(float a)
{
    return (1.0f / 6.0f) * (a * a * (3.0f * a - 6.0f) + 4.0f);
}

float w2(float a)
{
    return (1.0f / 6.0f) * (a * (a * (-3.0f * a + 3.0f) + 3.0f) + 1.0f);
}

float w3(float a)
{
    return (1.0f / 6.0f) * (a * a * a);
}

float g0(float a)
{
    return w0(a) + w1(a);
}

float g1(float a)
{
    return w2(a) + w3(a);
}

float h0(float a)
{
    return -1.0f + w1(a) / (w0(a) + w1(a)) + 0.5f;
}

float h1(float a)
{
    return 1.0f + w3(a) / (w2(a) + w3(a)) + 0.5f;
}

#ifdef XENOS_RECOMP_DXBC
float4 tfetch2DBicubicWithTexture(Texture2D<float4> sampledTexture, uint samplerDescriptorIndex, float2 texCoord, float2 offset)
{
    uint2 dimensions = getTexture2DDimensions(sampledTexture);

    float x = texCoord.x * dimensions.x + offset.x;
    float y = texCoord.y * dimensions.y + offset.y;
    x -= 0.5f;
    y -= 0.5f;
    float px = floor(x);
    float py = floor(y);
    float fx = x - px;
    float fy = y - py;

    float g0x = g0(fx);
    float g1x = g1(fx);
    float h0x = h0(fx);
    float h1x = h1(fx);
    float h0y = h0(fy);
    float h1y = h1(fy);

    float4 r =
        g0(fy) * (g0x * sample2DWithSampler(sampledTexture, samplerDescriptorIndex, float2(px + h0x, py + h0y) / float2(dimensions)) +
            g1x * sample2DWithSampler(sampledTexture, samplerDescriptorIndex, float2(px + h1x, py + h0y) / float2(dimensions))) +
        g1(fy) * (g0x * sample2DWithSampler(sampledTexture, samplerDescriptorIndex, float2(px + h0x, py + h1y) / float2(dimensions)) +
            g1x * sample2DWithSampler(sampledTexture, samplerDescriptorIndex, float2(px + h1x, py + h1y) / float2(dimensions)));

    return r;
}

float4 tfetch2DBicubic(uint resourceDescriptorIndex, uint samplerDescriptorIndex, float2 texCoord, float2 offset)
{
    if (resourceDescriptorIndex == 0) return tfetch2DBicubicWithTexture(g_Texture2DDescriptorHeap[0], samplerDescriptorIndex, texCoord, offset);
    else if (resourceDescriptorIndex == 1) return tfetch2DBicubicWithTexture(g_Texture2DDescriptorHeap[1], samplerDescriptorIndex, texCoord, offset);
    else if (resourceDescriptorIndex == 2) return tfetch2DBicubicWithTexture(g_Texture2DDescriptorHeap[2], samplerDescriptorIndex, texCoord, offset);
    else if (resourceDescriptorIndex == 3) return tfetch2DBicubicWithTexture(g_Texture2DDescriptorHeap[3], samplerDescriptorIndex, texCoord, offset);
    else if (resourceDescriptorIndex == 4) return tfetch2DBicubicWithTexture(g_Texture2DDescriptorHeap[4], samplerDescriptorIndex, texCoord, offset);
    else if (resourceDescriptorIndex == 5) return tfetch2DBicubicWithTexture(g_Texture2DDescriptorHeap[5], samplerDescriptorIndex, texCoord, offset);
    else if (resourceDescriptorIndex == 6) return tfetch2DBicubicWithTexture(g_Texture2DDescriptorHeap[6], samplerDescriptorIndex, texCoord, offset);
    else if (resourceDescriptorIndex == 7) return tfetch2DBicubicWithTexture(g_Texture2DDescriptorHeap[7], samplerDescriptorIndex, texCoord, offset);
    else if (resourceDescriptorIndex == 8) return tfetch2DBicubicWithTexture(g_Texture2DDescriptorHeap[8], samplerDescriptorIndex, texCoord, offset);
    else if (resourceDescriptorIndex == 9) return tfetch2DBicubicWithTexture(g_Texture2DDescriptorHeap[9], samplerDescriptorIndex, texCoord, offset);
    else if (resourceDescriptorIndex == 10) return tfetch2DBicubicWithTexture(g_Texture2DDescriptorHeap[10], samplerDescriptorIndex, texCoord, offset);
    else if (resourceDescriptorIndex == 11) return tfetch2DBicubicWithTexture(g_Texture2DDescriptorHeap[11], samplerDescriptorIndex, texCoord, offset);
    else if (resourceDescriptorIndex == 12) return tfetch2DBicubicWithTexture(g_Texture2DDescriptorHeap[12], samplerDescriptorIndex, texCoord, offset);
    else if (resourceDescriptorIndex == 13) return tfetch2DBicubicWithTexture(g_Texture2DDescriptorHeap[13], samplerDescriptorIndex, texCoord, offset);
    else if (resourceDescriptorIndex == 14) return tfetch2DBicubicWithTexture(g_Texture2DDescriptorHeap[14], samplerDescriptorIndex, texCoord, offset);
    else if (resourceDescriptorIndex == 15) return tfetch2DBicubicWithTexture(g_Texture2DDescriptorHeap[15], samplerDescriptorIndex, texCoord, offset);
    return tfetch2DBicubicWithTexture(g_Texture2DDescriptorHeap[0], samplerDescriptorIndex, texCoord, offset);
}

#else
float4 tfetch2DBicubic(uint resourceDescriptorIndex, uint samplerDescriptorIndex, float2 texCoord, float2 offset)
{
    Texture2D<float4> sampledTexture = g_Texture2DDescriptorHeap[resourceDescriptorIndex];
    uint2 dimensions = getTexture2DDimensions(sampledTexture);

    float x = texCoord.x * dimensions.x + offset.x;
    float y = texCoord.y * dimensions.y + offset.y;
    x -= 0.5f;
    y -= 0.5f;
    float px = floor(x);
    float py = floor(y);
    float fx = x - px;
    float fy = y - py;

    float g0x = g0(fx);
    float g1x = g1(fx);
    float h0x = h0(fx);
    float h1x = h1(fx);
    float h0y = h0(fy);
    float h1y = h1(fy);

    float4 r =
        g0(fy) * (g0x * sample2DWithSampler(sampledTexture, samplerDescriptorIndex, float2(px + h0x, py + h0y) / float2(dimensions)) +
            g1x * sample2DWithSampler(sampledTexture, samplerDescriptorIndex, float2(px + h1x, py + h0y) / float2(dimensions))) +
        g1(fy) * (g0x * sample2DWithSampler(sampledTexture, samplerDescriptorIndex, float2(px + h0x, py + h1y) / float2(dimensions)) +
            g1x * sample2DWithSampler(sampledTexture, samplerDescriptorIndex, float2(px + h1x, py + h1y) / float2(dimensions)));

    return r;
}

#endif

#ifdef XENOS_RECOMP_DXBC
float4 tfetch3D(uint resourceDescriptorIndex, uint samplerDescriptorIndex, float3 texCoord)
{
    if (resourceDescriptorIndex == 0) return sample3DWithSampler(g_Texture3DDescriptorHeap[0], samplerDescriptorIndex, texCoord);
    else if (resourceDescriptorIndex == 1) return sample3DWithSampler(g_Texture3DDescriptorHeap[1], samplerDescriptorIndex, texCoord);
    else if (resourceDescriptorIndex == 2) return sample3DWithSampler(g_Texture3DDescriptorHeap[2], samplerDescriptorIndex, texCoord);
    else if (resourceDescriptorIndex == 3) return sample3DWithSampler(g_Texture3DDescriptorHeap[3], samplerDescriptorIndex, texCoord);
    else if (resourceDescriptorIndex == 4) return sample3DWithSampler(g_Texture3DDescriptorHeap[4], samplerDescriptorIndex, texCoord);
    else if (resourceDescriptorIndex == 5) return sample3DWithSampler(g_Texture3DDescriptorHeap[5], samplerDescriptorIndex, texCoord);
    else if (resourceDescriptorIndex == 6) return sample3DWithSampler(g_Texture3DDescriptorHeap[6], samplerDescriptorIndex, texCoord);
    else if (resourceDescriptorIndex == 7) return sample3DWithSampler(g_Texture3DDescriptorHeap[7], samplerDescriptorIndex, texCoord);
    else if (resourceDescriptorIndex == 8) return sample3DWithSampler(g_Texture3DDescriptorHeap[8], samplerDescriptorIndex, texCoord);
    else if (resourceDescriptorIndex == 9) return sample3DWithSampler(g_Texture3DDescriptorHeap[9], samplerDescriptorIndex, texCoord);
    else if (resourceDescriptorIndex == 10) return sample3DWithSampler(g_Texture3DDescriptorHeap[10], samplerDescriptorIndex, texCoord);
    else if (resourceDescriptorIndex == 11) return sample3DWithSampler(g_Texture3DDescriptorHeap[11], samplerDescriptorIndex, texCoord);
    else if (resourceDescriptorIndex == 12) return sample3DWithSampler(g_Texture3DDescriptorHeap[12], samplerDescriptorIndex, texCoord);
    else if (resourceDescriptorIndex == 13) return sample3DWithSampler(g_Texture3DDescriptorHeap[13], samplerDescriptorIndex, texCoord);
    else if (resourceDescriptorIndex == 14) return sample3DWithSampler(g_Texture3DDescriptorHeap[14], samplerDescriptorIndex, texCoord);
    else if (resourceDescriptorIndex == 15) return sample3DWithSampler(g_Texture3DDescriptorHeap[15], samplerDescriptorIndex, texCoord);
    return sample3DWithSampler(g_Texture3DDescriptorHeap[0], samplerDescriptorIndex, texCoord);
}

struct CubeMapData
{
    float3 cubeMapDirections[2];
    uint cubeMapIndex;
};

float4 tfetchCube(uint resourceDescriptorIndex, uint samplerDescriptorIndex, float3 texCoord, inout CubeMapData cubeMapData)
{
    if (resourceDescriptorIndex == 0) return sampleCubeWithSampler(g_TextureCubeDescriptorHeap[0], samplerDescriptorIndex, cubeMapData.cubeMapDirections[texCoord.z]);
    else if (resourceDescriptorIndex == 1) return sampleCubeWithSampler(g_TextureCubeDescriptorHeap[1], samplerDescriptorIndex, cubeMapData.cubeMapDirections[texCoord.z]);
    else if (resourceDescriptorIndex == 2) return sampleCubeWithSampler(g_TextureCubeDescriptorHeap[2], samplerDescriptorIndex, cubeMapData.cubeMapDirections[texCoord.z]);
    else if (resourceDescriptorIndex == 3) return sampleCubeWithSampler(g_TextureCubeDescriptorHeap[3], samplerDescriptorIndex, cubeMapData.cubeMapDirections[texCoord.z]);
    else if (resourceDescriptorIndex == 4) return sampleCubeWithSampler(g_TextureCubeDescriptorHeap[4], samplerDescriptorIndex, cubeMapData.cubeMapDirections[texCoord.z]);
    else if (resourceDescriptorIndex == 5) return sampleCubeWithSampler(g_TextureCubeDescriptorHeap[5], samplerDescriptorIndex, cubeMapData.cubeMapDirections[texCoord.z]);
    else if (resourceDescriptorIndex == 6) return sampleCubeWithSampler(g_TextureCubeDescriptorHeap[6], samplerDescriptorIndex, cubeMapData.cubeMapDirections[texCoord.z]);
    else if (resourceDescriptorIndex == 7) return sampleCubeWithSampler(g_TextureCubeDescriptorHeap[7], samplerDescriptorIndex, cubeMapData.cubeMapDirections[texCoord.z]);
    else if (resourceDescriptorIndex == 8) return sampleCubeWithSampler(g_TextureCubeDescriptorHeap[8], samplerDescriptorIndex, cubeMapData.cubeMapDirections[texCoord.z]);
    else if (resourceDescriptorIndex == 9) return sampleCubeWithSampler(g_TextureCubeDescriptorHeap[9], samplerDescriptorIndex, cubeMapData.cubeMapDirections[texCoord.z]);
    else if (resourceDescriptorIndex == 10) return sampleCubeWithSampler(g_TextureCubeDescriptorHeap[10], samplerDescriptorIndex, cubeMapData.cubeMapDirections[texCoord.z]);
    else if (resourceDescriptorIndex == 11) return sampleCubeWithSampler(g_TextureCubeDescriptorHeap[11], samplerDescriptorIndex, cubeMapData.cubeMapDirections[texCoord.z]);
    else if (resourceDescriptorIndex == 12) return sampleCubeWithSampler(g_TextureCubeDescriptorHeap[12], samplerDescriptorIndex, cubeMapData.cubeMapDirections[texCoord.z]);
    else if (resourceDescriptorIndex == 13) return sampleCubeWithSampler(g_TextureCubeDescriptorHeap[13], samplerDescriptorIndex, cubeMapData.cubeMapDirections[texCoord.z]);
    else if (resourceDescriptorIndex == 14) return sampleCubeWithSampler(g_TextureCubeDescriptorHeap[14], samplerDescriptorIndex, cubeMapData.cubeMapDirections[texCoord.z]);
    else if (resourceDescriptorIndex == 15) return sampleCubeWithSampler(g_TextureCubeDescriptorHeap[15], samplerDescriptorIndex, cubeMapData.cubeMapDirections[texCoord.z]);
    return sampleCubeWithSampler(g_TextureCubeDescriptorHeap[0], samplerDescriptorIndex, cubeMapData.cubeMapDirections[texCoord.z]);
}

#else
float4 tfetch3D(uint resourceDescriptorIndex, uint samplerDescriptorIndex, float3 texCoord)
{
    Texture3D<float4> sampledTexture = g_Texture3DDescriptorHeap[resourceDescriptorIndex];
    return sample3DWithSampler(sampledTexture, samplerDescriptorIndex, texCoord);
}

struct CubeMapData
{
    float3 cubeMapDirections[2];
    uint cubeMapIndex;
};

float4 tfetchCube(uint resourceDescriptorIndex, uint samplerDescriptorIndex, float3 texCoord, inout CubeMapData cubeMapData)
{
    TextureCube<float4> sampledTexture = g_TextureCubeDescriptorHeap[resourceDescriptorIndex];
    return sampleCubeWithSampler(
        sampledTexture, samplerDescriptorIndex, cubeMapData.cubeMapDirections[texCoord.z]);
}

#endif

float4 tfetchR11G11B10(uint4 value)
{
    if (g_SpecConstants() & SPEC_CONSTANT_R11G11B10_NORMAL)
    {
        return float4(
            (value.x & 0x00000400 ? -1.0 : 0.0) + ((value.x & 0x3FF) / 1024.0),
            (value.x & 0x00200000 ? -1.0 : 0.0) + (((value.x >> 11) & 0x3FF) / 1024.0),
            (value.x & 0x80000000 ? -1.0 : 0.0) + (((value.x >> 22) & 0x1FF) / 512.0),
            0.0);
    }
    else
    {
        return asfloat(value);
    }
}

float4 tfetchTexcoord(uint swappedTexcoords, float4 value, uint semanticIndex)
{
    return (swappedTexcoords & (1u << semanticIndex)) != 0 ? value.yxwz : value;
}

float4 cube(float4 value, inout CubeMapData cubeMapData)
{
    uint index = cubeMapData.cubeMapIndex;
    cubeMapData.cubeMapDirections[index] = value.xyz;
    ++cubeMapData.cubeMapIndex;
    
    return float4(0.0, 0.0, 0.0, index);
}

float4 dst(float4 src0, float4 src1)
{
    float4 dest;
    dest.x = 1.0;
    dest.y = src0.y * src1.y;
    dest.z = src0.z;
    dest.w = src1.w;
    return dest;
}

float4 max4(float4 src0)
{
    return max(max(src0.x, src0.y), max(src0.z, src0.w));
}

#ifdef XENOS_RECOMP_DXBC
float2 getPixelCoordWithTexture(Texture2D<float4> sampledTexture, float2 texCoord)
{
    return getTexture2DDimensions(sampledTexture) * texCoord;
}

float2 getPixelCoord(uint resourceDescriptorIndex, float2 texCoord)
{
    if (resourceDescriptorIndex == 0) return getPixelCoordWithTexture(g_Texture2DDescriptorHeap[0], texCoord);
    else if (resourceDescriptorIndex == 1) return getPixelCoordWithTexture(g_Texture2DDescriptorHeap[1], texCoord);
    else if (resourceDescriptorIndex == 2) return getPixelCoordWithTexture(g_Texture2DDescriptorHeap[2], texCoord);
    else if (resourceDescriptorIndex == 3) return getPixelCoordWithTexture(g_Texture2DDescriptorHeap[3], texCoord);
    else if (resourceDescriptorIndex == 4) return getPixelCoordWithTexture(g_Texture2DDescriptorHeap[4], texCoord);
    else if (resourceDescriptorIndex == 5) return getPixelCoordWithTexture(g_Texture2DDescriptorHeap[5], texCoord);
    else if (resourceDescriptorIndex == 6) return getPixelCoordWithTexture(g_Texture2DDescriptorHeap[6], texCoord);
    else if (resourceDescriptorIndex == 7) return getPixelCoordWithTexture(g_Texture2DDescriptorHeap[7], texCoord);
    else if (resourceDescriptorIndex == 8) return getPixelCoordWithTexture(g_Texture2DDescriptorHeap[8], texCoord);
    else if (resourceDescriptorIndex == 9) return getPixelCoordWithTexture(g_Texture2DDescriptorHeap[9], texCoord);
    else if (resourceDescriptorIndex == 10) return getPixelCoordWithTexture(g_Texture2DDescriptorHeap[10], texCoord);
    else if (resourceDescriptorIndex == 11) return getPixelCoordWithTexture(g_Texture2DDescriptorHeap[11], texCoord);
    else if (resourceDescriptorIndex == 12) return getPixelCoordWithTexture(g_Texture2DDescriptorHeap[12], texCoord);
    else if (resourceDescriptorIndex == 13) return getPixelCoordWithTexture(g_Texture2DDescriptorHeap[13], texCoord);
    else if (resourceDescriptorIndex == 14) return getPixelCoordWithTexture(g_Texture2DDescriptorHeap[14], texCoord);
    else if (resourceDescriptorIndex == 15) return getPixelCoordWithTexture(g_Texture2DDescriptorHeap[15], texCoord);
    return getPixelCoordWithTexture(g_Texture2DDescriptorHeap[0], texCoord);
}

#else
float2 getPixelCoord(uint resourceDescriptorIndex, float2 texCoord)
{
    return getTexture2DDimensions(g_Texture2DDescriptorHeap[resourceDescriptorIndex]) * texCoord;
}

#endif

float computeMipLevel(float2 pixelCoord)
{
    float2 dx = ddx(pixelCoord);
    float2 dy = ddy(pixelCoord);
    float deltaMaxSqr = max(dot(dx, dx), dot(dy, dy));
    return max(0.0, 0.5 * log2(deltaMaxSqr));
}

#endif

#endif
