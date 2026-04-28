#include "configs/models/CardResConfig.h"

#include "utils/CardValueUtils.h"

namespace cardgame {

namespace {

constexpr char kResourceRoot[] = "res/";

std::string buildNumberPath(const char* sizeToken, CardFaceType face, CardSuitType suit) {
    const std::string colorToken = CardValueUtils::isRedSuit(suit) ? "red" : "black";
    return std::string(kResourceRoot) + "number/" + sizeToken + "_" + colorToken + "_" +
           CardValueUtils::toFaceToken(face) + ".png";
}

}  // namespace

Size CardResConfig::getCardSize() {
    return {182.0F, 282.0F};
}

std::string CardResConfig::getFrontBackgroundPath() {
    return std::string(kResourceRoot) + "card_general.png";
}

std::string CardResConfig::getSmallNumberPath(CardFaceType face, CardSuitType suit) {
    return buildNumberPath("small", face, suit);
}

std::string CardResConfig::getBigNumberPath(CardFaceType face, CardSuitType suit) {
    return buildNumberPath("big", face, suit);
}

std::string CardResConfig::getSuitPath(CardSuitType suit) {
    return std::string(kResourceRoot) + "suits/" + CardValueUtils::toSuitToken(suit) + ".png";
}

}  // namespace cardgame
