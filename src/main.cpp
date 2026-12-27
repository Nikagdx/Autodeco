#include <Geode/Geode.hpp>
#include <Geode/modify/EditorPauseLayer.hpp>
#include <Geode/binding/EditorUI.hpp>
#include <Geode/binding/LevelEditorLayer.hpp>

using namespace geode::prelude;

namespace Ryofeer {
    void openStudio(EditorPauseLayer* pauseLayer);
}

class $modify(RyofeerEditorPauseLayer, EditorPauseLayer) {
    bool init(LevelEditorLayer* editorLayer) {
        if (!EditorPauseLayer::init(editorLayer)) return false;

        auto menu = this->getChildByID("actions-menu");
        if (!menu) menu = this->getChildByID("resume-menu");
        if (!menu) return true;

        auto button = CCMenuItemSpriteExtra::create(
            ButtonSprite::create("Ryofeer"),
            this,
            menu_selector(RyofeerEditorPauseLayer::onOpenRyofeer)
        );
        button->setID("ryofeer-studio-btn"_spr);
        menu->addChild(button);
        menu->updateLayout();
        return true;
    }

    void onOpenRyofeer(CCObject*) {
        Ryofeer::openStudio(this);
    }
};
