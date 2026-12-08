#include "drawing_test_widget.h"

#include <liboscar/graphics/render_texture.h>
#include <liboscar/maths/common_functions.h>
#include <liboscar/platform/app.h>
#include <liboscar/platform/widget_private.h>
#include <liboscar/ui/oscimgui.h>
#include <liboscar/utilities/assertions.h>

#include <memory>

using namespace osc;

class osc::DrawingTestWidget::Impl final : public WidgetPrivate {
public:
    static CStringView static_label() { return "oscar_demos/DrawingTest"; }

    explicit Impl(DrawingTestWidget& owner, Widget* parent) :
        WidgetPrivate{owner, parent}
    {
        set_name(static_label());
    }

    bool on_event(Event&) { return false; }
    void on_tick() {}
    void on_draw()
    {
        RenderTexture tex{{
            .pixel_dimensions =
                Vector2i{static_cast<int>(App::get().main_window_device_pixel_ratio() * 256.0f)},
            .device_pixel_ratio = App::get().main_window_device_pixel_ratio(),
        }};
        OSC_ASSERT(all_of(equal_within_absdiff(tex.dimensions(), Vector2{256.0f}, 0.5f)));

        ui::begin_panel("p");
        ui::DrawList dl;
        dl.push_clip_rect(Rect::from_corners(Vector2{}, tex.dimensions()));
        dl.add_circle({.origin = {}, .radius = 50.0f}, Color::red());
        dl.add_circle_filled({.origin = Vector2{128.0f}, .radius = 64.0f}, Color::purple());
        dl.add_rect_filled(
            Rect::from_corners(Vector2{128.0f}, Vector2{200.0f}), Color::blue(), 3.0f);
        dl.render_to(tex);
        dl.pop_clip_rect();
        ui::draw_image(tex);
        ui::end_panel();
    }
};

CStringView osc::DrawingTestWidget::id()
{
    return Impl::static_label();
}
osc::DrawingTestWidget::DrawingTestWidget(Widget* parent) :
    Widget{std::make_unique<Impl>(*this, parent)}
{}
bool osc::DrawingTestWidget::impl_on_event(Event& e)
{
    return private_data().on_event(e);
}
void osc::DrawingTestWidget::impl_on_tick()
{
    private_data().on_tick();
}
void osc::DrawingTestWidget::impl_on_draw()
{
    private_data().on_draw();
}
