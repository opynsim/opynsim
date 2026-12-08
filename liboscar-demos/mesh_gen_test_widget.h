#pragma once

#include <liboscar/platform/widget.h>

namespace osc
{
    class MeshGenTestWidget final : public Widget {
    public:
        static CStringView id();

        explicit MeshGenTestWidget(Widget*);

    private:
        void impl_on_draw() override;

        class Impl;
        OSC_WIDGET_DATA_GETTERS(Impl);
    };
}
