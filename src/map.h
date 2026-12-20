#ifndef MAP_H
#define MAP_H

#include "player.h"

#define GOLD_PER_FLOOR 10   /* Базовый множитель награды за этаж */

struct Map {
    char** cells;   /* Двумерный динамический массив */
    int width;
    int height;
    int floor;      /* Счётчик пройденных этажей/локаций */
};

/* Перечисление типов клеток */
enum CellType {
    CELL_EMPTY = '.',
    CELL_WALL = '#',
    CELL_COLUMN = 'C',
    CELL_INNER_WALL = 'W',
    CELL_PLAYER = '@',
    CELL_UP = 'U',
    CELL_DOWN = 'D',
    CELL_RUNE = '^'
};

/* Управление картой */
char** allocMemory(int height, int width);
void   freeMem(char** mem, int height);
struct Map* createMap(int h, int w, int floor);
void   destroyMap(struct Map* m);
void   printMap(struct Map* m);
void   findFreeCell(struct Map* m, int* outY, int* outX);
int    isSurrounded(struct Map* m, int y, int x);

/* Приключение */
void startAdventure(struct Player* p, int* day, int* hour);

#endif /* MAP_H */