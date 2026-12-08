#pragma once

#include <liboscar/platform/widget.h>

namespace osc
{
    class LOGLHDRWidget final : public Widget {
    public:
        static CStringView id();

        explicit LOGLHDRWidget(Widget*);

    private:
        void impl_on_mount() override;
        void impl_on_unmount() override;
        bool impl_on_event(Event&) override;
        void impl_on_draw() override;

        class Impl;
        OSC_WIDGET_DATA_GETTERS(Impl);
    };
}
