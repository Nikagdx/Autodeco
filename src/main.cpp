#include <Geode/Geode.hpp>
#include <Geode/modify/EditorPauseLayer.hpp>
#include "RyofeerEditorStudio.hpp"

using namespace geode::prelude;

class $modify(RyofeerEditorPauseLayer, EditorPauseLayer) {
    bool init(LevelEditorLayer* editorLayer) {
        if (!EditorPauseLayer::init(editorLayer)) return false;

        auto menu = this->getChildByID("actions-menu");
        if (!menu) menu = this->getChildByID("resume-menu");

        if (menu) {
            auto btn = CCMenuItemSpriteExtra::create(
                ButtonSprite::create("Ryofeer"),
                this,
                menu_selector(RyofeerEditorPauseLayer::onOpenRyofeer)
            );
            btn->setID("ryofeer-studio-btn"_spr);
            menu->addChild(btn);
            menu->updateLayout();
        }
        return true;
    }

    void onOpenRyofeer(CCObject*) {
        if (auto popup = RyofeerLayoutPopup::create()) {
            popup->show();
        }
    }
};
