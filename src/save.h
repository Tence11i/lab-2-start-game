#ifndef SAVE_H
#define SAVE_H

#include "player.h"

#define SAVE_FILE "save.txt"

/* Сохранить текущего персонажа в save.txt.
   Возвращает 1 при успехе, 0 при ошибке. */
int savePlayer(struct Player* p);

/* Загрузить персонажа из save.txt в новую динамическую память.
   Возвращает указатель на игрока или NULL, если файла нет/повреждён. */
struct Player* loadPlayer(void);

#endif