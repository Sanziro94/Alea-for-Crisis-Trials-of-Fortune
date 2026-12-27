#include "menustate.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define CLICKED(rect) (CheckCollisionPointRec(mousePos, (rect)) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT))

void MenuCharacters(Vector2 mousePos, int* menuState, int* selectedCharacter, char* battleLog, int maxLogLen) {
    (void)battleLog; (void)maxLogLen;
    for (int i = 0; i < PARTY_SIZE; i++) {
        if (CLICKED(PartyRect(i)) && party[i].stats[STAT_HP] > 0 && !party[i].actionDone) {
            *selectedCharacter = i;
            *menuState = MENU_ACTIONS;
        }
    }
    if (CLICKED(EXIT_RECT)) *menuState = MENU_ESCAPE_SPARE;
}

void MenuActions(Vector2 mousePos, int* menuState, int* selectedCharacter, char* battleLog, int maxLogLen) {
    if (CLICKED(PartyRect(0))) *menuState = MENU_SELECT_SKILL;          // Fight
    if (CLICKED(PartyRect(1))) {                                        // Guard
        ActionGuard(&party[*selectedCharacter], battleLog, maxLogLen);
        party[*selectedCharacter].actionDone = true;
        gameState = ENEMY_TURN_STATE;
        *menuState = MENU_CHARACTERS;
    }
    if (CLICKED(PartyRect(2))) *menuState = MENU_BAG_ITEMS;             // Bag
    if (CLICKED(BACK_RECT)) *menuState = MENU_CHARACTERS;
}

void MenuSkills(Vector2 mousePos, int* menuState, int* selectedCharacter, char* battleLog, int maxLogLen) {
    Character* hero = &party[*selectedCharacter];

    for (int j = 0; j < SKILLS_PER_HERO; j++) {
        Skill* skill = &hero->skills[j];
        if (skill->cooldown > 0) continue;
        if (!CLICKED(GridRect(j))) continue;

        skill->cooldown = skill->cooldownMax;

        if (SkillIsHarmful(skill)) {
            if (SkillCanTriggerClash(skill) && rand() % 100 < 15) {
                hero->actionDone = true;
                *menuState = MENU_CLASH;
                return;
            }
            int priority = CheckPriority(hero, &enemy);
            if (priority == 1 || (priority == 2 && rand() % 2 == 0)) {
                snprintf(battleLog, maxLogLen, "[INTERCEPT] %s is faster and moves first!", enemy.name);
                EnemyTurn(&enemy, hero, battleLog, maxLogLen);
                if (hero->stats[STAT_HP] > 0) {
                    char playerLog[256];
                    ActionSkill(hero, &enemy, skill, playerLog, sizeof(playerLog));
                    strncat(battleLog, "\n", maxLogLen - strlen(battleLog) - 1);
                    strncat(battleLog, playerLog, maxLogLen - strlen(battleLog) - 1);
                } else {
                    strncat(battleLog, "\n...but the hero was knocked out before acting!", maxLogLen - strlen(battleLog) - 1);
                }
            } else {
                ActionSkill(hero, &enemy, skill, battleLog, maxLogLen);
            }
        } else {
            ActionSkill(hero, &enemy, skill, battleLog, maxLogLen);
        }
        hero->actionDone = true;
        gameState = ENEMY_TURN_STATE;
        *menuState = MENU_CHARACTERS;
        break;
    }
}

void MenuItems(Vector2 mousePos, int* menuState, int* selectedCharacter, char* battleLog, int maxLogLen) {
    for (int i = 0; i < OBJECT_COUNT; i++) {
        if (bag[i] > 0 && CLICKED(GridRect(i))) {
            ActionUseObject(i, &party[*selectedCharacter], &enemy, battleLog, maxLogLen);
            bag[i]--;
            party[*selectedCharacter].actionDone = true;
            gameState = ENEMY_TURN_STATE;
            *menuState = MENU_CHARACTERS;
            return;
        }
    }
    if (CLICKED(GridRect(5))) *menuState = MENU_ACTIONS;    // BACK
}

void MenuEscape(Vector2 mousePos, int* menuState, int* selectedCharacter, char* battleLog, int maxLogLen) {
    (void)selectedCharacter;
    int leaderIdx = 0;
    for (int i = 0; i < PARTY_SIZE; i++) {
        if (party[i].stats[STAT_HP] > 0) {
            leaderIdx = i;
            break;
        }
    }
    if (CLICKED(ESCAPE_RECT)) {
        if (ActionEscape(&party[leaderIdx], &enemy, battleLog, maxLogLen)) {
            outcome = OUTCOME_ESCAPED;
            gameState = ROUND_END_STATE;
        } else {
            EnemyTurnRandomTarget(battleLog, maxLogLen);
            *menuState = MENU_CHARACTERS;
        }
    }
    if (CLICKED(SPARE_RECT)) {
        if (ActionSpare(battleLog, maxLogLen)) {
            outcome = OUTCOME_MERCY;
            gameState = ROUND_END_STATE;
        } else {
            EnemyTurnRandomTarget(battleLog, maxLogLen);
            *menuState = MENU_CHARACTERS;
        }
    }
}

MenuHandler MenuStateTable[MENU_COUNT] = {
    [MENU_CHARACTERS]   = MenuCharacters,
    [MENU_ACTIONS]      = MenuActions,
    [MENU_SELECT_SKILL] = MenuSkills,
    [MENU_BAG_ITEMS]    = MenuItems,
    [MENU_ESCAPE_SPARE] = MenuEscape
};
