#include <Geode/Geode.hpp>
#include <Geode/modify/EditorPauseLayer.hpp>
#include <cmath>
#include <set>
#include <algorithm>
using namespace geode::prelude;

static std::pair<int, int> cell(CCPoint p) {
    return { (int)std::floor(p.x / 30.f), (int)std::floor(p.y / 30.f) };
}

class $modify(DecoPause, EditorPauseLayer) {
    bool init(LevelEditorLayer* editor) {
        if (!EditorPauseLayer::init(editor)) return false;
        auto size = CCDirector::get()->getWinSize();
        auto menu = CCMenu::create();
        menu->setPosition({ size.width / 2, 25.f });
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
        menu->setScale(.7f);
        menu->alignItemsHorizontallyWithPadding(10.f);
        this->addChild(menu, 100);
        return true;
    }

    void onLayout(CCObject*) {
        auto editor = m_editorLayer;
        auto mod = Mod::get();
        int top = mod->getSettingValue<int64_t>("top-id");
        int bottom = mod->getSettingValue<int64_t>("bottom-id");
        int spacing = mod->getSettingValue<int64_t>("spacing");
        int layer = mod->getSettingValue<int64_t>("layer");
        int total = mod->getSettingValue<int64_t>("obstacles");

        // Empieza despues del ultimo objeto para no encimar nada
        float last = 0.f;
        for (auto obj : CCArrayExt<GameObject*>(editor->m_objects)) {
            last = std::max(last, obj->getPositionX());
        }
        int col = std::max(15, (int)(last / 30.f) + 8);

        std::string data;
        std::set<std::pair<int, int>> used;
        std::vector<std::pair<int, int>> blocks;
        auto put = [&](int id, int c, int row) {
            data += fmt::format("1,{},2,{},3,{};", id, c * 30 + 15, row * 30 + 15);
            used.insert({ c, row });
            if (id == 1) blocks.push_back({ c, row });
        };

        for (int i = 0; i < total; i++) {
            switch (std::rand() % 4) {
                case 0: // un pincho
                    put(8, col, 0); col += 1; break;
                case 1: // dos pinchos
                    put(8, col, 0); put(8, col + 1, 0); col += 2; break;
                case 2: // plataforma
                    for (int k = 0; k < 4; k++) put(1, col + k, 0);
                    col += 4; break;
                default: // escalera
                    for (int k = 0; k < 3; k++) put(1, col + k, 0);
                    for (int k = 3; k < 6; k++) { put(1, col + k, 0); put(1, col + k, 1); }
                    col += 6; break;
            }
            col += 6; // espacio para aterrizar
        }

        for (auto [c, row] : blocks) {
            if (c % spacing != 0) continue;
            auto deco = [&](int id, int r) {
                if (r < 0 || used.count({ c, r })) return;
                data += fmt::format("1,{},2,{},3,{},20,{};", id, c * 30 + 15, r * 30 + 15, layer);
            };
            deco(top, row + 1);
            deco(bottom, row - 1);
        }

        editor->createObjectsFromString(data, false, false);
        FLAlertLayer::create("Auto Deco", "Layout creado. Pruebalo en modo cubo.", "OK")->show();
    }

    void onDeco(CCObject*) {
        decorate(m_editorLayer->m_editorUI->getSelectedObjects());
    }

    void onDecoAll(CCObject*) {
        decorate(m_editorLayer->m_objects);
    }

    void decorate(CCArray* selected) {
        auto editor = m_editorLayer;
        if (!selected || selected->count() == 0) {
            FLAlertLayer::create("Auto Deco", "No hay bloques para decorar.", "OK")->show();
            return;
        }

        auto mod = Mod::get();
        int top = mod->getSettingValue<int64_t>("top-id");
        int bottom = mod->getSettingValue<int64_t>("bottom-id");
        int spacing = mod->getSettingValue<int64_t>("spacing");
        int layer = mod->getSettingValue<int64_t>("layer");

        // Casillas ocupadas, para no poner deco dentro de otro bloque
        std::set<std::pair<int, int>> used;
        for (auto obj : CCArrayExt<GameObject*>(editor->m_objects)) {
            used.insert(cell(obj->getPosition()));
        }

        std::string data;
        int count = 0;
        auto add = [&](int id, float x, float y) {
            if (used.count(cell({ x, y }))) return;
            data += fmt::format("1,{},2,{},3,{},20,{};", id, x, y - 90.f, layer);
            count++;
        };

        for (auto obj : CCArrayExt<GameObject*>(selected)) {
            if (obj->m_objectType != GameObjectType::Solid) continue;
            auto p = obj->getPosition();
            if (cell(p).first % spacing != 0) continue;
            if (!used.count(cell({ p.x, p.y + 30.f }))) add(top, p.x, p.y + 30.f);
            if (!used.count(cell({ p.x, p.y - 30.f })) && p.y - 30.f > 90.f)
                add(bottom, p.x, p.y - 30.f);
        }

        if (!data.empty()) editor->createObjectsFromString(data, false, false);
        FLAlertLayer::create("Auto Deco",
            fmt::format("Objetos agregados: {}", count), "OK")->show();
    }
};
