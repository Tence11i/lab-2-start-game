#ifndef PLAYER_H
#define PLAYER_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NAME_LEN 32
#define INV_SLOTS    10
#define MAX_ITEMS    10

enum ItemId {
    ITEM_NONE = 0,
    ITEM_TREE = 1,
    ITEM_STONE = 2,
    ITEM_SEEDS = 3,
    ITEM_IRON = 4,
    ITEM_GOLD = 5,
    ITEM_DIAMOND = 6,
    ITEM_COIN = 7,
    ITEM_TORCH = 8,
    ITEM_SCYTHE = 9
};

/* Статистика фермера */
struct Stats {
    int total_steps;
    int resources_collected;
    int monsters_defeated;
    int max_floor;
    int max_damage_dealt;
    int max_damage_taken;
    double min_floor_time;
    double total_time;

    time_t created_at;   /* момент создания персонажа */
    time_t session_start;     /* начало текущей сессии */
};

struct Player {
    char name[MAX_NAME_LEN];
    int hp;
    int max_hp;
    int stamina;
    int max_stamina;
    int gold;
    int x, y;
    int attack;
    int defense;
    int inventory[INV_SLOTS];
    int godmode;

    /* Время */
    int current_day;
    int current_hour;

    /* Статистика */
    struct Stats stats;
};

extern char item_names[MAX_ITEMS][MAX_NAME_LEN];

struct Player* createPlayer(void);
struct Player* createPlayerNamed(const char* name);
void destroyPlayer(struct Player** p);

void showPlayerCard(struct Player* p, int day, int hour);
void show_inventory(struct Player* p);
void put_item(struct Player* p);
void throw_item(struct Player* p);
void fav_item(struct Player* p);
void search_item(struct Player* p);
void write_diary(struct Player* p, int day, int hour);
void restPlayer(struct Player* p);

void fillDefaultNames(char names[MAX_ITEMS][MAX_NAME_LEN]);
int  loadItemNames(char names[MAX_ITEMS][MAX_NAME_LEN], const char* filename);
void items_id(void);

/* Время */
void showTime(struct Player* p);
void waitTime(struct Player* p);
void sleepPlayer(struct Player* p);

/* Статистика */
void initStats(struct Stats* s);
void showStats(struct Player* p);

#endif