// part incomplete waiting for peer's code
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
