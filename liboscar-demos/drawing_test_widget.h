#pragma once

#include <liboscar/platform/widget.h>
#include <liboscar/utilities/c_string_view.h>

namespace osc
{
    class DrawingTestWidget : public Widget {
    public:
        static CStringView id();

        explicit DrawingTestWidget(Widget*);

    private:
        bool impl_on_event(Event&) override;
        void impl_on_tick() override;
        void impl_on_draw() override;

        class Impl;
        OSC_WIDGET_DATA_GETTERS(Impl);
    };
}
