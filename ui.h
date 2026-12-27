#ifndef UI_H
#define UI_H

#include "raylib.h"
#include "gameplay.h"

typedef enum { PLAYER_TURN_STATE, ENEMY_TURN_STATE, ROUND_END_STATE } States;
typedef enum {
    MENU_CHARACTERS,
    MENU_ACTIONS,
    MENU_SELECT_SKILL,
    MENU_BAG_ITEMS,
    MENU_ESCAPE_SPARE,
    MENU_CLASH,
    MENU_COUNT
} MenuState;

// ---- Layout: le posizioni si calcolano, non si memorizzano ----------------
// Riga in basso: i 4 eroi e i bottoni Fight / Guard / Bag usano gli stessi rettangoli
static inline Rectangle PartyRect(int i) { return (Rectangle){ 16.0f + i * 196, 510, 180, 80 }; }
// Griglia 3x2 per skill, oggetti e per il tasto BACK dell'inventario (indice 5)
static inline Rectangle GridRect(int i)  { return (Rectangle){ 40.0f + (i % 3) * 240, 420.0f + (i / 3) * 80, 220, 60 }; }

#define BACK_RECT    ((Rectangle){ 604, 510, 180, 80 })
#define EXIT_RECT    ((Rectangle){ 745, 15, 40, 40 })
#define ESCAPE_RECT  ((Rectangle){ 350, 240, 100, 40 })
#define SPARE_RECT   ((Rectangle){ 350, 310, 100, 40 })

extern States gameState;

// UI and menu management functions
void InitGameData(void);
void UpdateMenuLogic(Vector2 mousePos, int* menuState, int* selectedCharacter, char* battleLog, int maxLogLen);
void DrawMenuUI(int menuState, int selectedCharacter, const char* battleLog);
void PlayerTurnLogic(Vector2 mousePos, int* menuState, int* selectedCharacter, char* battleLog, int maxLogLen);

#endif
