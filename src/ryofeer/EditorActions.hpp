#pragma once
#include <Geode/Geode.hpp>
#include <Geode/binding/EditorUI.hpp>

namespace Ryofeer {
    bool createLayout(EditorUI* editor, int blocks = 24);
    bool createBasicDeco(EditorUI* editor, int sections = 6);
    bool selectEverything(EditorUI* editor);
    bool deleteSelection(EditorUI* editor);
    bool undo(EditorUI* editor);
    bool redo(EditorUI* editor);
}
