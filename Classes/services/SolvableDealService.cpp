#include "services/SolvableDealService.h"

#include <algorithm>
#include <chrono>
#include <random>
#include <unordered_set>
#include <vector>

#include "utils/CardValueUtils.h"

namespace cardgame {

namespace {

constexpr int kMinCardRank = 1;
constexpr int kMaxCardRank = 13;

std::mt19937 createRandomEngine() {
    std::random_device device;
    const auto timeSeed =
        static_cast<unsigned int>(std::chrono::steady_clock::now().time_since_epoch().count());
    std::seed_seq seed{
        device(),
        device(),
        device(),
        timeSeed,
    };
    return std::mt19937(seed);
}

bool isCurrentlyExposed(int cardId, const GameModel& gameModel, const std::unordered_set<int>& remainingCardIds) {
    const CardModel* card = gameModel.findCard(cardId);
    if (card == nullptr) {
        return false;
    }

    return std::all_of(card->blockedByIds.begin(), card->blockedByIds.end(), [&remainingCardIds](int blockerId) {
        return remainingCardIds.find(blockerId) == remainingCardIds.end();
    });
}

std::vector<int> buildRandomSolutionOrder(const GameModel& gameModel, std::mt19937& randomEngine) {
    std::unordered_set<int> remainingCardIds(gameModel.playfieldCardIds.begin(), gameModel.playfieldCardIds.end());
    std::vector<int> solutionOrder;
    solutionOrder.reserve(gameModel.playfieldCardIds.size());

    while (!remainingCardIds.empty()) {
        std::vector<int> candidates;
        candidates.reserve(remainingCardIds.size());
        for (int cardId : remainingCardIds) {
            if (isCurrentlyExposed(cardId, gameModel, remainingCardIds)) {
                candidates.push_back(cardId);
            }
        }

        if (candidates.empty()) {
            return {};
        }

        std::shuffle(candidates.begin(), candidates.end(), randomEngine);
        const int selectedCardId = candidates.front();
        solutionOrder.push_back(selectedCardId);
        remainingCardIds.erase(selectedCardId);
    }

    return solutionOrder;
}

CardFaceType makeRandomFace(std::mt19937& randomEngine) {
    std::uniform_int_distribution<int> distribution(kMinCardRank, kMaxCardRank);
    return CardValueUtils::fromRank(distribution(randomEngine));
}

CardSuitType makeRandomSuit(std::mt19937& randomEngine) {
    std::uniform_int_distribution<int> distribution(
        static_cast<int>(CardSuitType::Clubs), static_cast<int>(CardSuitType::Spades));
    return static_cast<CardSuitType>(distribution(randomEngine));
}

CardFaceType makeAdjacentFace(CardFaceType currentFace, std::mt19937& randomEngine) {
    const int currentRank = CardValueUtils::toRank(currentFace);
    std::vector<int> candidateRanks;
    if (currentRank > kMinCardRank) {
        candidateRanks.push_back(currentRank - 1);
    }
    if (currentRank < kMaxCardRank) {
        candidateRanks.push_back(currentRank + 1);
    }

    std::shuffle(candidateRanks.begin(), candidateRanks.end(), randomEngine);
    return CardValueUtils::fromRank(candidateRanks.front());
}

void assignPlayfieldFacesAlongSolution(const std::vector<int>& solutionOrder,
                                       GameModel& gameModel,
                                       std::mt19937& randomEngine) {
    CardModel* trayCard = gameModel.findCard(gameModel.getTrayTopCardId());
    if (trayCard == nullptr) {
        return;
    }

    trayCard->face = makeRandomFace(randomEngine);
    trayCard->suit = makeRandomSuit(randomEngine);

    CardFaceType currentFace = trayCard->face;
    for (int cardId : solutionOrder) {
        CardModel* card = gameModel.findCard(cardId);
        if (card == nullptr) {
            continue;
        }

        card->face = makeAdjacentFace(currentFace, randomEngine);
        card->suit = makeRandomSuit(randomEngine);
        currentFace = card->face;
    }
}

void assignStockFaces(GameModel& gameModel, std::mt19937& randomEngine) {
    for (int cardId : gameModel.handCardIds) {
        CardModel* card = gameModel.findCard(cardId);
        if (card == nullptr) {
            continue;
        }

        card->face = makeRandomFace(randomEngine);
        card->suit = makeRandomSuit(randomEngine);
    }
}

}  // namespace

void SolvableDealService::applyRandomSolvableDeal(GameModel& gameModel) {
    std::mt19937 randomEngine = createRandomEngine();
    const std::vector<int> solutionOrder = buildRandomSolutionOrder(gameModel, randomEngine);
    if (solutionOrder.empty() && !gameModel.playfieldCardIds.empty()) {
        return;
    }

    assignPlayfieldFacesAlongSolution(solutionOrder, gameModel, randomEngine);
    assignStockFaces(gameModel, randomEngine);
}

}  // namespace cardgame
