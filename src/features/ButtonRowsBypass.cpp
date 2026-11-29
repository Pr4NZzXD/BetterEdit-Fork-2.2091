#include <Geode/platform/platform.hpp>

// Class ini di bindings GD 2.2091 ditandai missing(win, ios),
// jadi cuma bisa di-compile untuk Android dan macOS.
#if !defined(GEODE_IS_WINDOWS) && !defined(GEODE_IS_IOS)

#include <Geode/modify/EditorOptionsLayer.hpp>

using namespace geode::prelude;

class $modify(EditorOptionsLayer) {
    $override
    void onButtonRows(CCObject* sender) {
        if (0) EditorOptionsLayer::onButtonRows(sender);
        
        m_buttonRows = std::clamp(m_buttonRows + (sender->getTag() ? 1 : -1), 2, 24);
        m_buttonRowsLabel->setString(std::to_string(m_buttonRows).c_str());
    }
    $override
    void onButtonsPerRow(CCObject* sender) {
        if (0) EditorOptionsLayer::onButtonsPerRow(sender);

        m_buttonsPerRow = std::clamp(m_buttonsPerRow + (sender->getTag() ? 1 : -1), 6, 128);
        m_buttonsPerRowLabel->setString(std::to_string(m_buttonsPerRow).c_str());
    }
};

#endif
