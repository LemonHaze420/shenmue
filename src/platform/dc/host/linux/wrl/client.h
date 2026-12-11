#pragma once
#include <windows.h>

namespace Microsoft {
namespace WRL {
template <typename T> class ComPtr {
public:
    ComPtr() = default;
    ComPtr(std::nullptr_t) {
    }
    ComPtr(const ComPtr &other) : pointer(other.pointer) {
        if (pointer)
            pointer->AddRef();
    }
    ~ComPtr() {
        Reset();
    }
    ComPtr &operator=(T *other) {
        if (other)
            other->AddRef();
        Reset();
        pointer = other;
        return *this;
    }
    ComPtr &operator=(const ComPtr &other) {
        if (other.pointer)
            other.pointer->AddRef();
        Reset();
        pointer = other.pointer;
        return *this;
    }
    T *Get() const {
        return pointer;
    }
    T *operator->() const {
        return pointer;
    }
    T **operator&() {
        Reset();
        return &pointer;
    }
    T **GetAddressOf() {
        return &pointer;
    }
    T **ReleaseAndGetAddressOf() {
        Reset();
        return &pointer;
    }
    ULONG Reset() {
        T *const previous = pointer;
        pointer = nullptr;
        return previous ? previous->Release() : 0;
    }
    template <typename U> HRESULT As(U **other) const {
        return pointer->QueryInterface(__uuidof(U), reinterpret_cast<void **>(other));
    }
    explicit operator bool() const {
        return pointer != nullptr;
    }

private:
    T *pointer = nullptr;
};
}
}
