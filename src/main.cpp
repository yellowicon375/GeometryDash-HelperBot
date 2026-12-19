#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>

#include "AssistantPopup.hpp"

using namespace geode::prelude;

class $modify(HelperBotMenuLayer, MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) {
            return false;
        }

        auto menu = this->getChildByID("bottom-menu");
        if (!menu) {
            log::error("Could not find the main menu's bottom-menu node.");
            return true;
        }

        auto button = CCMenuItemSpriteExtra::create(
            ButtonSprite::create("Helper Bot"),
            this,
            menu_selector(HelperBotMenuLayer::onOpenHelperBot)
        );
        menu->addChild(button);
        menu->updateLayout();
        return true;
    }

    void onOpenHelperBot(CCObject*) {
        auto popup = new AssistantPopup();
        if (popup->setup()) {
            popup->autorelease();
            popup->show();
        }
        else {
            popup->release();
            FLAlertLayer::create("Helper Bot AI", "The assistant window could not be opened.", "Close")->show();
        }
    }
};
