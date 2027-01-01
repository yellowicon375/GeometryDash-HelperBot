#include "AssistantPopup.hpp"

#include "DesignPlan.hpp"
#include "LevelGenerator.hpp"

#include <Geode/Geode.hpp>
#include <Geode/utils/web.hpp>
#include <Geode/binding/EditLevelLayer.hpp>
#include <Geode/binding/GameLevelManager.hpp>
#include <Geode/binding/GJGameLevel.hpp>
#include <Geode/mapping/CCTransitionFade.hpp>
#include <Geode/cocos/support/zip_support/ZipUtils.h>

#include <utility>

using namespace geode::prelude;

namespace {
    constexpr size_t MAX_PROMPT_LENGTH = 1000;

    std::string makeSystemPrompt() {
        return
            "You are a Geometry Dash level-design assistant. Turn the player's request into a concise, "
            "practical design brief with these exact headings: THEME, DIFFICULTY TARGET, GAMEPLAY, "
            "DECORATION, EFFECTS, PACING. Discuss readable, fair gameplay and coherent decoration. "
            "Treat difficulty as a target, not a verified rating. Do not claim the level was built or tested.";
    }

    void showResult(std::string const& text) {
        FLAlertLayer::create("Helper Bot AI - Design Brief", text, "Close")->show();
    }

    void showError(std::string const& text) {
        FLAlertLayer::create("Helper Bot AI", text, "Close")->show();
    }
}

bool AssistantPopup::setup() {
    if (!Popup::init(400.f, 365.f)) {
        return false;
    }

    this->setTitle("Helper Bot AI");

    m_promptInput = TextInput::createMultiline({ 348.f, 100.f }, "Describe your level idea...");
    m_promptInput->setMaxCharCount(MAX_PROMPT_LENGTH);
    m_promptInput->setWrap(true);
    m_promptInput->setPosition({ 0.f, 88.f });
    m_mainLayer->addChild(m_promptInput);

    m_endpointInput = TextInput::create(348.f, "Optional HTTPS OpenAI-compatible endpoint");
    m_endpointInput->setCommonFilter(CommonFilter::Text);
    m_endpointInput->setMaxCharCount(500);
    m_endpointInput->setPosition({ 0.f, 5.f });
    m_mainLayer->addChild(m_endpointInput);

    m_modelInput = TextInput::create(348.f, "Model name (optional)");
    m_modelInput->setCommonFilter(CommonFilter::Text);
    m_modelInput->setMaxCharCount(100);
    m_modelInput->setPosition({ 0.f, -35.f });
    m_mainLayer->addChild(m_modelInput);

    m_apiKeyInput = TextInput::create(348.f, "API key (optional; not saved)");
    m_apiKeyInput->setCommonFilter(CommonFilter::Text);
    m_apiKeyInput->setPasswordMode(true);
    m_apiKeyInput->setMaxCharCount(500);
    m_apiKeyInput->setPosition({ 0.f, -75.f });
    m_mainLayer->addChild(m_apiKeyInput);

    auto menu = CCMenu::create();
    auto buildButton = CCMenuItemSpriteExtra::create(
        ButtonSprite::create("Design Brief"),
        this,
        menu_selector(AssistantPopup::onBuildPlan)
    );
    buildButton->setPosition({ -82.f, -132.f });
    menu->addChild(buildButton);

    auto generateButton = CCMenuItemSpriteExtra::create(
        ButtonSprite::create("Build Level"),
        this,
        menu_selector(AssistantPopup::onGenerateLevel)
    );
    generateButton->setPosition({ 82.f, -132.f });
    menu->addChild(generateButton);

    menu->setPosition({ 0.f, 0.f });
    m_mainLayer->addChild(menu);

    return true;
}

void AssistantPopup::onGenerateLevel(CCObject*) {
    auto prompt = m_promptInput->getString();
    if (prompt.empty()) {
        showError("Describe the level you want before building it.");
        return;
    }

    auto generated = helperbot::generateLevel(prompt);
    auto compressedLevel = cocos2d::ZipUtils::compressString(generated.levelString, false, 9, 9);
    if (compressedLevel.empty()) {
        showError("The generated level data could not be prepared.");
        return;
    }

    auto level = GameLevelManager::sharedState()->createNewLevel();
    if (!level) {
        showError("Geometry Dash could not create a new local level.");
        return;
    }

    level->m_levelName = generated.name;
    level->m_levelString = std::move(compressedLevel);
    level->m_levelType = GJLevelType::Editor;
    level->m_isEditable = true;

    auto scene = EditLevelLayer::scene(level);
    if (!scene) {
        showError("Geometry Dash could not open the generated level in the editor.");
        return;
    }

    auto transition = CCTransitionFade::create(0.5f, scene);
    if (!transition) {
        showError("Geometry Dash could not transition to the level editor.");
        return;
    }

    CCDirector::sharedDirector()->replaceScene(transition);
}

void AssistantPopup::onBuildPlan(CCObject*) {
    auto prompt = m_promptInput->getString();
    if (prompt.empty()) {
        showError("Describe the level you want before creating a design brief.");
        return;
    }

    auto endpoint = m_endpointInput->getString();
    auto apiKey = m_apiKeyInput->getString();
    auto model = m_modelInput->getString();

    if (endpoint.empty() && apiKey.empty()) {
        showResult(helperbot::formatPlan(helperbot::createOfflinePlan(prompt)));
        return;
    }
    if (endpoint.empty() || apiKey.empty()) {
        showError("To use an AI endpoint, enter both its HTTPS URL and an API key. Leave both blank for the offline assistant.");
        return;
    }
    if (!endpoint.starts_with("https://")) {
        showError("The AI endpoint must use HTTPS.");
        return;
    }
    if (model.empty()) {
        model = "gpt-4o-mini";
    }

    matjson::Value payload = matjson::Value::object();
    payload["model"] = model;
    payload["temperature"] = 0.7;

    matjson::Value messages = matjson::Value::array();
    matjson::Value systemMessage = matjson::Value::object();
    systemMessage["role"] = "system";
    systemMessage["content"] = makeSystemPrompt();
    messages.push(systemMessage);

    matjson::Value userMessage = matjson::Value::object();
    userMessage["role"] = "user";
    userMessage["content"] = prompt;
    messages.push(userMessage);
    payload["messages"] = messages;

    Ref<AssistantPopup> self = this;
    auto request = utils::web::WebRequest()
        .header("Authorization", "Bearer " + apiKey)
        .header("Content-Type", "application/json")
        .bodyJSON(payload)
        .post(endpoint);

    geode::async::spawn(std::move(request), [self = std::move(self)](utils::web::WebResponse response) {
        (void)self;
        if (!response.ok()) {
            showError(fmt::format("The AI request failed (HTTP {}). Check the endpoint, model, and API key.", response.code()));
            return;
        }

        auto parsed = response.json();
        if (!parsed) {
            showError("The AI endpoint returned invalid JSON.");
            return;
        }

        auto result = std::move(parsed).unwrap();
        auto content = result["choices"][0]["message"]["content"].asString();
        if (!content || content.unwrap().empty()) {
            showError("The AI response did not contain a chat-completion message.");
            return;
        }

        showResult(content.unwrap());
    });
}
