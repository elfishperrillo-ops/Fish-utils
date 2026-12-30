#pragma once

#include <Geode/Geode.hpp>
#include "MainMenu.hpp"

using namespace geode::prelude;

class SettingsView : public CCNode {
protected:
    FishUtilsMainMenu* m_parentMenu = nullptr;
    CCLabelBMFont* m_maxObjValue = nullptr;
    CCLabelBMFont* m_qualityValue = nullptr;
    CCLabelBMFont* m_themeValue = nullptr;

    bool init(CCSize size, FishUtilsMainMenu* parent);
    void updateValues();

    CCMenuItemSpriteExtra* createPillToggle(bool initialState, SEL_MenuHandler callback);
    void updatePillVisual(CCMenuItemSpriteExtra* btn, bool state);

    void onToggleLayout(CCObject* sender);
    void onToggleDeco(CCObject* sender);
    void onToggleArt(CCObject* sender);
    void onCycleTheme(CCObject* sender);
    void onSelectThemePreset(CCObject* sender);
    void onChangeMaxObjects(CCObject* sender);
    void onCycleQuality(CCObject* sender);
    void onResetDefaults(CCObject* sender);

public:
    static SettingsView* create(CCSize size, FishUtilsMainMenu* parent);
};
