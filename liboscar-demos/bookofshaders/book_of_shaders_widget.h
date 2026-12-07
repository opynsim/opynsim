#pragma once

#include <liboscar/platform/widget.h>

namespace osc
{
    class BookOfShadersWidget final : public Widget {
    public:
        static CStringView id();

        explicit BookOfShadersWidget(Widget*);

    private:
        void impl_on_draw() override;

        class Impl;
        OSC_WIDGET_DATA_GETTERS(Impl);
    };
}
