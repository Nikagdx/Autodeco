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
        class StudioPopup : public geode::Popup {
        protected:
            enum class Tab { Layout, Deco, AppChat };

            EditorUI* m_editor = nullptr;
            Tab m_tab = Tab::Layout;

            CCNode* m_layoutPage = nullptr;
            CCNode* m_decoPage = nullptr;
            CCNode* m_chatPage = nullptr;

            CCLabelBMFont* m_statusLabel = nullptr;
            ButtonSprite* m_tabLayoutSpr = nullptr;
            ButtonSprite* m_tabDecoSpr = nullptr;
            ButtonSprite* m_tabChatSpr = nullptr;
            ButtonSprite* m_levelSpr = nullptr;
            ButtonSprite* m_styleSpr = nullptr;

            geode::TextInput* m_input = nullptr;

            CCMenuItemSpriteExtra* makeButton(
                char const* text, float scale, float x, float y,
                CCNode* parentMenu, cocos2d::SEL_MenuHandler handler,
                ButtonSprite** outSprite = nullptr
            ) {
                auto sprite = ButtonSprite::create(text);
                sprite->setScale(scale);
                if (outSprite) *outSprite = sprite;
                auto button = CCMenuItemSpriteExtra::create(sprite, this, handler);
                button->setPosition({x, y});
                parentMenu->addChild(button);
                return button;
            }

            void setStatus(std::string const& text) {
                if (m_statusLabel) m_statusLabel->setString(text.c_str());
            }

            void updateTabButtons() {
                auto active = ccc3(90, 235, 255);
                auto idle = ccc3(255, 255, 255);
                if (m_tabLayoutSpr) m_tabLayoutSpr->setColor(m_tab == Tab::Layout ? active : idle);
                if (m_tabDecoSpr)   m_tabDecoSpr->setColor(m_tab == Tab::Deco ? active : idle);
                if (m_tabChatSpr)   m_tabChatSpr->setColor(m_tab == Tab::AppChat ? active : idle);

                if (m_layoutPage) m_layoutPage->setVisible(m_tab == Tab::Layout);
                if (m_decoPage)   m_decoPage->setVisible(m_tab == Tab::Deco);
                if (m_chatPage)   m_chatPage->setVisible(m_tab == Tab::AppChat);
            }

            void buildLayoutPage() {
                m_layoutPage = CCNode::create();
                m_layoutPage->setContentSize(m_mainLayer->getContentSize());
                auto menu = CCMenu::create();
                menu->setPosition({0.f, 0.f});
                m_layoutPage->addChild(menu);

                makeButton("Crear Layout 1.0", 0.60f, 102.f, 158.f, menu, menu_selector(StudioPopup::onLayout));
                makeButton(
                    fmt::format("Dificultad: {}", difficultyName()).c_str(),
                    0.56f, 260.f, 158.f, menu, menu_selector(StudioPopup::onLevel), &m_levelSpr
                );

                makeButton("Ver layout", 0.58f, 102.f, 112.f, menu, menu_selector(StudioPopup::onShow));
                makeButton("Seleccionar todo", 0.54f, 260.f, 112.f, menu, menu_selector(StudioPopup::onSelectAll));

                makeButton("Borrar", 0.58f, 92.f, 68.f, menu, menu_selector(StudioPopup::onDelete));
                makeButton("Deshacer", 0.58f, 180.f, 68.f, menu, menu_selector(StudioPopup::onUndo));
                makeButton("Rehacer", 0.58f, 268.f, 68.f, menu, menu_selector(StudioPopup::onRedo));

                m_mainLayer->addChild(m_layoutPage);
            }

            void buildDecoPage() {
                m_decoPage = CCNode::create();
                m_decoPage->setContentSize(m_mainLayer->getContentSize());
                auto menu = CCMenu::create();
                menu->setPosition({0.f, 0.f});
                m_decoPage->addChild(menu);

                makeButton("Aplicar Deco", 0.66f, 180.f, 158.f, menu, menu_selector(StudioPopup::onDeco));
                makeButton(
                    fmt::format("Estilo: {}", decoStyleName()).c_str(),
                    0.60f, 180.f, 112.f, menu, menu_selector(StudioPopup::onStyle), &m_styleSpr
                );
                makeButton("Ver layout", 0.58f, 180.f, 68.f, menu, menu_selector(StudioPopup::onShow));

                m_mainLayer->addChild(m_decoPage);
            }

            void buildChatPage() {
                m_chatPage = CCNode::create();
                m_chatPage->setContentSize(m_mainLayer->getContentSize());
                auto menu = CCMenu::create();
                menu->setPosition({0.f, 0.f});
                m_chatPage->addChild(menu);

                auto hint = CCLabelBMFont::create(
                    "Escribe ordenes en espanol o pega datos 1,id,2,x,3,y; de tu app:",
                    "chatFont.fnt"
                );
                hint->setScale(0.50f);
                hint->setPosition({180.f, 162.f});
                m_chatPage->addChild(hint);

                m_input = geode::TextInput::create(308.f, "Ej: layout hard / 1,1,2,315,3,15;", "chatFont.fnt");
                m_input->setCommonFilter(geode::CommonFilter::Any);
                m_input->setMaxCharCount(1000);
                m_input->setPosition({180.f, 122.f});
                m_chatPage->addChild(m_input);

                makeButton("Ejecutar / Importar", 0.58f, 180.f, 72.f, menu, menu_selector(StudioPopup::onSendChat));

                m_mainLayer->addChild(m_chatPage);
            }

            bool init(EditorUI* editor) {
                if (!Popup::init(360.f, 270.f)) return false;
                m_editor = editor;
                this->setTitle("AutoDeco Studio");

                makeButton("Layout",   0.56f, 80.f,  212.f, m_buttonMenu, menu_selector(StudioPopup::onTabLayout), &m_tabLayoutSpr);
                makeButton("Deco",     0.56f, 180.f, 212.f, m_buttonMenu, menu_selector(StudioPopup::onTabDeco), &m_tabDecoSpr);
                makeButton("App/Chat", 0.52f, 280.f, 212.f, m_buttonMenu, menu_selector(StudioPopup::onTabChat), &m_tabChatSpr);

                buildLayoutPage();
                buildDecoPage();
                buildChatPage();

                m_statusLabel = CCLabelBMFont::create("Listo.", "chatFont.fnt");
                m_statusLabel->setScale(0.62f);
                m_statusLabel->setPosition({132.f, 28.f});
                m_mainLayer->addChild(m_statusLabel);

                makeButton("Salir", 0.56f, 304.f, 28.f, m_buttonMenu, menu_selector(StudioPopup::onExit));

                updateTabButtons();
                return true;
            }

            void onTabLayout(CCObject*) {
                m_tab = Tab::Layout;
                updateTabButtons();
                setStatus("Pestana Layout 1.0.");
            }
            void onTabDeco(CCObject*) {
                m_tab = Tab::Deco;
                updateTabButtons();
                setStatus(fmt::format("Estilo: {}", decoStyleName()));
            }
            void onTabChat(CCObject*) {
                m_tab = Tab::AppChat;
                updateTabButtons();
                setStatus("Orden en espanol o datos de tu app.");
            }

            void onLayout(CCObject*) {
                if (createLayout(m_editor)) this->onClose(nullptr);
                else setStatus("No se pudo crear el layout.");
            }
            void onDeco(CCObject*) {
                if (createBasicDeco(m_editor)) this->onClose(nullptr);
                else setStatus("Crea un layout antes de decorar.");
            }
            void onSelectAll(CCObject*) {
                selectEverything(m_editor);
                this->onClose(nullptr);
            }
            void onDelete(CCObject*) {
                deleteSelection(m_editor);
                this->onClose(nullptr);
            }
            void onUndo(CCObject*) {
                undo(m_editor);
                setStatus("Accion deshecha.");
            }
            void onRedo(CCObject*) {
                redo(m_editor);
                setStatus("Accion rehecha.");
            }
            void onStyle(CCObject*) {
                auto name = nextDecoStyle();
                if (m_styleSpr) m_styleSpr->setString(fmt::format("Estilo: {}", name).c_str());
                setStatus(fmt::format("Estilo: {}", name));
            }
            void onShow(CCObject*) {
                showLayout(m_editor);
                this->onClose(nullptr);
            }
            void onLevel(CCObject*) {
                auto name = nextDifficulty();
                if (m_levelSpr) m_levelSpr->setString(fmt::format("Dificultad: {}", name).c_str());
                setStatus(fmt::format("Dificultad: {}", name));
            }
            void onSendChat(CCObject*) {
                if (!m_input) return;
                std::string text = m_input->getString();
                if (importLevelString(m_editor, text)) {
                    this->onClose(nullptr);
                    return;
                }
                if (runSpanishCommand(m_editor, text)) {
                    this->onClose(nullptr);
                    return;
                }
                setStatus("Orden invalida o sin layout.");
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
