#include "configs/loaders/LevelConfigLoader.h"

#include "cocos2d.h"
#include <json/document.h>

namespace cardgame {

namespace {

Point parsePoint(const rapidjson::Value& value) {
    Point point;
    point.x = value["x"].GetFloat();
    point.y = value["y"].GetFloat();
    return point;
}

LevelCardConfig parseCard(const rapidjson::Value& value) {
    LevelCardConfig config;
    config.cardId = value["CardId"].GetInt();
    config.face = static_cast<CardFaceType>(value["CardFace"].GetInt());
    config.suit = static_cast<CardSuitType>(value["CardSuit"].GetInt());
    config.position = parsePoint(value["Position"]);
    return config;
}

}  // namespace

bool LevelConfigLoader::loadLevelConfig(const std::string& filePath, LevelConfig& output) {
    const std::string jsonText = cocos2d::FileUtils::getInstance()->getStringFromFile(filePath);
    if (jsonText.empty()) {
        return false;
    }

    rapidjson::Document document;
    document.Parse(jsonText.c_str());
    if (document.HasParseError() || !document.IsObject()) {
        return false;
    }

    if (!document.HasMember("Playfield") || !document["Playfield"].IsArray()) {
        return false;
    }

    if (!document.HasMember("Hand") || !document["Hand"].IsArray()) {
        return false;
    }

    if (!document.HasMember("Tray") || !document["Tray"].IsObject()) {
        return false;
    }

    output = LevelConfig();
    for (const auto& cardValue : document["Playfield"].GetArray()) {
        output.playfieldCards.push_back(parseCard(cardValue));
    }

    for (const auto& cardValue : document["Hand"].GetArray()) {
        output.handCards.push_back(parseCard(cardValue));
    }

    output.trayCard = parseCard(document["Tray"]);
    return true;
}

}  // namespace cardgame
