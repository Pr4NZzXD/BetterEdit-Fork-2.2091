
#include <Geode/modify/EditorUI.hpp>
#include <Geode/modify/CCTextInputNode.hpp>
#include <utils/EditableBMLabelProxy.hpp>
#include <Geode/binding/CCMenuItemSpriteExtra.hpp>
#include <Geode/binding/LevelEditorLayer.hpp>
#include <Geode/binding/GameManager.hpp>
#include <Geode/binding/GameObject.hpp>
#include <utils/Editor.hpp>

using namespace geode::prelude;

class $modify(TypeInUI, EditorUI) {
    struct Fields {
        ListenerHandle onUIHide;
    };

    bool init(LevelEditorLayer* lel) {
        if (!EditorUI::init(lel))
            return false;
        
        // The layer menu is left untouched (no resizing, no moving, no extra 
        // lock / next free buttons): changing it stretched the layer controls 
        // when changing layers. Only typing the layer number is kept.
        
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

        m_fields->onUIHide = UIShowEvent(this).listen([this](bool show) {
            m_currentLayerLabel->setVisible(show);
            this->updateLockBtn(show);
        });
        
        return true;
    }

    void updateLockBtn(bool show) {
        auto onAll = m_editorLayer->m_currentLayer == -1;
        auto layerLocked = !onAll && m_editorLayer->isLayerLocked(m_editorLayer->m_currentLayer);
        if (m_currentLayerLabel) {
            m_currentLayerLabel->setColor(layerLocked ? ccc3(255, 150, 0) : ccc3(255, 255, 255));
        }

        auto layerMenu = this->getChildByID("layer-menu");
        if (!layerMenu) return;
        auto lockBtn = static_cast<CCMenuItemSpriteExtra*>(layerMenu->getChildByID("lock-layer"_spr));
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
