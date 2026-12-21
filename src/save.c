#include "save.h"
#include "utils.h"
#include <stdio.h>
#include <string.h>
#include <time.h>

static int readKeyValue(FILE* f, const char* key, char* value, size_t size)
{
    char line[256];
    size_t keyLen = strlen(key);

    rewind(f);
    while (fgets(line, sizeof(line), f) != NULL) {
        if (strncmp(line, key, keyLen) == 0 && line[keyLen] == '=') {
            char* v = line + keyLen + 1;
            v[strcspn(v, "\r\n")] = '\0';
            strncpy(value, v, size - 1);
            value[size - 1] = '\0';
            return 1;
        }
    }
    return 0;
}

int savePlayer(struct Player* p)
{
    if (p == NULL) return 0;

    FILE* f = fopen(SAVE_FILE, "w");
    if (f == NULL) {
        printf("Ошибка: не удалось открыть %s для записи!\n", SAVE_FILE);
        return 0;
    }

    {
        double session = difftime(time(NULL), p->stats.session_start);
        p->stats.total_time += session;
        p->stats.session_start = time(NULL);
    }

    fprintf(f, "name=%s\n", p->name);
    fprintf(f, "hp=%d\n", p->hp);
    fprintf(f, "max_hp=%d\n", p->max_hp);
    fprintf(f, "stamina=%d\n", p->stamina);
    fprintf(f, "max_stamina=%d\n", p->max_stamina);
    fprintf(f, "gold=%d\n", p->gold);
    fprintf(f, "attack=%d\n", p->attack);
    fprintf(f, "defense=%d\n", p->defense);
    fprintf(f, "x=%d\n", p->x);
    fprintf(f, "y=%d\n", p->y);
    fprintf(f, "current_day=%d\n", p->current_day);
    fprintf(f, "current_hour=%d\n", p->current_hour);

    for (int i = 0; i < INV_SLOTS; i++)
        fprintf(f, "inv%d=%d\n", i, p->inventory[i]);

    fprintf(f, "godmode=%d\n", p->godmode);

    fprintf(f, "stats_total_steps=%d\n", p->stats.total_steps);
    fprintf(f, "stats_resources_collected=%d\n", p->stats.resources_collected);
    fprintf(f, "stats_monsters_defeated=%d\n", p->stats.monsters_defeated);
    fprintf(f, "stats_max_floor=%d\n", p->stats.max_floor);
    fprintf(f, "stats_max_damage_dealt=%d\n", p->stats.max_damage_dealt);
    fprintf(f, "stats_max_damage_taken=%d\n", p->stats.max_damage_taken);
    fprintf(f, "stats_min_floor_time=%.6f\n", p->stats.min_floor_time);
    fprintf(f, "stats_total_time=%.6f\n", p->stats.total_time);
    fprintf(f, "stats_created_at=%lld\n", (long long)p->stats.created_at);

    fclose(f);
    printf("Персонаж \"%s\" сохранён в %s!\n", p->name, SAVE_FILE);
    return 1;
}

static int getInt(FILE* f, const char* key, int* out)
{
    char buf[64];
    if (!readKeyValue(f, key, buf, sizeof(buf))) return 0;
    *out = atoi(buf);
    return 1;
}

static int getDouble(FILE* f, const char* key, double* out)
{
    char buf[64];
    if (!readKeyValue(f, key, buf, sizeof(buf))) return 0;
    *out = atof(buf);
    return 1;
}

struct Player* loadPlayerFromFile(const char* filename)
{
    if (filename == NULL) return NULL;

    FILE* f = fopen(filename, "r");
    if (f == NULL) {
        printf("Файл сохранения %s не найден!\n", filename);
        return NULL;
    }

    struct Player* p = (struct Player*)malloc(sizeof(struct Player));
    if (p == NULL) {
        printf("Ошибка выделения памяти под персонажа!\n");
        fclose(f);
        return NULL;
    }

    if (!readKeyValue(f, "name", p->name, sizeof(p->name))) {
        printf("Ошибка: файл сохранения повреждён (нет имени)!\n");
        free(p);
        fclose(f);
        return NULL;
    }

    if (!getInt(f, "hp", &p->hp) ||
        !getInt(f, "max_hp", &p->max_hp) ||
        !getInt(f, "stamina", &p->stamina) ||
        !getInt(f, "max_stamina", &p->max_stamina) ||
        !getInt(f, "gold", &p->gold) ||
        !getInt(f, "attack", &p->attack) ||
        !getInt(f, "defense", &p->defense) ||
        !getInt(f, "x", &p->x) ||
        !getInt(f, "y", &p->y) ||
        !getInt(f, "current_day", &p->current_day) ||
        !getInt(f, "current_hour", &p->current_hour)) {
        printf("Ошибка: файл сохранения повреждён (не все параметры персонажа)!\n");
        free(p);
        fclose(f);
        return NULL;
    }

    for (int i = 0; i < INV_SLOTS; i++) {
        char key[32];
        snprintf(key, sizeof(key), "inv%d", i);
        if (!getInt(f, key, &p->inventory[i])) {
            printf("Ошибка: файл сохранения повреждён (инвентарь)!\n");
            free(p);
            fclose(f);
            return NULL;
        }
        if (p->inventory[i] < 0 || p->inventory[i] >= MAX_ITEMS)
            p->inventory[i] = ITEM_NONE;
    }

    if (!getInt(f, "godmode", &p->godmode))
        p->godmode = 0;

    initStats(&p->stats);
    getInt(f, "stats_total_steps", &p->stats.total_steps);
    getInt(f, "stats_resources_collected", &p->stats.resources_collected);
    getInt(f, "stats_monsters_defeated", &p->stats.monsters_defeated);
    getInt(f, "stats_max_floor", &p->stats.max_floor);
    getInt(f, "stats_max_damage_dealt", &p->stats.max_damage_dealt);
    getInt(f, "stats_max_damage_taken", &p->stats.max_damage_taken);
    getDouble(f, "stats_min_floor_time", &p->stats.min_floor_time);
    getDouble(f, "stats_total_time", &p->stats.total_time);

    {
        char buf[64];
        if (readKeyValue(f, "stats_created_at", buf, sizeof(buf))) {
            p->stats.created_at = (time_t)atoll(buf);
        }
        else {
            p->stats.created_at = time(NULL);
        }

        p->stats.session_start = time(NULL);
    }

    fclose(f);
    printf("Персонаж \"%s\" загружен из %s!\n", p->name, filename);
    return p;
}

struct Player* loadPlayer(void)
{
    return loadPlayerFromFile(SAVE_FILE);
}