#pragma once

#include <Geode/Geode.hpp>
#include <initializer_list>
#include <set>
#include <string>

namespace be {
    /**
     * Finds a child node of `parent` by trying several IDs in order (first 
     * direct children, then recursively). Node IDs differ between GD / Node 
     * IDs versions, so a missing node must never crash the editor: if none 
     * of the IDs is found, a warning is logged (once per `what`) and nullptr 
     * is returned so the caller can skip the feature.
     */
    inline cocos2d::CCNode* findNode(
        cocos2d::CCNode* parent,
        std::initializer_list<char const*> ids,
        char const* what = nullptr
    ) {
        if (!parent) return nullptr;
        for (auto id : ids) {
            if (auto node = parent->getChildByID(id)) {
                return node;
            }
        }
        for (auto id : ids) {
            if (auto node = parent->getChildByIDRecursive(id)) {
                return node;
            }
        }
        static std::set<std::string> warned;
        std::string key = what ? what : (ids.size() ? *ids.begin() : "?");
        if (warned.insert(key).second) {
            geode::log::warn(
                "Could not find node '{}' (tried {} ID(s)), skipping the feature that needs it",
                key, ids.size()
            );
        }
        return nullptr;
    }

    /**
     * Reads a bool setting, falling back to `def` if mod.json does not 
     * declare the setting (for example on platforms it is not available on)
     */
    inline bool boolSetting(char const* key, bool def) {
        auto mod = geode::Mod::get();
        if (!mod->hasSetting(key)) {
            return def;
        }
        return mod->getSettingValue<bool>(key);
    }
}
