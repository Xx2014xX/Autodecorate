#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>

#include "ui/DecorPopup.hpp"

using namespace geode::prelude;

class $modify(AutoDecorEditorUI, EditorUI) {
    bool init(LevelEditorLayer* editorLayer) {
        if (!EditorUI::init(editorLayer)) return false;

        auto* spr = ButtonSprite::create("Deco");
        spr->setScale(0.7f);
        auto* btn = CCMenuItemSpriteExtra::create(spr, this, menu_selector(AutoDecorEditorUI::onAutoDecor));
        btn->setID("open-popup-button"_spr);

        // Preferido: menú de Node IDs. Fallback: menú propio arriba a la izquierda.
        if (auto* menu = this->getChildByID("undo-menu")) {
            menu->addChild(btn);
            menu->updateLayout();
        } else {
            auto* m = CCMenu::create();
            auto win = CCDirector::get()->getWinSize();
            m->setPosition(50.f, win.height - 40.f);
            m->addChild(btn);
            this->addChild(m);
        }
        return true;
    }

    void onAutoDecor(CCObject*) { DecorPopup::create(this)->show(); }
};
