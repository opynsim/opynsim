#pragma once

#include <liboscar/platform/widget.h>

namespace osc
{
    class CustomWidgetsWidget final : public Widget {
    public:
        static CStringView id();

        explicit CustomWidgetsWidget(Widget*);

    private:
        void impl_on_draw() override;

        class Impl;
        OSC_WIDGET_DATA_GETTERS(Impl);
    };
}
