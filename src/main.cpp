#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>

#include "AssistantPopup.hpp"

using namespace geode::prelude;

class $modify(HelperBotMenuLayer, MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) {
            return false;
        }

        this->scheduleOnce(schedule_selector(HelperBotMenuLayer::installHelperButton), 0.f);
        return true;
    }

    void installHelperButton(float) {
        auto menu = this->getChildByID("bottom-menu");
        if (menu && menu->getChildByID("helperbot-button")) {
            return;
        }

        auto button = CCMenuItemSpriteExtra::create(
            ButtonSprite::create("Helper Bot", "goldFont.fnt", "GJ_button_01.png"),
            this,
            menu_selector(HelperBotMenuLayer::onOpenHelperBot)
        );
        button->setID("helperbot-button");

        if (menu) {
            menu->addChild(button);
            menu->updateLayout();
            log::info("Added Helper Bot to the main menu.");
            return;
        }

        auto fallbackMenu = CCMenu::create();
        fallbackMenu->setID("helperbot-fallback-menu");
        auto winSize = CCDirector::sharedDirector()->getWinSize();
        fallbackMenu->setPosition({ winSize.width / 2.f, 35.f });
        fallbackMenu->addChild(button);
        this->addChild(fallbackMenu, 100);
        log::warn("The main-menu bottom-menu node was unavailable; added Helper Bot fallback button.");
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
