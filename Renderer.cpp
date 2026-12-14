// =====================================================================
// Renderer.cpp  -  PERSON B
// Everything the player SEES and PRESSES: window, text, images, HUD,
// jump scares, and key input.
//
// Sources:
//   - raylib function reference: https://www.raylib.com/cheatsheet/cheatsheet.html
//   - raylib examples (window loop, textures): https://www.raylib.com/examples.html
//   - Word-wrap, texture cache, and screen code written with help from
//     Claude (Anthropic AI); cited per the class ai-citations.md policy.
//   - Font: fonts/mono.ttf  ->  TODO: write the font name + where you got it here
// =====================================================================

#include "Renderer.h"
#include "Player.h"     // Player.h already includes Location.h
#include "Story.h"      // story text + art lookups (Story.cpp / AsciiArt.cpp)
using namespace std;

// ---- layout numbers (change these to adjust the look) ----
const int HUD_HEIGHT = 50;       // height of the top status bar
const int TEXT_X     = 20;       // left edge of the story text
const int TEXT_Y     = 70;       // top of the story text
const int TEXT_WIDTH = 560;      // story text wraps at this width
const int IMAGE_X    = 600;      // image box position and size
const int IMAGE_Y    = 70;
const int IMAGE_W    = 380;
const int IMAGE_H    = 280;
const int ART_X      = 600;      // ASCII art sits under the image
const int ART_Y      = 365;
const int CHOICES_Y  = 500;      // first choice line

const Color BG_COLOR = {10, 10, 15, 255};   // near-black background

// Small helper (not in the class): draws one line of text with a given font.
static void drawOneLine(Font f, string line, int x, int y, int size, Color c) {
    Vector2 pos = {(float)x, (float)y};          // top-left corner of the text
    DrawTextEx(f, line.c_str(), pos, (float)size, 1, c);
}

// ---------------------------------------------------------------------
// Constructor / destructor / setup
// ---------------------------------------------------------------------
Renderer::Renderer() {
    useDefaultFont = true;   // changed in Init() if our font file exists
    font = Font();           // empty font until the window is open
}

// Destructor: runs automatically at the end; frees everything we loaded.
Renderer::~Renderer() {
    for (int i = 0; i < (int)textures.size(); i++) {
        if (textures[i].id != 0) {         // id 0 means the image never loaded
            UnloadTexture(textures[i]);    // free the image memory
        }
    }
    if (!useDefaultFont) {
        UnloadFont(font);                  // free our custom font
    }
    if (IsWindowReady()) {
        CloseWindow();                     // close the raylib window
    }
}

// Opens the window. Must be called before drawing or loading anything.
void Renderer::Init() {
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Hollowbrook Sanatorium");
    SetTargetFPS(60);          // run at 60 frames per second
    SetExitKey(KEY_NULL);      // ESC will not close the game by accident

    // A monospace font keeps ASCII art lined up. Fall back to the default
    // font if the file is missing (art will look a little crooked).
    if (FileExists("fonts/mono.ttf")) {
        font = LoadFontEx("fonts/mono.ttf", 20, 0, 0);
        useDefaultFont = false;
    } else {
        font = GetFontDefault();
        useDefaultFont = true;
    }
}

// True while the window is still open (false after the X button is clicked).
bool Renderer::WindowIsOpen() {
    return !WindowShouldClose();
}

// ---------------------------------------------------------------------
// Texture cache: load each image once, reuse it after that.
// Missing files are remembered (id == 0) so we do not retry every frame.
// ---------------------------------------------------------------------
Texture2D* Renderer::FindTexture(string file) {
    if (file == "") {
        return nullptr;                    // no image for this location
    }

    // linear search through the images we already loaded
    for (int i = 0; i < (int)loadedNames.size(); i++) {
        if (loadedNames[i] == file) {
            if (textures[i].id == 0) {
                return nullptr;            // this file failed to load before
            }
            return &textures[i];           // found it, reuse
        }
    }

    // not in the cache yet: load it from disk
    Texture2D tex = Texture2D();
    if (FileExists(file.c_str())) {
        tex = LoadTexture(file.c_str());
    }
    loadedNames.push_back(file);           // remember the name...
    textures.push_back(tex);               // ...and the image (same position)

    if (tex.id == 0) {
        return nullptr;                    // load failed
    }
    return &textures[textures.size() - 1];
}

// ---------------------------------------------------------------------
// Drawing helpers
// ---------------------------------------------------------------------

// Draws text that wraps to the next line when it gets wider than maxWidth.
// '\n' in the text forces a line break.
void Renderer::DrawWrappedText(string text, int x, int y, int maxWidth,
                               int fontSize, Color c) {
    int lineHeight = fontSize + 6;   // spacing between lines
    int cy = y;                      // current y position
    string line = "";                // the line we are building
    string word = "";                // the word we are building

    // go one past the end so the last word gets handled
    for (int i = 0; i <= (int)text.size(); i++) {
        char ch = ' ';               // acts as a final space at the end
        if (i < (int)text.size()) {
            ch = text[i];
        }

        if (ch == ' ' || ch == '\n') {            // a word just ended
            if (word != "") {
                string test = word;
                if (line != "") {
                    test = line + " " + word;     // try adding the word to the line
                }
                // too wide? draw the line so far and start a new one
                if (MeasureTextEx(font, test.c_str(), (float)fontSize, 1).x > maxWidth
                    && line != "") {
                    drawOneLine(font, line, x, cy, fontSize, c);
                    cy += lineHeight;
                    line = word;
                } else {
                    line = test;
                }
                word = "";
            }
            if (ch == '\n') {                     // explicit line break
                drawOneLine(font, line, x, cy, fontSize, c);
                cy += lineHeight;
                line = "";
            }
        } else {
            word += ch;                           // still inside a word
        }
    }
    if (line != "") {
        drawOneLine(font, line, x, cy, fontSize, c);   // draw the final line
    }
}

// Draws the location picture in the right-hand box, scaled to fit.
void Renderer::DrawImage(string file) {
    Texture2D* tex = FindTexture(file);

    if (tex == nullptr) {
        // placeholder box so the game still runs without the picture
        DrawRectangle(IMAGE_X, IMAGE_Y, IMAGE_W, IMAGE_H, {25, 25, 30, 255});
        DrawRectangleLines(IMAGE_X, IMAGE_Y, IMAGE_W, IMAGE_H, DARKGRAY);
        if (file != "") {
            drawOneLine(font, "[missing image]", IMAGE_X + 10, IMAGE_Y + 10, 16, GRAY);
        }
        return;
    }

    // pick the smaller scale so the picture fits without stretching
    float scaleW = (float)IMAGE_W / tex->width;
    float scaleH = (float)IMAGE_H / tex->height;
    float scale = scaleW;
    if (scaleH < scaleW) {
        scale = scaleH;
    }
    float w = tex->width * scale;
    float h = tex->height * scale;

    Rectangle source = {0, 0, (float)tex->width, (float)tex->height};   // whole image
    Rectangle dest = {IMAGE_X + (IMAGE_W - w) / 2,                       // centered in box
                      IMAGE_Y + (IMAGE_H - h) / 2, w, h};
    DrawTexturePro(*tex, source, dest, {0, 0}, 0.0f, WHITE);
    DrawRectangleLines(IMAGE_X, IMAGE_Y, IMAGE_W, IMAGE_H, DARKGRAY);    // frame
}

// Draws ASCII art one line at a time (the art is one big string with '\n').
void Renderer::DrawAsciiArt(string art, int x, int y) {
    string line = "";
    int cy = y;
    for (int i = 0; i < (int)art.size(); i++) {
        if (art[i] == '\n') {                    // end of one art line
            drawOneLine(font, line, x, cy, 14, GREEN);
            cy += 15;
            line = "";
        } else {
            line += art[i];
        }
    }
    if (line != "") {
        drawOneLine(font, line, x, cy, 14, GREEN);   // last line
    }
}

// Top bar: sanity meter + inventory list.
void Renderer::DrawHUD(Player& p) {
    DrawRectangle(0, 0, SCREEN_WIDTH, HUD_HEIGHT, {20, 20, 28, 255});   // bar background

    // keep sanity between 0 and 100 so the bar never draws outside its box
    int sanity = p.GetSanity();
    if (sanity < 0) {
        sanity = 0;
    }
    if (sanity > 100) {
        sanity = 100;
    }

    // bar color: green when healthy, orange when shaky, red when low
    Color barColor = GREEN;
    if (sanity <= 30) {
        barColor = RED;
    } else if (sanity <= 60) {
        barColor = ORANGE;
    }

    drawOneLine(font, "SANITY", 20, 15, 18, LIGHTGRAY);
    DrawRectangle(100, 15, 200, 20, DARKGRAY);            // empty bar
    DrawRectangle(100, 15, sanity * 2, 20, barColor);     // filled part (100 -> 200px)
    DrawRectangleLines(100, 15, 200, 20, GRAY);           // outline

    // inventory joined into one line: "ITEMS: Flashlight, Key"
    vector<string> items = p.GetInv();
    string itemText = "ITEMS: ";
    if (items.size() == 0) {
        itemText += "none";
    }
    for (int i = 0; i < (int)items.size(); i++) {
        itemText += items[i];
        if (i < (int)items.size() - 1) {
            itemText += ", ";                             // comma between items
        }
    }
    drawOneLine(font, itemText, 330, 15, 18, LIGHTGRAY);

    drawOneLine(font, "[TAB] status", 880, 15, 16, GRAY); // reminder of the status key
}

// ---------------------------------------------------------------------
// One full frame of the main game screen
// ---------------------------------------------------------------------
void Renderer::DrawScene(Location* loc, Player& p) {
    BeginDrawing();                  // start drawing this frame
    ClearBackground(BG_COLOR);

    if (loc != nullptr) {
        string name = loc->GetLocName();     // story text is looked up by this name

        // at low sanity the text jitters a little
        int shakeX = 0;
        int shakeY = 0;
        if (p.GetSanity() < 30) {
            shakeX = GetRandomValue(-2, 2);
            shakeY = GetRandomValue(-2, 2);
        }

        DrawWrappedText(GetStoryText(name), TEXT_X + shakeX, TEXT_Y + shakeY,
                        TEXT_WIDTH, 22, RAYWHITE);       // story text (Story.cpp)

        DrawImage(loc->GetLocImage());                   // picture set by Person A

        string art = GetAsciiArt(GetAsciiNameForLocation(name));   // ASCII art (AsciiArt.cpp)
        if (art != "") {
            DrawAsciiArt(art, ART_X, ART_Y);
        }

        // numbered choices at the bottom (not shown on ending locations)
        if (!IsEnding(name)) {
            vector<string> choices = loc->GetChoices();
            for (int i = 0; i < (int)choices.size(); i++) {
                string choiceLine = to_string(i + 1) + ". " + choices[i];
                drawOneLine(font, choiceLine, TEXT_X, CHOICES_Y + i * 30, 22, YELLOW);
            }
        }
    }

    DrawHUD(p);

    // red tint over the whole screen when sanity is low
    if (p.GetSanity() < 30) {
        float strength = (30 - p.GetSanity()) / 100.0f;
        DrawRectangle(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, Fade(RED, strength));
    }

    EndDrawing();                    // show the finished frame
}

// ---------------------------------------------------------------------
// Input: 0-based choice for keys 1-9, -1 for nothing, -2 for TAB
// ---------------------------------------------------------------------
int Renderer::GetChoiceInput(int numChoices) {
    if (IsKeyPressed(KEY_TAB)) {
        return -2;                           // player wants the status screen
    }
    for (int i = 0; i < numChoices && i < 9; i++) {
        if (IsKeyPressed(KEY_ONE + i)) {     // key codes for 1..9 are in order
            return i;
        }
    }
    return -1;                               // nothing pressed this frame
}

// ---------------------------------------------------------------------
// Blocking screens (each one runs its own loop until it is done)
// ---------------------------------------------------------------------

// Flashes a full-screen image with a red flicker for about 1.3 seconds.
void Renderer::ShowJumpScare(string imageFile) {
    Texture2D* tex = FindTexture(imageFile);
    double start = GetTime();                // seconds since the window opened

    while (GetTime() - start < 1.3 && !WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(BLACK);

        if (tex != nullptr) {
            Rectangle source = {0, 0, (float)tex->width, (float)tex->height};
            Rectangle dest = {0, 0, (float)SCREEN_WIDTH, (float)SCREEN_HEIGHT};
            DrawTexturePro(*tex, source, dest, {0, 0}, 0.0f, WHITE);   // stretch to screen
        } else {
            // no picture available: red screen with "!!!"
            DrawRectangle(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, MAROON);
            drawOneLine(font, "!!!", SCREEN_WIDTH / 2 - 60, SCREEN_HEIGHT / 2 - 40, 80, WHITE);
        }

        // flicker: red flash on every other tiny slice of time
        int slice = (int)((GetTime() - start) * 20);
        if (slice % 2 == 0) {
            DrawRectangle(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, Fade(RED, 0.3f));
        }
        EndDrawing();
    }
}

// Shows a message in the middle of the screen until ENTER or SPACE.
void Renderer::ShowMessage(string msg) {
    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(BG_COLOR);
        DrawWrappedText(msg, 100, 250, SCREEN_WIDTH - 200, 28, RAYWHITE);
        drawOneLine(font, "Press ENTER to continue", 100, 600, 20, GRAY);
        EndDrawing();

        if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_SPACE)) {
            return;                          // leave the loop = leave the screen
        }
    }
}

// Status screen (required by the assignment): sanity + inventory.
void Renderer::ShowStatusScreen(Player& p) {
    vector<string> items = p.GetInv();       // copy of the inventory

    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(BG_COLOR);

        drawOneLine(font, "STATUS", 100, 80, 40, RED);
        drawOneLine(font, "Sanity: " + to_string(p.GetSanity()) + " / 100",
                    100, 160, 26, RAYWHITE);
        drawOneLine(font, "Inventory:", 100, 220, 26, RAYWHITE);

        if (items.size() == 0) {
            drawOneLine(font, "  (empty)", 100, 260, 24, GRAY);
        }
        for (int i = 0; i < (int)items.size(); i++) {
            drawOneLine(font, "  - " + items[i], 100, 260 + i * 32, 24, YELLOW);
        }

        drawOneLine(font, "Press ENTER to return", 100, 620, 20, GRAY);
        EndDrawing();

        if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_TAB)) {
            return;
        }
    }
}

// Ending screen: big title, story text, and the final sanity.
void Renderer::ShowEnding(string title, string text, Player& p) {
    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(BLACK);

        drawOneLine(font, title, 80, 80, 44, RED);
        DrawWrappedText(text, 80, 180, SCREEN_WIDTH - 160, 26, RAYWHITE);
        drawOneLine(font, "Final sanity: " + to_string(p.GetSanity()), 80, 520, 26, YELLOW);
        drawOneLine(font, "Press ENTER to exit", 80, 620, 20, GRAY);
        EndDrawing();

        if (IsKeyPressed(KEY_ENTER)) {
            return;
        }
    }
}
