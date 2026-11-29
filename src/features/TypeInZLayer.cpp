
#include <Geode/modify/EditorUI.hpp>
#include <Geode/modify/CCTextInputNode.hpp>
#include <utils/EditableBMLabelProxy.hpp>
#include <Geode/binding/CCMenuItemSpriteExtra.hpp>
#include <Geode/binding/LevelEditorLayer.hpp>
#include <Geode/binding/GameManager.hpp>
#include <Geode/binding/GameObject.hpp>
#include <utils/Editor.hpp>
#include <utils/NodeFinder.hpp>

using namespace geode::prelude;

class $modify(TypeInUI, EditorUI) {
    struct Fields {
        ListenerHandle onUIHide;
        Ref<CCMenu> extras;
        Ref<CCNode> layerMenu;
        Ref<CCMenuItemSpriteExtra> lockBtn;
        bool uiShown = true;
    };

    bool init(LevelEditorLayer* lel) {
        if (!EditorUI::init(lel))
            return false;
        
        // The vanilla layer menu is left untouched (resizing / moving it 
        // stretched the layer controls). The extra lock layer and next free 
        // layer buttons live in their own small menu placed right above it
        this->addLayerExtras();

        auto proxy = EditableBMLabelProxy::replace(
            m_currentLayerLabel, this, 40.f, "Z",
            [this](auto str) {
                m_editorLayer->m_currentLayer = numFromString<int>(str).unwrapOr(-1);
            },
            [this](auto) {
                this->updateLockBtn(true);
            }
        );
        m_currentLayerLabel = proxy;

        // Replace the vanilla lock overlay (it sits on top of the text) with 
        // our own lock button
        if (m_fields->lockBtn) {
            if (auto lock = this->getChildByIDRecursive("lock-layer-button")) {
                lock->removeFromParent();
            }
            // setVisible is used by GD but setOpacity is not :-)
            if (auto lockedSpr = typeinfo_cast<CCSprite*>(this->getChildByID("layer-locked-sprite"))) {
                lockedSpr->setOpacity(0);
            }
        }

        m_fields->onUIHide = UIShowEvent(this).listen([this](bool show) {
            m_fields->uiShown = show;
            m_currentLayerLabel->setVisible(show);
            this->updateLockBtn(show);
            this->syncLayerExtras(0.f);
        });
        
        return true;
    }

    void addLayerExtras() {
        auto layerMenu = be::findNode(this, { "layer-menu" }, "editor layer-menu");
        if (!layerMenu || !layerMenu->getParent()) return;

        auto extras = CCMenu::create();
        extras->setID("layer-extras-menu"_spr);
        extras->ignoreAnchorPointForPosition(false);
        extras->setAnchorPoint({ .5f, .5f });
        extras->setContentSize({ 70.f, 26.f });

        auto lockSpr = CCSprite::createWithSpriteFrameName("GJ_lockGray_001.png");
        lockSpr->setScale(.75f);
        auto lockBtn = CCMenuItemSpriteExtra::create(
            lockSpr, this, menu_selector(TypeInUI::onLockLayer)
        );
        lockBtn->setID("lock-layer"_spr);
        extras->addChildAtPosition(lockBtn, Anchor::Center, ccp(-17, 0));

        auto nextFreeSpr = CCSprite::createWithSpriteFrameName("GJ_arrow_02_001.png");
        nextFreeSpr->setScale(.54f);
        nextFreeSpr->setOpacity(175);
        nextFreeSpr->setFlipX(true);
        auto nextFreeBtn = CCMenuItemSpriteExtra::create(
            nextFreeSpr, this, menu_selector(TypeInUI::onNextFreeLayer)
        );
        nextFreeBtn->setID("next-free-layer-button"_spr);
        extras->addChildAtPosition(nextFreeBtn, Anchor::Center, ccp(17, 0));

        // Placed from the measured bounds of the layer menu instead of fixed 
        // numbers so it follows wherever the layout puts the layer controls
        auto box = layerMenu->boundingBox();
        extras->setPosition(ccp(box.getMidX(), box.getMaxY() + 16.f));
        layerMenu->getParent()->addChild(extras, layerMenu->getZOrder());

        m_fields->extras = extras;
        m_fields->layerMenu = layerMenu;
        m_fields->lockBtn = lockBtn;

        this->schedule(schedule_selector(TypeInUI::syncLayerExtras), .1f);
    }

    // Keep the extra buttons shown only while the layer menu itself is shown
    void syncLayerExtras(float) {
        auto extras = m_fields->extras;
        if (!extras) return;
        auto layerMenu = m_fields->layerMenu;
        extras->setVisible(m_fields->uiShown && layerMenu && layerMenu->isVisible());
    }

    void updateLockBtn(bool show) {
        auto onAll = m_editorLayer->m_currentLayer == -1;
        auto layerLocked = !onAll && m_editorLayer->isLayerLocked(m_editorLayer->m_currentLayer);
        if (m_currentLayerLabel) {
            m_currentLayerLabel->setColor(layerLocked ? ccc3(255, 150, 0) : ccc3(255, 255, 255));
        }

        auto lockBtn = m_fields->lockBtn;
        if (!lockBtn) return;
        const char* sprite = "GJ_lock_open_001.png";
        
        if (onAll) {
            sprite = "GJ_lockGray_001.png";
        }
        else if (layerLocked) {
            sprite = "GJ_lock_001.png";
        }

        auto spr = CCSprite::createWithSpriteFrameName(sprite);
        spr->setScale((layerLocked || onAll) ? .68f : .7f);
        spr->setPosition(lockBtn->getNormalImage()->getPosition());
        if (m_editorLayer->m_currentLayer == -1) {
            spr->setOpacity(120);
        }
        lockBtn->setNormalImage(spr);
        spr->setAnchorPoint((layerLocked || onAll) ? ccp(.47f, .48f) : ccp(.5f, .2f));

        lockBtn->setVisible(show && m_editorLayer->m_layerLockingEnabled && !onAll);
        m_currentLayerLabel->setColor(layerLocked ? ccc3(255, 150, 0) : ccc3(255, 255, 255));
    }

    void onNextFreeLayer(CCObject*) {
        std::set<short> usedLayers;
        for (auto obj : CCArrayExt<GameObject*>(m_editorLayer->m_objects)) {
            usedLayers.insert(obj->m_editorLayer);
            usedLayers.insert(obj->m_editorLayer2);
        }

        short nextFree  ;
        for (nextFree = 0; nextFree < std::numeric_limits<short>::max(); nextFree += 1) {
            if (!usedLayers.contains(nextFree)) {
                break;
            }
        }
        m_editorLayer->m_currentLayer = nextFree;
        m_currentLayerLabel->setString(fmt::format("{}", nextFree).c_str());

        if (auto btn = this->querySelector("all-layers-button")) {
            btn->setVisible(true);
        }
        this->updateLockBtn(true);
    }

    $override
    void onLockLayer(CCObject* sender) {
        EditorUI::onLockLayer(sender);
        this->updateLockBtn(true);
    }
};
