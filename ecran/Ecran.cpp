#include "Ecran.h"

#include <cstdint>

namespace nkentseu::mboaveroo
{
    Ecran::Ecran() = default;

    bool Ecran::OnGuiInit()
    {
        return NkCanvasGuiApp::OnGuiInit();
    }

    void Ecran::OnTick(float32 deltaTime)
    {
        NkCanvasGuiApp::OnTick(deltaTime);
    }

    void Ecran::OnDraw(nkgui::NkGuiDrawList &dl)
    {
        (void)dl;
    }

    bool Ecran::OnPointer(const NkPointer &pointer)
    {
        return NkCanvasGuiApp::OnPointer(pointer);
    }

    bool Ecran::OnKeyPress(const NkKeyPressEvent &event)
    {
        return NkCanvasGuiApp::OnKeyPress(event);
    }

    bool Ecran::OnEvent(const NkEvent &event)
    {
        return NkCanvasGuiApp::OnEvent(event);
    }
}
