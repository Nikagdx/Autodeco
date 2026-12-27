#include <Geode/Geode.hpp>
#include <Geode/modify/EditorPauseLayer.hpp>
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <set>
#include <vector>

using namespace geode::prelude;

static std::pair<int, int> cell(CCPoint p) {
    return {
        static_cast<int>(std::floor(p.x / 30.f)),
        static_cast<int>(std::floor(p.y / 30.f))
    };
}

class $modify(DecoPause, EditorPauseLayer) {
    bool init(LevelEditorLayer* editor) {
        if (!EditorPauseLayer::init(editor)) return false;

        auto size = CCDirector::get()->getWinSize();
        auto menu = CCMenu::create();
        menu->setPosition({ size.width / 2.f, 25.f });

        auto btn = CCMenuItemSpriteExtra::create(
            ButtonSprite::create("Auto Deco"), this,
            menu_selector(DecoPause::onDeco));
        menu->addChild(btn);

        auto gen = CCMenuItemSpriteExtra::create(
            ButtonSprite::create("Layout + Deco"), this,
            menu_selector(DecoPause::onLayout));
        menu->addChild(gen);

        auto all = CCMenuItemSpriteExtra::create(
            ButtonSprite::create("Decorar todo"), this,
            menu_selector(DecoPause::onDecoAll));
        menu->addChild(all);

        menu->setScale(0.7f);
        menu->alignItemsHorizontallyWithPadding(10.f);
        this->addChild(menu, 100);
        return true;
    }

    void onLayout(CCObject*) {
        auto editor = m_editorLayer;
        if (!editor) return;

        auto mod = Mod::get();
        int top = static_cast<int>(mod->getSettingValue<int64_t>("top-id"));
        int bottom = static_cast<int>(mod->getSettingValue<int64_t>("bottom-id"));
        int spacing = std::max(1, static_cast<int>(mod->getSettingValue<int64_t>("spacing")));
        int layer = static_cast<int>(mod->getSettingValue<int64_t>("layer"));
        int total = std::max(1, static_cast<int>(mod->getSettingValue<int64_t>("obstacles")));

        float last = 0.f;
        if (editor->m_objects) {
            for (auto obj : CCArrayExt<GameObject*>(editor->m_objects)) {
                last = std::max(last, obj->getPositionX());
            }
        }
        int col = std::max(15, static_cast<int>(last / 30.f) + 8);

        std::string data;
        std::set<std::pair<int, int>> used;
        std::vector<std::pair<int, int>> blocks;

        auto put = [&](int id, int c, int row, int editorLayer = 0) {
            int x = c * 30 + 15;
            int y = row * 30 + 15;
            if (editorLayer > 0) {
                data += fmt::format("1,{},2,{},3,{},20,{};", id, x, y, editorLayer);
            } else {
                data += fmt::format("1,{},2,{},3,{};", id, x, y);
            }
            used.insert({ c, row });
            if (id == 1) blocks.push_back({ c, row });
        };

        for (int i = 0; i < total; i++) {
            switch (std::rand() % 4) {
                case 0:
                    put(8, col, 0);
                    col += 1;
                    break;
                case 1:
                    put(8, col, 0);
                    put(8, col + 1, 0);
                    col += 2;
                    break;
                case 2:
                    for (int k = 0; k < 4; k++) put(1, col + k, 0);
                    col += 4;
                    break;
                default:
                    for (int k = 0; k < 3; k++) put(1, col + k, 0);
                    for (int k = 3; k < 6; k++) {
                        put(1, col + k, 0);
                        put(1, col + k, 1);
                    }
                    col += 6;
                    break;
            }
            col += 6;
        }

        for (auto [c, row] : blocks) {
            if (c % spacing != 0) continue;
            if (top > 0 && !used.count({ c, row + 1 })) {
                put(top, c, row + 1, layer);
            }
            if (bottom > 0 && row - 1 >= 0 && !used.count({ c, row - 1 })) {
                put(bottom, c, row - 1, layer);
            }
        }

        if (!data.empty()) editor->createObjectsFromString(data, false, false);
        FLAlertLayer::create("Auto Deco", "Layout creado. Pruebalo en modo cubo.", "OK")->show();
    }

    void onDeco(CCObject*) {
        if (!m_editorLayer || !m_editorLayer->m_editorUI) return;
        decorate(m_editorLayer->m_editorUI->getSelectedObjects());
    }

    void onDecoAll(CCObject*) {
        if (!m_editorLayer) return;
        decorate(m_editorLayer->m_objects);
    }

    void decorate(CCArray* selected) {
        auto editor = m_editorLayer;
        if (!editor || !selected || selected->count() == 0) {
            FLAlertLayer::create("Auto Deco", "No hay bloques para decorar.", "OK")->show();
            return;
        }

        auto mod = Mod::get();
        int top = static_cast<int>(mod->getSettingValue<int64_t>("top-id"));
        int bottom = static_cast<int>(mod->getSettingValue<int64_t>("bottom-id"));
        int spacing = std::max(1, static_cast<int>(mod->getSettingValue<int64_t>("spacing")));
        int layer = static_cast<int>(mod->getSettingValue<int64_t>("layer"));

        std::set<std::pair<int, int>> used;
        if (editor->m_objects) {
            for (auto obj : CCArrayExt<GameObject*>(editor->m_objects)) {
                used.insert(cell(obj->getPosition()));
            }
        }

        std::string data;
        int count = 0;

        auto addCell = [&](int id, int c, int r) {
            if (id <= 0 || r < 0 || used.count({ c, r })) return;
            data += fmt::format("1,{},2,{},3,{},20,{};", id, c * 30 + 15, r * 30 + 15, layer);
            used.insert({ c, r });
            count++;
        };

        for (auto obj : CCArrayExt<GameObject*>(selected)) {
            if (obj->m_objectType != GameObjectType::Solid) continue;
            auto [c, r] = cell(obj->getPosition());
            if (c % spacing != 0) continue;
            addCell(top, c, r + 1);
            addCell(bottom, c, r - 1);
        }

        if (!data.empty()) editor->createObjectsFromString(data, false, false);
        FLAlertLayer::create("Auto Deco", fmt::format("Objetos agregados: {}", count), "OK")->show();
    }
};
