#include "im_gui_demo_tab.h"

#include <liboscar/platform/widget_private.h>
#include <liboscar/ui/oscimgui.h>

#include <memory>

using namespace osc;

class osc::ImGuiDemoTab::Impl final : public WidgetPrivate {
public:
    static CStringView static_label() { return "oscar_demos/ImGui"; }

    explicit Impl(ImGuiDemoTab& owner, Widget* parent) :
        WidgetPrivate{owner, parent}
    {
        set_name(static_label());
    }

    void on_draw() { ui::show_demo_panel(); }
};

CStringView osc::ImGuiDemoTab::id()
{
    return Impl::static_label();
}

osc::ImGuiDemoTab::ImGuiDemoTab(Widget* parent) :
    Widget{std::make_unique<Impl>(*this, parent)}
{}
void osc::ImGuiDemoTab::impl_on_draw()
{
    private_data().on_draw();
}
