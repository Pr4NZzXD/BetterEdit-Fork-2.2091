#include <Geode/modify/EditorPauseLayer.hpp>
#include <Geode/ui/BasedButtonSprite.hpp>
#include <Geode/binding/GameToolbox.hpp>
#include "AboutBEPopup.hpp"

using namespace geode::prelude;

// "guidelines-menu" does not exist in every GD / Node IDs version; fall back to 
// our own menu so the pause layer never crashes
static CCNode* getAboutMenu(CCNode* pauseLayer) {
    if (auto menu = pauseLayer->getChildByID("guidelines-menu")) {
        return menu;
    }
    if (auto menu = pauseLayer->getChildByID("about-menu"_spr)) {
        return menu;
    }
    auto winSize = CCDirector::get()->getWinSize();
    auto menu = CCMenu::create();
    menu->setID("about-menu"_spr);
    menu->setPosition(winSize.width - 30.f, 30.f);
    menu->setContentSize(ccp(40.f, 40.f));
    menu->setZOrder(10);
    pauseLayer->addChild(menu);
    return menu;
}

class $modify(AboutBEPauseLayer, EditorPauseLayer) {
    $override
    bool init(LevelEditorLayer* lel) {
        if (!EditorPauseLayer::init(lel))
            return false;

        auto menu = getAboutMenu(this);
        if (!menu) return true;

        auto spr = CCSprite::createWithSpriteFrameName("be-button.png"_spr);
        spr->setScale(.92f);
        auto btn = CCMenuItemSpriteExtra::create(
            spr, this, menu_selector(AboutBEPauseLayer::onAbout)
        );
        btn->setID("about"_spr);
        menu->addChild(btn);
        menu->updateLayout();

        if (!Mod::get()->template getSavedValue<bool>("highlighted-be-button")) {
            auto overlay = CCLayerColor::create({ 0, 0, 0, 150 });
            overlay->setOpacity(0);
            overlay->runAction(CCFadeTo::create(.25f, 185));
            overlay->setZOrder(500);
            overlay->setID("be-highlight-overlay"_spr);
            this->addChild(overlay);

            btn->setPosition(btn->getParent()->convertToWorldSpace(btn->getPosition()));
            {
                auto ref = Ref(btn);
                btn->removeFromParent();
                overlay->addChild(btn);
            }

            btn->runAction(CCSequence::create(
                CCDelayTime::create(.1f),
                CCEaseElasticOut::create(CCScaleTo::create(.75f, 2.f), 2.f),
                CCTintTo::create(.15f, 0, 155, 255),
                CCTintTo::create(.15f, 255, 255, 255),
                CCDelayTime::create(.1f),
                CCTintTo::create(.15f, 0, 155, 255),
                CCTintTo::create(.15f, 255, 255, 255),
                CCEaseElasticIn::create(CCScaleTo::create(.75f, .92f), 2.f),
                CCCallFunc::create(this, callfunc_selector(AboutBEPauseLayer::markButtonAsHighlighted)),
                nullptr
            ));
        }
        
        return true;
    }

    void markButtonAsHighlighted() {
        Mod::get()->setSavedValue("highlighted-be-button", true);
        auto overlay = this->getChildByID("be-highlight-overlay"_spr);
        if (!overlay) return;
        {
            auto btn = overlay->getChildByID("about"_spr);
            auto menu = getAboutMenu(this);
            if (btn && menu) {
                auto ref = Ref(btn);
                btn->removeFromParent();
                menu->addChild(btn);
                menu->updateLayout();
            }
        }
        overlay->runAction(CCSequence::create(
            CCFadeTo::create(.25f, 0),
            CCRemoveSelf::create(),
            nullptr
        ));
    }

    void onAbout(CCObject*) {
        AboutBEPopup::create()->show();
    }
};