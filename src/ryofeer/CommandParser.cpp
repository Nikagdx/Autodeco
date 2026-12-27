#include "CommandParser.hpp"
#include <algorithm>
#include <cctype>

namespace Ryofeer {
    Command parseSpanishCommand(std::string text) {
        std::transform(text.begin(), text.end(), text.begin(), [](unsigned char c) {
            return static_cast<char>(std::tolower(c));
        });

        if (text.find("seleccionar todo") != std::string::npos || text.find("select all") != std::string::npos)
            return Command::SelectAll;
        if (text.find("borrar") != std::string::npos || text.find("eliminar") != std::string::npos)
            return Command::DeleteSelected;
        if (text.find("deshacer") != std::string::npos || text.find("undo") != std::string::npos)
            return Command::Undo;
        if (text.find("rehacer") != std::string::npos || text.find("redo") != std::string::npos)
            return Command::Redo;
        if (text.find("deco") != std::string::npos || text.find("decora") != std::string::npos || text.find("decorar") != std::string::npos)
            return Command::Deco;
        if (text.find("layout") != std::string::npos || text.find("nivel base") != std::string::npos)
            return Command::Layout;
        return Command::Unknown;
    }
}
