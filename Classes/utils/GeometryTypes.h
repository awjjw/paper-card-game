#pragma once

namespace cardgame {

/**
 * Lightweight point type used by models and services.
 * It keeps the core logic independent from cocos classes.
 */
struct Point {
    float x = 0.0F;
    float y = 0.0F;
};

/**
 * Lightweight size type used by models and services.
 */
struct Size {
    float width = 0.0F;
    float height = 0.0F;
};

}  // namespace cardgame
