#pragma once

#include "cocos2d.h"

/**
 * Standard cocos application delegate.
 */
class AppDelegate final : private cocos2d::Application {
public:
    AppDelegate();
    ~AppDelegate() override;

    /**
     * Starts the app and opens the gameplay scene.
     */
    bool applicationDidFinishLaunching() override;

    /**
     * Pauses animation when the app enters background.
     */
    void applicationDidEnterBackground() override;

    /**
     * Resumes animation when the app returns to foreground.
     */
    void applicationWillEnterForeground() override;
};
