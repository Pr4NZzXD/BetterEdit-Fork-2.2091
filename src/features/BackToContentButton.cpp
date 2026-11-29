
#include <Geode/modify/EditorPauseLayer.hpp>
#include <Geode/binding/ButtonSprite.hpp>
#include <Geode/binding/CCMenuItemSpriteExtra.hpp>
#include <Geode/binding/LevelEditorLayer.hpp>
#include <Geode/binding/EditorUI.hpp>

#undef min
#undef max

#include <utils/NodeFinder.hpp>

using namespace geode::prelude;

class $modify(ScrollBackLayer, EditorPauseLayer) {
    $override
    bool init(LevelEditorLayer* lel) {
        if (!EditorPauseLayer::init(lel))
            return false;

        // The menu may not exist in every GD / Node IDs version
        auto menu = be::findNode(this, { "small-actions-menu" }, "pause small-actions-menu");
        if (!menu) return true;
        
        auto resetScrollSpr = ButtonSprite::create(
            "Reset\nScroll", 30, 0, .4f, true,
            "bigFont.fnt", "GJ_button_04.png", 30.f
        );
        resetScrollSpr->setScale(.8f);
        auto farFromContentBtn = CCMenuItemSpriteExtra::create(
            resetScrollSpr, this, menu_selector(ScrollBackLayer::onResetScroll)
        );
        farFromContentBtn->setID("far-from-content-button"_spr);
        menu->insertBefore(farFromContentBtn, nullptr);

        menu->updateLayout();
        
        return true;
    }

    void onResetScroll(CCObject*) {
        m_editorLayer->m_objectLayer->setPosition(ccp(0, 0));
        m_editorLayer->m_editorUI->updateZoom(1.f);
    }
};
