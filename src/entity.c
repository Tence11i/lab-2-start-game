#include "entity.h"
#include "utils.h"
#include <math.h>

char entityChar(enum EntityType t)
{
    switch (t) {
    case ENT_BOX:     return 'B';
    case ENT_COLUMN:  return 'C';
    case ENT_MONSTER: return 'M';
    case ENT_HEAL:    return '+';
    default:          return '?';
    }
}

int entityBaseHp(enum EntityType t)
{
    switch (t) {
    case ENT_BOX:     return 10;
    case ENT_COLUMN:  return 25;
    case ENT_MONSTER: return 30;
    case ENT_HEAL:    return 1;
    default:          return 10;
    }
}

int entityBaseAtk(enum EntityType t)
{
    switch (t) {
    case ENT_BOX:     return 0;
    case ENT_COLUMN:  return 0;
    case ENT_MONSTER: return 5;
    default:          return 0;
    }
}

int entityBaseDef(enum EntityType t)
{
    switch (t) {
    case ENT_BOX:     return 0;
    case ENT_COLUMN:  return 3;
    case ENT_MONSTER: return 2;
    default:          return 0;
    }
}

int entityBaseDrop(enum EntityType t)
{
    switch (t) {
    case ENT_BOX:     return ITEM_TREE;
    case ENT_COLUMN:  return ITEM_STONE;
    case ENT_MONSTER: return ITEM_COIN;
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

        /* 40% коробки, 20% колонны, 25% монстры, 15% аптечки */
        int roll = rand_in_range(0, 99);
        if (roll < 40)      e->type = ENT_BOX;
        else if (roll < 60) e->type = ENT_COLUMN;
        else if (roll < 85) e->type = ENT_MONSTER;
        else                e->type = ENT_HEAL;

        double multHp = pow(ENT_HP_MULT, floor - 1);
        double multAtk = pow(ENT_ATK_MULT, floor - 1);
        double multDef = pow(ENT_DEF_MULT, floor - 1);

        e->max_hp = (int)(entityBaseHp(e->type) * multHp);
        if (e->max_hp < 1) e->max_hp = 1;
        e->hp = e->max_hp;

        e->attack = (int)(entityBaseAtk(e->type) * multAtk);
        e->defense = (int)(entityBaseDef(e->type) * multDef);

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