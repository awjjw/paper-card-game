#include "models/ModelSerialization.h"

#include <utility>

#include <json/document.h>
#include <json/stringbuffer.h>
#include <json/writer.h>

namespace cardgame {

namespace {

rapidjson::Value serializePoint(const Point& point, rapidjson::Document::AllocatorType& allocator) {
    rapidjson::Value value(rapidjson::kObjectType);
    value.AddMember("x", point.x, allocator);
    value.AddMember("y", point.y, allocator);
    return value;
}

rapidjson::Value serializeSize(const Size& size, rapidjson::Document::AllocatorType& allocator) {
    rapidjson::Value value(rapidjson::kObjectType);
    value.AddMember("width", size.width, allocator);
    value.AddMember("height", size.height, allocator);
    return value;
}

rapidjson::Value serializeIntArray(const std::vector<int>& values, rapidjson::Document::AllocatorType& allocator) {
    rapidjson::Value value(rapidjson::kArrayType);
    for (int item : values) {
        value.PushBack(item, allocator);
    }
    return value;
}

rapidjson::Value serializeCardModelValue(const CardModel& cardModel,
                                         rapidjson::Document::AllocatorType& allocator) {
    rapidjson::Value value(rapidjson::kObjectType);
    value.AddMember("cardId", cardModel.cardId, allocator);
    value.AddMember("face", static_cast<int>(cardModel.face), allocator);
    value.AddMember("suit", static_cast<int>(cardModel.suit), allocator);
    value.AddMember("homeArea", static_cast<int>(cardModel.homeArea), allocator);
    value.AddMember("currentArea", static_cast<int>(cardModel.currentArea), allocator);
    value.AddMember("homePosition", serializePoint(cardModel.homePosition, allocator), allocator);
    value.AddMember("currentPosition", serializePoint(cardModel.currentPosition, allocator), allocator);
    value.AddMember("blockedByIds", serializeIntArray(cardModel.blockedByIds, allocator), allocator);
    value.AddMember("isFaceUp", cardModel.isFaceUp, allocator);
    value.AddMember("isEnabled", cardModel.isEnabled, allocator);
    return value;
}

rapidjson::Value serializeUndoModelValue(const UndoModel& undoModel,
                                         rapidjson::Document::AllocatorType& allocator) {
    rapidjson::Value value(rapidjson::kObjectType);
    value.AddMember("movedCardId", undoModel.movedCardId, allocator);
    value.AddMember("previousArea", static_cast<int>(undoModel.previousArea), allocator);
    value.AddMember("previousPosition", serializePoint(undoModel.previousPosition, allocator), allocator);
    value.AddMember("previousTrayTopCardId", undoModel.previousTrayTopCardId, allocator);
    value.AddMember("moveReason", static_cast<int>(undoModel.moveReason), allocator);
    return value;
}

bool deserializePoint(const rapidjson::Value& value, Point& output) {
    if (!value.IsObject() || !value.HasMember("x") || !value.HasMember("y") || !value["x"].IsNumber() ||
        !value["y"].IsNumber()) {
        return false;
    }

    output.x = value["x"].GetFloat();
    output.y = value["y"].GetFloat();
    return true;
}

bool deserializeSize(const rapidjson::Value& value, Size& output) {
    if (!value.IsObject() || !value.HasMember("width") || !value.HasMember("height") ||
        !value["width"].IsNumber() || !value["height"].IsNumber()) {
        return false;
    }

    output.width = value["width"].GetFloat();
    output.height = value["height"].GetFloat();
    return true;
}

bool deserializeIntArray(const rapidjson::Value& value, std::vector<int>& output) {
    if (!value.IsArray()) {
        return false;
    }

    output.clear();
    output.reserve(value.Size());
    for (const auto& item : value.GetArray()) {
        if (!item.IsInt()) {
            return false;
        }

        output.push_back(item.GetInt());
    }
    return true;
}

bool deserializeCardModelValue(const rapidjson::Value& value, CardModel& output) {
    if (!value.IsObject() || !value.HasMember("cardId") || !value.HasMember("face") ||
        !value.HasMember("suit") || !value.HasMember("homeArea") || !value.HasMember("currentArea") ||
        !value.HasMember("homePosition") || !value.HasMember("currentPosition") ||
        !value.HasMember("blockedByIds") || !value.HasMember("isFaceUp") || !value.HasMember("isEnabled") ||
        !value["cardId"].IsInt() || !value["face"].IsInt() || !value["suit"].IsInt() ||
        !value["homeArea"].IsInt() || !value["currentArea"].IsInt() || !value["isFaceUp"].IsBool() ||
        !value["isEnabled"].IsBool()) {
        return false;
    }

    CardModel cardModel;
    cardModel.cardId = value["cardId"].GetInt();
    cardModel.face = static_cast<CardFaceType>(value["face"].GetInt());
    cardModel.suit = static_cast<CardSuitType>(value["suit"].GetInt());
    cardModel.homeArea = static_cast<CardAreaType>(value["homeArea"].GetInt());
    cardModel.currentArea = static_cast<CardAreaType>(value["currentArea"].GetInt());
    cardModel.isFaceUp = value["isFaceUp"].GetBool();
    cardModel.isEnabled = value["isEnabled"].GetBool();
    if (!deserializePoint(value["homePosition"], cardModel.homePosition) ||
        !deserializePoint(value["currentPosition"], cardModel.currentPosition) ||
        !deserializeIntArray(value["blockedByIds"], cardModel.blockedByIds)) {
        return false;
    }

    output = cardModel;
    return true;
}

bool deserializeUndoModelValue(const rapidjson::Value& value, UndoModel& output) {
    if (!value.IsObject() || !value.HasMember("movedCardId") || !value.HasMember("previousArea") ||
        !value.HasMember("previousPosition") || !value.HasMember("previousTrayTopCardId") ||
        !value.HasMember("moveReason") || !value["movedCardId"].IsInt() ||
        !value["previousArea"].IsInt() || !value["previousTrayTopCardId"].IsInt() ||
        !value["moveReason"].IsInt()) {
        return false;
    }

    UndoModel undoModel;
    undoModel.movedCardId = value["movedCardId"].GetInt();
    undoModel.previousArea = static_cast<CardAreaType>(value["previousArea"].GetInt());
    undoModel.previousTrayTopCardId = value["previousTrayTopCardId"].GetInt();
    undoModel.moveReason = static_cast<MoveReason>(value["moveReason"].GetInt());
    if (!deserializePoint(value["previousPosition"], undoModel.previousPosition)) {
        return false;
    }

    output = undoModel;
    return true;
}

std::string writeJsonString(const rapidjson::Document& document) {
    rapidjson::StringBuffer buffer;
    rapidjson::Writer<rapidjson::StringBuffer> writer(buffer);
    document.Accept(writer);
    return buffer.GetString();
}

}  // namespace

std::string ModelSerialization::serialize(const CardModel& cardModel) {
    rapidjson::Document document(rapidjson::kObjectType);
    auto& allocator = document.GetAllocator();
    document.CopyFrom(serializeCardModelValue(cardModel, allocator), allocator);
    return writeJsonString(document);
}

bool ModelSerialization::deserialize(const std::string& jsonText, CardModel& output) {
    rapidjson::Document document;
    document.Parse(jsonText.c_str());
    if (document.HasParseError()) {
        return false;
    }

    return deserializeCardModelValue(document, output);
}

std::string ModelSerialization::serialize(const UndoModel& undoModel) {
    rapidjson::Document document(rapidjson::kObjectType);
    auto& allocator = document.GetAllocator();
    document.CopyFrom(serializeUndoModelValue(undoModel, allocator), allocator);
    return writeJsonString(document);
}

bool ModelSerialization::deserialize(const std::string& jsonText, UndoModel& output) {
    rapidjson::Document document;
    document.Parse(jsonText.c_str());
    if (document.HasParseError()) {
        return false;
    }

    return deserializeUndoModelValue(document, output);
}

std::string ModelSerialization::serialize(const GameModel& gameModel) {
    rapidjson::Document document(rapidjson::kObjectType);
    auto& allocator = document.GetAllocator();

    rapidjson::Value cardsValue(rapidjson::kArrayType);
    for (const CardModel& card : gameModel.cards) {
        cardsValue.PushBack(serializeCardModelValue(card, allocator), allocator);
    }

    document.AddMember("cards", cardsValue, allocator);
    document.AddMember("playfieldCardIds", serializeIntArray(gameModel.playfieldCardIds, allocator), allocator);
    document.AddMember("handCardIds", serializeIntArray(gameModel.handCardIds, allocator), allocator);
    document.AddMember("trayCardIds", serializeIntArray(gameModel.trayCardIds, allocator), allocator);
    document.AddMember("trayPosition", serializePoint(gameModel.trayPosition, allocator), allocator);
    document.AddMember("cardSize", serializeSize(gameModel.cardSize, allocator), allocator);
    return writeJsonString(document);
}

bool ModelSerialization::deserialize(const std::string& jsonText, GameModel& output) {
    rapidjson::Document document;
    document.Parse(jsonText.c_str());
    if (document.HasParseError() || !document.IsObject() || !document.HasMember("cards") ||
        !document.HasMember("playfieldCardIds") || !document.HasMember("handCardIds") ||
        !document.HasMember("trayCardIds") || !document.HasMember("trayPosition") ||
        !document.HasMember("cardSize") || !document["cards"].IsArray()) {
        return false;
    }

    GameModel gameModel;
    for (const auto& cardValue : document["cards"].GetArray()) {
        CardModel cardModel;
        if (!deserializeCardModelValue(cardValue, cardModel)) {
            return false;
        }
        gameModel.cards.push_back(cardModel);
    }

    if (!deserializeIntArray(document["playfieldCardIds"], gameModel.playfieldCardIds) ||
        !deserializeIntArray(document["handCardIds"], gameModel.handCardIds) ||
        !deserializeIntArray(document["trayCardIds"], gameModel.trayCardIds) ||
        !deserializePoint(document["trayPosition"], gameModel.trayPosition) ||
        !deserializeSize(document["cardSize"], gameModel.cardSize)) {
        return false;
    }

    gameModel.rebuildIndex();
    output = std::move(gameModel);
    return true;
}

}  // namespace cardgame
