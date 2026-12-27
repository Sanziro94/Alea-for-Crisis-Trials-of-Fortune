#include "gameplay.h"
#include "raylib.h"
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

const Objects objectTable[OBJECT_COUNT] = {
    {"Life Orb", HEAL, 20},
    {"Poison Jar", DAMAGE, 15},
    {"Spinach", BUFF_ATTACK, 5},
    {"Armor", BUFF_DEFENSE, 5},
    {"Speed Boost", BUFF_SPEED, 3}
};

Character party[PARTY_SIZE];
Character enemy;
int bag[OBJECT_COUNT] = {2, 1, 1, 1, 1};
Outcome outcome = OUTCOME_ONGOING;

// ---- Dati iniziali -------------------------------------------------------
static const char* const SKILL_NAMES[PARTY_SIZE][SKILLS_PER_HERO] = {
    {"Normal Skill M1", "Normal Skill M2", "Normal Skill M3", "Piercing Skill M4", "Vampirism Skill M5", "Buff Skill M6"},
    {"Normal Skill E1", "Normal Skill E2", "Normal Skill E3", "Piercing Skill E4", "Vampirism Skill E5", "Buff Skill E6"},
    {"Normal Skill A1", "Normal Skill A2", "Normal Skill A3", "Piercing Skill A4", "Vampirism Skill A5", "Buff Skill A6"},
    {"Normal Skill C1", "Normal Skill C2", "Normal Skill C3", "Piercing Skill C4", "Vampirism Skill C5", "Buff Skill C6"}
};

static const struct {
    const char* name;
    int hp, atk, def, spd;
    StatIndex buffStat;     // stat potenziata dalla skill dello slot 6
    int buffValue;
} HEROES[PARTY_SIZE] = {
    {"Mercenary", 100, 12,  8,  5, STAT_ATK, 5},
    {"Elf",        80, 10,  5, 12, STAT_HP,  5},
    {"Assassin",   75, 15,  4, 15, STAT_SPD, 2},
    {"Cyborg",    120, 14, 10,  4, STAT_DEF, 1}
};

// Tipo, valore e ricarica di ogni slot (uguali per tutti gli eroi)
static const struct { SkillType type; int value; int cooldownMax; } SLOT[SKILLS_PER_HERO] = {
    {SKILL_NORMAL_DAMAGE,  8, 0},
    {SKILL_NORMAL_DAMAGE,  9, 0},
    {SKILL_NORMAL_DAMAGE, 10, 0},
    {SKILL_PIERCING,       5, 4},
    {SKILL_VAMPIRISM,      5, 4},
    {SKILL_BUFF,           0, 4}      // il valore reale arriva da HEROES[].buffValue
};

static Character MakeCharacter(const char* name, int hp, int atk, int def, int spd) {
    Character c = { 0 };
    c.name = name;
    c.stats[STAT_HP] = hp;
    c.stats[STAT_ATK] = atk;
    c.stats[STAT_DEF] = def;
    c.stats[STAT_SPD] = spd;
    c.maxHealth = hp;           // un solo valore, impossibile che divergano
    return c;
}

void InitGameplayData(void) {
    for (int i = 0; i < PARTY_SIZE; i++) {
        party[i] = MakeCharacter(HEROES[i].name, HEROES[i].hp, HEROES[i].atk, HEROES[i].def, HEROES[i].spd);
        for (int j = 0; j < SKILLS_PER_HERO; j++) {
            party[i].skills[j] = (Skill){ SKILL_NAMES[i][j], SLOT[j].type, SLOT[j].value, STAT_HP, SLOT[j].cooldownMax, 0 };
        }
        party[i].skills[SKILLS_PER_HERO - 1].value = HEROES[i].buffValue;
        party[i].skills[SKILLS_PER_HERO - 1].affected_stat = HEROES[i].buffStat;
    }
    enemy = MakeCharacter("Boss Goblin", 500, 24, 12, 8);
    for (int i = 0; i < OBJECT_COUNT; i++) bag[i] = (i == 0) ? 2 : 1;
    outcome = OUTCOME_ONGOING;
}

// ---- Regole di combattimento ---------------------------------------------
int RollDice(int type) {
    int diceSides[] = {6, 12, 2, 100};
    int sides = (type >= 0 && type < 4) ? diceSides[type] : 6;
    return rand() % sides + 1;
}

int CheckPriority(Character* ally, Character* foe) {
    if (ally->stats[STAT_SPD] > foe->stats[STAT_SPD]) return 0;
    if (ally->stats[STAT_SPD] < foe->stats[STAT_SPD]) return 1;
    return 2;
}

int ApplyDamage(Character* target, int dmg) {
    if (dmg < 1) dmg = 1;
    target->stats[STAT_HP] -= dmg;
    if (target->stats[STAT_HP] < 0) target->stats[STAT_HP] = 0;
    return dmg;
}

void ActionAttackPhysical(Character* attacker, Character* target, char* outMessage, int maxMsgLen) {
    int damage = attacker->stats[STAT_ATK] - target->stats[STAT_DEF];
    if (target->guarding) {
        damage -= GUARD_REDUCTION;
        target->guarding = false;
    }
    damage = ApplyDamage(target, damage);
    snprintf(outMessage, maxMsgLen, "%s attacks %s, dealing %d damage!", attacker->name, target->name, damage);
}

void ActionSkill(Character* attacker, Character* target, Skill* skill, char* outMessage, int maxMsgLen) {
    int dice = RollDice(0);
    int final_damage = 0;

    switch (skill->type) {
        case SKILL_NORMAL_DAMAGE:
            final_damage = (attacker->stats[STAT_ATK] + skill->value + dice) - target->stats[STAT_DEF];
            if (target->guarding) { final_damage -= GUARD_REDUCTION; target->guarding = false; }
            final_damage = ApplyDamage(target, final_damage);
            snprintf(outMessage, maxMsgLen, "%s uses %s! Dice: %d. Deals %d damage!", attacker->name, skill->name, dice, final_damage);
            break;

        case SKILL_PIERCING:
            final_damage = (attacker->stats[STAT_ATK] + skill->value + dice);
            final_damage = ApplyDamage(target, final_damage);
            snprintf(outMessage, maxMsgLen, "%s uses %s (Piercing)! Ignores defense and deals %d damage!", attacker->name, skill->name, final_damage);
            break;

        case SKILL_VAMPIRISM:
            final_damage = (attacker->stats[STAT_ATK] + skill->value + dice) - target->stats[STAT_DEF];
            final_damage = ApplyDamage(target, final_damage);
            attacker->stats[STAT_HP] += final_damage / 2;
            if (attacker->stats[STAT_HP] > attacker->maxHealth) attacker->stats[STAT_HP] = attacker->maxHealth;
            snprintf(outMessage, maxMsgLen, "%s uses %s! Deals %d damage and heals for %d HP!", attacker->name, skill->name, final_damage, final_damage / 2);
            break;

        case SKILL_BUFF: {
            static const char* const statNames[] = {"HP", "Attack", "Defense", "Speed"};
            attacker->stats[skill->affected_stat] += skill->value;
            snprintf(outMessage, maxMsgLen, "%s uses %s! Raises %s by %d!", attacker->name, skill->name, statNames[skill->affected_stat], skill->value);
            break;
        }
    }
}

void ActionUseObject(int itemIndex, Character* attacker, Character* target, char* outMessage, int maxMsgLen)
{
    if (itemIndex < 0 || itemIndex >= OBJECT_COUNT) return;
    Objects obj = objectTable[itemIndex];
    switch (obj.type)
    {
        case HEAL:
            attacker->stats[STAT_HP] += obj.value;
            if (attacker->stats[STAT_HP] > attacker->maxHealth) attacker->stats[STAT_HP] = attacker->maxHealth;
            snprintf(outMessage, maxMsgLen, "%s uses %s and recovers %d HP!", attacker->name, obj.name, obj.value);
            break;
        case DAMAGE:
            target->poisonTurns = 3;
            target->poisonDamage = obj.value;
            snprintf(outMessage, maxMsgLen, "%s throws %s and poison %s for %d turns!", attacker->name, obj.name, target->name, target->poisonTurns);
            break;
        case BUFF_ATTACK:
            attacker->stats[STAT_ATK] += obj.value;
            snprintf(outMessage, maxMsgLen, "%s uses %s! Attack increased!", attacker->name, obj.name);
            break;
        case BUFF_DEFENSE:
            attacker->stats[STAT_DEF] += obj.value;
            snprintf(outMessage, maxMsgLen, "%s uses %s! Defense increased!", attacker->name, obj.name);
            break;
        case BUFF_SPEED:
            attacker->stats[STAT_SPD] += obj.value;
            snprintf(outMessage, maxMsgLen, "%s uses %s! Speed increased!", attacker->name, obj.name);
            break;
    }
}

void ActionGuard(Character* character, char* outMessage, int maxMsgLen)
{
    character->guarding = true;
    snprintf(outMessage, maxMsgLen, "%s takes a defensive stance!", character->name);
}

bool ActionEscape(Character* ally, Character* foe, char* outMessage, int maxMsgLen)
{
    int escape_chance = RollDice(3);
    if (ally->stats[STAT_SPD] >= foe->stats[STAT_SPD] && escape_chance > 30) return true;
    else if (escape_chance > 70) return true;
    snprintf(outMessage, maxMsgLen, "Escape failed! The enemy blocks your path!");
    return false;
}

bool ActionSpare(char* outMessage, int maxMsgLen)
{
    int dice = RollDice(0);
    if (dice >= 5) return true;
    snprintf(outMessage, maxMsgLen, "The enemy rejects your mercy!");
    return false;
}

// ---- Clash (QTE) ---------------------------------------------------------
int currentStep = 0;
float timeRemaining = 3.0f;
bool clashInitialized = false;
int targetSequence[SEQUENCE_LENGTH] = { 0 };

// Tempo massimo del Clash: una sola formula, usata da logica e UI
float ClashMaxTime(const Character* hero) {
    return 2.5f + (hero->stats[STAT_SPD] * 0.1f);
}

// Il nome del tasto si ricava dal tasto: niente array paralleli da tenere allineati
const char* KeyName(int key) {
    switch (key) {
        case KEY_UP:    return "UP";
        case KEY_DOWN:  return "DOWN";
        case KEY_LEFT:  return "LEFT";
        case KEY_RIGHT: return "RIGHT";
        case KEY_SPACE: return "SPACE";
        default:        return "";
    }
}

static void GenerateClashSequence(void) {
    int keys[4] = { KEY_UP, KEY_DOWN, KEY_LEFT, KEY_RIGHT };
    for (int i = 0; i < SEQUENCE_LENGTH - 1; i++)
        targetSequence[i] = keys[rand() % 4];
    targetSequence[SEQUENCE_LENGTH - 1] = KEY_SPACE;
}

bool ActionClash(Character* attacker, Character* target, char* outMessage, int maxMsgLen)
{
    if (!clashInitialized) {
        currentStep = 0;
        timeRemaining = ClashMaxTime(attacker);
        GenerateClashSequence();
        clashInitialized = true;
        snprintf(outMessage, maxMsgLen, "CLASH! Press the key sequence quickly!");
        return false;
    }

    timeRemaining -= GetFrameTime();
    if (timeRemaining <= 0.0f) {
        snprintf(outMessage, maxMsgLen, "Time is up! %s wins the clash!", target->name);
        ApplyDamage(attacker, (target->stats[STAT_ATK] * 2) - attacker->stats[STAT_DEF]);
        clashInitialized = false;
        return true;
    }

    int expectedKey = targetSequence[currentStep];

    if (IsKeyPressed(expectedKey)) {
        currentStep++;
        if (currentStep >= SEQUENCE_LENGTH) {
            snprintf(outMessage, maxMsgLen, "%s wins the clash with a devastating blow!", attacker->name);
            ApplyDamage(target, (attacker->stats[STAT_ATK] * 2) - target->stats[STAT_DEF]);
            clashInitialized = false;
            return true;
        }
    }
    else {
        int pressedKey = GetKeyPressed();
        if (pressedKey != 0 && pressedKey != expectedKey)
            timeRemaining -= 0.4f;
    }
    return false;
}

// ---- IA del nemico -------------------------------------------------------
void EnemyTurn(Character* attacker, Character* target, char* outMessage, int maxMsgLen) {
    if (attacker->stats[STAT_HP] <= 0) return;

    int decision = rand() % 100;
    char enemyAction[128] = "";

    if (attacker->stats[STAT_HP] < (attacker->maxHealth * 0.35f) && decision < 50)
        ActionGuard(attacker, enemyAction, sizeof(enemyAction));
    else if (decision > 75) {
        int dmg = (attacker->stats[STAT_ATK] * 1.5f) - target->stats[STAT_DEF];
        ApplyDamage(target, dmg);
        snprintf(enemyAction, sizeof(enemyAction), "%s unleashes a devastating heavy attack!", attacker->name);
    }
    else
        ActionAttackPhysical(attacker, target, enemyAction, sizeof(enemyAction));

    char tempLog[256];
    snprintf(tempLog, sizeof(tempLog), "%s", outMessage);
    snprintf(outMessage, maxMsgLen, "%s\n[ENEMY TURN]: %s", tempLog, enemyAction);
}

// Il nemico attacca un eroe vivo a caso
void EnemyTurnRandomTarget(char* battleLog, int maxLogLen) {
    int aliveHeroes[PARTY_SIZE];
    int aliveCount = 0;
    for (int i = 0; i < PARTY_SIZE; i++) {
        if (party[i].stats[STAT_HP] > 0)
            aliveHeroes[aliveCount++] = i;
    }
    if (aliveCount > 0) {
        int targetIdx = aliveHeroes[rand() % aliveCount];
        EnemyTurn(&enemy, &party[targetIdx], battleLog, maxLogLen);
    }
}