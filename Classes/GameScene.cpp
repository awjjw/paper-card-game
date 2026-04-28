#include "GameScene.h"

#include "controllers/GameController.h"
#include "views/GameView.h"

namespace cardgame {

cocos2d::Scene* GameScene::createScene() {
    return GameScene::create();
}

GameScene::~GameScene() = default;

bool GameScene::init() {
    if (!Scene::init()) {
        return false;
    }

    _gameView = GameView::create();
    addChild(_gameView);

    _gameController = std::make_unique<GameController>(_gameView);
    _levelOptions = createLevelOptions();
    buildLevelSelectView();

    _gameView->setOnRestartClick([this]() {
        if (_gameController != nullptr) {
            _gameController->restartGame();
        }
    });
    _gameView->setOnOpenLevelSelectClick([this]() {
        if (_levelSelectView != nullptr) {
            _levelSelectView->setVisible(true);
        }
    });

    if (_levelSelectView != nullptr) {
        _levelSelectView->setVisible(true);
    }

    return true;
}

void GameScene::loadLevel(const LevelOption& levelOption) {
    if (_gameController == nullptr) {
        return;
    }

    if (_gameController->startGame(levelOption.configPath, levelOption.title)) {
        if (_levelSelectView != nullptr) {
            _levelSelectView->setVisible(false);
        }
        return;
    }

    auto* failureLabel = cocos2d::Label::createWithSystemFont(
        u8"\u5173\u5361\u914d\u7f6e\u52a0\u8f7d\u5931\u8d25",
        "Microsoft YaHei",
        46);
    failureLabel->setPosition(cocos2d::Vec2(540.0F, 1040.0F));
    addChild(failureLabel, 20);
}

void GameScene::buildLevelSelectView() {
    _levelSelectView = LevelSelectView::create();
    _levelSelectView->setLevels(_levelOptions);
    _levelSelectView->setOnLevelSelected([this](const LevelOption& levelOption) {
        loadLevel(levelOption);
    });
    addChild(_levelSelectView, 50);
}

std::vector<LevelOption> GameScene::createLevelOptions() const {
    return {
        {u8"\u7b2c 1 \u5173", "configs/levels/level_1.json"},
        {u8"\u7b2c 2 \u5173", "configs/levels/level_2.json"},
        {u8"\u7b2c 3 \u5173", "configs/levels/level_3.json"},
    };
}

}  // namespace cardgame
