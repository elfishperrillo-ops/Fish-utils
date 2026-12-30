#include "Settings.hpp"

SettingsView* SettingsView::create(CCSize size, FishUtilsMainMenu* parent) {
    auto ret = new SettingsView();
    if (ret && ret->init(size, parent)) {
        ret->autorelease();
        return ret;
    }
    CC_SAFE_DELETE(ret);
    return nullptr;
}

CCMenuItemSpriteExtra* SettingsView::createPillToggle(bool initialState, SEL_MenuHandler callback) {
    auto container = CCNode::create();
    container->setContentSize({32.f, 16.f});

    auto track = CCLayerColor::create({65, 50, 110, 255}, 32.f, 16.f);
    track->setTag(1);
    container->addChild(track);

    auto knob = CCLayerColor::create({245, 245, 255, 255}, 12.f, 12.f);
    knob->setTag(2);
    container->addChild(knob);

    auto btn = CCMenuItemSpriteExtra::create(container, this, callback);
    this->updatePillVisual(btn, initialState);
    return btn;
}

void SettingsView::updatePillVisual(CCMenuItemSpriteExtra* btn, bool state) {
    auto container = btn->getNormalImage();
    auto track = static_cast<CCLayerColor*>(container->getChildByTag(1));
    auto knob = static_cast<CCLayerColor*>(container->getChildByTag(2));

    if (state) {
        track->setColor({110, 80, 195});
        knob->setPosition({18.f, 2.f});
    } else {
        track->setColor({50, 44, 75});
        knob->setPosition({2.f, 2.f});
    }
}

bool SettingsView::init(CCSize size, FishUtilsMainMenu* parent) {
    if (!CCNode::init()) return false;
    this->setContentSize(size);
    m_parentMenu = parent;

    auto menu = CCMenu::create();
    menu->setPosition({0.f, 0.f});
    this->addChild(menu, 2);

    // --- COLUMNA IZQUIERDA (Settings & Módulos) ---
    auto leftTitle = CCLabelBMFont::create("Settings", "chatFont.fnt");
    leftTitle->setScale(0.75f);
    leftTitle->setColor({185, 175, 215});
    leftTitle->setAnchorPoint({0.f, 0.5f});
    leftTitle->setPosition({14.f, size.height - 16.f});
    this->addChild(leftTitle);

    auto addRowBox = [&](float x, float y, float w, float h) {
        auto box = CCLayerColor::create({34, 27, 60, 230}, w, h);
        box->setPosition({x, y});
        this->addChild(box, 0);
    };

    // Fila Theme
    addRowBox(12.f, 185.f, 165.f, 22.f);
    auto thLbl = CCLabelBMFont::create("Theme", "chatFont.fnt");
    thLbl->setScale(0.72f);
    thLbl->setAnchorPoint({0.f, 0.5f});
    thLbl->setPosition({18.f, 196.f});
    this->addChild(thLbl, 1);

    m_themeValue = CCLabelBMFont::create("Indigo", "chatFont.fnt");
    m_themeValue->setScale(0.72f);
    m_themeValue->setColor({170, 160, 210});
    m_themeValue->setAnchorPoint({1.f, 0.5f});
    m_themeValue->setPosition({170.f, 196.f});
    this->addChild(m_themeValue, 1);

    // Fila Quality
    addRowBox(12.f, 159.f, 165.f, 22.f);
    auto qLbl = CCLabelBMFont::create("Quality", "chatFont.fnt");
    qLbl->setScale(0.72f);
    qLbl->setAnchorPoint({0.f, 0.5f});
    qLbl->setPosition({18.f, 170.f});
    this->addChild(qLbl, 1);

    m_qualityValue = CCLabelBMFont::create("Medium", "chatFont.fnt");
    m_qualityValue->setScale(0.72f);
    m_qualityValue->setColor({170, 160, 210});
    auto qBtn = CCMenuItemSpriteExtra::create(m_qualityValue, this, menu_selector(SettingsView::onCycleQuality));
    qBtn->setPosition({148.f, 170.f});
    menu->addChild(qBtn);

    // Fila Max Objects
    addRowBox(12.f, 133.f, 165.f, 22.f);
    auto objLbl = CCLabelBMFont::create("Obj Limit", "chatFont.fnt");
    objLbl->setScale(0.72f);
    objLbl->setAnchorPoint({0.f, 0.5f});
    objLbl->setPosition({18.f, 144.f});
    this->addChild(objLbl, 1);

    m_maxObjValue = CCLabelBMFont::create("15000", "chatFont.fnt");
    m_maxObjValue->setScale(0.72f);
    m_maxObjValue->setColor({0, 215, 255});
    auto objBtn = CCMenuItemSpriteExtra::create(m_maxObjValue, this, menu_selector(SettingsView::onChangeMaxObjects));
    objBtn->setPosition({150.f, 144.f});
    menu->addChild(objBtn);

    // Toggles inferiores columna izquierda
    auto addToggleRow = [&](const char* name, const char* key, SEL_MenuHandler cb, float yPos) {
        auto lbl = CCLabelBMFont::create(name, "chatFont.fnt");
        lbl->setScale(0.72f);
        lbl->setColor({215, 210, 235});
        lbl->setAnchorPoint({0.f, 0.5f});
        lbl->setPosition({16.f, yPos});
        this->addChild(lbl, 1);

        bool state = Mod::get()->getSavedValue<bool>(key, true);
        auto pill = this->createPillToggle(state, cb);
        pill->setPosition({158.f, yPos});
        menu->addChild(pill);
    };

    addToggleRow("AI Layout Module", "mod_ai_layout", menu_selector(SettingsView::onToggleLayout), 104.f);
    addToggleRow("AI Deco Module", "mod_ai_deco", menu_selector(SettingsView::onToggleDeco), 78.f);
    addToggleRow("Image Art Module", "mod_image_art", menu_selector(SettingsView::onToggleArt), 52.f);

    // --- COLUMNA DERECHA (Theme & Presets) ---
    auto rightTitle = CCLabelBMFont::create("Theme", "chatFont.fnt");
    rightTitle->setScale(0.75f);
    rightTitle->setColor({185, 175, 215});
    rightTitle->setAnchorPoint({0.f, 0.5f});
    rightTitle->setPosition({192.f, size.height - 16.f});
    this->addChild(rightTitle);

    struct ThemeSwatch {
        const char* label;
        ccColor3B color;
        int tag;
    };

    std::vector<ThemeSwatch> swatches = {
        {"Indigo", {85, 58, 155}, 0},
        {"Cyan", {0, 175, 225}, 1},
        {"Slate", {65, 65, 80}, 2}
    };

    for (size_t i = 0; i < swatches.size(); ++i) {
        float xPos = 215.f + (i * 52.f);
        auto card = CCLayerColor::create({38, 30, 66, 255}, 44.f, 34.f);
        card->setPosition({xPos - 22.f, 173.f});
        this->addChild(card, 0);

        auto dot = CCLayerColor::create({swatches[i].color.r, swatches[i].color.g, swatches[i].color.b, 255}, 20.f, 20.f);
        dot->setPosition({12.f, 7.f});
        card->addChild(dot);

        auto hit = CCNode::create();
        hit->setContentSize({44.f, 34.f});
        auto btn = CCMenuItemSpriteExtra::create(hit, this, menu_selector(SettingsView::onSelectThemePreset));
        btn->setTag(swatches[i].tag);
        btn->setPosition({xPos, 190.f});
        menu->addChild(btn);
    }

    // Botones de acción estilo plano ("Reset", "Save")
    auto makeFlatButton = [&](const char* text, float x, float y, float w, SEL_MenuHandler cb) {
        auto bg = CCLayerColor::create({42, 34, 72, 255}, w, 20.f);
        auto lbl = CCLabelBMFont::create(text, "chatFont.fnt");
        lbl->setScale(0.72f);
        lbl->setPosition({w / 2.f, 10.f});
        bg->addChild(lbl);

        auto btn = CCMenuItemSpriteExtra::create(bg, this, cb);
        btn->setPosition({x, y});
        menu->addChild(btn);
    };

    makeFlatButton("Reset Defaults", 272.f, 145.f, 160.f, menu_selector(SettingsView::onResetDefaults));

    // Tarjeta de información del mod
    addRowBox(192.f, 40.f, 160.f, 88.f);
    auto infoLbl = CCLabelBMFont::create(
        "Fish Utils v1.0.0\nTarget: GD 2.2091 (ARM64)\nSDK: Geode 6.2.0\n\nEtapa 1 Activa:\nUI + Configuracion Real",
        "chatFont.fnt"
    );
    infoLbl->setScale(0.60f);
    infoLbl->setColor({185, 180, 215});
    infoLbl->setPosition({272.f, 84.f});
    this->addChild(infoLbl, 1);

    this->updateValues();
    return true;
}

void SettingsView::updateValues() {
    int64_t maxObj = Mod::get()->getSavedValue<int64_t>("max_objects", 15000);
    m_maxObjValue->setString(fmt::format("{}", maxObj).c_str());

    int64_t qual = Mod::get()->getSavedValue<int64_t>("gen_quality", 1);
    m_qualityValue->setString(qual == 0 ? "Low" : qual == 1 ? "Medium" : "High");

    int64_t theme = Mod::get()->getSavedValue<int64_t>("ui_theme", 0);
    m_themeValue->setString(theme == 0 ? "Indigo" : theme == 1 ? "Cyan" : "Slate");
}

void SettingsView::onToggleLayout(CCObject* sender) {
    bool next = !Mod::get()->getSavedValue<bool>("mod_ai_layout", true);
    Mod::get()->setSavedValue<bool>("mod_ai_layout", next);
    this->updatePillVisual(static_cast<CCMenuItemSpriteExtra*>(sender), next);
}

void SettingsView::onToggleDeco(CCObject* sender) {
    bool next = !Mod::get()->getSavedValue<bool>("mod_ai_deco", true);
    Mod::get()->setSavedValue<bool>("mod_ai_deco", next);
    this->updatePillVisual(static_cast<CCMenuItemSpriteExtra*>(sender), next);
}

void SettingsView::onToggleArt(CCObject* sender) {
    bool next = !Mod::get()->getSavedValue<bool>("mod_image_art", true);
    Mod::get()->setSavedValue<bool>("mod_image_art", next);
    this->updatePillVisual(static_cast<CCMenuItemSpriteExtra*>(sender), next);
}

void SettingsView::onSelectThemePreset(CCObject* sender) {
    int64_t theme = sender->getTag();
    Mod::get()->setSavedValue<int64_t>("ui_theme", theme);
    this->updateValues();
    if (m_parentMenu) {
        m_parentMenu->applyThemeColors();
    }
}

void SettingsView::onCycleTheme(CCObject*) {
    int64_t theme = (Mod::get()->getSavedValue<int64_t>("ui_theme", 0) + 1) % 3;
    Mod::get()->setSavedValue<int64_t>("ui_theme", theme);
    this->updateValues();
    if (m_parentMenu) {
        m_parentMenu->applyThemeColors();
    }
}

void SettingsView::onChangeMaxObjects(CCObject*) {
    int64_t current = Mod::get()->getSavedValue<int64_t>("max_objects", 15000);
    current += 5000;
    if (current > 60000) current = 5000;
    Mod::get()->setSavedValue<int64_t>("max_objects", current);
    this->updateValues();
}

void SettingsView::onCycleQuality(CCObject*) {
    int64_t qual = (Mod::get()->getSavedValue<int64_t>("gen_quality", 1) + 1) % 3;
    Mod::get()->setSavedValue<int64_t>("gen_quality", qual);
    this->updateValues();
}

void SettingsView::onResetDefaults(CCObject*) {
    Mod::get()->setSavedValue<int64_t>("max_objects", 15000);
    Mod::get()->setSavedValue<int64_t>("gen_quality", 1);
    Mod::get()->setSavedValue<int64_t>("ui_theme", 0);
    Mod::get()->setSavedValue<bool>("mod_ai_layout", true);
    Mod::get()->setSavedValue<bool>("mod_ai_deco", true);
    Mod::get()->setSavedValue<bool>("mod_image_art", true);
