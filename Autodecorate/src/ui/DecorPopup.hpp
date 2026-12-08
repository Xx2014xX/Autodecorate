#pragma once
#include <Geode/Geode.hpp>

#include "core/Types.hpp"

class DecorPopup : public geode::Popup {
public:
    static DecorPopup* create(EditorUI* ui);

protected:
    bool init(EditorUI* ui);

    void refresh();
    void onPrevStyle(cocos2d::CCObject*);
    void onNextStyle(cocos2d::CCObject*);
    void onToggle(cocos2d::CCObject*);
    void onDensityDown(cocos2d::CCObject*);
    void onDensityUp(cocos2d::CCObject*);
    void onDice(cocos2d::CCObject*);
    void onApply(cocos2d::CCObject*);
    void onClear(cocos2d::CCObject*);
    void onSaveDefaults(cocos2d::CCObject*);
    void onDump(cocos2d::CCObject*);

    EditorUI* m_ui = nullptr;
    autodeco::Options m_opt;
    cocos2d::CCLabelBMFont* m_styleLabel = nullptr;
    cocos2d::CCLabelBMFont* m_densityLabel = nullptr;
    cocos2d::CCLabelBMFont* m_seedLabel = nullptr;
};
