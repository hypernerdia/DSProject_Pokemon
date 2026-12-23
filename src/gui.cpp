#include "raylib.h"
#define main console_main   // reuse your loader without its main
#include "main.cpp"
#undef main

int main() {
    Capsule* buf = new Capsule[10000];
    int n = loadCSV("../data_scripts/capsules_100k.csv", buf, 10000);
    AVLTree vault;
    for (int i = 0; i < n; i++) vault.insert(buf[i]);
    delete[] buf;

    InitWindow(800, 500, "ChronoCapsule");
    SetTargetFPS(60);

    // Pokemon pictures and where each one sits
    const char* files[6] = {"pikachu.png", "lugia.png", "pichu.png", "pokeball.png", "snorlax.png", "vulpix.png"};
    Vector2 spots[6] = {{20, 20}, {670, 20}, {20, 220}, {670, 220}, {20, 375}, {670, 375}};
    Texture2D pics[6] = {};
    for (int i = 0; i < 6; i++) pics[i] = LoadTexture(files[i]);

    string typed;
    Capsule* found = NULL;
    bool searched = false;

    while (!WindowShouldClose()) {
        int key = GetCharPressed();
        if (key >= '0' && key <= '9' && typed.size() < 6) typed += (char)key;
        if (IsKeyPressed(KEY_BACKSPACE) && !typed.empty()) typed.pop_back();
        if (IsKeyPressed(KEY_ENTER) && !typed.empty()) {
            found = vault.search(stoi(typed));
            searched = true;
        }

        BeginDrawing();
        ClearBackground(Color{42, 77, 160, 255});
        DrawText("CHRONOCAPSULE", 190, 30, 46, GOLD);
        DrawText("Type a capsule ID and press Enter", 200, 95, 20, RAYWHITE);
        DrawRectangle(250, 130, 300, 50, RAYWHITE);
        DrawText(typed.c_str(), 265, 142, 28, DARKBLUE);
        if (found) {
            DrawRectangle(150, 210, 500, 200, GOLD);
            DrawText(found->pokemon_card.c_str(), 175, 230, 30, DARKBLUE);
            DrawText(found->catchphrase.c_str(), 175, 285, 22, BLACK);
            DrawText(TextFormat("%s  |  Mood %d", found->badge_tier.c_str(), found->mood_score), 175, 345, 22, MAROON);
        } else if (searched) DrawText("It got away! (not found)", 250, 250, 24, ORANGE);

        for (int i = 0; i < 6; i++) {
            if (pics[i].id == 0) continue;
            float w = pics[i].width, h = pics[i].height;
            float scale = 110 / (w > h ? w : h);   // fit in a 110x110 space
            DrawTextureEx(pics[i], spots[i], 0, scale, WHITE);
        }
        EndDrawing();
    }
    CloseWindow();
}