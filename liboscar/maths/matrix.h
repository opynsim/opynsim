#pragma once

#include <algorithm>
#include <cstddef>
#include <format>
#include <ostream>
#include <string_view>
#include <tuple>
#include <utility>

namespace osc
{
    // a column-major matrix containing `C` columns and `R` rows of type-`T` values
    template<typename T, size_t C, size_t R>
    struct Matrix;

    template<typename T, size_t C, size_t R>
    std::ostream& operator<<(std::ostream& o, const Matrix<T, C, R>& m)
    {
        return o << std::format("{}", m);
    }

    // when handled as a tuple-like object, a `Matrix` decomposes into its column `Vector`s

    template<size_t I, typename T, size_t C, size_t R>
    constexpr const typename Matrix<T, C, R>::value_type& get(const Matrix<T, C, R>& m)
    {
        return m[I];
    }

    template<size_t I, typename T, size_t C, size_t R>
    constexpr typename Matrix<T, C, R>::value_type& get(Matrix<T, C, R>& m)
    {
        return m[I];
    }

    template<size_t I, typename T, size_t C, size_t R>
    constexpr typename Matrix<T, C, R>::value_type&& get(Matrix<T, C, R>&& m)
    {
        return std::move(m[I]);
    }

    template<size_t I, typename T, size_t C, size_t R>
    constexpr const typename Matrix<T, C, R>::value_type&& get(const Matrix<T, C, R>&& m)
    {
        return std::move(m[I]);
    }
}

template<typename T, size_t C, size_t R>
struct std::tuple_size<osc::Matrix<T, C, R>> {
    static constexpr size_t value = C;
};

template<size_t I, typename T, size_t C, size_t R>
struct std::tuple_element<I, osc::Matrix<T, C, R>> {
    using type = typename osc::Matrix<T, C, R>::value_type;
};

// A `std::formatter` that pretty-prints the `Matrix`. The format string applies to
// each element of the `Matrix`.
template<typename T, size_t C, size_t R>
struct std::formatter<osc::Matrix<T, C, R>> {
    template<class ParseCtx>
    constexpr typename ParseCtx::iterator parse(ParseCtx& ctx)
    {
        return inner_.parse(ctx);
    }

    template<class FmtCtx>
    typename FmtCtx::iterator format(const osc::Matrix<T, C, R>& m, FmtCtx& ctx) const
    {
        auto it = ctx.out();

        for (size_t row = 0; row < R; ++row) {
            std::string_view delimiter;
            for (size_t column = 0; column < C; ++column) {
                it = std::ranges::copy(delimiter, it).out;
                ctx.advance_to(it);
                it = inner_.format(m[column][row], ctx);

                delimiter = " ";
            }
            *it++ = '\n';
        }
        return it;
    }

private:
    std::formatter<T> inner_;
};
