#include "Ecran.h"
#include <NKWindow/NKMain.h>

NKENTSEU_DEFINE_APP_DATA(([]() {
    nkentseu::NkAppData data{};
    data.appName = "mboaveroo";
    data.appVersion = "0.2.0";
    return data;
})());

int nkmain(const nkentseu::NkEntryState& state)
{
    return nkentseu::renderer::NkCanvasApp::Run<nkentseu::mboaveroo::Ecran>(state);
}
