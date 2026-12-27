#include "EditorActions.hpp"
#include <Geode/binding/LevelEditorLayer.hpp>
#include <Geode/binding/GameObject.hpp>
#include <string>
#include <vector>
#include <algorithm>
#include "Styles.hpp"
#include <cctype>
#include <cmath>
#include <random>
#include <utility>

using namespace geode::prelude;

namespace Ryofeer {
    namespace {
        constexpr int kStyleCount = 7;
        constexpr char const* kStyleNames[kStyleCount] = {
            "Limpio", "Dreiton", "Aquarius", "First Race", "Slam", "Shock", "Sunshine"
        };
        int s_style = 0;

        constexpr char const* kLevelNames[3] = {"Easy", "Normal", "Hard"};
        int s_level = 1;

        // Offset vertical al crear deco desde getPosition().y.
        // Antes restaba 90.f y desplazaba la deco fuera de los bloques.
        constexpr float kDecoYOffset = 0.f;

        std::vector<Template> const kCleanDeco = {
            {{207, 0.f, 0.f, ",21,900,22,900"}},
            {{207, 0.f, 0.f, ",21,900,22,900"}},
            {{207, 0.f, 0.f, ",21,900,22,900"}, {120, 0.f, -10.f, ",21,901,24,-3"}}
        };

        std::vector<Color> const kCleanColors = {
            {1000, 20, 20, 60, 1.f, false}, {1001, 10, 10, 35, 1.f, false},
            {900, 0, 220, 255, 1.f, false}, {901, 255, 255, 255, .5f, true}
        };

        struct Cell { int col, row, id; };
        struct Pattern { int level; int width; std::vector<Cell> cells; };
        std::vector<Pattern> const kPatterns = {
            // Easy (1.0)
            {0, 1, {{0,0,8}}},
            {0, 1, {{0,0,1}}},
            {0, 5, {{0,0,1},{1,0,1},{2,0,1},{3,0,1},{4,0,1}}},
            // Normal (1.0)
            {1, 2, {{0,0,8},{1,0,8}}},
            {1, 8, {{0,0,1},{1,0,1},{2,0,1},{3,0,1},{4,0,1},{5,0,1},{6,0,1},{7,0,1},{5,1,8}}},
            {1, 9, {{0,0,1},{1,0,1},{2,0,1},{3,0,1},{4,0,1},{5,0,1},{6,0,1},{7,0,1},{8,0,1},
                    {4,1,1},{5,1,1},{6,1,1},{7,1,1},{8,1,1}}},
            // Hard (1.0)
            {2, 3, {{0,0,8},{1,0,8},{2,0,8}}},
            {2, 8, {{0,0,1},{1,0,1},{2,0,1},{3,0,8},{4,0,8},{5,0,1},{6,0,1},{7,0,1}}},
            {2, 10, {{0,0,1},{1,0,1},{2,0,1},{3,0,1},{4,0,1},{5,0,1},{6,0,1},{7,0,1},{8,0,1},{9,0,1},
                     {4,1,8},{9,1,8}}}
        };

        std::string objectString(Piece const& p, float x, float y) {
            return fmt::format("1,{},2,{},3,{}{};", p.id, x + p.x, y + p.y, p.extra);
        }

        std::vector<Template> const kDreitonDeco = {
            {{207, 0.f, 0.f, ",21,900,22,900"}, {211, -15.f, 15.f, ",21,1,24,11,128,4,129,4"},
             {120, 10.f, -2.f, ",21,901,24,-3,128,1.7,129,1.7"}},
            {{207, 0.f, 0.f, ",21,900,22,900"}, {551, -8.f, 2.f, ",21,901,24,-3,128,1.7,129,1.7"}},
            {{207, 0.f, 0.f, ",21,900,22,900"}, {211, -15.f, -15.f, ",21,1,24,11,128,4,129,4"},
             {120, 1.f, -11.f, ",21,901,24,-3,128,1.7,129,1.7"}}
        };

        void setBlockHidden(LevelEditorLayer* layer, CCPoint const& where, bool hidden) {
            if (!layer || !layer->m_objects) return;
            for (auto object : CCArrayExt<GameObject*>(layer->m_objects)) {
                if (object && object->m_objectID >= 1 && object->m_objectID <= 7 &&
                    ccpDistance(object->getPosition(), where) < 1.f) {
                    object->m_isHide = hidden;
                }
            }
        }
    }

    char const* nextDecoStyle() {
        s_style = (s_style + 1) % kStyleCount;
        return kStyleNames[s_style];
    }

    char const* decoStyleName() {
        return kStyleNames[s_style];
    }

    char const* nextDifficulty() {
        s_level = (s_level + 1) % 3;
        return kLevelNames[s_level];
    }

    char const* difficultyName() {
        return kLevelNames[s_level];
    }

    void chooseStyleFromText(std::string const& text) {
        std::string lower = text;
        std::transform(lower.begin(), lower.end(), lower.begin(), [](unsigned char c) {
            return static_cast<char>(std::tolower(c));
        });
        constexpr char const* words[kStyleCount] = {
            "limpio", "dreiton", "aquarius", "first race", "slam", "shock", "sunshine"
        };
        auto has = [&lower](char const* w) { return lower.find(w) != std::string::npos; };
        if (has("easy") || has("facil") || has("fácil")) s_level = 0;
        if (has("normal")) s_level = 1;
        if (has("hard") || has("dif")) s_level = 2;
        for (int i = 0; i < kStyleCount; ++i) {
            if (lower.find(words[i]) != std::string::npos) s_style = i;
        }
    }

    bool importLevelString(EditorUI* editor, std::string const& levelData) {
        if (!editor || !editor->m_editorLayer || levelData.empty()) return false;
        if (levelData.find(',') == std::string::npos || levelData.find(';') == std::string::npos) {
            return false;
        }
        editor->m_editorLayer->createObjectsFromString(levelData, false, false);
        return true;
    }

    bool createLayout(EditorUI* editor, int sections) {
        if (!editor || !editor->m_editorLayer) return false;
        auto layer = editor->m_editorLayer;
        sections = std::clamp(sections, 2, 60);

        float last = 0.f;
        if (layer->m_objects) {
            for (auto object : CCArrayExt<GameObject*>(layer->m_objects)) {
                if (object) last = std::max(last, object->getPosition().x);
            }
        }
        int column = std::max(10, static_cast<int>(last / 30.f) + 6);

        std::vector<size_t> pool;
        for (size_t i = 0; i < kPatterns.size(); ++i) {
            if (kPatterns[i].level <= s_level) pool.push_back(i);
        }
        if (pool.empty()) return false;

        static std::mt19937 rng{std::random_device{}()};
        std::uniform_int_distribution<size_t> pick(0, pool.size() - 1);
        std::uniform_int_distribution<int> extra(0, 2);
        int const gap = 7 - s_level;

        std::string result;
        size_t previous = pool.size();
        for (int i = 0; i < sections; ++i) {
            size_t index = pick(rng);
            if (index == previous) index = (index + 1) % pool.size();
            previous = index;
            auto const& pattern = kPatterns[pool[index]];
            for (auto const& cell : pattern.cells) {
                result += fmt::format("1,{},2,{},3,{};", cell.id,
                    (column + cell.col) * 30 + 15, cell.row * 30 + 15);
            }
            column += pattern.width + gap + extra(rng);
        }

        layer->createObjectsFromString(result, false, false);
        return true;
    }

    bool showLayout(EditorUI* editor) {
        if (!editor || !editor->m_editorLayer || !editor->m_editorLayer->m_objects) return false;
        for (auto object : CCArrayExt<GameObject*>(editor->m_editorLayer->m_objects)) {
            if (object && object->m_objectID >= 1 && object->m_objectID <= 7) object->m_isHide = false;
        }
        return true;
    }

    bool createBasicDeco(EditorUI* editor) {
        if (!editor || !editor->m_editorLayer || !editor->m_editorLayer->m_objects) return false;
        auto layer = editor->m_editorLayer;
        auto const& templates = s_style == 0 ? kCleanDeco
            : s_style == 1 ? kDreitonDeco : kDecoStyles[s_style - 2];

        std::vector<CCPoint> blocks;
        std::vector<std::pair<int, CCPoint>> existing;
        for (auto object : CCArrayExt<GameObject*>(layer->m_objects)) {
            if (!object) continue;
            int id = object->m_objectID;
            if (id >= 1 && id <= 7) blocks.push_back(object->getPosition());
            existing.push_back({id, object->getPosition()});
        }

        if (blocks.empty()) return false;

        std::string result;
        size_t index = 0;
        for (auto const& block : blocks) {
            auto const& t = templates[index % templates.size()];
            bool decorated = std::any_of(templates.begin(), templates.end(), [&](Template const& other) {
                auto const& first = other.front();
                CCPoint where{block.x + first.x, block.y + first.y};
                return std::any_of(existing.begin(), existing.end(), [&](auto const& e) {
                    return e.first == first.id && ccpDistance(e.second, where) < 1.f;
                });
            });
            if (decorated) continue;

            if (s_style <= 1) setBlockHidden(layer, block, true);

            for (auto const& piece : t) {
                result += objectString(piece, block.x, block.y + kDecoYOffset);
            }
            ++index;
        }

        if (result.empty()) return false;

        std::vector<GameObject*> old;
        for (auto object : CCArrayExt<GameObject*>(layer->m_objects)) {
            if (!object) continue;
            auto pos = object->getPosition();
            if (object->m_objectID == 899 && pos.x < 0.f && pos.y >= 900.f) old.push_back(object);
        }
        for (auto object : old) layer->removeObject(object, false);

        auto const& colors = s_style == 0 ? kCleanColors : kStyleColors[s_style - 1];
        int row = 0;
        for (auto const& c : colors) {
            result += fmt::format("1,899,2,-45,3,{},36,1,7,{},8,{},9,{},10,0,35,{},23,{}{};",
                915 + 30 * row++, c.r, c.g, c.b, c.opacity, c.channel, c.blending ? ",17,1" : "");
        }
        layer->createObjectsFromString(result, false, false);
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
