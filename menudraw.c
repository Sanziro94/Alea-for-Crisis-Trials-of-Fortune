#include "menudraw.h"
#include "raylib.h"
#include <stdio.h>

void DrawCharacterButtons(int selectedCharacter) {
    (void)selectedCharacter;
    DrawRectangle(0, 500, 800, 100, DARKGRAY);
    for (int i = 0; i < PARTY_SIZE; i++) {
        Rectangle r = PartyRect(i);
        if (!party[i].actionDone && party[i].stats[STAT_HP] > 0) {
            DrawRectangleRec(r, LIGHTGRAY);
            DrawRectangleLinesEx(r, 1, BLACK);
            DrawText(party[i].name, r.x + 20, r.y + 30, 20, BLACK);
        } else {
            DrawRectangleRec(r, GRAY);
            DrawRectangleLinesEx(r, 1, DARKGRAY);
            DrawText(party[i].name, r.x + 20, r.y + 30, 20, DARKGRAY);
        }
    }
    DrawRectangleRec(EXIT_RECT, RED);
    DrawRectangleLinesEx(EXIT_RECT, 1, WHITE);
    DrawText("X", EXIT_RECT.x + 13, EXIT_RECT.y + 10, 20, WHITE);
}

void DrawActionButtons(int selectedCharacter) {
    (void)selectedCharacter;
    static const char* const names[3] = { "Fight", "Guard", "Bag" };
    Color fill[3] = { MAROON, SKYBLUE, GOLD };
    Color line[3] = { WHITE, BLACK, BLACK };
    Color text[3] = { WHITE, BLACK, BLACK };

    DrawRectangle(0, 500, 800, 100, DARKGRAY);
    for (int i = 0; i < 3; i++) {
        Rectangle r = PartyRect(i);
        DrawRectangleRec(r, fill[i]);
        DrawRectangleLinesEx(r, 1, line[i]);
        DrawText(names[i], r.x + 40, r.y + 30, 20, text[i]);
    }
    DrawRectangleRec(BACK_RECT, RED);
    DrawRectangleLinesEx(BACK_RECT, 1, WHITE);
    DrawText("BACK", BACK_RECT.x + 40, BACK_RECT.y + 30, 20, WHITE);
}

void DrawSkill(int selectedCharacter) {
    DrawRectangle(0, 400, 800, 200, DARKGRAY);
    for (int j = 0; j < SKILLS_PER_HERO; j++) {
        const Skill* skill = &party[selectedCharacter].skills[j];
        Rectangle r = GridRect(j);
        if (skill->cooldown == 0) {
            DrawRectangleRec(r, MAROON);
            DrawRectangleLinesEx(r, 1, WHITE);
            DrawText(skill->name, r.x + 15, r.y + 20, 18, WHITE);
        } else {
            DrawRectangleRec(r, GRAY);
            DrawRectangleLinesEx(r, 1, DARKGRAY);
            DrawText("Recharging", r.x + 15, r.y + 20, 18, DARKGRAY);
        }
    }
}

void DrawItems(int selectedCharacter) {
    (void)selectedCharacter;
    DrawRectangle(0, 400, 800, 200, DARKGRAY);
    for (int i = 0; i < OBJECT_COUNT; i++) {
        Rectangle r = GridRect(i);
        if (bag[i] > 0) {
            DrawRectangleRec(r, LIGHTGRAY);
            DrawRectangleLinesEx(r, 1, BLACK);
            DrawText(TextFormat("%s (x%d)", objectTable[i].name, bag[i]), r.x + 15, r.y + 20, 18, BLACK);
        } else {
            DrawRectangleRec(r, GRAY);
            DrawRectangleLinesEx(r, 1, DARKGRAY);
            DrawText("Empty", r.x + 15, r.y + 20, 18, DARKGRAY);
        }
    }
    Rectangle back = GridRect(5);
    DrawRectangleRec(back, RED);
    DrawRectangleLinesEx(back, 1, WHITE);
    DrawText("BACK", back.x + 80, back.y + 20, 18, WHITE);
}

void DrawEscape(int selectedCharacter) {
    (void)selectedCharacter;
    DrawRectangle(250, 200, 300, 220, DARKGRAY);
    DrawRectangleLines(250, 200, 300, 220, WHITE);

    DrawRectangleRec(ESCAPE_RECT, LIGHTGRAY);
    DrawText("Escape", ESCAPE_RECT.x + 10, ESCAPE_RECT.y + 10, 18, BLACK);

    DrawRectangleRec(SPARE_RECT, LIGHTGRAY);
    DrawText("Spare", SPARE_RECT.x + 15, SPARE_RECT.y + 10, 18, BLACK);
}

void DrawClash(int selectedCharacter) {
    DrawRectangle(100, 380, 600, 200, BLACK);
    DrawRectangleLines(100, 380, 600, 200, RED);
    DrawText("!! ATTACK CLASH !!", 295, 400, 24, ORANGE);

    for (int i = 0; i < SEQUENCE_LENGTH; i++) {
        Color stepColor = WHITE;
        if (i < currentStep) stepColor = GREEN;
        else if (i == currentStep) stepColor = YELLOW;
        DrawText(KeyName(targetSequence[i]), 160 + (i * 100), 450, 22, stepColor);
    }
    float maxClashTime = ClashMaxTime(&party[selectedCharacter]);
    DrawRectangle(200, 520, (int)(400 * (timeRemaining / maxClashTime)), 15, RED);
    DrawRectangleLines(200, 520, 400, 15, WHITE);
}

void (*MenuDrawTable[MENU_COUNT])(int) = {
    [MENU_CHARACTERS]   = DrawCharacterButtons,
    [MENU_ACTIONS]      = DrawActionButtons,
    [MENU_SELECT_SKILL] = DrawSkill,
    [MENU_BAG_ITEMS]    = DrawItems,
    [MENU_ESCAPE_SPARE] = DrawEscape,
    [MENU_CLASH]        = DrawClash
};
