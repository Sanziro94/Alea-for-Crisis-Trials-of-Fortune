#ifndef GAMEPLAY_H
#define GAMEPLAY_H

#include <stdbool.h>
#include "raylib.h"

#define SEQUENCE_LENGTH   5
#define PARTY_SIZE        4
#define SKILLS_PER_HERO   6
#define OBJECT_COUNT      5
#define GUARD_REDUCTION   5      // danno assorbito da chi è in guardia

// Shared definitions
typedef enum { STAT_HP, STAT_ATK, STAT_DEF, STAT_SPD } StatIndex;
typedef enum { HEAL, DAMAGE, BUFF_ATTACK, BUFF_DEFENSE, BUFF_SPEED } ObjectType;
typedef enum { SKILL_NORMAL_DAMAGE, SKILL_PIERCING, SKILL_VAMPIRISM, SKILL_BUFF } SkillType;
typedef enum { OUTCOME_ONGOING, OUTCOME_ESCAPED, OUTCOME_MERCY, OUTCOME_VICTORY, OUTCOME_DEFEAT } Outcome;

typedef struct {
    const char* name;
    ObjectType type;
    int value;
} Objects;

typedef struct {
    const char* name;
    SkillType type;
    int value;
    StatIndex affected_stat;    // usato solo da SKILL_BUFF
    int cooldownMax;            // turni di ricarica dopo l'uso (0 = nessuno)
    int cooldown;               // turni residui
} Skill;

typedef struct {
    const char* name;
    int stats[4];               // HP, ATK, DEF, SPD (vedi StatIndex)
    int maxHealth;
    bool guarding;
    bool actionDone;
    int poisonTurns;            // > 0 = avvelenato
    int poisonDamage;
    Skill skills[SKILLS_PER_HERO];
} Character;

// Derivati dal tipo: non servono campi dedicati
static inline bool SkillIsHarmful(const Skill* s)       { return s->type != SKILL_BUFF; }
static inline bool SkillCanTriggerClash(const Skill* s) { return s->type == SKILL_NORMAL_DAMAGE; }

// Gameplay function declarations
void InitGameplayData(void);
int RollDice(int type);
int CheckPriority(Character* ally, Character* foe);
int ApplyDamage(Character* target, int dmg);
void ActionAttackPhysical(Character* attacker, Character* target, char* outMessage, int maxMsgLen);
void ActionSkill(Character* attacker, Character* target, Skill* skill, char* outMessage, int maxMsgLen);
void ActionUseObject(int itemIndex, Character* attacker, Character* target, char* outMessage, int maxMsgLen);
void ActionGuard(Character* character, char* outMessage, int maxMsgLen);
bool ActionEscape(Character* ally, Character* foe, char* outMessage, int maxMsgLen);
bool ActionSpare(char* outMessage, int maxMsgLen);

// Functions for dynamic gameplay and Clash
bool ActionClash(Character* attacker, Character* target, char* outMessage, int maxMsgLen);
void EnemyTurn(Character* attacker, Character* target, char* outMessage, int maxMsgLen);
void EnemyTurnRandomTarget(char* battleLog, int maxLogLen);
float ClashMaxTime(const Character* hero);
const char* KeyName(int key);

// Dati di gioco (unica fonte di verità)
extern const Objects objectTable[OBJECT_COUNT];
extern Character party[PARTY_SIZE];
extern Character enemy;
extern int bag[OBJECT_COUNT];       // quantità, stesso indice di objectTable
extern Outcome outcome;

// Global Clash state shared with the UI
extern int currentStep;
extern float timeRemaining;
extern bool clashInitialized;
extern int targetSequence[SEQUENCE_LENGTH];

#endif
