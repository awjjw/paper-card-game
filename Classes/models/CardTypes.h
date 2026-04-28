#pragma once

namespace cardgame {

/**
 * Supported card suits.
 */
enum class CardSuitType {
    None = -1,
    Clubs = 0,
    Diamonds,
    Hearts,
    Spades,
    Count
};

/**
 * Supported card faces.
 * Values follow the requirement document so JSON config can use plain ints.
 */
enum class CardFaceType {
    None = -1,
    Ace = 0,
    Two,
    Three,
    Four,
    Five,
    Six,
    Seven,
    Eight,
    Nine,
    Ten,
    Jack,
    Queen,
    King,
    Count
};

/**
 * Runtime area where a card currently belongs.
 */
enum class CardAreaType {
    None = 0,
    Playfield,
    Hand,
    Tray
};

/**
 * Logical reason for a move. It is stored for undo and future extensions.
 */
enum class MoveReason {
    None = 0,
    PlayfieldMatch,
    HandReplace
};

}  // namespace cardgame
