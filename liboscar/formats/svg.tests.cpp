#include "svg.h"

#include <gtest/gtest.h>

#include <liboscar/graphics/color.h>
#include <liboscar/maths/vector.h>

#include <array>
#include <sstream>
#include <string>
#include <string_view>
#include <vector>

using namespace osc;

namespace
{
    constexpr std::string_view c_minimal_svg = R"(
        <svg height="100" width="100" xmlns="http://www.w3.org/2000/svg">
          <circle r="45" cx="50" cy="50" fill="red" />
        </svg>
    )";
    constexpr Vector2i c_minimal_svg_dimensions = {100, 100};

    constexpr std::string_view c_rgbw_svg = R"(
        <svg xmlns="http://www.w3.org/2000/svg" width="2" height="2">
            <rect x="0" y="0" width="1" height="1" fill="#ff0000"/>
            <rect x="1" y="0" width="1" height="1" fill="#00ff00"/>
            <rect x="0" y="1" width="1" height="1" fill="#0000ff"/>
            <rect x="1" y="1" width="1" height="1" fill="#ffffff"/>
        </svg>
    )";
    constexpr Vector2i c_rgbw_svg_dimensions = {2, 2};

    // Oscar currently stores rows bottom-to-top, so `pixels()[0]` is the bottom-left
    // pixel. This is expected to flip in #65 (PR 1).
    const std::array<Color, 4>& expected_rgbw_pixels()
    {
        static constexpr std::array s_pixels = {
            Color::blue(), Color::white(),  // bottom row
            Color::red(),  Color::green(),  // top row
        };
        return s_pixels;
    }
}

TEST(SVG, read_into_texture_returns_expected_texture_dimensions_for_basic_case)
{
    std::istringstream ss{std::string{c_minimal_svg}};
    const Texture2D returned_texture = SVG::read_into_texture(ss);
    ASSERT_EQ(returned_texture.pixel_dimensions(), c_minimal_svg_dimensions);
}

TEST(SVG, read_into_texture_returns_2x_dimension_texture_if_given_2x_scale)
{
    std::istringstream ss{std::string{c_minimal_svg}};
    const Texture2D returned_texture = SVG::read_into_texture(ss, 2.0f);
    ASSERT_EQ(returned_texture.pixel_dimensions(), 2 * c_minimal_svg_dimensions);
}

TEST(SVG, read_into_texture_throws_if_given_0x_scale)
{
    std::istringstream ss{std::string{c_minimal_svg}};
    ASSERT_ANY_THROW({ SVG::read_into_texture(ss, 0.0f); });
}

TEST(SVG, read_into_texture_loads_rgbw_svg_in_expected_row_order)
{
    std::istringstream ss{std::string{c_rgbw_svg}};
    const Texture2D returned_texture = SVG::read_into_texture(ss);

    ASSERT_EQ(returned_texture.pixel_dimensions(), c_rgbw_svg_dimensions);
    const std::vector<Color> pixels = returned_texture.pixels();
    ASSERT_EQ(pixels.size(), expected_rgbw_pixels().size());
    for (size_t i = 0; i < pixels.size(); ++i) {
        ASSERT_EQ(pixels[i], expected_rgbw_pixels()[i]) << "pixel " << i;
    }
}
