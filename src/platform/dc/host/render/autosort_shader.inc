R"(
cbuffer SortParameters : register(b2) {
    uint sortWidth, sortHeight, sortCapacity, sortSubmission;
    uint sortTsp, sortIsp, sortUsed, sortReserved;
};
struct SortFragment {
    float4 rgba;
    float q, depth;
    uint submission, primitiveOrdinal, tsp, isp, next, reserved;
};
#if SHENMUE_SORT_TYPED_COUNTER
#define SORT_COUNTER(name, slot) RWBuffer<uint> name : register(slot)
#define SORT_OR(name, offset, value) InterlockedOr(name[(offset) / 4], value)
#define SORT_ADD(name, offset, value, original) InterlockedAdd(name[(offset) / 4], value, original)
#else
#define SORT_COUNTER(name, slot) RWByteAddressBuffer name : register(slot)
#define SORT_OR(name, offset, value) name.InterlockedOr(offset, value)
#define SORT_ADD(name, offset, value, original) name.InterlockedAdd(offset, value, original)
#endif
#if SHENMUE_SORT_TYPED_COUNTER && SHENMUE_SORT_GATHER
RWTexture2D<uint> sortHeads : register(u2);
RWStructuredBuffer<SortFragment> sortFragments : register(u3);
SORT_COUNTER(sortCounter, u4);
#elif !SHENMUE_SORT_TYPED_COUNTER
RWTexture2D<uint> sortHeads : register(u1);
RWStructuredBuffer<SortFragment> sortFragments : register(u2);
SORT_COUNTER(sortCounter, u3);
#endif
#if !SHENMUE_SORT_TYPED_COUNTER || SHENMUE_SORT_GATHER

[earlydepthstencil]
void ps_gather(Output value, uint primitiveOrdinal : SV_PrimitiveID) {
    const float4 rgba = ps_main(value);
#if SHENMUE_SORT_TYPED_COUNTER
    if (value.nativeDepth != value.nativeDepth)
        return;
#endif
    if (!isfinite(value.nativeDepth) || value.nativeDepth <= 0 || !all(isfinite(rgba))) {
        SORT_OR(sortCounter, 8, 1U);
        return;
    }
    uint index;
    SORT_ADD(sortCounter, 0, 1U, index);
    if (index >= sortCapacity) {
        SORT_OR(sortCounter, 4, 1U);
        return;
    }
    SortFragment fragment;
    fragment.rgba = rgba;
    fragment.q = value.nativeDepth;
    fragment.depth = value.position.z;
    fragment.submission = sortSubmission;
    fragment.primitiveOrdinal = primitiveOrdinal;
    fragment.tsp = sortTsp;
    fragment.isp = sortIsp;
    fragment.reserved = 0;
    InterlockedExchange(sortHeads[uint2(value.position.xy)], index, fragment.next);
    sortFragments[index] = fragment;
}
#endif
#if !SHENMUE_SORT_TYPED_COUNTER || !SHENMUE_SORT_GATHER

Texture2D<float4> sortOriginalColour : register(t1);
Texture2D<float> sortOriginalDepth : register(t2);
Texture2D<uint> sortInputHeads : register(t3);
StructuredBuffer<SortFragment> sortInputFragments : register(t4);
SORT_COUNTER(sortResolveStatus, u2);

float4 vs_resolve(uint id : SV_VertexID) : SV_POSITION {
    return float4(id == 2 ? 3 : -1, id == 1 ? 3 : -1, 0, 1);
}
bool SortBefore(SortFragment a, SortFragment b) {
    if (a.q != b.q) return a.q < b.q;
    if (a.submission != b.submission) return a.submission < b.submission;
    return a.primitiveOrdinal < b.primitiveOrdinal;
}
float4 SortFactor(uint instruction, float4 source, float4 destination, bool destinationFactor) {
    if (instruction == 0) return 0;
    if (instruction == 1) return 1;
    if (instruction == 2) return destinationFactor ? source : destination;
    if (instruction == 3) return 1 - (destinationFactor ? source : destination);
    if (instruction == 4) return source.a;
    if (instruction == 5) return 1 - source.a;
    if (instruction == 6) return destination.a;
    return 1 - destination.a;
}
float4 SortQuantize(float4 value) {
    return round(saturate(value) * 255.0) / 255.0;
}
struct SortResult { float4 colour : SV_TARGET0; float2 depthMask : SV_TARGET1; };
SortResult ps_resolve(float4 position : SV_POSITION) {
    const uint2 pixel = uint2(position.xy);
    float4 primary = sortOriginalColour.Load(int3(pixel, 0));
    float4 secondary = 0;
    bool secondaryInitialized = false;
    float depth = sortOriginalDepth.Load(int3(pixel, 0));
    const uint head = sortInputHeads.Load(int3(pixel, 0));
    if (head == 0xffffffffU)
        discard;
    bool writeDepth = false;
    uint length = 0;
    for (uint node = head; node != 0xffffffffU; node = sortInputFragments[node].next) {
        if (node >= sortUsed || ++length > sortUsed) {
            SORT_OR(sortResolveStatus, 8, 2U);
            discard;
        }
    }
    uint previous = 0xffffffffU;
    for (uint layer = 0; layer < length; ++layer) {
        uint chosen = 0xffffffffU;
        for (uint node = head; node != 0xffffffffU; node = sortInputFragments[node].next) {
            if (previous != 0xffffffffU && !SortBefore(sortInputFragments[previous], sortInputFragments[node]))
                continue;
            if (chosen == 0xffffffffU || SortBefore(sortInputFragments[node], sortInputFragments[chosen]))
                chosen = node;
        }
        if (chosen == 0xffffffffU) {
            SORT_OR(sortResolveStatus, 8, 4U);
            discard;
        }
        const SortFragment fragment = sortInputFragments[chosen];
        const uint sourceInstruction = fragment.tsp >> 29U;
        const uint destinationInstruction = (fragment.tsp >> 26U) & 7U;
        const bool sourceSecondary = (fragment.tsp & (1U << 25U)) != 0;
        const bool destinationSecondary = (fragment.tsp & (1U << 24U)) != 0;
        const bool readSource = sourceInstruction != 0 || (destinationInstruction >= 2 && destinationInstruction <= 5);
        const bool readDestination = destinationInstruction != 0 || sourceInstruction == 2 || sourceInstruction == 3 || sourceInstruction >= 6;
        if (!secondaryInitialized && ((sourceSecondary && readSource) || (destinationSecondary && readDestination))) {
            SORT_OR(sortResolveStatus, 8, 8U);
            discard;
        }
        const float4 source = sourceSecondary ? secondary : fragment.rgba;
        const float4 destination = destinationSecondary ? secondary : primary;
        const float4 combined = SortQuantize(source * SortFactor(sourceInstruction, source, destination, false) +
            destination * SortFactor(destinationInstruction, source, destination, true));
        if (destinationSecondary) {
            secondary = combined;
            secondaryInitialized = true;
        } else {
            primary = combined;
        }
        if (!(fragment.isp & (1U << 26U))) {
            depth = max(depth, fragment.depth);
            writeDepth = true;
        }
        previous = chosen;
    }
    SortResult result;
    result.colour = primary;
    result.depthMask = float2(depth, writeDepth ? 1 : 0);
    return result;
}
#endif
Texture2D<float2> sortDepthMask : register(t5);
float ps_copy_depth(float4 position : SV_POSITION) : SV_DEPTH {
    const float2 value = sortDepthMask.Load(int3(uint2(position.xy), 0));
    if (value.y == 0)
        discard;
    return value.x;
}
)"
