// =====================================================================
// Story.h  -  PERSON B
// Declares the story and ASCII art functions (written in Story.cpp
// and AsciiArt.cpp). Everything is looked up by the LOCATION NAME that
// Person A passes to SetLocName(), for example "foyer" or "tunnel".
// =====================================================================

#ifndef STORY_H
#define STORY_H

#include <string>
using namespace std;

// ---- Story.cpp ----
string GetStoryText(string locName);     // story paragraph for a location
string GetEndingTitle(string locName);   // "ENDING: ..." title, or "" if not an ending
bool   IsEnding(string locName);         // true for the 5 ending locations
bool   IsJumpScare(string locName);      // true if a scare should play on arrival

// ---- AsciiArt.cpp ----
string GetAsciiNameForLocation(string locName);   // which art a location shows ("" = none)
string GetAsciiArt(string artName);               // the art itself for "title", "monster", ...
string GetTitleScreenArt();
string GetMonsterArt();
string GetDoorArt();
string GetSkullArt();

#endif
