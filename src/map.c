#include "map.h"
#include "utils.h"
#include <time.h>
#include <math.h>

#define EVENT_LOG_SIZE 4
#define EVENT_LEN      160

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
        if (cell == CELL_EMPTY || cell == CELL_PLAYER ||
            cell == CELL_UP || cell == CELL_DOWN || cell == CELL_RUNE)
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

static int isNightTime(int hour)
{
    return (hour >= 2 && hour < 8);
}

/* Проверка клетки на сущность */
static struct Entity* entityAtCell(struct Entity* ents, int count, int y, int x)
{
    for (int i = 0; i < count; i++) {
        if (ents[i].alive && ents[i].y == y && ents[i].x == x)
            return &ents[i];
    }
    return NULL;
}
/* ---------- Журнал события и дневник ---------- */



static char g_event_log[EVENT_LOG_SIZE][EVENT_LEN];
static int  g_event_count = 0;

static void setLastEvent(const char* text)
{
    if (text == NULL) return;
    if (g_event_count < EVENT_LOG_SIZE) {
        strncpy(g_event_log[g_event_count], text, EVENT_LEN - 1);
        g_event_log[g_event_count][EVENT_LEN - 1] = '\0';
        g_event_count++;
    }
    else {
        for (int i = 1; i < EVENT_LOG_SIZE; i++)
            strcpy(g_event_log[i - 1], g_event_log[i]);
        strncpy(g_event_log[EVENT_LOG_SIZE - 1], text, EVENT_LEN - 1);
        g_event_log[EVENT_LOG_SIZE - 1][EVENT_LEN - 1] = '\0';
    }
}

static void printLastEvent(void)
{
    if (g_event_count == 0) {
        printf("Последнее событие: (пока ничего)\n");
        return;
    }
    printf("Последнее событие:\n");
    for (int i = 0; i < g_event_count; i++)
        printf("  %s\n", g_event_log[i]);
}

static void appendAdventureDiary(int day, int floor, int resources, int monsters)
{
    FILE* f = fopen("diary.txt", "a");
    if (f == NULL) return;
    fprintf(f, "=== Поход завершён ===\n");
    fprintf(f, "День: %d | Этаж: %d\n", day, floor);
    fprintf(f, "Добыто ресурсов: %d | Побеждено монстров: %d\n\n",
        resources, monsters);
    fclose(f);
}

/* Формула урона: Атака - (Защита / 2), но не менее 1 */
static int calcDamage(int attack, int defense)
{
    int dmg = attack - (defense / 2);
    if (dmg < 1) dmg = 1;
    return dmg;
}

/* Добавление предмета в первый свободный слот (id == 0) */
static int addItemToInventory(struct Player* p, int item_id)
{
    if (item_id <= 0 || item_id >= MAX_ITEMS) return 0;
    for (int i = 0; i < INV_SLOTS; i++) {
        if (p->inventory[i] == ITEM_NONE) {
            p->inventory[i] = item_id;
            return 1;
        }
    }
    return 0;
}

void startAdventure(struct Player* p, int* day, int* hour, struct Weather* w)
{
    if (p == NULL || w == NULL) return;

    if (p->godmode) {
        p->hp = p->max_hp;
        p->stamina = p->max_stamina;
    }

    if (p->stamina <= 0) {
        printf("Нет выносливости для похода!\n");
        return;
    }
    if (isNightTime(*hour)) {
        printf("Сейчас ночь (до 08:00), фермеру пора спать!\n");
        return;
    }

    int floor = 1;
    int resourcesCollected = 0;
    int monstersDefeated = 0;
    clock_t advStart = clock();

    while (1) {
        int h, w_map;
        struct Map* m = NULL;
        int playerY = 0, playerX = 0;
        int upY = 0, upX = 0;

        while (1) {
            h = rand_in_range(5, 30);
            w_map = rand_in_range(5, 30);

            m = createMap(h, w_map, floor);
            if (m == NULL) {
                printf("Ошибка выделения памяти!\n");
                return;
            }

            for (int y = 0; y < h; y++) {
                for (int x = 0; x < w_map; x++) {
                    if (y == 0 || y == h - 1 || x == 0 || x == w_map - 1)
                        m->cells[y][x] = CELL_WALL;
                    else
                        m->cells[y][x] = CELL_EMPTY;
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

        /* Генерация сущностей: количество зависит от площади карты */
        int area = (h - 2) * (w_map - 2);
        int entCount = area / 5;
        if (entCount < 3) entCount = 3;
        if (entCount > 80) entCount = 80;

        int actualEnts = 0;
        struct Entity* ents = createEntities(entCount, floor, h, w_map, &actualEnts);

        /* Размещаем сущности на карте, не на клетках игрока и U */
        if (ents != NULL) {
            for (int i = 0; i < actualEnts; i++) {
                if (ents[i].y == playerY && ents[i].x == playerX) { ents[i].alive = 0; continue; }
                if (ents[i].y == upY && ents[i].x == upX) { ents[i].alive = 0; continue; }
                m->cells[ents[i].y][ents[i].x] = entityChar(ents[i].type);
            }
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
        clock_t floorStart = clock();   /* старт таймера этажа */

        while (!nextFloor && !leaveTower && !emergency) {
            clearscreen();
            

            printf("\n=== Башня: Этаж %d | Карта (%dx%d) ===\n",
                m->floor, m->width, m->height);
            printHUD(p, m, *day, *hour, w);
            printLastEvent();
            printf("Под ногами: [%c] | U - вверх | D - выход (Q) | ^ - руна | B - коробка | P - плита | C - сундук | M - монстр | # - стена | @ - игрок\n",
                underPlayer);
            printMap(m);
            printf("Ход (W - вверх, A - влево, S - вниз, D - вправо, Q - домой): ");

            char cmd[32];
            readLine(cmd, sizeof(cmd));

            if (cmd[0] == 'Q' || cmd[0] == 'q' || strcmp(cmd, "Й") == 0 || strcmp(cmd, "й") == 0) {
                if (underPlayer == CELL_DOWN) {
                    clearscreen();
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

            if (target == CELL_WALL) {
                printf("Путь заблокирован (стена)!\n");
                continue;
            }

            /* Ураган */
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
                    if (c == CELL_EMPTY || c == CELL_UP || c == CELL_DOWN || c == CELL_RUNE)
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

            int stepCost = (w->type == WEATHER_RAIN) ? 2 : 1;
            p->stamina -= stepCost;
            if (p->stamina < 0) p->stamina = 0;
            printf("Шаг стоит %d выносливости (погода: %s)\n",
                stepCost, weatherName(w->type));

            /* Обработка сущности на целевой клетке */
            struct Entity* ent = entityAtCell(ents, actualEnts, nextY, nextX);
            if (ent != NULL) {
                p->stamina -= 2;
                if (p->stamina < 0) p->stamina = 0;

                if (ent->type == ENT_HEAL) {
                    /* Сбор аптечки: перемещаемся на клетку, лечимся, + исчезает */
                    m->cells[playerY][playerX] = underPlayer;
                    playerY = nextY;
                    playerX = nextX;
                    p->x = playerX;
                    p->y = playerY;
                    p->stats.total_steps++;
                    underPlayer = CELL_EMPTY;

                    p->hp += ent->heal_hp;
                    if (p->hp > p->max_hp) p->hp = p->max_hp;
                    p->stamina += ent->heal_stamina;
                    if (p->stamina > p->max_stamina) p->stamina = p->max_stamina;
                    p->stats.resources_collected++;

                    ent->alive = 0;
                    m->cells[playerY][playerX] = CELL_PLAYER;

                    char ev[160];
                    snprintf(ev, sizeof(ev), "Собрана аптечка: +%d HP, +%d выносливости",
                        ent->heal_hp, ent->heal_stamina);
                    setLastEvent(ev);
                    printf("%s\n", ev);
                }
                else if (ent->type == ENT_MONSTER) {
                    /* Стычка: обмен ударами, бой до победы или обморока */
                    int playerDmg = calcDamage(p->attack, ent->defense);
                    if (!p->godmode && playerDmg > p->stats.max_damage_dealt)
                        p->stats.max_damage_dealt = playerDmg;
                    ent->hp -= playerDmg;

                    char ev[160];
                    snprintf(ev, sizeof(ev), "Удар по монстру: -%d HP (у монстра %d/%d)",
                        playerDmg, ent->hp > 0 ? ent->hp : 0, ent->max_hp);
                    setLastEvent(ev);
                    printf("%s\n", ev);

                    if (ent->hp <= 0) {
                        ent->alive = 0;
                        m->cells[nextY][nextX] = CELL_EMPTY;
                        monstersDefeated++;
                        p->stats.monsters_defeated++;

                        int reward = rand_in_range(5, 15);
                        p->gold += reward;
                        printf("Монстр побеждён! +%d золота\n", reward);

                        if (rand_in_range(1, 100) <= 60) {
                            int drop = ent->drop_item_id;
                            if (addItemToInventory(p, drop)) {
                                snprintf(ev, sizeof(ev), "Трофей: %s", item_names[drop]);
                                setLastEvent(ev);
                                printf("%s\n", ev);
                            }
                            else {
                                setLastEvent("Рюкзак полон!");
                                printf("Рюкзак полон!\n");
                            }
                        }
                    }
                    else {
                        int monsterDmg = calcDamage(ent->attack, p->defense);
                        if (!p->godmode && monsterDmg > p->stats.max_damage_taken)
                            p->stats.max_damage_taken = monsterDmg;
                        p->hp -= monsterDmg;
                        if (p->godmode) p->hp = p->max_hp;
                        snprintf(ev, sizeof(ev), "Монстр нанёс -%d HP (у вас %d/%d)",
                            monsterDmg, p->hp > 0 ? p->hp : 0, p->max_hp);
                        setLastEvent(ev);
                        printf("%s\n", ev);

                        if (p->hp <= 0) {
                            printf("!!! Герой погиб !!!\n");
                            emergency = 1;
                            break;
                        }
                    }
                }
                else if (ent->type == ENT_CHEST) {
                    if (ent->is_mimic) {
                        /* Мимик — ведём себя как с монстром */
                        int playerDmg = calcDamage(p->attack, ent->defense);
                        if (!p->godmode && playerDmg > p->stats.max_damage_dealt)
                            p->stats.max_damage_dealt = playerDmg;
                        ent->hp -= playerDmg;

                        char ev[160];
                        snprintf(ev, sizeof(ev), "Мимик! Удар: -%d HP (у мимика %d/%d)",
                            playerDmg, ent->hp > 0 ? ent->hp : 0, ent->max_hp);
                        setLastEvent(ev);
                        printf("%s\n", ev);

                        if (ent->hp <= 0) {
                            ent->alive = 0;
                            m->cells[nextY][nextX] = CELL_EMPTY;
                            monstersDefeated++;
                            p->stats.monsters_defeated++;

                            int reward = rand_in_range(10, 25);
                            p->gold += reward;
                            printf("Мимик побеждён! +%d золота\n", reward);

                            if (rand_in_range(1, 100) <= 60) {
                                int drop = ent->drop_item_id;
                                if (addItemToInventory(p, drop)) {
                                    snprintf(ev, sizeof(ev), "Трофей мимика: %s", item_names[drop]);
                                    setLastEvent(ev);
                                    printf("%s\n", ev);
                                }
                                else {
                                    setLastEvent("Рюкзак полон!");
                                    printf("Рюкзак полон!\n");
                                }
                            }
                        }
                        else {
                            int monsterDmg = calcDamage(ent->attack, p->defense);
                            if (!p->godmode && monsterDmg > p->stats.max_damage_taken)
                                p->stats.max_damage_taken = monsterDmg;
                            p->hp -= monsterDmg;
                            if (p->godmode) p->hp = p->max_hp;
                            snprintf(ev, sizeof(ev), "Мимик нанёс -%d HP (у вас %d/%d)",
                                monsterDmg, p->hp > 0 ? p->hp : 0, p->max_hp);
                            setLastEvent(ev);
                            printf("%s\n", ev);

                            if (p->hp <= 0) {
                                printf("!!! Герой погиб !!!\n");
                                emergency = 1;
                                break;
                            }
                        }
                    }
                    else {
                        /* Обычный сундук: 70% — клад */
                        if (rand_in_range(1, 100) <= 70) {
                            int goldGain = rand_in_range(10, 30);
                            p->gold += goldGain;
                            p->hp += 10;
                            if (p->hp > p->max_hp) p->hp = p->max_hp;

                            char ev[160];
                            snprintf(ev, sizeof(ev), "Клад! +%d золота, +10 HP", goldGain);
                            setLastEvent(ev);
                            printf("%s\n", ev);

                            int drop = ent->drop_item_id;
                            if (addItemToInventory(p, drop)) {
                                snprintf(ev, sizeof(ev), "Редкий предмет: %s", item_names[drop]);
                                setLastEvent(ev);
                                printf("%s\n", ev);
                            }
                            else {
                                setLastEvent("Рюкзак полон!");
                                printf("Рюкзак полон!\n");
                            }
                        }
                        else {
                            printf("Сундук оказался пуст.\n");
                            setLastEvent("Сундук пуст.");
                        }

                        ent->alive = 0;
                        m->cells[nextY][nextX] = CELL_EMPTY;
                    }
                }
                else {
                    /* Добыча ресурса (B или P): прочность уменьшается на attack */
                    ent->hp -= p->attack;
                    char ev[160];
                    snprintf(ev, sizeof(ev), "Добыча %c: -%d прочности (осталось %d)",
                        entityChar(ent->type), p->attack, ent->hp > 0 ? ent->hp : 0);
                    setLastEvent(ev);
                    printf("%s\n", ev);

                    if (ent->hp <= 0) {
                        ent->alive = 0;
                        m->cells[nextY][nextX] = CELL_EMPTY;
                        resourcesCollected++;
                        p->stats.resources_collected++;

                        int drop = ent->drop_item_id;
                        if (addItemToInventory(p, drop)) {
                            snprintf(ev, sizeof(ev), "Вы разрушили объект и получили: %s!",
                                item_names[drop]);
                            setLastEvent(ev);
                            printf("%s\n", ev);
                        }
                        else {
                            setLastEvent("Рюкзак полон!");
                            printf("Рюкзак полон!\n");
                        }
                    }
                }

                if (p->godmode) {
                    p->hp = p->max_hp;
                    p->stamina = p->max_stamina;
                }

                if (p->stamina <= 0) {
                    printf("\n!!! Герой падает без сил (выносливость 0) !!!\n");
                    emergency = 1;
                }
                continue;   /* шаг не выполняется — взаимодействие вместо шага */
            }

            /* Успешный шаг */
            m->cells[playerY][playerX] = underPlayer;
            playerY = nextY;
            playerX = nextX;
            p->x = playerX;
            p->y = playerY;
            p->stats.total_steps++;

            if (target == CELL_UP) {
                printf("Вы нашли лестницу вверх и поднимаетесь на этаж %d!\n", m->floor + 1);
                double floorTime = (double)(clock() - floorStart) / CLOCKS_PER_SEC;
                if (!p->godmode) {
                    if (p->stats.min_floor_time < 0.0 || floorTime < p->stats.min_floor_time)
                        p->stats.min_floor_time = floorTime;
                }
                floor++;
                if (!p->godmode && floor > p->stats.max_floor)
                    p->stats.max_floor = floor;
                nextFloor = 1;
                if (floor > 1) {
                    changeWeather(w);
                    printf("\n--- Погода изменилась! ---\n");
                    printWeather(w);
                }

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
                } while ((isSurrounded(m, safeY, safeX) ||
                    entityAtCell(ents, actualEnts, safeY, safeX) != NULL) &&
                    attempts < 100);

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

            if (p->godmode) {
                p->hp = p->max_hp;
                p->stamina = p->max_stamina;
            }

            if (p->stamina <= 0) {
                printf("\n!!! Герой падает без сил (выносливость 0) !!!\n");
                emergency = 1;
            }
            if (isNightTime(*hour)) {
                printf("\n!!! Наступила ночь (02:00) — герой засыпает на ходу !!!\n");
                emergency = 1;
            }
        }

        destroyEntities(&ents);
        destroyMap(m);
        m = NULL;

        if (emergency) {
            int loss = p->gold / 2;
            p->gold -= loss;
            printf("Спасательная служба доставила героя домой. Забрано золота: %d (осталось: %d)\n",
                loss, p->gold);
            *day += 1;
            *hour = 8;
            restPlayer(p);
            appendAdventureDiary(*day, floor, resourcesCollected, monstersDefeated);
            p->stats.total_time += (double)(clock() - advStart) / CLOCKS_PER_SEC;
            break;
        }

        if (leaveTower) {
            appendAdventureDiary(*day, floor, resourcesCollected, monstersDefeated);
            p->stats.total_time += (double)(clock() - advStart) / CLOCKS_PER_SEC;
            break;
        }
    }
}