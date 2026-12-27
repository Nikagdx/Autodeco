#include <Geode/Geode.hpp>
#include <Geode/ui/Popup.hpp>
#include <Geode/binding/EditorUI.hpp>
#include <Geode/binding/LevelEditorLayer.hpp>
#include "EditorActions.hpp"

using namespace geode::prelude;

namespace Ryofeer {
    namespace {
        // Una sola ventana. La X y el boton atras de Android la cierran
        // sin ejecutar ninguna accion.
        class StudioPopup : public geode::Popup {
        protected:
            EditorUI* m_editor = nullptr;

            void addButton(char const* text, float x, float y, cocos2d::SEL_MenuHandler handler) {
                auto sprite = ButtonSprite::create(text);
                sprite->setScale(.65f);
                auto button = CCMenuItemSpriteExtra::create(sprite, this, handler);
                button->setPosition({x, y});
                m_buttonMenu->addChild(button);
            }

            bool init(EditorUI* editor) {
                if (!Popup::init(340.f, 230.f)) return false;
                m_editor = editor;
                this->setTitle("AutoDeco");

                addButton("Crear Layout", 90.f, 165.f, menu_selector(StudioPopup::onLayout));
                addButton("Deco basica", 250.f, 165.f, menu_selector(StudioPopup::onDeco));
                addButton("Seleccionar todo", 90.f, 125.f, menu_selector(StudioPopup::onSelectAll));
                addButton("Borrar", 250.f, 125.f, menu_selector(StudioPopup::onDelete));
                addButton("Deshacer", 90.f, 85.f, menu_selector(StudioPopup::onUndo));
                addButton("Rehacer", 250.f, 85.f, menu_selector(StudioPopup::onRedo));
                addButton("Salir", 170.f, 35.f, menu_selector(StudioPopup::onExit));
                return true;
            }

            void onLayout(CCObject*) {
                createLayout(m_editor);
                this->onClose(nullptr);
            }
            void onDeco(CCObject*) {
                createBasicDeco(m_editor);
                this->onClose(nullptr);
            }
            void onSelectAll(CCObject*) {
                selectEverything(m_editor);
                this->onClose(nullptr);
            }
            void onDelete(CCObject*) {
                deleteSelection(m_editor);
                this->onClose(nullptr);
            }
            void onUndo(CCObject*) { undo(m_editor); }
            void onRedo(CCObject*) { redo(m_editor); }
            void onExit(CCObject*) { this->onClose(nullptr); }

        public:
            static StudioPopup* create(EditorUI* editor) {
                auto popup = new StudioPopup;
                if (popup->init(editor)) {
                    popup->autorelease();
                    return popup;
                }
                delete popup;
                return nullptr;
            }
        };
    }

    void openStudio(EditorUI* editor) {
        if (!editor) return;
        if (auto popup = StudioPopup::create(editor)) popup->show();
    }
}
