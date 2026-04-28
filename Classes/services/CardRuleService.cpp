#include "services/CardRuleService.h"

#include "utils/CardValueUtils.h"

namespace cardgame {

bool CardRuleService::canMatch(CardFaceType candidateFace, CardFaceType trayTopFace) {
    return CardValueUtils::isAdjacent(candidateFace, trayTopFace);
}

}  // namespace cardgame
