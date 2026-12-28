#include "FitnessClubApp.h"
#include "ColorTerminalView.h"
#include <memory>
#include <windows.h>

int main() {
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);

    auto view = std::make_unique<ColorTerminalView>();
    FitnessClubApp app(std::move(view));
    app.run();

    return 0;
}
