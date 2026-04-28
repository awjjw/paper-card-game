#include "views/LevelSelectView.h"

namespace cardgame {

namespace {

constexpr int kDesignWidth = 1080;
constexpr int kDesignHeight = 2080;
constexpr char kUiFont[] = "Microsoft YaHei";

cocos2d::Label* createPanelLabel(const std::string& text,
                                 float fontSize,
                                 const cocos2d::Color3B& color,
                                 const cocos2d::Vec2& position) {
    auto* label = cocos2d::Label::createWithSystemFont(text, kUiFont, fontSize);
    label->setColor(color);
    label->setPosition(position);
    return label;
}

void configureButton(cocos2d::ui::Button* button,
                     const cocos2d::Vec2& position,
                     const cocos2d::Size& size,
                     const std::string& title) {
    button->setScale9Enabled(true);
    button->setContentSize(size);
    button->setTitleFontName(kUiFont);
    button->setTitleFontSize(34.0F);
    button->setTitleText(title);
    button->setPosition(position);
    button->setColor(cocos2d::Color3B(124, 72, 36));
    button->setTitleColor(cocos2d::Color3B(255, 248, 227));
    button->setOpacity(235);
}

}  // namespace

void LevelSelectView::setLevels(const std::vector<LevelOption>& levels) {
    _panel->removeAllChildren();

    auto* title = createPanelLabel(
        u8"\u9009\u62e9\u5173\u5361",
        58.0F,
        cocos2d::Color3B(92, 54, 24),
        cocos2d::Vec2(0.0F, 300.0F));
    _panel->addChild(title);

    int index = 0;
    for (const LevelOption& level : levels) {
        auto* button = cocos2d::ui::Button::create();
        configureButton(button,
                        cocos2d::Vec2(0.0F, 130.0F - index * 120.0F),
                        cocos2d::Size(380.0F, 86.0F),
                        level.title);
        button->addClickEventListener([this, level](cocos2d::Ref*) {
            if (_onLevelSelected) {
                _onLevelSelected(level);
            }
        });
        _panel->addChild(button);
        ++index;
    }
}

void LevelSelectView::setOnLevelSelected(const std::function<void(const LevelOption&)>& callback) {
    _onLevelSelected = callback;
}

bool LevelSelectView::init() {
    if (!LayerColor::initWithColor(cocos2d::Color4B(0, 0, 0, 170), kDesignWidth, kDesignHeight)) {
        return false;
    }

    auto* swallow = cocos2d::EventListenerTouchOneByOne::create();
    swallow->setSwallowTouches(true);
    swallow->onTouchBegan = [this](cocos2d::Touch*, cocos2d::Event*) {
        return isVisible();
    };
    _eventDispatcher->addEventListenerWithSceneGraphPriority(swallow, this);

    auto* panelBackground = cocos2d::LayerColor::create(cocos2d::Color4B(246, 232, 205, 255), 620, 760);
    panelBackground->setIgnoreAnchorPointForPosition(false);
    panelBackground->setAnchorPoint(cocos2d::Vec2::ANCHOR_MIDDLE);
    panelBackground->setPosition(cocos2d::Vec2(540.0F, 1040.0F));
    addChild(panelBackground);

    auto* border = cocos2d::DrawNode::create();
    const cocos2d::Vec2 borderPoints[] = {
        cocos2d::Vec2(6.0F, 6.0F),
        cocos2d::Vec2(614.0F, 6.0F),
        cocos2d::Vec2(614.0F, 754.0F),
        cocos2d::Vec2(6.0F, 754.0F),
    };
    border->drawPolygon(borderPoints,
                        4,
                        cocos2d::Color4F(0.0F, 0.0F, 0.0F, 0.0F),
                        6.0F,
                        cocos2d::Color4F(0.55F, 0.33F, 0.16F, 1.0F));
    panelBackground->addChild(border);

    _panel = cocos2d::Node::create();
    _panel->setPosition(cocos2d::Vec2(310.0F, 370.0F));
    panelBackground->addChild(_panel);
    return true;
}

}  // namespace cardgame
