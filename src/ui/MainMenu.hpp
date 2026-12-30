#pragma once

#include <Geode/Geode.hpp>
#include <Geode/ui/Popup.hpp>
#include <vector>
#include <string>

using namespace geode::prelude;

enum class FishTab {
    LayoutGen,
    Decoration,
    StyleLib,
    StyleMixer,
    ImageArt,
    VersionMgr,
    Settings
};

struct TabButtonEntry {
    CCMenuItemSpriteExtra* btn;
    CCLayerColor* activeBg;
    CCLabelBMFont* label;
    FishTab tab;
};

class FishUtilsMainMenu : public Popup<> {
protected:
    CCLayerColor* m_mainBg = nullptr;
    CCLayerColor* m_headerBg = nullptr;
    CCLayerColor* m_sidebarBg = nullptr;
    CCLayerColor* m_contentContainer = nullptr;
    CCMenu* m_sidebarMenu = nullptr;
    std::vector<TabButtonEntry> m_tabEntries;
    FishTab m_currentTab = FishTab::Settings;

    bool setup() override;
    void createSidebar();
    void switchTab(FishTab tab);
    void onTabButton(CCObject* sender);

public:
    void applyThemeColors();
    static FishUtilsMainMenu* create();
};
