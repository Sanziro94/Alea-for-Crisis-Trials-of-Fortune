#include "ui.h"
#include "menustate.h"
#include "menudraw.h"
#include <stdio.h>

States gameState = PLAYER_TURN_STATE;

void InitGameData(void) {
    InitGameplayData();
}

// ---- Utilità derivate dallo stato (niente flag globali duplicati) ---------
static bool AllHeroesActed(void) {
    for (int i = 0; i < PARTY_SIZE; i++)
        if (party[i].stats[STAT_HP] > 0 && !party[i].actionDone) return false;
    return true;
}

static bool AllHeroesDead(void) {
    for (int i = 0; i < PARTY_SIZE; i++)
        if (party[i].stats[STAT_HP] > 0) return false;
    return true;
}

// ---- Logica dei tre stati di gioco ---------------------------------------
void PlayerTurnLogic(Vector2 mousePos, int* menuState, int* selectedCharacter, char* battleLog, int maxLogLen) {
    if (*menuState >= MENU_CHARACTERS && *menuState < MENU_COUNT && MenuStateTable[*menuState])
        MenuStateTable[*menuState](mousePos, menuState, selectedCharacter, battleLog, maxLogLen);
}

static void EnemyTurnLogic(Vector2 mousePos, int* menuState, int* selectedCharacter, char* battleLog, int maxLogLen) {
    (void)mousePos; (void)menuState; (void)selectedCharacter;
    if (AllHeroesActed()) {
        EnemyTurnRandomTarget(battleLog, maxLogLen);
        gameState = ROUND_END_STATE;
    } else {
        gameState = PLAYER_TURN_STATE;
    }
}

static void EndTurnLogic(Vector2 mousePos, int* menuState, int* selectedCharacter, char* battleLog, int maxLogLen) {
    (void)mousePos; (void)menuState; (void)selectedCharacter; (void)battleLog; (void)maxLogLen;

    if (outcome == OUTCOME_ONGOING) {
        if (enemy.poisonTurns > 0) {
            ApplyDamage(&enemy, enemy.poisonDamage);
            enemy.poisonTurns--;
        }
        if (enemy.stats[STAT_HP] <= 0) outcome = OUTCOME_VICTORY;
        if (AllHeroesDead())           outcome = OUTCOME_DEFEAT;
    }
    // Battaglia finita: si resta in ROUND_END_STATE e si disegna la schermata finale
    if (outcome != OUTCOME_ONGOING) return;

    for (int i = 0; i < PARTY_SIZE; i++)
        for (int j = 0; j < SKILLS_PER_HERO; j++)
            if (party[i].skills[j].cooldown > 0) party[i].skills[j].cooldown--;

    if (AllHeroesActed()) {
        for (int i = 0; i < PARTY_SIZE; i++) party[i].actionDone = false;
    }
    gameState = PLAYER_TURN_STATE;
}

static void (*GameStateTable[])(Vector2, int*, int*, char*, int) = {
    PlayerTurnLogic,
    EnemyTurnLogic,
    EndTurnLogic
};

void UpdateMenuLogic(Vector2 mousePos, int* menuState, int* selectedCharacter, char* battleLog, int maxLogLen) {
    if (outcome != OUTCOME_ONGOING) return;     // battaglia conclusa: nessun aggiornamento

    // Isolated Clash state handling
    if (*menuState == MENU_CLASH) {
        bool clashFinished = ActionClash(&party[*selectedCharacter], &enemy, battleLog, maxLogLen);
        if (clashFinished) {
            gameState = ENEMY_TURN_STATE;
            *menuState = MENU_CHARACTERS;
        }
        return;
    }
    GameStateTable[gameState](mousePos, menuState, selectedCharacter, battleLog, maxLogLen);
}

// ---- Disegno -------------------------------------------------------------
static void DrawPlayerTurn(int menuState, int selectedCharacter) {
    if (menuState >= MENU_CHARACTERS && menuState < MENU_COUNT)
        MenuDrawTable[menuState](selectedCharacter);
}

static void DrawEnemyTurn(int menuState, int selectedCharacter) {
    (void)menuState;
    DrawCharacterButtons(selectedCharacter);
}

static void DrawTurnEnd(int menuState, int selectedCharacter) {
    (void)menuState;
    DrawCharacterButtons(selectedCharacter);
    if (outcome == OUTCOME_ONGOING) return;

    DrawRectangle(0, 0, 800, 600, BLACK);
    switch (outcome) {
        case OUTCOME_ESCAPED: DrawText("ESCAPED!",      270, 250, 32, SKYBLUE); break;
        case OUTCOME_MERCY:   DrawText("MERCY GIVEN!",  270, 250, 32, SKYBLUE); break;
        case OUTCOME_VICTORY: DrawText("VICTORY!",      270, 250, 32, GOLD);    break;
        case OUTCOME_DEFEAT:  DrawText("DEFEAT...",     270, 250, 32, RED);     break;
        default: break;
    }
}

static void (*GameDrawTable[])(int, int) = {
    DrawPlayerTurn,
    DrawEnemyTurn,
    DrawTurnEnd
};

void DrawMenuUI(int menuState, int selectedCharacter, const char* battleLog) {
    // Enemy info, always visible on screen
    DrawText(enemy.name, 50, 50, 22, RED);
    DrawText(TextFormat("HP: %d/%d", enemy.stats[STAT_HP], enemy.maxHealth), 50, 80, 20, LIGHTGRAY);

    // Battle log box
    DrawRectangle(50, 150, 700, 100, DARKGRAY);
    DrawRectangleLines(50, 150, 700, 100, WHITE);
    DrawText(battleLog, 65, 165, 16, WHITE);

    // Hero info
    for (int i = 0; i < PARTY_SIZE; i++)
        DrawText(TextFormat("%s HP: %d", party[i].name, party[i].stats[STAT_HP]), 50 + i * 180, 300, 18, GREEN);

    GameDrawTable[gameState](menuState, selectedCharacter);
}
