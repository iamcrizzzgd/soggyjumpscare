#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>

using namespace geode::prelude;

class RandomPopup : public cocos2d::CCLayer {
public:
    static RandomPopup* create() {
        auto ret = new RandomPopup();
        if (ret && ret->init()) {
            ret->autorelease();
            return ret;
        }
        delete ret;
        return nullptr;
    }

    bool init() override {
        if (!CCLayer::init()) return false;

        auto winSize = CCDirector::sharedDirector()->getWinSize();

        // Fondo oscuro
        auto bg = CCLayerColor::create({0, 0, 0, 150});
        this->addChild(bg);

        // Cuadro tipo alerta
        auto alert = CCScale9Sprite::create("GJ_square01.png");
        alert->setContentSize({300, 200});
        alert->setPosition({
            winSize.width / 2,
            winSize.height / 2
        });
        this->addChild(alert);

        // Imagen Soggy
        auto sprite = CCSprite::create("SJ_SoggyCat.png"_spr);

        float scale = winSize.width / sprite->getContentSize().width;
        sprite->setScale(scale * 0.4f); // ajusta aquí tamaño

        sprite->setPosition({
            winSize.width / 2,
            winSize.height / 2
        });
        sprite->setScale(0.1f);
        sprite->setOpacity(0);

        this->addChild(sprite);
        
        sprite->runAction(CCSpawn::create(
    CCScaleTo::create(0.15f, 0.4f),
    CCFadeIn::create(0.15f),
    nullptr
));

FMODAudioEngine::sharedEngine()->playEffect("honk.ogg"_spr);
        // Botón cerrar
        auto menu = CCMenu::create();

        auto closeBtn = CCMenuItemSpriteExtra::create(
            CCSprite::createWithSpriteFrameName("GJ_closeBtn_001.png"),
            this,
            menu_selector(RandomPopup::onClose)
        );

        menu->addChild(closeBtn);
        menu->setPosition({
            winSize.width / 2,
            winSize.height / 2 - 60
        });

        this->addChild(menu);

        return true;
    }

    void onClose(CCObject*) {
        this->removeFromParentAndCleanup(true);
    }
};

// Hook MenuLayer
class $modify(MyMenuLayer, MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) return false;

        // 25% de probabilidad
        if (rand() % 4 == 0) {
            auto popup = RandomPopup::create();
            this->addChild(popup, 999);
        }

        return true;
    }
};