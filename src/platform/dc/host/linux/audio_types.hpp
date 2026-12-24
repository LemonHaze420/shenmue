#pragma once
#include <cstdint>
using HRESULT = std::int32_t;
using ULONG = std::uint32_t;
using WORD = std::uint16_t;
using UINT32 = std::uint32_t;
using BOOL = std::int32_t;
struct HostInterfaceId {
    std::uint32_t first;
    std::uint16_t second, third;
    std::uint8_t fourth[8];
};
using REFIID = const HostInterfaceId &;
#define STDMETHODCALLTYPE
inline constexpr HRESULT S_OK = 0;
inline constexpr HRESULT E_FAIL = static_cast<HRESULT>(0x80004005U);
inline constexpr HRESULT E_NOINTERFACE = static_cast<HRESULT>(0x80004002U);
inline constexpr BOOL TRUE = 1;
inline bool FAILED(HRESULT result) {
    return result < 0;
}
inline bool SUCCEEDED(HRESULT result) {
    return result >= 0;
}
struct IUnknown {
    virtual HRESULT QueryInterface(REFIID, void **) = 0;
    virtual ULONG AddRef() = 0;
    virtual ULONG Release() = 0;
};
