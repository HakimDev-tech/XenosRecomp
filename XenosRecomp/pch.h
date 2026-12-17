#pragma once

#ifdef _WIN32
#include <Windows.h>
#endif

#include <dxcapi.h>

#include <bit>
#include <cassert>
#include <cstdint>
#include <execution>
#include <filesystem>
#include <map>
#include <smolv.h>
#include <fmt/core.h>
#include <string>
#include <type_traits>
#include <unordered_map>
#include <xxhash.h>
#include <zstd.h>

template<typename T>
static T byteSwap(T value)
{
    static_assert(std::is_integral_v<T>, "byteSwap requires an integral type");
    using U = std::make_unsigned_t<T>;
    const U v = static_cast<U>(value);

    if constexpr (sizeof(U) == 1)
        return value;
    else if constexpr (sizeof(U) == 2)
        return static_cast<T>((v >> 8) | (v << 8));
    else if constexpr (sizeof(U) == 4)
        return static_cast<T>(
            ((v & U{ 0x000000FF }) << 24) |
            ((v & U{ 0x0000FF00 }) << 8) |
            ((v & U{ 0x00FF0000 }) >> 8) |
            ((v & U{ 0xFF000000 }) >> 24));
    else if constexpr (sizeof(U) == 8)
        return static_cast<T>(
            ((v & U{ 0x00000000000000FFull }) << 56) |
            ((v & U{ 0x000000000000FF00ull }) << 40) |
            ((v & U{ 0x0000000000FF0000ull }) << 24) |
            ((v & U{ 0x00000000FF000000ull }) << 8) |
            ((v & U{ 0x000000FF00000000ull }) >> 8) |
            ((v & U{ 0x0000FF0000000000ull }) >> 24) |
            ((v & U{ 0x00FF000000000000ull }) >> 40) |
            ((v & U{ 0xFF00000000000000ull }) >> 56));

    assert(false && "Unexpected byte size.");
    return value;
}

template<typename T>
struct be
{
    T value;

    T get() const
    {
        if constexpr (std::is_enum_v<T>)
            return T(byteSwap(std::underlying_type_t<T>(value)));
        else
            return byteSwap(value);
    }

    operator T() const
    {
        return get();
    }
};  
