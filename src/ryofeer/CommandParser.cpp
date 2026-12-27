#include "CommandParser.hpp"
#include <algorithm>
#include <cctype>

namespace Ryofeer {
    Command parseSpanishCommand(std::string text) {
        std::transform(text.begin(), text.end(), text.begin(), [](unsigned char c) {
            return static_cast<char>(std::tolower(c));
        });

        auto has = [&text](char const* word) { return text.find(word) != std::string::npos; };

        // Raices cortas para aceptar "borra", "borrar", "selecciona"...
        if (has("deshac") || has("deshaz") || has("undo")) return Command::Undo;
        if (has("rehac") || has("rehaz") || has("redo")) return Command::Redo;
        if (has("borr") || has("elimin")) return Command::DeleteSelected;
        if (has("select all") || (has("seleccion") && has("tod"))) return Command::SelectAll;
        if (has("mostrar") || has("muestra")) return Command::ShowLayout;
        if (has("deco")) return Command::Deco;
        if (has("layout") || has("nivel base")) return Command::Layout;
        return Command::Unknown;
    }
}
