#include <Geode/Geode.hpp>
#include <Geode/ui/Popup.hpp>
#include <Geode/ui/TextInput.hpp>
#include <Geode/binding/EditorUI.hpp>
#include <Geode/binding/LevelEditorLayer.hpp>
#include "EditorActions.hpp"
#include "CommandRunner.hpp"

using namespace geode::prelude;

namespace Ryofeer {
    namespace {
        class ChatPopup : public geode::Popup {
        protected:
            EditorUI* m_editor = nullptr;
            geode::TextInput* m_input = nullptr;

            bool init(EditorUI* editor) {
                if (!Popup::init(340.f, 180.f)) return false;
                m_editor = editor;
                this->setTitle("Chat AutoDeco");

                m_input = geode::TextInput::create(290.f, "Ej: crea un layout", "chatFont.fnt");
                m_input->setCommonFilter(geode::CommonFilter::Any);
                m_input->setMaxCharCount(80);
                m_input->setPosition({170.f, 100.f});
                m_mainLayer->addChild(m_input);

                auto button = CCMenuItemSpriteExtra::create(
                    ButtonSprite::create("Enviar"), this, menu_selector(ChatPopup::onSend));
                button->setPosition({170.f, 45.f});
                m_buttonMenu->addChild(button);
                return true;
            }

            void onSend(CCObject*) {
                std::string text = m_input->getString();
                if (runSpanishCommand(m_editor, text)) {
                    this->onClose(nullptr);
                    return;
                }
                FLAlertLayer::create("AutoDeco",
                    "No pude hacerlo. Para decorar, crea antes un layout. Ordenes: crea un layout, decora, selecciona todo, borra, deshaz, rehaz.",
                    "OK")->show();
            }

        public:
            static ChatPopup* create(EditorUI* editor) {
                auto popup = new ChatPopup;
                if (popup->init(editor)) {
                    popup->autorelease();
                    return popup;
                }
                delete popup;
                return nullptr;
            }
        };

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
                if (!Popup::init(340.f, 270.f)) return false;
                m_editor = editor;
                this->setTitle("AutoDeco");

                addButton("Crear Layout", 90.f, 205.f, menu_selector(StudioPopup::onLayout));
                addButton("Deco basica", 250.f, 205.f, menu_selector(StudioPopup::onDeco));
                addButton("Seleccionar todo", 90.f, 165.f, menu_selector(StudioPopup::onSelectAll));
                addButton("Borrar", 250.f, 165.f, menu_selector(StudioPopup::onDelete));
                addButton("Deshacer", 90.f, 125.f, menu_selector(StudioPopup::onUndo));
                addButton("Rehacer", 250.f, 125.f, menu_selector(StudioPopup::onRedo));
                addButton("Dificultad", 90.f, 80.f, menu_selector(StudioPopup::onLevel));
                addButton("Ver layout", 250.f, 80.f, menu_selector(StudioPopup::onShow));
                addButton("Chat", 70.f, 35.f, menu_selector(StudioPopup::onChat));
                addButton("Estilo", 170.f, 35.f, menu_selector(StudioPopup::onStyle));
                addButton("Salir", 270.f, 35.f, menu_selector(StudioPopup::onExit));
                return true;
            }

            void onLayout(CCObject*) {
                createLayout(m_editor);
                this->onClose(nullptr);
            }
            void onDeco(CCObject*) {
                bool ok = createBasicDeco(m_editor);
                this->onClose(nullptr);
                if (!ok) {
                    FLAlertLayer::create("AutoDeco",
                        "No hay bloques nuevos para decorar. Crea primero un layout.", "OK")->show();
                }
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
            void onStyle(CCObject*) {
                FLAlertLayer::create("AutoDeco",
                    fmt::format("Estilo de deco: {}", nextDecoStyle()).c_str(), "OK")->show();
            }
            void onShow(CCObject*) {
                showLayout(m_editor);
                this->onClose(nullptr);
            }
            void onLevel(CCObject*) {
                FLAlertLayer::create("AutoDeco",
                    fmt::format("Dificultad del layout: {}", nextDifficulty()).c_str(), "OK")->show();
            }
            void onChat(CCObject*) {
                auto editor = m_editor;
                this->onClose(nullptr);
                if (auto chat = ChatPopup::create(editor)) chat->show();
            }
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
