// Sources:
//   - zyBooks, CSC 103:
//       Sections of strings / getline, Sections of vectors,
//       Sections of for and while loops, Sections of functions,
//       Sections of pass by reference, Sections of classes, pointers and ->
//   - cppreference.com,
//       https://en.cppreference.com/w/cpp/string/basic_string/getline
//       Used to learn why getline after cin >> reads an empty line,
//       so every input in this file uses getline.
//   - Code written with help from Claude (Anthropic AI), and edited by me.

#include "Display.h"
#include "Player.h"     // Player.h already includes Location.h (peer 1)
#include "Story.h"      // story text and ASCII art functions
#include <iostream>
#include <string>
#include <vector>
using namespace std;

// Prints a line of dashes so each screen is easy to tell apart.
void PrintDivider() {
    cout << "\n------------------------------------------------------------\n" << endl;
}

// Waits until the player presses ENTER.
void PressEnter() {
    string dummy;
    cout << "\n[Press ENTER to continue]";
    getline(cin, dummy);      // reads (and throws away) the line
}

// Title screen: haunted house art, then how to play.
void ShowTitleScreen() {
    cout << GetTitleScreenArt() << endl;
    cout << "A horror text adventure" << endl;
    cout << "Type the number of a choice to play. Type i to see your status." << endl;
    PressEnter();
}

// Prints the story text for a location, and its ASCII art if it has any.
void PrintLocation(Location* loc) {
    string name = loc->GetLocName();     // story is looked up by location name

    PrintDivider();

    // print the art first (GetAsciiArt returns "" if there is none)
    string art = GetAsciiArt(GetAsciiNameForLocation(name));
    if (art != "") {
        cout << art << endl;
    }

    cout << GetStoryText(name) << endl;
}

// Prints the numbered choices, like "1. Go east".
void PrintChoices(Location* loc) {
    vector<string> choices = loc->GetChoices();

    cout << endl;
    for (int i = 0; i < (int)choices.size(); i++) {
        cout << (i + 1) << ". " << choices[i] << endl;
    }
}

// Prints the player's sanity and everything in the inventory.
void PrintStatus(Player& p) {
    vector<string> items = p.GetInv();

    PrintDivider();
    cout << "STATUS" << endl;
    cout << "Sanity: " << p.GetSanity() << " / 100" << endl;
    cout << "Inventory: ";

    if (items.size() == 0) {
        cout << "(empty)";
    }
    for (int i = 0; i < (int)items.size(); i++) {
        cout << items[i];
        if (i < (int)items.size() - 1) {
            cout << ", ";                 // comma between items
        }
    }
    cout << endl;
    PressEnter();
}

// Ending screen: ending title and final sanity (story text is printed
// by PrintLocation just before this).
void PrintEnding(Location* loc, Player& p) {
    string name = loc->GetLocName();

    cout << endl << "=== " << GetEndingTitle(name) << " ===" << endl;
    cout << "Final sanity: " << p.GetSanity() << endl;
    cout << "\nThanks for playing!" << endl;
}

// Asks the player to pick a choice from 1 to numChoices.
// Returns the 0-based index of the choice, or -2 if the player typed i.
// Keeps asking until the input is valid, so bad input cannot crash the game.
int AskChoice(int numChoices) {
    string input;

    while (true) {
        cout << "\n> ";
        getline(cin, input);              // read the whole line the player typed

        if (input == "i" || input == "I") {
            return -2;                    // player wants the status screen
        }

        // valid input is exactly one character, from '1' up to the last choice
        if (input.size() == 1 && input[0] >= '1' && input[0] < '1' + numChoices) {
            return input[0] - '1';        // '1' -> 0, '2' -> 1, ...
        }

        cout << "Please type a number from 1 to " << numChoices
             << " (or i for status)." << endl;
    }
}
