#include "im_plot_demo_widget.h"

#include <liboscar/platform/widget_private.h>
#include <liboscar/ui/oscimgui.h>
#include <liboscar/utilities/c_string_view.h>

#include <memory>

using namespace osc;

class osc::ImPlotDemoWidget::Impl final : public WidgetPrivate {
public:
    static CStringView static_label() { return "oscar_demos/ImPlot"; }

    explicit Impl(ImPlotDemoWidget& owner, Widget* parent) :
        WidgetPrivate{owner, parent}
    {
        set_name(static_label());
    }

    void on_draw() { ui::plot::show_demo_panel(); }
};

CStringView osc::ImPlotDemoWidget::id()
{
    return Impl::static_label();
}

osc::ImPlotDemoWidget::ImPlotDemoWidget(Widget* parent) :
    Widget{std::make_unique<Impl>(*this, parent)}
{}
void osc::ImPlotDemoWidget::impl_on_draw()
{
    private_data().on_draw();
}
