#pragma once
#include <Geode/Geode.hpp>
#include <Geode/binding/EditorUI.hpp>
#include <string>

namespace Ryofeer {
    bool createLayout(EditorUI* editor, int sections = 20);
    bool createBasicDeco(EditorUI* editor);
    bool importLevelString(EditorUI* editor, std::string const& levelData);
    char const* nextDifficulty();
    char const* difficultyName();
    char const* nextDecoStyle();
    char const* decoStyleName();
    void chooseStyleFromText(std::string const& text);
    bool showLayout(EditorUI* editor);
    bool selectEverything(EditorUI* editor);
    bool deleteSelection(EditorUI* editor);
    bool undo(EditorUI* editor);
    bool redo(EditorUI* editor);
}
