#include "image.h"

#include <liboscar/graphics/color_space.h>
#include <liboscar/graphics/texture2d.h>
#include <liboscar/maths/common_functions.h>
#include <liboscar/maths/geometric_functions.h>
#include <liboscar/platform/resource_stream.h>
#include <liboscar/tests/oscar_tests_config.h>
#include <liboscar/utilities/null_ostream.h>

#include <gtest/gtest.h>

#include <algorithm>
#include <array>
#include <cstddef>
#include <filesystem>
#include <sstream>
#include <string>
#include <vector>

using namespace osc;

namespace
{
    // A 2x2 image:
    // - red, green on the top row
    // - blue, white on the bottom row
    std::filesystem::path rgbw_png_path()
    {
        return std::filesystem::path{OSCAR_TESTS_RESOURCES_DIR} / "rgbw.png";
    }

    std::filesystem::path rgbw_jpeg_path()
    {
        return std::filesystem::path{OSCAR_TESTS_RESOURCES_DIR} / "rgbw.jpeg";
    }

    std::filesystem::path rgbw_hdr_path()
    {
        return std::filesystem::path{OSCAR_TESTS_RESOURCES_DIR} / "rgbw.hdr";
    }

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

    void assert_color_near(
        const Color& actual,
        const Color& expected,
        const float tolerance)
    {
        const float tol = tolerance / 255.0f;
        for (size_t i = 0; i < 4; ++i) {
            ASSERT_NEAR(actual[i], expected[i], tol) << "component " << i;
        }
    }

    void assert_pixels_near(
        const std::vector<Color>& actual,
        const std::vector<Color>& expected,
        const float tolerance)
    {
        ASSERT_EQ(actual.size(), expected.size());
        for (size_t i = 0; i < actual.size(); ++i) {
            SCOPED_TRACE("pixel " + std::to_string(i));
            assert_color_near(actual[i], expected[i], tolerance);
        }
    }
}

TEST(Image, read_into_texture_respects_sRGB_color_space)
{
    const auto path = std::filesystem::path{OSCAR_TESTS_RESOURCES_DIR} / "awesomeface.png";
    const Texture2D loaded_texture =
        Image::read_into_texture(ResourceStream{path}, ColorSpace::sRGB);

    ASSERT_EQ(loaded_texture.color_space(), ColorSpace::sRGB);
}

TEST(Image, read_into_texture_respects_linear_color_space)
{
    const auto path = std::filesystem::path{OSCAR_TESTS_RESOURCES_DIR} / "awesomeface.png";
    const Texture2D loaded_texture =
        Image::read_into_texture(ResourceStream{path}, ColorSpace::Linear);

    ASSERT_EQ(loaded_texture.color_space(), ColorSpace::Linear);
}

TEST(Image, read_into_texture_is_compatible_with_PNG_write)
{
    const auto path = std::filesystem::path{OSCAR_TESTS_RESOURCES_DIR} / "awesomeface.png";
    const Texture2D loaded_texture =
        Image::read_into_texture(ResourceStream{path}, ColorSpace::Linear);

    NullOstream out;
    ASSERT_NO_THROW({ PNG::write(out, loaded_texture); });
    ASSERT_TRUE(out.was_written_to());
}

TEST(Image, read_into_texture_can_load_image_from_ResourceStream)
{
    const auto path = std::filesystem::path{OSCAR_TESTS_RESOURCES_DIR} / "awesomeface.png";
    const Texture2D loaded_texture =
        Image::read_into_texture(ResourceStream{path}, ColorSpace::sRGB);

    ASSERT_EQ(loaded_texture.pixel_dimensions(), Vector2i(512, 512));
}

TEST(Image, read_into_texture_throws_when_called_with_an_invalid_path)
{
    ASSERT_ANY_THROW({
        Image::read_into_texture(
            ResourceStream{"oscar/textures/doesnt_exist.png"}, ColorSpace::sRGB);
    });
}

TEST(Image, read_into_texture_with_TreatComponentsAsSpatialVectors_negates_Y)
{
    // This is just a quick and dirty test to ensure that the implementation is
    // actually flipping the G component of the image if the caller indicates that
    // the pixels of the image are actually spatial vectors (e.g. as in normal
    // maps).

    const auto path = std::filesystem::path{OSCAR_TESTS_RESOURCES_DIR} / "awesomeface.png";

    const Texture2D normally_loaded_texture =
        Image::read_into_texture(ResourceStream{path}, ColorSpace::sRGB);
    const Texture2D spatial_texture = Image::read_into_texture(
        ResourceStream{path}, ColorSpace::sRGB, ImageLoadingFlag::TreatComponentsAsSpatialVectors);
    const auto normal_pixels = normally_loaded_texture.pixels();
    const auto corrected_pixels = spatial_texture.pixels();

    ASSERT_EQ(normally_loaded_texture.pixel_dimensions(), spatial_texture.pixel_dimensions());
    ASSERT_EQ(normal_pixels.size(), corrected_pixels.size());
    for (size_t i = 0; i < normal_pixels.size(); ++i) {
        const Color normal_pixel = normal_pixels[i];
        const Color corrected_pixel = corrected_pixels[i];
        // Accounts for the image encoding being non-floating-point.
        constexpr float abs_error = 1.0f / 255.0f;
        ASSERT_EQ(normal_pixel.r, corrected_pixel.r);
        ASSERT_NEAR(normal_pixel.g, 1.0f - corrected_pixel.g, abs_error)
            << "no correction applied?";
        ASSERT_EQ(normal_pixel.b, corrected_pixel.b);
        ASSERT_EQ(normal_pixel.a, corrected_pixel.a);
    }
}

TEST(JPEG, write_is_compatible_with_reader)
{
    // clang-format off
    constexpr std::array<Color32, 4> pixels = {
        Color::red(),  Color::green(),
        Color::blue(), Color::white(),
    };
    // clang-format on

    Texture2D texture({2, 2});
    texture.set_pixels32(pixels);

    std::ostringstream written_stream;
    JPEG::write(written_stream, texture, 1.0f);
    const std::string data = written_stream.str();

    ASSERT_FALSE(data.empty());

    std::istringstream input_stream{data};
    const Texture2D parsed_texture =
        Image::read_into_texture(input_stream, "data.jpeg", ColorSpace::sRGB);

    ASSERT_EQ(parsed_texture.pixel_dimensions(), Vector2i(2, 2));
    const auto parsed_pixels = parsed_texture.pixels32();

    // Ensure the pixels are approximately equal to (lossy compression) the ones that were put in.
    ASSERT_EQ(parsed_pixels.size(), pixels.size());
    for (size_t i = 0; i < parsed_pixels.size(); ++i) {
        for (size_t component = 0; component < std::tuple_size_v<Color32>; ++component) {
            ASSERT_TRUE(equal_within_absdiff(
                parsed_pixels[i][component].normalized_value(),
                pixels[i][component].normalized_value(),
                0.01f));
        }
    }
}

TEST(Image, read_into_texture_loads_rgbw_png_in_expected_row_order)
{
    const Texture2D texture =
        Image::read_into_texture(ResourceStream{rgbw_png_path()}, ColorSpace::sRGB);

    ASSERT_EQ(texture.pixel_dimensions(), Vector2i(2, 2));
    const std::vector<Color> pixels = texture.pixels();
    ASSERT_EQ(pixels.size(), expected_rgbw_pixels().size());
    for (size_t i = 0; i < pixels.size(); ++i) {
        ASSERT_EQ(pixels[i], expected_rgbw_pixels()[i]) << "pixel " << i;
    }
}

TEST(Image, read_into_texture_loads_rgbw_jpeg_in_expected_row_order)
{
    const Texture2D texture =
        Image::read_into_texture(ResourceStream{rgbw_jpeg_path()}, ColorSpace::sRGB);

    ASSERT_EQ(texture.pixel_dimensions(), Vector2i(2, 2));
    const std::vector<Color> pixels = texture.pixels();
    ASSERT_EQ(pixels.size(), expected_rgbw_pixels().size());
    for (size_t i = 0; i < pixels.size(); ++i) {
        SCOPED_TRACE("pixel " + std::to_string(i));

        // Accounts for lossy (JPEG) compression: equivalent to the Python tests' atol=2.
        assert_color_near(pixels[i], expected_rgbw_pixels()[i], 2.0f);
    }
}

TEST(Image, read_into_texture_loads_rgbw_hdr_in_expected_row_order)
{
    const Texture2D texture =
        Image::read_into_texture(ResourceStream{rgbw_hdr_path()}, ColorSpace::Linear);

    ASSERT_EQ(texture.pixel_dimensions(), Vector2i(2, 2));
    ASSERT_EQ(texture.texture_format(), TextureFormat::RGBFloat);  // The HDR loader was used.

    // stb decodes RGBE to the middle of each mantissa step, so values are off by up to 1/256.
    const std::vector<Color> pixels = texture.pixels();
    ASSERT_EQ(pixels.size(), expected_rgbw_pixels().size());
    for (size_t i = 0; i < pixels.size(); ++i) {
        SCOPED_TRACE("pixel " + std::to_string(i));
        assert_color_near(pixels[i], expected_rgbw_pixels()[i], 2.0f);
    }
}

TEST(PNG, write_produces_same_row_order_as_externally_created_png)
{
    // The `read_into_texture_loads_rgbw_png_*` test pins the reader to an externally
    // created file. This test then pins the writer to the reader, so a flip that is
    // removed from only one of them is caught (a plain write/read round trip
    // can't catch a flip that is removed from both).
    const Texture2D reference =
        Image::read_into_texture(ResourceStream{rgbw_png_path()}, ColorSpace::sRGB);

    std::ostringstream written_stream;
    PNG::write(written_stream, reference);
    std::istringstream input_stream{written_stream.str()};
    const Texture2D reparsed =
        Image::read_into_texture(input_stream, "written.png", ColorSpace::sRGB);

    ASSERT_EQ(reparsed.pixel_dimensions(), reference.pixel_dimensions());
    ASSERT_EQ(reparsed.pixels(), reference.pixels());
}

TEST(JPEG, write_produces_same_row_order_as_externally_created_png)
{
    // See `PNG.write_produces_same_row_order_as_externally_created_png`.
    const Texture2D reference =
        Image::read_into_texture(ResourceStream{rgbw_png_path()}, ColorSpace::sRGB);

    std::ostringstream written_stream;
    JPEG::write(written_stream, reference, 1.0f);
    std::istringstream input_stream{written_stream.str()};
    const Texture2D reparsed =
        Image::read_into_texture(input_stream, "written.jpeg", ColorSpace::sRGB);

    ASSERT_EQ(reparsed.pixel_dimensions(), reference.pixel_dimensions());

    // Accounts for lossy (JPEG) compression: equivalent to the Python tests' atol=2.
    assert_pixels_near(reparsed.pixels(), reference.pixels(), 2.0f);
}

TEST(Image, read_into_texture_with_FlipVertically_loads_rgbw_png_top_row_first)
{
    const Texture2D texture =
        Image::read_into_texture(
            ResourceStream{rgbw_png_path()},
            ColorSpace::sRGB,
            ImageLoadingFlag::FlipVertically);

    // Currently the inverse of the default (see `expected_rgbw_pixels`). Expected to flip in #65 (PR 1).
    ASSERT_EQ(texture.pixels(), (std::vector{Color::red(), Color::green(), Color::blue(), Color::white()}));
}
