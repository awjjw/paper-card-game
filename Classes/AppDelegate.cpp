#include "AppDelegate.h"

#include "GameScene.h"

namespace {

constexpr int kWindowWidth = 1080;
constexpr int kWindowHeight = 2080;

}  // namespace

AppDelegate::AppDelegate() = default;

AppDelegate::~AppDelegate() = default;

bool AppDelegate::applicationDidFinishLaunching() {
    auto* director = cocos2d::Director::getInstance();
    auto* glview = director->getOpenGLView();
    if (glview == nullptr) {
        glview = cocos2d::GLViewImpl::createWithRect(
            "Card Requirement One", cocos2d::Rect(0.0F, 0.0F, kWindowWidth, kWindowHeight), 0.5F);
        director->setOpenGLView(glview);
    }

    glview->setDesignResolutionSize(static_cast<float>(kWindowWidth),
                                    static_cast<float>(kWindowHeight),
                                    ResolutionPolicy::FIXED_WIDTH);
    director->setAnimationInterval(1.0 / 60.0);
    director->runWithScene(cardgame::GameScene::createScene());
    return true;
}

void AppDelegate::applicationDidEnterBackground() {
    cocos2d::Director::getInstance()->stopAnimation();
}

void AppDelegate::applicationWillEnterForeground() {
    cocos2d::Director::getInstance()->startAnimation();
}
