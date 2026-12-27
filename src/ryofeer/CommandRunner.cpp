#include "CommandRunner.hpp"
#include "CommandParser.hpp"
#include "EditorActions.hpp"
#include <Geode/Geode.hpp>

namespace Ryofeer {
    bool runSpanishCommand(EditorUI* editor, std::string const& text) {
        chooseStyleFromText(text);
        switch (parseSpanishCommand(text)) {
            case Command::Layout: return createLayout(editor);
            case Command::Deco: return createBasicDeco(editor);
            case Command::SelectAll: return selectEverything(editor);
            case Command::DeleteSelected: return deleteSelection(editor);
            case Command::Undo: return undo(editor);
            case Command::Redo: return redo(editor);
            case Command::ShowLayout: return showLayout(editor);
            case Command::Unknown: return false;
        }
        return false;
    }
}
