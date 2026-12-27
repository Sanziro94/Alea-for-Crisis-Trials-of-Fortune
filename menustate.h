#ifndef MENUSTATE_H
#define MENUSTATE_H

#include "ui.h"

typedef void (*MenuHandler)(Vector2 mousePos, int* menuState, int* selectedCharacter, char* battleLog, int maxLogLen);

void MenuCharacters(Vector2 mousePos, int* menuState, int* selectedCharacter, char* battleLog, int maxLogLen);
void MenuActions(Vector2 mousePos, int* menuState, int* selectedCharacter, char* battleLog, int maxLogLen);
void MenuSkills(Vector2 mousePos, int* menuState, int* selectedCharacter, char* battleLog, int maxLogLen);
void MenuItems(Vector2 mousePos, int* menuState, int* selectedCharacter, char* battleLog, int maxLogLen);
void MenuEscape(Vector2 mousePos, int* menuState, int* selectedCharacter, char* battleLog, int maxLogLen);

// MENU_CLASH non ha handler: è gestito direttamente da UpdateMenuLogic (voce NULL)
extern MenuHandler MenuStateTable[MENU_COUNT];

#endif
