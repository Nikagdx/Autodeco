#include <Geode/Geode.hpp>
#include <Geode/modify/EditorPauseLayer.hpp>
#include <Geode/modify/EditorUI.hpp>
#include <Geode/binding/EditorUI.hpp>
#include <Geode/binding/LevelEditorLayer.hpp>

using namespace geode::prelude;

namespace Ryofeer {
    void openStudio(EditorUI* editor);
}

// Los botones usan un CCMenu propio: no dependen de los IDs de menus del juego,
// que podian no existir y dejaban el mod sin boton.

class $modify(AutoDecoEditorUI, EditorUI) {
    bool init(LevelEditorLayer* editorLayer) {
        if (!EditorUI::init(editorLayer)) return false;

        auto size = CCDirector::get()->getWinSize();
        auto menu = CCMenu::create();
        menu->setPosition({0.f, 0.f});
        menu->setID("autodeco-menu"_spr);

        auto sprite = ButtonSprite::create("AutoDeco");
        sprite->setScale(.5f);
        auto button = CCMenuItemSpriteExtra::create(
            sprite, this, menu_selector(AutoDecoEditorUI::onOpenAutoDeco)
        );
        button->setID("autodeco-button"_spr);
        button->setPosition({size.width / 2.f, size.height - 55.f});

        menu->addChild(button);
        this->addChild(menu, 100);
        return true;
    }

    void onOpenAutoDeco(CCObject*) {
        Ryofeer::openStudio(this);
    }
};

class $modify(AutoDecoPauseLayer, EditorPauseLayer) {
    bool init(LevelEditorLayer* editorLayer) {
        if (!EditorPauseLayer::init(editorLayer)) return false;

        auto size = CCDirector::get()->getWinSize();
        auto menu = CCMenu::create();
        menu->setPosition({0.f, 0.f});
        menu->setID("autodeco-pause-menu"_spr);

        auto button = CCMenuItemSpriteExtra::create(
            ButtonSprite::create("AutoDeco"), this,
            menu_selector(AutoDecoPauseLayer::onOpenAutoDeco)
        );
        button->setID("autodeco-pause-button"_spr);
        button->setPosition({size.width / 2.f, 30.f});

        menu->addChild(button);
        this->addChild(menu, 100);
        return true;
    }

    void onOpenAutoDeco(CCObject*) {
        if (m_editorLayer) Ryofeer::openStudio(m_editorLayer->m_editorUI);
    }
};
