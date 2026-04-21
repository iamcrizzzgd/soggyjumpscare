#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>

using namespace geode::prelude;

class RandomPopup : public CCLayer {
public:
    static RandomPopup* create() {
        auto ret = new RandomPopup();
        if (ret && ret->init()) {
            ret->autorelease();
            return ret;
        }
        CC_SAFE_DELETE(ret);
        return nullptr;
    }

    
    void registerWithTouchDispatcher() override {
        CCDirector::get()->getTouchDispatcher()->addTargetedDelegate(this, -500, true);
    }

    bool init() override {
        if (!CCLayer::init()) return false;
        auto winSize = CCDirector::get()->getWinSize();
        auto center = winSize / 2;
        this->setTouchEnabled(true);
        this->setKeypadEnabled(true);
        auto bg = CCLayerColor::create({ 0, 0, 0, 150 });
        this->addChild(bg);
        auto alert = CCScale9Sprite::create("GJ_square01.png");
        alert->setContentSize({ 300, 200 });
        alert->setPosition(center);
        this->addChild(alert);

        
     auto sprite = CCSprite::create("SJ_SoggyCat.png"_spr);
        if (sprite) {
            sprite->setPosition(center);
            sprite->setScale(0.4f);
            sprite->setOpacity(0);
            
            this->addChild(sprite); 

            sprite->runAction(CCEaseBackOut::create(CCSpawn::create(
                CCScaleTo::create(0.3f, 0.4f),
                CCFadeIn::create(0.2f),
                nullptr
            )));
        }

        FMODAudioEngine::sharedEngine()->playEffect("honk.ogg"_spr);

        auto menu = CCMenu::create();
        auto closeBtn = CCMenuItemSpriteExtra::create(
            CCSprite::createWithSpriteFrameName("GJ_longBtn07_001.png"),
            this,
            menu_selector(RandomPopup::onClose)
        );

        menu->addChild(closeBtn);
        menu->setPosition(center + ccp(0, -70));
        menu->setTouchPriority(-501); 
        this->addChild(menu);

        return true;
    }

    bool ccTouchBegan(CCTouch* touch, CCEvent* event) override {
        return true; 
    }

    void onClose(CCObject*) {
        this->removeFromParentAndCleanup(true);
    }

    void keyBackClicked() override {
        onClose(nullptr);
    }
};

class $modify(MyMenuLayer, MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) return false;

        if (std::rand() % 4 == 0) {
            auto popup = RandomPopup::create();

            this->addChild(popup, 10000);
        }

        return true;
    }
};