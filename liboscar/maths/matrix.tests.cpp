#include "matrix3x3.h"
#include "matrix4x4.h"

#include <gtest/gtest.h>

#include <format>
#include <sstream>

using namespace osc;

TEST(Matrix, can_be_written_to_a_std_ostream)
{
    std::stringstream ss;

    // Matrix is column-major: each line below is one *column*.
    // Element values are `<row><column>`, e.g. `21` is row 2, column 1.
    constexpr Matrix3x3i m{
        11, 21, 31,
        12, 22, 32,
        13, 23, 33,
    };
    ss << m;
    ASSERT_EQ(
        ss.str(),
        "11 12 13\n"
        "21 22 23\n"
        "31 32 33\n");
}

TEST(Matrix, can_be_formatted)
{
    constexpr Matrix3x3i m{
        11, 21, 31,
        12, 22, 32,
        13, 23, 33,
    };
    ASSERT_EQ(
        std::format("{}", m),
        "11 12 13\n"
        "21 22 23\n"
        "31 32 33\n");
}

TEST(Matrix, uses_formatting_string_correctly)
{
    constexpr Matrix3x3d m{
        0.123, 1.234, 2.345,
        3.456, 4.567, 5.678,
        6.789, 7.890, 8.901
    };
    ASSERT_EQ(
        std::format("{:.2f}", m),
        "0.12 3.46 6.79\n"
        "1.23 4.57 7.89\n"
        "2.35 5.68 8.90\n");
}

TEST(Matrix, formats_padded_string_correctly)
{
    constexpr Matrix3x3 m{
        0.123f, 1.234f, 2.345f,
        3.456f, 4.567f, 5.678f,
        6.789f, 7.890f, 8.901f
    };
    ASSERT_EQ(
        std::format("{:>6.1f}", m),
        "   0.1    3.5    6.8\n"
        "   1.2    4.6    7.9\n"
        "   2.3    5.7    8.9\n");
}

TEST(Matrix, can_format_a_4x4_matrix)
{
    constexpr Matrix4x4i m{
        11, 21, 31, 41,
        12, 22, 32, 42,
        13, 23, 33, 43,
        14, 24, 34, 44};
    ASSERT_EQ(
        std::format("{}", m),
        "11 12 13 14\n"
        "21 22 23 24\n"
        "31 32 33 34\n"
        "41 42 43 44\n");
}
