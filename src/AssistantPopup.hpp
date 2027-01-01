#pragma once

#include <Geode/ui/Popup.hpp>
#include <Geode/ui/TextInput.hpp>

class AssistantPopup final : public geode::Popup {
public:
    bool setup();

protected:
    void onBuildPlan(cocos2d::CCObject*);
    void onGenerateLevel(cocos2d::CCObject*);

private:
    geode::TextInput* m_promptInput = nullptr;
    geode::TextInput* m_endpointInput = nullptr;
    geode::TextInput* m_modelInput = nullptr;
    geode::TextInput* m_apiKeyInput = nullptr;
};
