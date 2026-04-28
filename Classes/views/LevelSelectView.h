#pragma once

#include <functional>
#include <string>
#include <vector>

#include "cocos2d.h"
#include "ui/CocosGUI.h"

namespace cardgame {

/**
 * Simple level metadata used by the select panel.
 */
struct LevelOption {
    std::string title;
    std::string configPath;
};

/**
 * Overlay panel for selecting one of the available levels.
 */
class LevelSelectView final : public cocos2d::LayerColor {
public:
    /**
     * Creates the selection view.
     */
    CREATE_FUNC(LevelSelectView);

    /**
     * Rebuilds the button list from the provided level options.
     */
    void setLevels(const std::vector<LevelOption>& levels);

    /**
     * Sets the callback triggered when the user picks a level.
     */
    void setOnLevelSelected(const std::function<void(const LevelOption&)>& callback);

private:
    /**
     * Initializes the dim background and content container.
     */
    bool init() override;

    /**
     * Card-like panel that holds the title and level buttons.
     */
    cocos2d::Node* _panel = nullptr;

    /**
     * Selection callback owned by the scene layer.
     */
    std::function<void(const LevelOption&)> _onLevelSelected;
};

}  // namespace cardgame
