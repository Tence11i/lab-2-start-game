#ifndef MAP_H
#define MAP_H

#include "player.h"
#include "entity.h"

#define GOLD_PER_FLOOR 10

enum WeatherType {
    WEATHER_CLEAR = 0,
    WEATHER_RAIN = 1,
    WEATHER_FOG = 2,
    WEATHER_HURRICANE = 3
};

struct Weather {
    enum WeatherType type;
    int temperature;
    int wind_strength;
};

struct Map {
    char** cells;
    int width;
    int height;
    int floor;
};

enum CellType {
    CELL_EMPTY = '.',
    CELL_WALL = '#',
    CELL_PLAYER = '@',
    CELL_UP = 'U',
    CELL_DOWN = 'D',
    CELL_RUNE = '^'
};

char** allocMemory(int height, int width);
void   freeMem(char** mem, int height);
struct Map* createMap(int h, int w, int floor);
void   destroyMap(struct Map* m);
void   printMap(struct Map* m);
void   findFreeCell(struct Map* m, int* outY, int* outX);
int    isSurrounded(struct Map* m, int y, int x);

void initWeather(struct Weather* w);
void changeWeather(struct Weather* w);
const char* weatherName(enum WeatherType t);
void printWeather(const struct Weather* w);

void startAdventure(struct Player* p, int* day, int* hour, struct Weather* w);

#endif