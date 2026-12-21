#ifndef SAVE_H
#define SAVE_H

#include "player.h"

#define SAVE_FILE "save.txt"

int savePlayer(struct Player* p);
struct Player* loadPlayer(void);

/* Загрузить персонажа из произвольного файла (для аргумента командной строки) */
struct Player* loadPlayerFromFile(const char* filename);

#endif