#pragma once

#include <memory>
#include <vector>

#include "cocos2d.h"
#include "controllers/GameController.h"
#include "views/LevelSelectView.h"

namespace cardgame {

/**
 * Scene entry point for the requirement demo.
 */
class GameScene final : public cocos2d::Scene {
public:
    /**
     * Creates the playable scene.
     */
    static cocos2d::Scene* createScene();

    ~GameScene() override;

    /**
     * Initializes the scene.
     */
    bool init() override;

    CREATE_FUNC(GameScene);

private:
    /**
     * Loads the chosen level and hides the select overlay.
     */
    void loadLevel(const LevelOption& levelOption);

    /**
     * Creates the initial level-select overlay and callbacks.
     */
    void buildLevelSelectView();

    /**
     * Returns the built-in selectable levels.
     */
    std::vector<LevelOption> createLevelOptions() const;

    GameView* _gameView = nullptr;
    LevelSelectView* _levelSelectView = nullptr;
    std::unique_ptr<GameController> _gameController;
    std::vector<LevelOption> _levelOptions;
};

}  // namespace cardgame
