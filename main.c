#include "raylib.h"
#include "gameplay.h"
#include "ui.h"
#include <stdlib.h>
#include <time.h>

int main(void) {
    srand(time(NULL));
    InitWindow(800, 600, "Alea for Crisis : Trial of Fortune");
    SetTargetFPS(60);

    int menuState = MENU_CHARACTERS;
    int selectedCharacter = 0;
    char battleLog[512] = "Choose an action to begin.";

    InitGameData();

    while (!WindowShouldClose()) {
        Vector2 mousePos = GetMousePosition();

        UpdateMenuLogic(mousePos, &menuState, &selectedCharacter, battleLog, sizeof(battleLog));

        BeginDrawing();
            ClearBackground(DARKGREEN);
            DrawMenuUI(menuState, selectedCharacter, battleLog);
        EndDrawing();
    }
    CloseWindow();
    return 0;
}
