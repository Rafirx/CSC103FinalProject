// =====================================================================
// Display.h  -  PERSON B
// Declares the functions that PRINT the game and READ the player's
// choices in the console. (Simple version: no raylib needed.)
//
// HOW PERSON A USES THESE (example for the game loop in main.cpp):
//
//   ShowTitleScreen();
//   Location* loc = startLocation;
//   while (true) {
//       string name = loc->GetLocName();
//       PrintLocation(loc);                       // story text + art
//       if (IsEnding(name)) { PrintEnding(loc, player); break; }
//       PrintChoices(loc);                        // numbered choices
//       int pick = AskChoice(loc->GetChoices().size());
//       if (pick == -2) { PrintStatus(player); continue; }   // player typed i
//       loc = loc->GetNextLoc(pick);
//   }
//
// NOTE: all input here uses getline, so if you read input in your own
// code (like the lock game) use getline too, or the Enter key from
// one input can get read by the next one.
//
// Sources:
//   Code written with help from Claude (Anthropic AI); cite this the way
//   the class ai-citations.md page asks.
// =====================================================================

#ifndef DISPLAY_H
#define DISPLAY_H

#include <string>
using namespace std;

// Forward declarations: the full classes come from Location.h / Player.h
class Location;
class Player;

void ShowTitleScreen();                       // title art + intro, waits for ENTER
void PrintDivider();                          // prints a line of dashes between screens
void PrintLocation(Location* loc);            // prints story text and ASCII art
void PrintChoices(Location* loc);             // prints "1. ...", "2. ..." for each choice
void PrintStatus(Player& p);                  // prints sanity and inventory
void PrintEnding(Location* loc, Player& p);   // prints the ending title and final sanity
void PressEnter();                            // waits until the player presses ENTER
int  AskChoice(int numChoices);               // returns 0-based choice, or -2 if player typed i

#endif
