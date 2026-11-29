#include <Geode/modify/EditorUI.hpp>
#include <Geode/modify/GameObject.hpp>
#include <Geode/modify/DrawGridLayer.hpp>
#include <Geode/modify/FMODAudioEngine.hpp>
#include <Geode/modify/LevelEditorLayer.hpp>
#include <Geode/binding/CCMenuItemSpriteExtra.hpp>
#include <Geode/binding/ButtonSprite.hpp>
#include <Geode/binding/EditButtonBar.hpp>
#include <Geode/binding/GameManager.hpp>
#include <Geode/binding/GJGroundLayer.hpp>
#include <Geode/utils/cocos.hpp>
#include <utils/BEMenuItemToggler.hpp>
#include <utils/Editor.hpp>
#include <utils/HolyUB.hpp>
#include <features/supporters/Pro.hpp>

using namespace geode::prelude;

class $modify(GameObjectExtra, GameObject) {
    // Not a hook: GameObject has no such function in the 2.2091 bindings
    void updateVisibility() {
        this->setVisible(m_bVisible || !this->shouldHide());
    }
    $override
    void setVisible(bool visible) {
        if (this->shouldHide()) {
            visible = false;
        }
        GameObject::setVisible(visible);
    }
    bool shouldHide() const {
        return
            m_isHighDetail &&
            // Only in the editor
            EditorUI::get() && 
            Mod::get()->template getSavedValue<bool>("hide-ldm", false);
    }
};

// NOTE: the View tab itself (built on EditorTabAPI 2.x) is disabled for now,
// since EditorTabAPI 2.x does not build against Geode 6. Only the parts that
// don't need the tab API are kept here.
struct $modify(ViewTabUI, EditorUI) {
    static void onModify(auto& self) {
        (void)self.setHookPriority("EditorUI::selectObject",  Priority::VeryLate);
        (void)self.setHookPriority("EditorUI::selectObjects", Priority::VeryLate);
    }

    $override
    void selectObject(GameObject* obj, bool filter) {
        if (!static_cast<GameObjectExtra*>(obj)->shouldHide()) {
            EditorUI::selectObject(obj, filter);
        }
    }
    $override
    void selectObjects(CCArray* objs, bool ignoreFilters) {
        // filter out LDM objects
        if (objs) {
            unsigned int objCount = objs->count();
            for (unsigned int i = 0; i < objCount; i++) {
                auto obj = static_cast<GameObjectExtra*>(objs->objectAtIndex(i));
                if (obj->shouldHide()) {
                    objs->removeObjectAtIndex(i, false);
                }
                i -= 1;
                objCount -= 1;
            }
        }
        EditorUI::selectObjects(objs, ignoreFilters);
    }
};

class $modify(DrawGridLayer) {
    $override
    void draw() {
        bool origBool = m_editorLayer->m_previewMode;
        m_editorLayer->m_previewMode = Mod::get()->template getSavedValue<bool>("pos-line");
        DrawGridLayer::draw();
        m_editorLayer->m_previewMode = origBool;
    }
};
