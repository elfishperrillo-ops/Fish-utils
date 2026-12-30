#pragma once
#include <Geode/Geode.hpp>
#include <vector>

using namespace geode::prelude;

enum class FishTab { LayoutGen, Decoration, StyleLib, StyleMixer, ImageArt, VersionMgr, Settings };

struct TabEntry {
    CCMenuItemSpriteExtra* btn;
    CCLayerColor* activeBg;
    CCLabelBMFont* label;
    FishTab tab;
};

class FishUtilsMainMenu : public geode::Popup {
protected:
    CCLayerColor* m_mainBg = nullptr;
    CCLayerColor* m_headerBg = nullptr;
    CCLayerColor* m_sidebarBg = nullptr;
    CCLayerColor* m_contentContainer = nullptr;
    CCMenu* m_sidebarMenu = nullptr;
    std::vector<TabEntry> m_tabEntries;

    CCLabelBMFont* m_maxObjValue = nullptr;
    CCLabelBMFont* m_qualityValue = nullptr;
    CCLabelBMFont* m_themeValue = nullptr;

    bool init() {
        if (!Popup::init(470.f, 285.f, "GJ_square05.png")) return false;
        this->setTitle("");

        m_mainBg = CCLayerColor::create({22, 18, 36, 250}, 458.f, 273.f);
        m_mainBg->setPosition({6.f, 6.f});
        m_mainLayer->addChild(m_mainBg, -1);

        m_headerBg = CCLayerColor::create({30, 24, 50, 255}, 458.f, 30.f);
        m_headerBg->setPosition({6.f, 249.f});
        m_mainLayer->addChild(m_headerBg, 0);

        auto dividerH = CCLayerColor::create({70, 55, 115, 180}, 458.f, 1.f);
        dividerH->setPosition({6.f, 249.f});
        m_mainLayer->addChild(dividerH, 1);

        if (auto icon = CCSprite::create("logo.png"_spr)) {
            float sc = 22.f / std::max(icon->getContentWidth(), icon->getContentHeight());
            icon->setScale(sc);
            icon->setPosition({22.f, 264.f});
            m_mainLayer->addChild(icon, 2);
        }

        auto titleLbl = CCLabelBMFont::create("Fish Utils v1.0.0", "chatFont.fnt");
        titleLbl->setScale(0.85f);
        titleLbl->setColor({235, 235, 245});
        titleLbl->setAnchorPoint({0.f, 0.5f});
        titleLbl->setPosition({40.f, 264.f});
        m_mainLayer->addChild(titleLbl, 2);

        auto subLbl = CCLabelBMFont::create("GD 2.2091  |  ARM64  |  Geode", "chatFont.fnt");
        subLbl->setScale(0.68f);
        subLbl->setColor({165, 155, 195});
        subLbl->setPosition({245.f, 264.f});
        m_mainLayer->addChild(subLbl, 2);

        if (m_closeBtn) m_closeBtn->setVisible(false);
        auto topMenu = CCMenu::create();
        topMenu->setPosition({0.f, 0.f});
        m_mainLayer->addChild(topMenu, 3);

        auto xLbl = CCLabelBMFont::create("x", "chatFont.fnt");
        xLbl->setScale(1.1f);
        xLbl->setColor({180, 175, 205});
        auto xBtn = CCMenuItemSpriteExtra::create(xLbl, this, menu_selector(FishUtilsMainMenu::onClose));
        xBtn->setPosition({450.f, 265.f});
        topMenu->addChild(xBtn);

        m_sidebarBg = CCLayerColor::create({26, 21, 44, 255}, 92.f, 243.f);
        m_sidebarBg->setPosition({6.f, 6.f});
        m_mainLayer->addChild(m_sidebarBg, 0);

        auto dividerV = CCLayerColor::create({70, 55, 115, 180}, 1.f, 243.f);
        dividerV->setPosition({98.f, 6.f});
        m_mainLayer->addChild(dividerV, 1);

        m_contentContainer = CCLayerColor::create({20, 16, 34, 255}, 365.f, 243.f);
        m_contentContainer->setPosition({99.f, 6.f});
        m_mainLayer->addChild(m_contentContainer, 0);

        this->applyThemeColors();
        this->buildSidebar();
        this->switchTab(FishTab::Settings);
        return true;
    }

    void applyThemeColors() {
        int64_t theme = Mod::get()->getSavedValue<int64_t>("ui_theme", 0);
        if (theme == 1) {
            m_mainBg->setColor({12, 24, 34}); m_headerBg->setColor({16, 34, 48});
            m_sidebarBg->setColor({14, 28, 40}); m_contentContainer->setColor({10, 20, 30});
        } else if (theme == 2) {
            m_mainBg->setColor({20, 20, 24}); m_headerBg->setColor({28, 28, 34});
            m_sidebarBg->setColor({24, 24, 29}); m_contentContainer->setColor({18, 18, 22});
        } else {
            m_mainBg->setColor({24, 18, 40}); m_headerBg->setColor({32, 24, 54});
            m_sidebarBg->setColor({28, 21, 46}); m_contentContainer->setColor({22, 16, 36});
        }
    }

    void buildSidebar() {
        m_sidebarMenu = CCMenu::create();
        m_sidebarMenu->setPosition({0.f, 0.f});
        m_mainLayer->addChild(m_sidebarMenu, 2);

        std::vector<std::pair<const char*, FishTab>> tabs = {
            {"AI Layout", FishTab::LayoutGen}, {"AI Deco", FishTab::Decoration},
            {"Styles", FishTab::StyleLib}, {"Mixer", FishTab::StyleMixer},
            {"Image Art", FishTab::ImageArt}, {"Versions", FishTab::VersionMgr},
            {"Settings", FishTab::Settings}
        };

        for (size_t i = 0; i < tabs.size(); ++i) {
            float yPos = 230.f - (i * 31.f);
            auto bg = CCLayerColor::create({82, 58, 148, 220}, 80.f, 22.f);
            bg->setPosition({12.f, yPos - 11.f});
            bg->setVisible(false);
            m_mainLayer->addChild(bg, 1);

            auto lbl = CCLabelBMFont::create(tabs[i].first, "chatFont.fnt");
            lbl->setScale(0.78f);
            auto hit = CCNode::create();
            hit->setContentSize({80.f, 22.f});
            lbl->setPosition({40.f, 11.f});
            hit->addChild(lbl);

            auto btn = CCMenuItemSpriteExtra::create(hit, this, menu_selector(FishUtilsMainMenu::onTabClick));
            btn->setTag(static_cast<int>(tabs[i].second));
            btn->setPosition({52.f, yPos});
            m_sidebarMenu->addChild(btn);
            m_tabEntries.push_back({btn, bg, lbl, tabs[i].second});
        }
    }

    void onTabClick(CCObject* sender) {
        this->switchTab(static_cast<FishTab>(sender->getTag()));
    }

    void switchTab(FishTab tab) {
        m_contentContainer->removeAllChildrenWithCleanup(true);
        int64_t theme = Mod::get()->getSavedValue<int64_t>("ui_theme", 0);
        ccColor3B actCol = (theme == 1) ? ccColor3B{0, 165, 215} : (theme == 2) ? ccColor3B{75, 75, 90} : ccColor3B{85, 58, 155};

        for (auto& e : m_tabEntries) {
            bool sel = (e.tab == tab);
            e.activeBg->setVisible(sel);
            e.activeBg->setColor(actCol);
            e.label->setColor(sel ? ccColor3B{255, 255, 255} : ccColor3B{165, 160, 190});
        }

        if (tab == FishTab::Settings) {
            this->renderSettings();
        } else {
            const char* title = "Modulo en Desarrollo";
            const char* desc = "Pendiente para la siguiente etapa.\nNo hay botones simulados.";
            if (tab == FishTab::LayoutGen) {
                title = "AI Layout Generator";
                desc = Mod::get()->getSavedValue<bool>("mod_ai_layout", true)
                    ? "Estado: Listo para Etapa 2.\nGeneracion procedural de gamemodes e insercion real en el editor."
                    : "Modulo desactivado en Settings.";
            } else if (tab == FishTab::Decoration) {
                title = "AI Auto Decoration";
                desc = "Estado: Pendiente (Etapa 3).\nDeteccion de espacios y colocacion automatica de estructuras.";
            } else if (tab == FishTab::StyleLib) {
                title = "Style Library & Creator";
                desc = "Estado: Pendiente (Etapa 3).\nPresets: Glow, Modern, Hell, Galaxy, Cyberpunk, Industrial.";
            } else if (tab == FishTab::StyleMixer) {
                title = "Style Mixer";
                desc = "Estado: Pendiente (Etapa 3).\nMezcla porcentual de paletas y bloques decorativos.";
            } else if (tab == FishTab::ImageArt) {
                title = "AI Image Art";
                desc = "Estado: Pendiente (Etapa 4).\nConversion de PNG/JPG/WEBP desde galeria Android a objetos.";
            } else if (tab == FishTab::VersionMgr) {
                title = "APK Version Manager";
                desc = "Estado: Pendiente (Etapa 5).\nLectura de APKs e instalacion segura via instalador oficial Android.";
            }

            auto tLbl = CCLabelBMFont::create(title, "goldFont.fnt");
            tLbl->setScale(0.55f);
            tLbl->setColor({0, 215, 255});
            tLbl->setPosition({182.f, 215.f});
            m_contentContainer->addChild(tLbl);

            auto dLbl = CCLabelBMFont::create(desc, "chatFont.fnt");
            dLbl->setScale(0.75f);
            dLbl->setAlignment(kCCTextAlignmentCenter);
            dLbl->setPosition({182.f, 120.f});
            m_contentContainer->addChild(dLbl);
        }
    }

    CCMenuItemSpriteExtra* makePill(bool state, SEL_MenuHandler cb) {
        auto box = CCNode::create();
        box->setContentSize({32.f, 16.f});
        auto track = CCLayerColor::create(state ? ccColor4B{110, 80, 195, 255} : ccColor4B{50, 44, 75, 255}, 32.f, 16.f);
        track->setTag(1);
        box->addChild(track);
        auto knob = CCLayerColor::create({245, 245, 255, 255}, 12.f, 12.f);
        knob->setTag(2);
        knob->setPosition({state ? 18.f : 2.f, 2.f});
        box->addChild(knob);
        return CCMenuItemSpriteExtra::create(box, this, cb);
    }

    void setPill(CCObject* sender, bool state) {
        auto node = static_cast<CCMenuItemSpriteExtra*>(sender)->getNormalImage();
        static_cast<CCLayerColor*>(node->getChildByTag(1))->setColor(state ? ccColor3B{110, 80, 195} : ccColor3B{50, 44, 75});
        node->getChildByTag(2)->setPosition({state ? 18.f : 2.f, 2.f});
    }

    void renderSettings() {
        auto menu = CCMenu::create();
        menu->setPosition({0.f, 0.f});
        m_contentContainer->addChild(menu, 2);

        auto addBox = [&](float x, float y, float w, float h) {
            auto b = CCLayerColor::create({34, 27, 60, 230}, w, h);
            b->setPosition({x, y});
            m_contentContainer->addChild(b, 0);
        };

        auto lTitle = CCLabelBMFont::create("Settings", "chatFont.fnt");
        lTitle->setScale(0.75f); lTitle->setColor({185, 175, 215});
        lTitle->setAnchorPoint({0.f, 0.5f}); lTitle->setPosition({14.f, 227.f});
        m_contentContainer->addChild(lTitle);

