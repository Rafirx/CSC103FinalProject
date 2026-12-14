// =====================================================================
// Renderer.h  -  PERSON B
// Declares the Renderer class: the raylib window, drawing, and key input.
//
// HOW PERSON A USES IT (example for main.cpp):
//
//   Renderer renderer;
//   renderer.Init();                              // open the window first!
//   Location* loc = ...;  Player player;          // built with new in main
//   while (renderer.WindowIsOpen()) {
//       string name = loc->GetLocName();
//       if (IsJumpScare(name)) renderer.ShowJumpScare(loc->GetLocImage());
//       if (IsEnding(name)) {
//           renderer.ShowEnding(GetEndingTitle(name), GetStoryText(name), player);
//           break;
//       }
//       renderer.DrawScene(loc, player);          // draws ONE frame
//       int pick = renderer.GetChoiceInput(loc->GetChoices().size());
//       if (pick == -2) renderer.ShowStatusScreen(player);   // TAB pressed
//       else if (pick >= 0) loc = loc->GetNextLoc(pick);
//   }
//
// Sources:
//   raylib cheatsheet: https://www.raylib.com/cheatsheet/cheatsheet.html
//   Code written with help from Claude (Anthropic AI). Cite this the way
//   the class ai-citations.md page asks.
// =====================================================================

#ifndef RENDERER_H
#define RENDERER_H

#include "raylib.h"     // window, drawing, textures, input
#include <string>
#include <vector>
using namespace std;

// Forward declarations: tells the compiler these classes exist.
// The full definitions come from Location.h / Player.h (included in Renderer.cpp).
class Location;
class Player;

const int SCREEN_WIDTH  = 1000;   // window width in pixels
const int SCREEN_HEIGHT = 700;    // window height in pixels

class Renderer {
public:
    Renderer();                   // sets starting values
    ~Renderer();                  // frees textures and closes the window

    void Init();                  // opens the window and loads the font
    bool WindowIsOpen();          // false after the player closes the window

    // --- draws one full frame (calls BeginDrawing/EndDrawing itself) ---
    void DrawScene(Location* loc, Player& p);

    // --- helpers that draw INSIDE a frame ---
    void DrawHUD(Player& p);                                  // sanity bar + items
    void DrawImage(string file);                              // picture in the right box
    void DrawWrappedText(string text, int x, int y, int maxWidth, int fontSize, Color c);
    void DrawAsciiArt(string art, int x, int y);              // draws art line by line

    // --- full-screen "blocking" screens (run their own loop) ---
    void ShowJumpScare(string imageFile);                     // flashes a picture for ~1 second
    void ShowMessage(string msg);                             // message until ENTER
    void ShowStatusScreen(Player& p);                         // sanity + inventory screen
    void ShowEnding(string title, string text, Player& p);    // game over screen

    // --- input ---
    // Returns 0-based choice for keys 1-9, -1 for no key, -2 for TAB (status).
    int GetChoiceInput(int numChoices);

private:
    vector<string> loadedNames;   // names of images already loaded
    vector<Texture2D> textures;   // the loaded images (same order as loadedNames)
    Font font;                    // font used for all text
    bool useDefaultFont;          // true if we did not load our own font

    Texture2D* FindTexture(string file);   // load-or-reuse an image
};

#endif
