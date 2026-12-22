#include "app.h"

#include <liboscar/graphics/camera.h>
#include <liboscar/graphics/color.h>
#include <liboscar/graphics/graphics.h>
#include <liboscar/graphics/material.h>
#include <liboscar/graphics/materials/mesh_basic_material.h>
#include <liboscar/graphics/mesh.h>
#include <liboscar/graphics/render_pass_config.h>
#include <liboscar/graphics/render_queue.h>
#include <liboscar/graphics/texture2d.h>
#include <liboscar/maths/matrix4x4.h>
#include <liboscar/maths/vector.h>
#include <liboscar/platform/screenshot.h>
#include <liboscar/platform/widget.h>

#include <gtest/gtest.h>

#include <algorithm>
#include <chrono>
#include <cstddef>
#include <future>
#include <span>
#include <vector>

using namespace osc;

namespace
{
    class TopHalfWidget final : public Widget
    {
    protected:
        void impl_on_draw() override
        {
            Mesh white_plane{};
            white_plane.set_vertices({
                {-1.0f, 0.0f, 0.0f},
                {-1.0f, 1.0f, 0.0f},
                { 1.0f, 0.0f, 0.0f},
                { 1.0f, 1.0f, 0.0f},
            });
            white_plane.set_indices({0, 2, 3, 0, 3, 1});

            RenderQueue queue{};
            queue.emplace(white_plane, MeshBasicMaterial{Color::white()});

            Camera camera;
            camera.set_projection_matrix_override(identity<Matrix4x4>());
            camera.set_view_matrix_override(identity<Matrix4x4>());

            graphics::render_to_main_window(queue, camera, {.clear_color = Color::red()});
        }
    };

    std::span<const Color> get_row(const std::vector<Color>& pixels, const ptrdiff_t stride, const ptrdiff_t row)
    {
        return std::span{pixels}.subspan(row * stride, stride);
    }
}

TEST(App, main_window_request_screenshot_has_bottom_row_first)
{
    App app;
    app.setup_main_loop<TopHalfWidget>();
    std::future<Screenshot> future = app.main_window_request_screenshot();
    app.do_main_loop_step();

    const std::future_status status = future.wait_for(std::chrono::seconds{0});

    app.teardown_main_loop();

    ASSERT_EQ(status, std::future_status::ready);

    const Texture2D texture = future.get().texture();
    const ptrdiff_t stride = texture.pixel_dimensions().x();
    const ptrdiff_t height = texture.pixel_dimensions().y();

    const std::vector<Color> pixels = texture.pixels();

    const std::span<const Color> bottom_row = get_row(pixels, stride, 0);
    ASSERT_EQ(std::ranges::count(bottom_row, Color::red()), stride);

    const std::span<const Color> top_row = get_row(pixels, stride, height - 1);
    ASSERT_EQ(std::ranges::count(top_row, Color::white()), stride);
}
