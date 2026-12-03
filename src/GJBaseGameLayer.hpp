#include <Geode/modify/GJBaseGameLayer.hpp>

class $modify(HookedGJBaseGameLayer, GJBaseGameLayer) {
    struct Fields {
        std::string type;
        geode::Ref<cocos2d::CCSprite> p1Sprite;
        geode::Ref<cocos2d::CCSprite> p2Sprite;
    };

    cocos2d::CCSprite* createIndicator(geode::ZStringView type);

    bool init();
    void update(float dt);
};
