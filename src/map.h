#ifndef MAP_H
#define MAP_H



// Функции работы с картой и Башней
char** allocMemory(int height, int width);
void free_mem(char** mem, int height);
void printMap(char** map, int h, int w);
void findFreeCell(char** map, int h, int w, int* outY, int* outX);
int isSurrounded(char** map, int y, int x);
void startAdventure(void);

#endif // MAP_H