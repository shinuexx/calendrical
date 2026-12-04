#pragma once

#include <algorithm>
#include <cstdint>
#include <functional>
#include <iterator>
#include <utility>

namespace calendrical::detail {
    /** @brief Returns true if @p x is an integer-valued floating-point number. */
    bool is_integer(double x);

    /** @brief Sign function for floating-point values: -1, 0, or 1. */
    inline constexpr int sign(double y)
    {
        if (y < 0)
            return -1;
        if (y > 0)
            return 1;
        return 0;
    }
    /** @brief Sign function for integral values: -1, 0, or 1. */
    inline constexpr int sign(int64_t y)
    {
        if (y < 0)
            return -1;
        if (y > 0)
            return 1;
        return 0;
    }

    template <typename T>
    /** @brief Unary predicate type alias. */
    using predicate_t = std::function<bool(const T&)>;
    template <typename T>
    /** @brief Binary predicate type alias. */
    using double_predicate_t = std::function<bool(const T&, const T&)>;
    template <typename T>
    /** @brief Unary value-transform function alias. */
    using value_function_t = std::function<T(const T&)>;

    /** @brief Sum of `f(i)` for `i = k, k + 1, ...` while `p(i)` holds (0 if `p(k)` fails). */
    int64_t sigma(const predicate_t<int64_t> &p, const value_function_t<int64_t>& f, int64_t k);
    /** @brief Product of `f(i)` for `i = k, k + 1, ...` while `p(i)` holds (1 if `p(k)` fails). */
    int64_t pi(const predicate_t<int64_t>& p, const value_function_t<int64_t>& f, int64_t k);

    /**
     * @brief Smallest integer `d` in [@p d0, @p d0 + 400] for which @p phi holds.
     * @throws std::runtime_error if @p phi fails on the whole range.
     */
    int64_t least_passing(const predicate_t<int64_t>& phi, int64_t d0);
    /**
     * @brief Scans upward from @p d0 and returns the day before the first `d` for which @p phi fails.
     *
     * Returns `d0 - 1` if @p phi already fails at @p d0. At most 401 days are checked.
     * @throws std::runtime_error if @p phi holds on the whole range or `d0 - 1` is not representable.
     */
    int64_t last_passing(const predicate_t<int64_t>& phi, int64_t d0);

    /**
     * @brief Bisection on [@p u, @p v]: @p phi selects the half, @p psi decides when to stop.
     * @return Midpoint of the final interval.
     * @throws std::runtime_error if @p psi is not satisfied within 1000 iterations.
     */
    double binary_search(const predicate_t<double>& phi, const double_predicate_t<double>& psi, double u, double v);

    /** @brief Inverts an angular function over interval [`a`, `b`) for target @p y. */
    double inverse_angular(const value_function_t<double>& f, double y, double a, double b);

    template <typename T, typename ContainerT>
    /** @brief Returns whether @p value is present in a generic container. */
    inline constexpr bool in(const ContainerT& cont, const T& value)
    {
        return std::find(std::begin(cont), std::end(cont), value) != std::end(cont);
    }

    template <typename TIn, typename TOut>
    /** @brief Adapts a typed function to `value_function_t<double>`. */
    value_function_t<double> make_value_function(const std::function<TOut(const TIn&)>& func)
    {
        return [func](const double& x)
        {
            auto i = static_cast<TIn>(x);
            return static_cast<double>(func(i));
        };
    }

    template <typename TIn, typename TOut>
    /** @brief Rvalue overload of @ref make_value_function for `std::function`. */
    value_function_t<double> make_value_function(std::function<TOut(const TIn&)>&& func)
    {
        return [func = std::move(func)](const double& x)
        {
            auto i = static_cast<TIn>(x);
            return static_cast<double>(func(i));
        };
    }
    template <typename TIn, typename TOut>
    /** @brief Adapts a function pointer to `value_function_t<double>`. */
    value_function_t<double> make_value_function(TOut(&Func)(const TIn&))
    {
        return [&Func](const double& x)
        {
            auto i = static_cast<TIn>(x);
            return static_cast<double>(Func(i));
        };
    }

    template<typename TIn>
    /** @brief Adapts a typed predicate to `predicate_t<int64_t>` (rvalue overload). */
    predicate_t<int64_t> make_predicate(std::function<bool(const TIn&)>&& func) {
        return [func = std::move(func)](const int64_t& x) { return func(static_cast<TIn>(x)); };
    }

    template<typename TIn>
    /** @brief Adapts a typed predicate to `predicate_t<int64_t>` (const lvalue overload). */
    predicate_t<int64_t> make_predicate(const std::function<bool(const TIn&)>& func) {
        return [func](const int64_t& x) { return func(static_cast<TIn>(x)); };
    }

    template<typename TIn>
    /** @brief Adapts a predicate function pointer to `predicate_t<int64_t>`. */
    predicate_t<int64_t> make_predicate(bool(&Func)(const TIn&)) {
        return [&Func](const int64_t& x) { return Func(static_cast<TIn>(x)); };
    }
}
