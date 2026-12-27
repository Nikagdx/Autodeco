#include "EditorActions.hpp"
#include <Geode/binding/LevelEditorLayer.hpp>
#include <algorithm>
#include "ObjectDatabase.hpp"

using namespace geode::prelude;

namespace Ryofeer {
    namespace {
        // The uploaded catalogue contains these object IDs. The first milestone
        // deliberately uses a small, fixed palette rather than guessing at all
        // 1,606 catalogued IDs (the file does not label their visual categories).
        constexpr int kGroundBlock = 1;
        constexpr int kSpike = 8;
        constexpr int kDecorationBlock = 2;

        void place(EditorUI* editor, int objectID, float x, float y) {
            if (!editor || !isCataloguedObjectId(objectID)) return;
            // onCreateObject performs the editor's normal object creation path,
            // including snapping, adding to the level and registering undo data.
            editor->m_clickAtPosition = CCPoint(x, y);
            editor->onCreateObject(objectID);
        }
    }

    bool createLayout(EditorUI* editor, int blocks) {
        if (!editor || !editor->m_editorLayer) return false;
        blocks = std::clamp(blocks, 12, 80);

        // Simple 1.0 gameplay base: a ground row with spaced obstacles.
        // It is intentionally a starter layout, not a difficulty-perfect level.
        for (int i = 0; i < blocks; ++i) {
            const float x = 90.f + static_cast<float>(i) * 30.f;
            place(editor, kGroundBlock, x, 90.f);
        }
        for (int i = 4; i < blocks - 2; i += 6) {
            const float x = 90.f + static_cast<float>(i) * 30.f;
            place(editor, kSpike, x, 120.f);
        }
        return true;
    }

    bool createBasicDeco(EditorUI* editor, int sections) {
        if (!editor || !editor->m_editorLayer) return false;
        sections = std::clamp(sections, 2, 20);

        // Basic geometric trim using a confirmed ID from the supplied level
        // catalogue. A richer style palette needs visual/category labels for IDs.
        for (int section = 0; section < sections; ++section) {
            const float x = 120.f + static_cast<float>(section) * 180.f;
            place(editor, kDecorationBlock, x, 210.f);
            place(editor, kDecorationBlock, x + 30.f, 240.f);
            place(editor, kDecorationBlock, x + 60.f, 210.f);
        }
        return true;
    }

    bool selectEverything(EditorUI* editor) {
        if (!editor) return false;
        editor->selectAll();
        return true;
    }

    bool deleteSelection(EditorUI* editor) {
        if (!editor) return false;
        editor->onDeleteSelected(nullptr);
        return true;
    }

    bool undo(EditorUI* editor) {
        if (!editor || !editor->m_editorLayer) return false;
        editor->m_editorLayer->undoLastAction();
        return true;
    }

    bool redo(EditorUI* editor) {
        if (!editor || !editor->m_editorLayer) return false;
        editor->m_editorLayer->redoLastAction();
        return true;
    }
}
