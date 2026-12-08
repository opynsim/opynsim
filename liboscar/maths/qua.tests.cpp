#include "qua.h"

#include <gtest/gtest.h>

#include <format>
#include <sstream>

using namespace osc;

TEST(Qua, can_be_written_to_a_std_ostream)
{
    std::stringstream ss;
    ss << Qua<int>::wxyz(-5, 0, 9, 3);
    ASSERT_EQ(ss.str(), "Quaternion(-5, 0, 9, 3)");
}

TEST(Qua, can_be_formatted)
{
    ASSERT_EQ(std::format("{}", Qua<int>::wxyz(1, 2, 3, 4)), "Quaternion(1, 2, 3, 4)");
}

TEST(Qua, uses_formatting_string_correctly)
{
    ASSERT_EQ(
        std::format("{:.2f}", Qua<double>::wxyz(1.337123, -2.89123, 50.1234, 0.005)),
        "Quaternion(1.34, -2.89, 50.12, 0.01)");
}

TEST(Qua, formats_padded_string_correctly)
{
    ASSERT_EQ(
        std::format("{:>6.1f}", Qua<float>::wxyz(1.337123f, -2.89123f, 50.1234f, 0.005f)),
        "Quaternion(   1.3,   -2.9,   50.1,    0.0)");
}
