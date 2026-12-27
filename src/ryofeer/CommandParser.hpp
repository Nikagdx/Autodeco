#pragma once
#include <string>

namespace Ryofeer {
    enum class Command {
        Unknown,
        Layout,
        Deco,
        SelectAll,
        DeleteSelected,
        Undo,
        Redo,
        ShowLayout
    };

    Command parseSpanishCommand(std::string text);
}
