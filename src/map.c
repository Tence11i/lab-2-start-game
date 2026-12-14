#include "map.h"
#include "utils.h"
#include "player.h"
#include <time.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>


/* =========== Карта =========== */

// Выделение памяти для двумерного массива
char** allocMemory(int height, int width)
{
	char** mem = (char**)malloc((size_t)height * sizeof(char*)); // Типо память, а типо мем))
	if (mem == NULL) return NULL;

	for (int i = 0; i < height; i++)
	{
		// Для каждой строки выделяются столбцы
		mem[i] = (char*)malloc((size_t)width * sizeof(char));
		if (mem[i] == NULL)
		{
			for (int j = 0; j < i; j++) free(mem[j]);
			free(mem);
			return NULL;
		}
	}
	return mem; // возвращаем указатель на массив, если все выделилось
}

// Освобождение памяти (мемов)
void free_mem(char** mem, int height)
{
	if (mem == NULL) return;

	for (int i = 0; i < height; i++) free(mem[i]);
	free(mem);
}

void printMap(char** map, int h, int w)
{
	for (int y = 0; y < h; y++)
	{
		for (int x = 0; x < w; x++)
		{
			putchar(map[y][x]);
		}
		putchar('\n');
	}
}

// Поиск случайной пустой клетки '.' на карте
void findFreeCell(char** map, int h, int w, int* outY, int* outX)
{
	int y, x;
	do
	{
		y = rand_in_range(1, h - 2);
		x = rand_in_range(1, w - 2);
	} while (map[y][x] != '.');

	*outY = y;
	*outX = x;
}

// Возвращает 1, если все 4 соседние клетки заняты стенами/препятствиями, и 0 — если есть хотя бы один выход
int isSurrounded(char** map, int y, int x)
{
	int dY[4] = { -1, 1, 0, 0 };
	int dX[4] = { 0, 0, -1, 1 };

	for (int i = 0; i < 4; i++)
	{
		char cell = map[y + dY[i]][x + dX[i]];
		if (cell != '#' && cell != 'C' && cell != 'W')
		{
			return 0; // Есть хотя бы одна проходимая клетка рядом
		}
	}
	return 1; // Все 4 стороны заблокированы
}

void startAdventure()
{
	int floor = 1;
	char cmd[32];

	while (1) // Цикл генерации этажей башни
	{
		int h, w;
		char** map = NULL;
		int playerY, playerX;
		int upY, upX;

		// Генерируем этаж до тех пор, пока игрок и лестница U не будут свободны хотя бы с одной стороны
		while (1)
		{
			h = rand_in_range(5, 30);
			w = rand_in_range(5, 30);

			map = allocMemory(h, w);
			if (map == NULL)
			{
				printf("Ошибка выделения памяти!\n");
				return;
			}

			int obstacleChance = rand_in_range(15, 30);

			for (int y = 0; y < h; y++)
			{
				for (int x = 0; x < w; x++)
				{
					if (y == 0 || y == h - 1 || x == 0 || x == w - 1)
					{
						map[y][x] = '#'; // Внешние стены
					}
					else
					{
						int roll = rand_in_range(0, 99);
						if (roll < obstacleChance)
						{
							map[y][x] = (rand_in_range(0, 1) == 0) ? 'C' : 'W';
						}
						else
						{
							map[y][x] = '.';
						}
					}
				}
			}

			// Размещаем спавн героя (@) и лестницу вверх (U)
			findFreeCell(map, h, w, &playerY, &playerX);
			map[playerY][playerX] = '@';

			findFreeCell(map, h, w, &upY, &upX);
			map[upY][upX] = 'U';

			// Проверяем, что ни игрок, ни выход U не окружены со всех 4 сторон
			if (!isSurrounded(map, playerY, playerX) && !isSurrounded(map, upY, upX))
			{
				break;
			}

			// Если кто-то замурован — очищаем память и пробуем заново
			free_mem(map, h);
			map = NULL;
		}

		char underPlayer = 'D'; // Под героем на старте этажа всегда лестница вниз

		// Размещение рун телепортации (^)
		int maxRunes = (h - 2) * (w - 2) / 10;
		if (maxRunes < 1) maxRunes = 1;
		if (maxRunes > 5) maxRunes = 5;
		int runesCount = rand_in_range(1, maxRunes);

		for (int i = 0; i < runesCount; i++)
		{
			int ry, rx;
			findFreeCell(map, h, w, &ry, &rx);
			map[ry][rx] = '^';
		}

		int nextFloor = 0;
		int leaveTower = 0;

		// Игровой цикл передвижения по текущему этажу
		while (!nextFloor && !leaveTower)
		{
			printf("\n=== Башня: Этаж %d | Карта (%dx%d) ===\n", floor, w, h);
			printf("Под ногами: [%c] | U - вверх | D - выход (Q) | ^ - руна | C - колонна | W - Стена(внутренняя) | # - Стена(внешняя) | @ - Игрок\n", underPlayer);
			printMap(map, h, w);
			printf("Ход (W - вверх, A - влево, S - вниз, D - вправо, Q - домой): ");

			readLine(cmd, sizeof(cmd));

			if (cmd[0] == 'Q' || cmd[0] == 'q' || strcmp(cmd, "Й") == 0 || strcmp(cmd, "й") == 0)
			{
				if (underPlayer == 'D')
				{
					printf("Герой спустился по лестнице D и вернулся домой с %d этажа!\n", floor);
					leaveTower = 1;
				}
				else
				{
					printf("Выйти домой можно только стоя на лестнице вниз (D)!\n");
				}
				continue;
			}

			int nextY = playerY;
			int nextX = playerX;

			if (cmd[0] == 'W' || cmd[0] == 'w' || strcmp(cmd, "Ц") == 0 || strcmp(cmd, "ц") == 0) nextY--;
			else if (cmd[0] == 'S' || cmd[0] == 's' || strcmp(cmd, "Ы") == 0 || strcmp(cmd, "ы") == 0) nextY++;
			else if (cmd[0] == 'A' || cmd[0] == 'a' || strcmp(cmd, "Ф") == 0 || strcmp(cmd, "ф") == 0) nextX--;
			else if (cmd[0] == 'D' || cmd[0] == 'd' || strcmp(cmd, "В") == 0 || strcmp(cmd, "в") == 0) nextX++;
			else
			{
				printf("Неизвестная команда.\n");
				continue;
			}

			char target = map[nextY][nextX];

			if (target == '#' || target == 'C' || target == 'W')
			{
				printf("Путь заблокирован (%c)!\n", target);
				continue;
			}

			// Возвращаем старую клетку на место героя
			map[playerY][playerX] = underPlayer;
			playerY = nextY;
			playerX = nextX;

			if (target == 'U')
			{
				printf("Вы нашли лестницу вверх и поднимаетесь на этаж %d!\n", floor + 1);
				floor++;
				nextFloor = 1;
			}
			else if (target == '^')
			{
				printf("Вы наступили на руну (^) — вспышка телепортации!\n");

				map[playerY][playerX] = '.';
				int safeY, safeX;
				int attempts = 0;
				do
				{
					findFreeCell(map, h, w, &safeY, &safeX);
					attempts++;
				} while (isSurrounded(map, safeY, safeX) && attempts < 100);
				
				playerY = safeY;
				playerX = safeX;
				underPlayer = '.';
				map[playerY][playerX] = '@';
			}
			else
			{
				// Обычный шаг на '.' или возврат на 'D'
				underPlayer = target;
				map[playerY][playerX] = '@';
			}
		}

		// Обязательно освобождаем память текущего этажа перед переходом или выходом
		free_mem(map, h);

		if (leaveTower)
		{
			break;
		}
	}
}
