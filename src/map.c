#include "map.h"
#include "utils.h"
#include <time.h>

/* ---------- Управление памятью ---------- */

char** allocMemory(int height, int width)
{
    char** mem = (char**)malloc((size_t)height * sizeof(char*));
    if (mem == NULL) return NULL;

    for (int i = 0; i < height; i++) {
        mem[i] = (char*)malloc((size_t)width * sizeof(char));
        if (mem[i] == NULL) {
            for (int j = 0; j < i; j++) free(mem[j]);
            free(mem);
            return NULL;
        }
    }
    return mem;
}

void freeMem(char** mem, int height)
{
    if (mem == NULL) return;
    for (int i = 0; i < height; i++) free(mem[i]);
    free(mem);
}

struct Map* createMap(int h, int w, int floor)
{
    struct Map* m = (struct Map*)malloc(sizeof(struct Map));
    if (m == NULL) return NULL;

    m->cells = allocMemory(h, w);
    if (m->cells == NULL) {
        free(m);
        return NULL;
    }
    m->width = w;
    m->height = h;
    m->floor = floor;
    return m;
}

void destroyMap(struct Map* m)
{
    if (m == NULL) return;
    freeMem(m->cells, m->height);
    free(m);
}

/* ---------- Вспомогательные ---------- */

void printMap(struct Map* m)
{
    for (int y = 0; y < m->height; y++) {
        for (int x = 0; x < m->width; x++)
            putchar(m->cells[y][x]);
        putchar('\n');
    }
}

void findFreeCell(struct Map* m, int* outY, int* outX)
{
    int y, x;
    do {
        y = rand_in_range(1, m->height - 2);
        x = rand_in_range(1, m->width - 2);
    } while (m->cells[y][x] != CELL_EMPTY);

    *outY = y;
    *outX = x;
}

int isSurrounded(struct Map* m, int y, int x)
{
    int dY[4] = { -1, 1, 0, 0 };
    int dX[4] = { 0, 0, -1, 1 };

    for (int i = 0; i < 4; i++) {
        char cell = m->cells[y + dY[i]][x + dX[i]];
        if (cell != CELL_WALL && cell != CELL_COLUMN && cell != CELL_INNER_WALL)
            return 0;
    }
    return 1;
}

void initWeather(struct Weather* w)
{
    if (w == NULL) return;
    w->type = WEATHER_CLEAR;
    w->temperature = 20;
    w->wind_strength = 2;
}

const char* weatherName(enum WeatherType t)
{
    switch (t) {
    case WEATHER_CLEAR:     return "Ясно";
    case WEATHER_RAIN:      return "Ливень";
    case WEATHER_FOG:       return "Туман";
    case WEATHER_HURRICANE: return "Ураган";
    default:                return "Неизвестно";
    }
}

void changeWeather(struct Weather* w)
{
    if (w == NULL) return;

    w->type = (enum WeatherType)rand_in_range(WEATHER_CLEAR, WEATHER_HURRICANE);

    switch (w->type) {
    case WEATHER_CLEAR:
        w->temperature = rand_in_range(15, 30);
        w->wind_strength = rand_in_range(0, 5);
        break;
    case WEATHER_RAIN:
        w->temperature = rand_in_range(5, 18);
        w->wind_strength = rand_in_range(3, 10);
        break;
    case WEATHER_FOG:
        w->temperature = rand_in_range(0, 12);
        w->wind_strength = rand_in_range(0, 3);
        break;
    case WEATHER_HURRICANE:
        w->temperature = rand_in_range(8, 20);
        w->wind_strength = rand_in_range(15, 35);
        break;
    }
}

void printWeather(const struct Weather* w)
{
    if (w == NULL) return;
    printf("Погода: %s | Температура: %d°C | Ветер: %d м/с\n",
        weatherName(w->type), w->temperature, w->wind_strength);
}

/* ---------- Приключение ---------- */

static void printHUD(struct Player* p, struct Map* m, int day, int hour, const struct Weather* w)
{
    printf("HP: %d/%d | Выносливость: %d/%d | Золото: %d | Этаж: %d | Время: %d:00\n",
        p->hp, p->max_hp,
        p->stamina, p->max_stamina,
        p->gold,
        m->floor,
        hour);
    printf("Погода: %s | Температура: %d°C | Ветер: %d м/с\n",
        weatherName(w->type), w->temperature, w->wind_strength);
}

/* Проверка: не наступило ли 02:00 ночи (или позже) */
static int isNightTime(int hour)
{
    return (hour >= 2 && hour < 8);
}

void startAdventure(struct Player* p, int* day, int* hour, struct Weather* w)
{
    if (p == NULL || w == NULL) return;

    if (p->stamina <= 0) {
        printf("Нет выносливости для похода!\n");
        return;
    }
    if (isNightTime(*hour)) {
        printf("Сейчас ночь (до 08:00), фермеру пора спать!\n");
        return;
    }

    int floor = 1;

    while (1) {
        int h, w_map;
        struct Map* m = NULL;
        int playerY = 0, playerX = 0;
        int upY = 0, upX = 0;

        /* Генерируем этаж, пока игрок и U не будут свободны */
        while (1) {
            h = rand_in_range(5, 30);
            w_map = rand_in_range(5, 30);

            m = createMap(h, w_map, floor);
            if (m == NULL) {
                printf("Ошибка выделения памяти!\n");
                return;
            }

            int obstacleChance = rand_in_range(15, 30);

            for (int y = 0; y < h; y++) {
                for (int x = 0; x < w_map; x++) {
                    if (y == 0 || y == h - 1 || x == 0 || x == w_map - 1)
                        m->cells[y][x] = CELL_WALL;
                    else {
                        int roll = rand_in_range(0, 99);
                        if (roll < obstacleChance)
                            m->cells[y][x] = (rand_in_range(0, 1) == 0) ? CELL_COLUMN : CELL_INNER_WALL;
                        else
                            m->cells[y][x] = CELL_EMPTY;
                    }
                }
            }

            findFreeCell(m, &playerY, &playerX);
            m->cells[playerY][playerX] = CELL_PLAYER;

            findFreeCell(m, &upY, &upX);
            m->cells[upY][upX] = CELL_UP;

            if (!isSurrounded(m, playerY, playerX) && !isSurrounded(m, upY, upX))
                break;

            destroyMap(m);
            m = NULL;
        }

        char underPlayer = CELL_DOWN;

        /* Руны телепортации */
        int maxRunes = (h - 2) * (w_map - 2) / 10;
        if (maxRunes < 1) maxRunes = 1;
        if (maxRunes > 5) maxRunes = 5;
        int runesCount = rand_in_range(1, maxRunes);

        for (int i = 0; i < runesCount; i++) {
            int ry, rx;
            findFreeCell(m, &ry, &rx);
            m->cells[ry][rx] = CELL_RUNE;
        }

        int nextFloor = 0;
        int leaveTower = 0;
        int emergency = 0;

        while (!nextFloor && !leaveTower && !emergency) {

            /* Погода меняется при переходе на новый этаж */
            if (floor > 1) {
                changeWeather(w);
                printf("\n--- Погода изменилась! ---\n");
                printWeather(w);
            }

            printf("\n=== Башня: Этаж %d | Карта (%dx%d) ===\n",
                m->floor, m->width, m->height);
            printHUD(p, m, *day, *hour, w);
            printf("Под ногами: [%c] | U - вверх | D - выход (Q) | ^ - руна | C - колонна | W - Стена(внутренняя) | # - Стена(внешняя) | @ - Игрок\n",
                underPlayer);
            printMap(m);
            printf("Ход (W - вверх, A - влево, S - вниз, D - вправо, Q - домой): ");

            char cmd[32];
            readLine(cmd, sizeof(cmd));

            if (cmd[0] == 'Q' || cmd[0] == 'q' || strcmp(cmd, "Й") == 0 || strcmp(cmd, "й") == 0) {
                if (underPlayer == CELL_DOWN) {
                    printf("Герой спустился по лестнице D и вернулся домой с %d этажа!\n", m->floor);
                    leaveTower = 1;
                }
                else {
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
            else {
                printf("Неизвестная команда.\n");
                continue;
            }

            char target = m->cells[nextY][nextX];

            if (target == CELL_WALL || target == CELL_COLUMN || target == CELL_INNER_WALL) {
                printf("Путь заблокирован (%c)!\n", target);
                continue;
            }

            /* Ураган: 20% шанс, что героя сдует на соседнюю проходимую клетку */
            if (w->type == WEATHER_HURRICANE && rand_in_range(1, 100) <= 20) {
                printf("!!! Ураган! Героя сдуло ветром !!!\n");

                int dY[4] = { -1, 1, 0, 0 };
                int dX[4] = { 0, 0, -1, 1 };
                int candidates[4];
                int candCount = 0;

                for (int i = 0; i < 4; i++) {
                    int ny = playerY + dY[i];
                    int nx = playerX + dX[i];
                    char c = m->cells[ny][nx];
                    if (c != CELL_WALL && c != CELL_COLUMN && c != CELL_INNER_WALL)
                        candidates[candCount++] = i;
                }

                if (candCount > 0) {
                    int pick = candidates[rand_in_range(0, candCount - 1)];
                    nextY = playerY + dY[pick];
                    nextX = playerX + dX[pick];
                    target = m->cells[nextY][nextX];
                    printf("Героя сдуло в клетку [%c] (%d, %d)\n", target, nextY, nextX);
                }
                else {
                    printf("Ветер не смог сдвинуть героя — вокруг стены.\n");
                }
            }

            /* Расход выносливости за шаг: ливень — в 2 раза больше */
            int stepCost = (w->type == WEATHER_RAIN) ? 2 : 1;
            p->stamina -= stepCost;
            if (p->stamina < 0) p->stamina = 0;
            printf("Шаг стоит %d выносливости (погода: %s)\n",
                stepCost, weatherName(w->type));

            /* Возвращаем старую клетку на место героя */
            m->cells[playerY][playerX] = underPlayer;
            playerY = nextY;
            playerX = nextX;
            p->x = playerX;
            p->y = playerY;

            /* Дальше — обработка target (CELL_UP / CELL_RUNE / обычный шаг) без изменений */

            if (target == CELL_WALL || target == CELL_COLUMN || target == CELL_INNER_WALL) {
                printf("Путь заблокирован (%c)!\n", target);
                continue;
            }

            /* Успешный шаг — тратим 1 выносливости */
            p->stamina--;
            if (p->stamina < 0) p->stamina = 0;

            /* Возвращаем старую клетку на место героя */
            m->cells[playerY][playerX] = underPlayer;
            playerY = nextY;
            playerX = nextX;
            p->x = playerX;
            p->y = playerY;

            if (target == CELL_UP) {
                printf("Вы нашли лестницу вверх и поднимаетесь на этаж %d!\n", m->floor + 1);
                floor++;
                nextFloor = 1;

                /* Расход на переход + награда */
                p->stamina -= 5;
                if (p->stamina < 0) p->stamina = 0;

                (*hour)++;
                if (*hour >= 24) { *hour = 0; (*day)++; }

                int reward = GOLD_PER_FLOOR * floor;
                p->gold += reward;
                printf("Награда за этаж %d: +%d золота! (Всего: %d)\n", floor, reward, p->gold);
            }
            else if (target == CELL_RUNE) {
                printf("Вы наступили на руну (^) — вспышка телепортации!\n");

                m->cells[playerY][playerX] = CELL_EMPTY;
                int safeY, safeX;
                int attempts = 0;
                do {
                    findFreeCell(m, &safeY, &safeX);
                    attempts++;
                } while (isSurrounded(m, safeY, safeX) && attempts < 100);

                playerY = safeY;
                playerX = safeX;
                p->x = playerX;
                p->y = playerY;
                underPlayer = CELL_EMPTY;
                m->cells[playerY][playerX] = CELL_PLAYER;
            }
            else {
                underPlayer = target;
                m->cells[playerY][playerX] = CELL_PLAYER;
            }

            /* Проверка экстренной эвакуации */
            if (p->stamina <= 0) {
                printf("\n!!! Герой падает без сил (выносливость 0) !!!\n");
                emergency = 1;
            }
            if (isNightTime(*hour)) {
                printf("\n!!! Наступила ночь (02:00) — герой засыпает на ходу !!!\n");
                emergency = 1;
            }
        }

        destroyMap(m);
        m = NULL;

        if (emergency) {
            int loss = p->gold / 2;
            p->gold -= loss;
            printf("Спасательная служба доставила героя домой. Забрано золота: %d (осталось: %d)\n",
                loss, p->gold);
            /* Возвращаем домой: время = утро следующего дня, восстановление */
            *day += 1;
            *hour = 8;
            restPlayer(p);
            break;
        }

        if (leaveTower) {
            break;
        }
    }
}