#include "GJBaseGameLayer.hpp"

// TODO: different styles? (e.g. vignette)

cocos2d::CCSprite* HookedGJBaseGameLayer::createIndicator(geode::ZStringView type) {
    auto indicator = cocos2d::CCSprite::createWithSpriteFrameName("particle_193_001.png");
    indicator->setVisible(false);
    indicator->setOpacity(230);

    cocos2d::CCNode* parent = nullptr;
    if (type == "Player") {
        indicator->setZOrder(60);
        parent = m_objectLayer;
    } else if (type == "UI") {
        auto winSize = cocos2d::CCDirector::get()->getWinSize();
        indicator->setPosition({ winSize.width / 2.f, 40.f });
        parent = m_uiLayer;
    } else if (type == "Player (UI)") {
        parent = m_uiLayer;
    }

    if (parent) {
        this->runAction(geode::cocos::CallFuncExt::create([this, indicator, parent] { parent->addChild(indicator); }));
    }

    return indicator;
}

bool HookedGJBaseGameLayer::init() {
    if (!GJBaseGameLayer::init()) return false;

    auto fields = m_fields.self();
    fields->type = geode::Mod::get()->getSettingValue<std::string>("type");
    fields->p1Sprite = this->createIndicator(fields->type);
    fields->p2Sprite = this->createIndicator(fields->type);

    fields->p1Sprite->setID("player-1"_spr);
    fields->p2Sprite->setID("player-2"_spr);

    return true;
}

void HookedGJBaseGameLayer::update(float dt) {
    GJBaseGameLayer::update(dt);
    auto fields = m_fields.self();
    fields->p1Sprite->setVisible(m_player1->m_controlsDisabled);
    fields->p2Sprite->setVisible(m_player2->m_controlsDisabled);

    if (fields->type == "Player") {
        fields->p1Sprite->setPosition(m_player1->getPosition());
        fields->p2Sprite->setPosition(m_player2->getPosition());
        fields->p1Sprite->removeFromParent();
        fields->p2Sprite->removeFromParent();
        m_player1->getParent()->addChild(fields->p1Sprite);
        m_player2->getParent()->addChild(fields->p1Sprite);
    } else if (fields->type == "Player (UI)") {
        fields->p1Sprite->setPosition(m_objectLayer->convertToWorldSpace(m_player1->getPosition()));
        fields->p2Sprite->setPosition(m_objectLayer->convertToWorldSpace(m_player2->getPosition()));
    }
}
