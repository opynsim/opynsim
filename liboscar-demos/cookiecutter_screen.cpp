#include "cookiecutter_screen.h"

#include <liboscar/platform/widget_private.h>
#include <liboscar/ui/oscimgui.h>

#include <memory>

class osc::CookiecutterScreen::Impl final : public WidgetPrivate {
public:
    static CStringView static_label() { return "oscar_demos/Cookiecutter"; }

    explicit Impl(CookiecutterScreen& owner, Widget* parent) :
        WidgetPrivate{owner, parent}
    {
        set_name(static_label());
    }

    void on_mount()
    {
        // called when app receives the screen, but before it starts pumping events
        // into it, ticking it, drawing it, etc.
    }

    void on_unmount()
    {
        // called when the app is going to stop pumping events/ticks/draws into this
        // screen (e.g. because the app is quitting, or transitioning to some other screen)
    }

    bool on_event(Event&) { return false; }

    void on_tick()
    {
        // called once per frame, before drawing

        // use this if you need to regularly update something (e.g. an animation, or
        // file polling)
    }

    void on_draw()
    {
        // called once per frame. Code in here should use drawing primitives, `Graphics`,
        // `ui`, etc. to draw things into the screen.

        ui::begin_panel("cookiecutter panel");
        ui::draw_text("hello world");
        ui::draw_checkbox("checkbox_state", &checkbox_state_);
        ui::end_panel();
    }

private:
    bool checkbox_state_ = false;
};

osc::CStringView osc::CookiecutterScreen::id()
{
    return Impl::static_label();
}

osc::CookiecutterScreen::CookiecutterScreen(Widget* parent) :
    Widget{std::make_unique<Impl>(*this, parent)}
{}
void osc::CookiecutterScreen::impl_on_mount()
{
    private_data().on_mount();
}
void osc::CookiecutterScreen::impl_on_unmount()
{
    private_data().on_unmount();
}
bool osc::CookiecutterScreen::impl_on_event(Event& e)
{
    return private_data().on_event(e);
}
void osc::CookiecutterScreen::impl_on_tick()
{
    private_data().on_tick();
}
void osc::CookiecutterScreen::impl_on_draw()
{
    private_data().on_draw();
}
