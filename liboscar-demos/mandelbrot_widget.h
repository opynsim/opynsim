#pragma once

#include <liboscar/platform/widget.h>

namespace osc
{
    class MandelbrotWidget final : public Widget {
    public:
        static CStringView id();

        explicit MandelbrotWidget(Widget*);

    private:
        bool impl_on_event(Event&) override;
        void impl_on_draw() override;

        class Impl;
        OSC_WIDGET_DATA_GETTERS(Impl);
    };
}
