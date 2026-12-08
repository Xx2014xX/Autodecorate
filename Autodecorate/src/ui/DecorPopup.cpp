#include "DecorPopup.hpp"

#include <algorithm>
#include <random>

#include "core/Decorator.hpp"

using namespace geode::prelude;
using namespace autodeco;

DecorPopup* DecorPopup::create(EditorUI* ui) {
    auto* ret = new DecorPopup;
    if (ret->init(ui)) {
        ret->autorelease();
        return ret;
    }
    delete ret;
    return nullptr;
}

bool DecorPopup::init(EditorUI* ui) {
    // v6: Popup no es plantilla; init(ancho, alto). TODO: confirmar firma exacta en migrate-v6.
    if (!Popup::init(360.f, 320.f)) return false;
    m_ui = ui;
    m_opt = loadDefaults();
    this->setTitle("Auto Decorate");

    auto* menu = CCMenu::create();
    menu->setPosition(0.f, 0.f);
    m_mainLayer->addChild(menu);

    auto label = [&](char const* text, float x, float y, float scale) {
        auto* l = CCLabelBMFont::create(text, "bigFont.fnt");
        l->setScale(scale);
        l->setPosition(x, y);
        m_mainLayer->addChild(l);
        return l;
    };
    auto button = [&](CCNode* spr, SEL_MenuHandler cb, float x, float y) {
        auto* b = CCMenuItemSpriteExtra::create(spr, this, cb);
        b->setPosition(x, y);
        menu->addChild(b);
        return b;
    };

    // Estilo
    auto* left = CCSprite::createWithSpriteFrameName("edit_leftBtn_001.png");
    auto* right = CCSprite::createWithSpriteFrameName("edit_rightBtn_001.png");
    button(left, menu_selector(DecorPopup::onPrevStyle), 60.f, 270.f);
    button(right, menu_selector(DecorPopup::onNextStyle), 300.f, 270.f);
    m_styleLabel = label("", 180.f, 270.f, 0.7f);

    // Capas
    label("Capas a aplicar", 180.f, 238.f, 0.45f);
    struct T { char const* name; float x, y; };
    T toggles[4] = {{"Fondo", 60.f, 210.f}, {"Particulas", 190.f, 210.f},
                    {"Efectos", 60.f, 175.f}, {"Decoracion", 190.f, 175.f}};
    bool states[4] = {m_opt.layers.background, m_opt.layers.particles, m_opt.layers.effects,
                      m_opt.layers.decoration};
    for (int i = 0; i < 4; ++i) {
        auto* t = CCMenuItemToggler::createWithStandardSprites(this, menu_selector(DecorPopup::onToggle), 0.6f);
        t->setTag(i);
        t->setPosition(toggles[i].x, toggles[i].y);
        t->toggle(states[i]);
        menu->addChild(t);
        auto* l = label(toggles[i].name, toggles[i].x + 22.f, toggles[i].y, 0.4f);
        l->setAnchorPoint({0.f, 0.5f});
    }

    // Densidad
    button(CCSprite::createWithSpriteFrameName("edit_leftBtn_001.png"), menu_selector(DecorPopup::onDensityDown), 80.f, 135.f);
    button(CCSprite::createWithSpriteFrameName("edit_rightBtn_001.png"), menu_selector(DecorPopup::onDensityUp), 280.f, 135.f);
    m_densityLabel = label("", 180.f, 135.f, 0.5f);

    // Semilla
    m_seedLabel = label("", 150.f, 98.f, 0.45f);
    button(ButtonSprite::create("Azar"), menu_selector(DecorPopup::onDice), 270.f, 98.f);

    // Acciones
    button(ButtonSprite::create("Aplicar"), menu_selector(DecorPopup::onApply), 105.f, 58.f);
    button(ButtonSprite::create("Limpiar"), menu_selector(DecorPopup::onClear), 255.f, 58.f);
    button(ButtonSprite::create("Guardar ajustes"), menu_selector(DecorPopup::onSaveDefaults), 105.f, 22.f);
    button(ButtonSprite::create("Log obj."), menu_selector(DecorPopup::onDump), 255.f, 22.f);

    refresh();
    return true;
}

void DecorPopup::refresh() {
    m_styleLabel->setString(std::string(styleSettingName(m_opt.style)).c_str());
    m_densityLabel->setString(std::format("Densidad {:.2f}x", m_opt.density).c_str());
    m_seedLabel->setString(std::format("Semilla: {}", m_opt.seed).c_str());
}

void DecorPopup::onPrevStyle(CCObject*) {
    auto n = kAllStyles.size();
    m_opt.style = kAllStyles[(static_cast<std::size_t>(m_opt.style) + n - 1) % n];
    refresh();
}
void DecorPopup::onNextStyle(CCObject*) {
    m_opt.style = kAllStyles[(static_cast<std::size_t>(m_opt.style) + 1) % kAllStyles.size()];
    refresh();
}
void DecorPopup::onToggle(CCObject* s) {
    auto* t = static_cast<CCMenuItemToggler*>(s);
    bool on = !t->isToggled();  // el callback se ejecuta antes de cambiar el estado
    switch (t->getTag()) {
        case 0: m_opt.layers.background = on; break;
        case 1: m_opt.layers.particles = on; break;
        case 2: m_opt.layers.effects = on; break;
        case 3: m_opt.layers.decoration = on; break;
    }
}
void DecorPopup::onDensityDown(CCObject*) { m_opt.density = std::max(0.25f, m_opt.density - 0.25f); refresh(); }
void DecorPopup::onDensityUp(CCObject*) { m_opt.density = std::min(2.0f, m_opt.density + 0.25f); refresh(); }
void DecorPopup::onDice(CCObject*) {
    std::random_device rd;
    m_opt.seed = rd() % 1000000u;
    refresh();
}

static void show(Result const& r) {
    Notification::create(r.message, r.ok ? NotificationIcon::Success : NotificationIcon::Error)->show();
}

void DecorPopup::onApply(CCObject*) { show(applyStyle(m_ui, m_opt)); }
void DecorPopup::onClear(CCObject*) { show(clearStyle(m_ui)); }
void DecorPopup::onSaveDefaults(CCObject*) {
    saveDefaults(m_opt);
    Notification::create("Ajustes guardados como predeterminados", NotificationIcon::Success)->show();
}
void DecorPopup::onDump(CCObject*) { show(dumpSelected(m_ui)); }
