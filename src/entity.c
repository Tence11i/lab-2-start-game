#include "entity.h"
#include "utils.h"
#include <math.h>

char entityChar(enum EntityType t)
{
    switch (t) {
    case ENT_BOX:     return 'B';
    case ENT_PLATE:   return 'P';
    case ENT_MONSTER: return 'M';
    case ENT_HEAL:    return '+';
    case ENT_CHEST:   return 'C';
    default:          return '?';
    }
}

int entityBaseHp(enum EntityType t)
{
    switch (t) {
    case ENT_BOX:     return 10;
    case ENT_PLATE:   return 25;
    case ENT_MONSTER: return 30;
    case ENT_HEAL:    return 1;
    case ENT_CHEST:   return 1;   /* сундук не ломается, если не мимик */
    default:          return 10;
    }
}

int entityBaseAtk(enum EntityType t)
{
    switch (t) {
    case ENT_BOX:     return 0;
    case ENT_PLATE:   return 0;
    case ENT_MONSTER: return 5;
    case ENT_CHEST:   return 5;   /* как у монстра, если станет мимиком */
    default:          return 0;
    }
}

int entityBaseDef(enum EntityType t)
{
    switch (t) {
    case ENT_BOX:     return 0;
    case ENT_PLATE:   return 3;
    case ENT_MONSTER: return 2;
    case ENT_CHEST:   return 2;
    default:          return 0;
    }
}

int entityBaseDrop(enum EntityType t)
{
    switch (t) {
    case ENT_BOX:     return ITEM_TREE;
    case ENT_PLATE:   return ITEM_STONE;
    case ENT_MONSTER: return ITEM_COIN;
    case ENT_CHEST:   return ITEM_DIAMOND;  /* редкий предмет из сундука */
    default:          return ITEM_NONE;
    }
}

struct Entity* createEntities(int count, int floor, int mapH, int mapW, int* outCount)
{
    if (count < 1) count = 1;

    struct Entity* ents = (struct Entity*)malloc((size_t)count * sizeof(struct Entity));
    if (ents == NULL) {
        *outCount = 0;
        return NULL;
    }

    int created = 0;
    int attempts = 0;
    int maxAttempts = count * 200 + 100;

    while (created < count && attempts < maxAttempts) {
        attempts++;

        int y = rand_in_range(1, mapH - 2);
        int x = rand_in_range(1, mapW - 2);

        int occupied = 0;
        for (int i = 0; i < created; i++) {
            if (ents[i].y == y && ents[i].x == x) { occupied = 1; break; }
        }
        if (occupied) continue;

        struct Entity* e = &ents[created];
        e->y = y;
        e->x = x;
        e->alive = 1;
        e->heal_hp = 0;
        e->heal_stamina = 0; 
        e->is_mimic = 0;

        /* 35% коробки, 15% плиты, 25% монстры, 12% аптечки, 13% сундуки */
        int roll = rand_in_range(0, 99);
        if (roll < 35)      e->type = ENT_BOX;
        else if (roll < 50) e->type = ENT_PLATE;
        else if (roll < 75) e->type = ENT_MONSTER;
        else if (roll < 87) e->type = ENT_HEAL;
        else                e->type = ENT_CHEST;

        /* Для мимика считаем этаж «глубже» на 3 */
        int effFloor = floor;
        enum EntityType baseType = e->type;

        if (e->type == ENT_CHEST) {
            if (rand_in_range(1, 100) <= MIMIC_CHANCE) {
                e->is_mimic = 1;
                effFloor = floor + 3;
                baseType = ENT_MONSTER;   /* HP/ATK/DEF как у монстра */
            }
        }

        double multHp = pow(ENT_HP_MULT, effFloor - 1);
        double multAtk = pow(ENT_ATK_MULT, effFloor - 1);
        double multDef = pow(ENT_DEF_MULT, effFloor - 1);

        e->max_hp = (int)(entityBaseHp(baseType) * multHp);
        if (e->max_hp < 1) e->max_hp = 1;
        e->hp = e->max_hp;

        e->attack = (int)(entityBaseAtk(baseType) * multAtk);
        e->defense = (int)(entityBaseDef(baseType) * multDef);

        e->drop_item_id = entityBaseDrop(e->type);

        if (e->type == ENT_HEAL) {
            e->heal_hp = rand_in_range(10, 25);
            e->heal_stamina = rand_in_range(5, 15);
        }

        created++;
    }

    *outCount = created;
    return ents;
}

void destroyEntities(struct Entity** ents)
{
    if (ents == NULL || *ents == NULL) return;
    free(*ents);
    *ents = NULL;
}

struct Entity* entityAt(struct Entity* ents, int count, int y, int x)
{
    if (ents == NULL) return NULL;
    for (int i = 0; i < count; i++) {
        if (ents[i].alive && ents[i].y == y && ents[i].x == x)
            return &ents[i];
    }
    return NULL;
}