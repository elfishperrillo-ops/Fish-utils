#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include "ui/MainMenu.hpp"

using namespace geode::prelude;

$on_mod(Loaded) {
    if (!Mod::get()->hasSavedValue("max_objects")) {
        Mod::get()->setSavedValue<int64_t>("max_objects", 15000);
    }
    if (!Mod::get()->hasSavedValue("gen_quality")) {
        Mod::get()->setSavedValue<int64_t>("gen_quality", 1);
    }
    if (!Mod::get()->hasSavedValue("ui_theme")) {
        Mod::get()->setSavedValue<int64_t>("ui_theme", 0); // 0: Indigo, 1: Cyan, 2: Dark
    }
    if (!Mod::get()->hasSavedValue("mod_ai_layout")) {
        Mod::get()->setSavedValue<bool>("mod_ai_layout", true);
    }
    if (!Mod::get()->hasSavedValue("mod_ai_deco")) {
        Mod::get()->setSavedValue<bool>("mod_ai_deco", true);
    }
    if (!Mod::get()->hasSavedValue("mod_image_art")) {
        Mod::get()->setSavedValue<bool>("mod_image_art", true);
    }
    log::info("Fish Utils cargado correctamente en GD 2.2091 (ARM64)");
}

class $modify(FishUtilsMenuLayer, MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) {
            return false;
        }

        auto bottomMenu = this->getChildByID("bottom-menu");
        if (bottomMenu) {
            // Cargar el logo personalizado dentro del botón circular oscuro
            auto logoSpr = CCSprite::create("logo.png"_spr);
            if (!logoSpr) {
                logoSpr = CCSprite::createWithSpriteFrameName("GJ_starsIcon_001.png");
            }

            auto btnBg = CircleButtonSprite::create(
                logoSpr,
                CircleBaseColor::DarkPurple,
                CircleBaseSize::MediumAlt
            );

            auto fishBtn = CCMenuItemSpriteExtra::create(
                btnBg,
                this,
                menu_selector(FishUtilsMenuLayer::onOpenFishUtils)
            );
            fishBtn->setID("fish-utils-btn"_spr);

            bottomMenu->addChild(fishBtn);
            bottomMenu->updateLayout();
        }

        return true;
    }

    void onOpenFishUtils(CCObject*) {
        FishUtilsMainMenu::create()->show();
    }
};
