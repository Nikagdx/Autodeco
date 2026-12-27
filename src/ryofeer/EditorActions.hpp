#pragma once
#include <Geode/Geode.hpp>
#include <Geode/binding/EditorUI.hpp>
#include <string>

namespace Ryofeer {
    bool createLayout(EditorUI* editor, int sections = 10);
    bool createBasicDeco(EditorUI* editor);
    char const* nextDecoStyle();
    char const* decoStyleName();
    void chooseStyleFromText(std::string const& text);
    bool selectEverything(EditorUI* editor);
    bool deleteSelection(EditorUI* editor);
    bool undo(EditorUI* editor);
    bool redo(EditorUI* editor);
}
