#include <Geode/Geode.hpp>
#include <Geode/binding/EditorUI.hpp>
#include <Geode/binding/LevelEditorLayer.hpp>
#include <Geode/modify/EditorPauseLayer.hpp>
#include "EditorActions.hpp"
#include "CommandParser.hpp"

using namespace geode::prelude;

namespace Ryofeer {
    namespace {
        EditorUI* getEditor(EditorPauseLayer* pause) {
            if (!pause || !pause->m_editorLayer) return nullptr;
            return pause->m_editorLayer->m_editorUI;
        }

        void showEditorTools(EditorPauseLayer* pause) {
            createQuickPopup(
                "Ryofeer | Herramientas",
                "Selecciona una acción del editor.",
                "Seleccionar todo", "Borrar selección",
                [pause](auto, bool second) {
                    auto editor = getEditor(pause);
                    if (!editor) return;
                    if (second) {
                        deleteSelection(editor);
                        FLAlertLayer::create("Ryofeer", "Se envió la acción de borrar al editor.", "OK")->show();
                    } else {
                        selectEverything(editor);
                    }
                }
            );
        }

        void showHistory(EditorPauseLayer* pause) {
            createQuickPopup(
                "Ryofeer | Historial",
                "Deshacer o rehacer la última acción registrada por el editor.",
                "Deshacer", "Rehacer",
                [pause](auto, bool second) {
                    auto editor = getEditor(pause);
                    if (!editor) return;
                    if (second) redo(editor);
                    else undo(editor);
                }
            );
        }

        void showMore(EditorPauseLayer* pause) {
            createQuickPopup(
                "Ryofeer | Más acciones",
                "Puedes generar decoración básica o abrir el historial.",
                "Deco básica", "Historial",
                [pause](auto, bool second) {
                    if (second) {
                        showHistory(pause);
                        return;
                    }
                    auto editor = getEditor(pause);
                    if (!editor) return;
                    createBasicDeco(editor);
                    FLAlertLayer::create("Ryofeer", "Decoración geométrica básica añadida. Usa Deshacer si quieres revertirla.", "OK")->show();
                }
            );
        }
    }

    void openStudio(EditorPauseLayer* pauseLayer) {
        createQuickPopup(
            "Ryofeer | Editor Studio",
            "Escribe tus ideas en español en futuras versiones.\n\nEsta versión inicial incluye Layout 1.0, Deco básica, selección, borrar y Undo/Redo.",
            "Crear Layout", "Herramientas",
            [pauseLayer](auto, bool second) {
                if (second) {
                    createQuickPopup(
                        "Ryofeer | Herramientas",
                        "Elige qué quieres hacer.",
                        "Seleccionar", "Más acciones",
                        [pauseLayer](auto, bool more) {
                            if (more) {
                                showMore(pauseLayer);
                                return;
                            }
                            auto editor = getEditor(pauseLayer);
                            if (editor) selectEverything(editor);
                        }
                    );
                    return;
                }
                auto editor = getEditor(pauseLayer);
                if (!editor) return;
                createLayout(editor);
                FLAlertLayer::create("Ryofeer", "Layout 1.0 creado. Es una base sencilla para seguir editando y decorar.", "OK")->show();
            }
        );
    }
}
