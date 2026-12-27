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
        constexpr int kStyleCount = 6;
        constexpr char const* kStyleNames[kStyleCount] = {
            "Dreiton", "Aquarius", "First Race", "Slam", "Shock", "Sunshine"
        };
        int s_style = 0;

        // La cadena de nivel guarda la Y con 90 unidades menos que el editor.
        constexpr float kEditorGround = 90.f;

        std::string objectString(Piece const& p, float x, float y) {
            return fmt::format("1,{},2,{},3,{}{};", p.id, x + p.x, y + p.y, p.extra);
        }

        // Estilo original (nivel "Dreiton 2" de 4575 objetos).
        std::vector<Template> const kDreitonDeco = {
            {{207, 0.f, 0.f, ",21,7,22,7"}, {211, -15.f, 15.f, ",21,1,24,11,128,4,129,4"},
             {120, 10.f, -2.f, ",21,16,24,-3,128,1.7,129,1.7"}},
            {{207, 0.f, 0.f, ",21,7,22,7"}, {551, -8.f, 2.f, ",21,16,24,-3,128,1.7,129,1.7"}},
            {{207, 0.f, 0.f, ",21,7,22,7"}, {211, -15.f, -15.f, ",21,1,24,11,128,4,129,4"},
             {120, 1.f, -11.f, ",21,16,24,-3,128,1.7,129,1.7"}}
        };
    }

    char const* nextDecoStyle() {
        s_style = (s_style + 1) % kStyleCount;
        return kStyleNames[s_style];
    }

    char const* decoStyleName() {
        return kStyleNames[s_style];
    }

    void chooseStyleFromText(std::string const& text) {
        std::string lower = text;
        std::transform(lower.begin(), lower.end(), lower.begin(), [](unsigned char c) {
            return static_cast<char>(std::tolower(c));
        });
        constexpr char const* words[kStyleCount] = {
            "dreiton", "aquarius", "first race", "slam", "shock", "sunshine"
        };
        for (int i = 0; i < kStyleCount; ++i) {
            if (lower.find(words[i]) != std::string::npos) s_style = i;
        }
    }

    bool createLayout(EditorUI* editor, int sections) {
        if (!editor || !editor->m_editorLayer) return false;
        auto layer = editor->m_editorLayer;
        sections = std::clamp(sections, 2, 30);

        // Empieza despues del ultimo objeto que ya exista.
        float start = 90.f;
        for (auto object : CCArrayExt<GameObject*>(layer->m_objects)) {
            start = std::max(start, object->getPosition().x + 150.f);
        }
        start = std::floor(start / 30.f) * 30.f;

        static std::mt19937 rng{std::random_device{}()};
        std::uniform_int_distribution<size_t> pick(0, kLayoutChunks.size() - 1);

        std::string result;
        size_t last = kLayoutChunks.size();
        for (int i = 0; i < sections; ++i) {
            size_t index = pick(rng);
            if (index == last) index = (index + 1) % kLayoutChunks.size();
            last = index;
            for (auto const& piece : kLayoutChunks[index]) {
                result += objectString(piece, start, 0.f);
            }
            start += 330.f; // tramo de 8 casillas + 3 libres
        }

        layer->createObjectsFromString(result, false, false);
        return true;
    }

    bool createBasicDeco(EditorUI* editor) {
        if (!editor || !editor->m_editorLayer) return false;
        auto layer = editor->m_editorLayer;
        auto const& templates = s_style == 0 ? kDreitonDeco : kDecoStyles[s_style - 1];

        std::vector<CCPoint> blocks;
        std::vector<std::pair<int, CCPoint>> existing;
        for (auto object : CCArrayExt<GameObject*>(layer->m_objects)) {
            int id = object->m_objectID;
            if (id >= 1 && id <= 7) blocks.push_back(object->getPosition());
            existing.push_back({id, object->getPosition()});
        }

        std::string result;
        size_t index = 0;
        for (auto const& block : blocks) {
            auto const& t = templates[index % templates.size()];
            // No repetir la misma decoracion sobre un bloque ya decorado.
            bool decorated = std::any_of(templates.begin(), templates.end(), [&](Template const& other) {
                auto const& first = other.front();
                CCPoint where{block.x + first.x, block.y + first.y};
                return std::any_of(existing.begin(), existing.end(), [&](auto const& e) {
                    return e.first == first.id && ccpDistance(e.second, where) < 1.f;
                });
            });
            if (decorated) continue;

            for (auto const& piece : t) {
                result += objectString(piece, block.x, block.y - kEditorGround);
            }
            ++index;
        }

        if (result.empty()) return false;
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
