#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>

using namespace geode::prelude;

class $modify(Ton618MenuLayer, MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) return false;

        if (auto bg = this->getChildByID("main-menu-bg")) {
            bg->setVisible(false);
        }

        auto winSize = CCDirector::sharedDirector()->getWinSize();
        auto frames = CCArray::create();

        constexpr int frameCount = 12;
        for (int i = 0; i < frameCount; ++i) {
            auto spriteName = fmt::format("{}/ton618_{:02d}.png", Mod::get()->getID(), i);
            if (auto frame = CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName(spriteName.c_str())) {
                frames->addObject(frame);
            } else if (auto sprite = CCSprite::create(spriteName.c_str())) {
                if (auto tex = sprite->getTexture()) {
                    auto rect = CCRect(CCPointZero, tex->getContentSize());
                    frames->addObject(CCSpriteFrame::createWithTexture(tex, rect));
                }
            }
        }

        if (frames->count() > 0) {
            auto firstFrame = static_cast<CCSpriteFrame*>(frames->objectAtIndex(0));
            auto bgSprite = CCSprite::createWithSpriteFrame(firstFrame);
            bgSprite->setPosition(winSize / 2);
            bgSprite->setZOrder(-1);

            auto contentSize = bgSprite->getContentSize();
            if (contentSize.width > 0.f && contentSize.height > 0.f) {
                float scaleX = winSize.width / contentSize.width;
                float scaleY = winSize.height / contentSize.height;
                bgSprite->setScale(std::max(scaleX, scaleY));
            }

            auto anim = CCAnimation::createWithSpriteFrames(frames, 1.0f / 20.0f);
            bgSprite->runAction(CCRepeatForever::create(CCAnimate::create(anim)));
            this->addChild(bgSprite);
        }

        return true;
    }
};
