#ifndef ENTITY_H
#define ENTITY_H

#include "player.h"

enum EntityType {
    ENT_BOX = 0,      /* B - коробка */
    ENT_PLATE = 1,    /* P - каменная плита */
    ENT_MONSTER = 2,  /* M - монстр */
    ENT_HEAL = 3,     /* + - аптечка/ягоды */
    ENT_CHEST = 4     /* C - сундук (может быть мимиком) */
};

struct Entity {
    enum EntityType type;
    int y, x;
    int hp;
    int max_hp;
    int attack;
    int defense;
    int drop_item_id;
    int alive;
    int heal_hp;
    int heal_stamina;
    int is_mimic;     /* 1, если сундук оказался мимиком */
};

#define ENT_HP_MULT      1.15
#define ENT_ATK_MULT     1.10
#define ENT_DEF_MULT     1.05
#define MIMIC_CHANCE     30   /* % шанс, что сундук — мимик */

struct Entity* createEntities(int count, int floor, int mapH, int mapW, int* outCount);
void destroyEntities(struct Entity** ents);
struct Entity* entityAt(struct Entity* ents, int count, int y, int x);
char entityChar(enum EntityType t);
int  entityBaseHp(enum EntityType t);
int  entityBaseAtk(enum EntityType t);
int  entityBaseDef(enum EntityType t);
int  entityBaseDrop(enum EntityType t);

#endif