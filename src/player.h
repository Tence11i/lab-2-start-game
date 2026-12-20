#ifndef PLAYER_H
#define PLAYER_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LEN 32
#define INV_SLOTS    10
#define MAX_ITEMS    10

// Идентификаторы предметов (используются как индексы в item_names/inventory)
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

struct Player {
    char name[MAX_NAME_LEN];
    int hp;
    int max_hp;
    int stamina;
    int max_stamina;
    int gold;
    int x, y;                    // Координаты на карте приключения
    int inventory[INV_SLOTS];    // ID предметов в слотах
};

// Каталог названий предметов (заполняется из items.txt или по умолчанию)
extern char item_names[MAX_ITEMS][MAX_NAME_LEN];

// Жизненный цикл
struct Player* createPlayer(void);
void destroyPlayer(struct Player** p);

// Карточка и инвентарь
void showPlayerCard(struct Player* p, int day, int hour);
void show_inventory(struct Player* p);
void put_item(struct Player* p);
void throw_item(struct Player* p);
void fav_item(struct Player* p);
void search_item(struct Player* p);
void write_diary(struct Player* p, int day, int hour);

// Отдых
void restPlayer(struct Player* p);

// Загрузка названий предметов
void fillDefaultNames(char names[MAX_ITEMS][MAX_NAME_LEN]);
int  loadItemNames(char names[MAX_ITEMS][MAX_NAME_LEN], const char* filename);
void items_id(void);

#endif