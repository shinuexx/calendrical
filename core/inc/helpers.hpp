#pragma once

#include <algorithm>
#include <array>
#include <chrono>
#include <concepts>
#include <cstdint>
#include <functional>
#include <numbers>
#include <ranges>
#include <stdexcept>
#include <type_traits>
#include <utility>
#include <vector>
#include "interval.hpp"

namespace calendrical{

    /**
     * @brief Floor division for integers (rounds toward negative infinity).
     * @throws std::invalid_argument if @p y is zero.
     */
    inline constexpr int64_t floor_div(int64_t x, int64_t y)
    {
        if (y == 0)
        {
            throw std::invalid_argument("Division by zero in floor_div");
        }

        int64_t quotient = x / y;

        // If the signs of x and y are different and the remainder is non-zero,
        // adjust the quotient to floor division.
        if (const int64_t remainder = x % y; ((x < 0 && y > 0) || (x > 0 && y < 0)) && remainder != 0)
        {
            quotient--;
        }

        return quotient;
    }
    template<std::integral T1, std::integral T2, typename = std::enable_if_t<(sizeof(T1) < sizeof(int64_t) && sizeof(T2) < sizeof(int64_t))>>
    /** @brief Narrow-integral overload forwarding to `int64_t` floor division. */
    inline constexpr int64_t floor_div(T1 x, T2 y) {
        return floor_div(static_cast<int64_t>(x), static_cast<int64_t>(y));
    }
    /**
     * @brief Floor division for floating-point values.
     * @throws std::invalid_argument if @p y is zero.
     */
    double floor_div(double x, double y);

    /** @brief Mathematical modulo for integers using @ref floor_div semantics. */
    inline constexpr int64_t mod(int64_t x, int64_t y)
    {
        return x - y * floor_div(x, y);
    }
    template<std::integral T1, std::integral T2, typename = std::enable_if_t<(sizeof(T1) < sizeof(int64_t) && sizeof(T2) < sizeof(int64_t))>>
    /** @brief Narrow-integral overload forwarding to `int64_t` modulo. */
    inline constexpr int64_t mod(T1 x, T2 y) {
        return mod(static_cast<int64_t>(x), static_cast<int64_t>(y));
    }
    /** @brief Mathematical modulo for floating-point values. */
    double mod(double x, double y);

    /** @brief Maps @p x into the half-open interval [`a`, `b`) by modular wraparound. */
    inline constexpr int64_t interval_modulus(int64_t x, int64_t a, int64_t b)
    {
        if (a == b)
            return x;
        return a + mod(x - a, b - a);
    }
    template<std::integral T1, std::integral T2, std::integral T3, typename = std::enable_if_t<(sizeof(T1) < sizeof(int64_t) && sizeof(T2) < sizeof(int64_t) && sizeof(T3) < sizeof(int64_t))>>
    /** @brief Narrow-integral overload forwarding to `int64_t` interval modulus. */
    inline constexpr int64_t interval_modulus(T1 x, T2 a, T3 b) {
        return interval_modulus(static_cast<int64_t>(x), static_cast<int64_t>(a), static_cast<int64_t>(b));
    }
    /** @brief Floating-point interval modulus variant. */
    double interval_modulus(double x, double a, double b);

    /** @brief Remainder in `1..b` instead of `0..b-1` (for divisible values returns `b`). */
    inline constexpr int64_t adjusted_remainder(int64_t x, int64_t b)
    {
        const auto m = mod(x, b);
        return m == 0 ? b : m;
    }
    template<std::integral T1, std::integral T2, typename = std::enable_if_t<(sizeof(T1) < sizeof(int64_t) && sizeof(T2) < sizeof(int64_t))>>
    /** @brief Narrow-integral overload forwarding to `int64_t` adjusted remainder. */
    inline constexpr int64_t adjusted_remainder(T1 x, T2 b) {
        return adjusted_remainder(static_cast<int64_t>(x), static_cast<int64_t>(b));
    }

    template<typename T>
    /** @brief Returns periodic positions within a range using period @p c and offset data. */
    std::vector<T> positions_in_range(const T& p, const T& c, const T& D, const interval<T>& rng)
    {
        auto a = rng.min;
        auto tmp = p - D;
        std::vector<T> result{};
        for (auto date = interval_modulus(tmp, a, a + c); date < rng.max; a += c, date = interval_modulus(tmp, a, a + c))
            result.push_back(date);
        return result;
    }

    /** @brief Converts degrees to radians. */
    inline constexpr double radians(double degrees) { return degrees * (std::numbers::pi / 180.0); }
    /** @brief Converts radians to degrees. */
    inline constexpr double degrees(double radians) { return radians * (180.0 / std::numbers::pi); }

    template <typename T>
    /**
     * @brief Function object that forwards arguments to `T`'s constructor.
     */
    struct bind_constructor
    {
        template <typename... Args>
        /** @brief Constructs `T` from forwarded arguments. */
        constexpr T operator()(Args &&...args) const
        {
            return T(std::forward<Args>(args)...);
        }
    };
}
