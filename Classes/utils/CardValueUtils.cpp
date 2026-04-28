#include "utils/CardValueUtils.h"

#include <cstdlib>

namespace cardgame {

int CardValueUtils::toRank(CardFaceType face) {
    if (face == CardFaceType::None) {
        return -1;
    }

    return static_cast<int>(face) + 1;
}

CardFaceType CardValueUtils::fromRank(int rank) {
    if (rank < 1 || rank > 13) {
        return CardFaceType::None;
    }

    return static_cast<CardFaceType>(rank - 1);
}

std::string CardValueUtils::toFaceToken(CardFaceType face) {
    switch (face) {
        case CardFaceType::Ace:
            return "A";
        case CardFaceType::Two:
            return "2";
        case CardFaceType::Three:
            return "3";
        case CardFaceType::Four:
            return "4";
        case CardFaceType::Five:
            return "5";
        case CardFaceType::Six:
            return "6";
        case CardFaceType::Seven:
            return "7";
        case CardFaceType::Eight:
            return "8";
        case CardFaceType::Nine:
            return "9";
        case CardFaceType::Ten:
            return "10";
        case CardFaceType::Jack:
            return "J";
        case CardFaceType::Queen:
            return "Q";
        case CardFaceType::King:
            return "K";
        case CardFaceType::None:
        case CardFaceType::Count:
            return "unknown";
    }

    return "unknown";
}

std::string CardValueUtils::toSuitToken(CardSuitType suit) {
    switch (suit) {
        case CardSuitType::Clubs:
            return "club";
        case CardSuitType::Diamonds:
            return "diamond";
        case CardSuitType::Hearts:
            return "heart";
        case CardSuitType::Spades:
            return "spade";
        case CardSuitType::None:
        case CardSuitType::Count:
            return "unknown";
    }

    return "unknown";
}

bool CardValueUtils::isRedSuit(CardSuitType suit) {
    return suit == CardSuitType::Diamonds || suit == CardSuitType::Hearts;
}

bool CardValueUtils::isAdjacent(CardFaceType first, CardFaceType second) {
    const int firstRank = toRank(first);
    const int secondRank = toRank(second);
    if (firstRank < 0 || secondRank < 0) {
        return false;
    }

    return std::abs(firstRank - secondRank) == 1;
}

}  // namespace cardgame
