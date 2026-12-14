// =====================================================================
// AsciiArt.cpp  -  PERSON B
// ASCII art pieces (the assignment needs at least 2) and the function
// that decides which location shows which art.
//
// Raw string literals R"ART( ... )ART" let us paste art with backslashes
// without escaping every one (C++11 feature).
//
// Sources:
//   Art drawn with help from Claude (Anthropic AI); cite per the class
//   ai-citations.md policy. If you swap in art from https://www.asciiart.eu/
//   you MUST credit the artist in a comment above that piece.
// =====================================================================

#include "Story.h"
using namespace std;

// Haunted house + title: shown at the gate.
string GetTitleScreenArt() {
    return R"ART(
          ___
   /\    |   |    /\
  /  \___|___|___/  \
 /   |  _  _  _  |   \
/____| |_||_||_| |____\
     | _      _  |
     || |    | | |
 ____||_|____|_|_|___

 H O L L O W B R O O K
 S A N A T O R I U M
)ART";
}

// Monster: shown in the operating theater and the ritual room.
string GetMonsterArt() {
    return R"ART(
      .-"""""-.
     /  .===.  \
     \  | O O|  /
      \ \ ^ / /
   ____>-|VVV|-<____
  /  \  /|||||\  /  \
 /    \/ ||||| \/    \
 |    |  |||||  |    |
 /\/\/\  /   \  /\/\/\
)ART";
}

// Chained door: shown at the basement door.
string GetDoorArt() {
    return R"ART(
   _______
  |  ___  |
  | |   | |
  | | o | |
  | |___| |
  |_______|
   chained
)ART";
}

// Skull: shown in the morgue.
string GetSkullArt() {
    return R"ART(
    .-""""-.
   /  _  _  \
  |  (o)(o)  |
   \    ^   /
    | VVVV |
    '-....-'
)ART";
}

// Which art does each location show? Returns "" for no art.
string GetAsciiNameForLocation(string locName) {
    if (locName == "gate") {
        return "title";
    } else if (locName == "theater" || locName == "ritual_room") {
        return "monster";
    } else if (locName == "basement_door") {
        return "door";
    } else if (locName == "morgue") {
        return "skull";
    }
    return "";
}

// Turns an art name ("title", "monster", ...) into the art string.
string GetAsciiArt(string artName) {
    if (artName == "title") {
        return GetTitleScreenArt();
    } else if (artName == "monster") {
        return GetMonsterArt();
    } else if (artName == "door") {
        return GetDoorArt();
    } else if (artName == "skull") {
        return GetSkullArt();
    }
    return "";   // "" = no art
}
