#include "player.h"
#include "utils.h"
#include "map.h"

#define LINE_LEN 128

const char names[MAX_ITEMS][MAX_NAME_LEN] = {
    "Пусто", "Дерево", "Камень", "Семена", "Железо",
    "Золото", "Алмаз", "Монета", "Факел", "Коса"
};

char item_names[MAX_ITEMS][MAX_NAME_LEN];

void fillDefaultNames(char names[MAX_ITEMS][MAX_NAME_LEN])
{
    for (int i = 0; i < MAX_ITEMS; i++) {
        strncpy(names[i], names[i], MAX_NAME_LEN - 1);
        names[i][MAX_NAME_LEN - 1] = '\0';
    }
}

int loadItemNames(char names[MAX_ITEMS][MAX_NAME_LEN], const char* filename)
{
    fillDefaultNames(names);

    FILE* f = fopen(filename, "r");
    if (f == NULL) {
        printf("Предупреждение: файл %s не найден. Используются названия по умолчанию.\n", filename);
        return 0;
    }

    char line[LINE_LEN];
    int line_no = 0;

    while (fgets(line, sizeof(line), f) != NULL) {
        line_no++;
        line[strcspn(line, "\r\n")] = '\0';
        if (line[0] == '\0') continue;

        int id;
        char name[MAX_NAME_LEN];

        if (sscanf(line, "%d %31[^\n]", &id, name) != 2 || id < 0 || id >= MAX_ITEMS) {
            printf("Ошибка: строка %d в %s не считана - пропущена.\n", line_no, filename);
            continue;
        }

        strncpy(names[id], name, MAX_NAME_LEN - 1);
        names[id][MAX_NAME_LEN - 1] = '\0';
    }

    fclose(f);
    return 1;
}

void items_id(void)
{
    printf("0 - Ничего \n1 - Дерево \n2 - Камень \n3 - Семена \n4 - Железо \n"
        "5 - Золото \n6 - Алмаз \n7 - Монета \n8 - Факел \n9 - Коса \n\n");
}

struct Player* createPlayerNamed(const char* name)
{
    struct Player* p = (struct Player*)malloc(sizeof(struct Player));
    if (p == NULL) {
        printf("Ошибка выделения памяти под персонажа!\n");
        return NULL;
    }

    if (name != NULL && name[0] != '\0') {
        strncpy(p->name, name, sizeof(p->name) - 1);
        p->name[sizeof(p->name) - 1] = '\0';
    }
    else {
        printf("Ваше имя: ");
        readLine(p->name, sizeof(p->name));
        while (strlen(p->name) == 0 && !feof(stdin)) {
            printf("Имя не должно быть пустым!\nВаше имя: ");
            readLine(p->name, sizeof(p->name));
        }
    }

    p->max_hp = 100;
    p->hp = 100;
    p->max_stamina = 100;
    p->stamina = 100;
    p->gold = 0;
    p->current_day = 1;
    p->current_hour = 8;
    p->x = 0;
    p->y = 0;
    p->attack = 5;
    p->defense = 2;
    p->godmode = 0;

    initStats(&p->stats);
    p->stats.created_at = time(NULL);

    for (int i = 0; i < INV_SLOTS; i++) p->inventory[i] = 0;
    p->inventory[0] = 1;
    p->inventory[1] = 2;

    printf("\nПерсонаж \"%s\" создан!\n", p->name);
    return p;
}

struct Player* createPlayer(void)
{
    return createPlayerNamed(NULL);
}

void destroyPlayer(struct Player** p)
{
    if (p == NULL || *p == NULL) return;
    printf("Удаляем персонажа \"%s\"\n", (*p)->name);
    showStats(*p);
    free(*p);
    *p = NULL;
}

void showPlayerCard(struct Player* p, int day, int hour)
{
    printf("\n==== Карточка персонажа ====\n");
    printf("Имя: %s\n", p->name);
    printf("HP: %d/%d\n", p->hp, p->max_hp);
    printf("Выносливость: %d/%d\n", p->stamina, p->max_stamina);
    printf("Атака: %d | Защита: %d\n", p->attack, p->defense);
    printf("Золото: %d\n", p->gold);
    printf("Время: День %d, %d:00\n", day, hour);
    printf("Инвентарь:\n");
    for (int i = 0; i < INV_SLOTS; i++) {
        int id = p->inventory[i];
        printf("  Слот %d: [%d] - %s\n", i, id, item_names[id]);
    }
}

void show_inventory(struct Player* p)
{
    printf("\n==== Инвентарь ====\n");
    for (int i = 0; i < INV_SLOTS; i++) {
        int id = p->inventory[i];
        printf("Слот %d: [%d] - %s\n", i, id, item_names[id]);
    }
}

void put_item(struct Player* p)
{
    printf("\nВыберите индекс слота 0-%d\n\n", INV_SLOTS - 1);
    int index = safeInt();

    if (index < 0 || index >= INV_SLOTS) {
        printf("\nОшибка! Такого слота не существует\n");
        return;
    }

    printf("\nВыберите предмет\n\n");
    items_id();
    int id = safeInt();

    if (id == 0) {
        printf("\nЗачем ложить в слот \"Ничего\", если можно выкинуть предмет, ты дурак?\n");
        return;
    }
    if (id < 0 || id >= MAX_ITEMS) {
        printf("\nНеверный ID предмета\n");
        return;
    }

    p->inventory[index] = id;
    printf("\nПредмет \"%s\" положен в слот [%d]\n", item_names[id], index);
}

void throw_item(struct Player* p)
{
    printf("\nВыберите индекс слота 0-%d\n\n", INV_SLOTS - 1);
    int indexdel = safeInt();

    if (indexdel < 0 || indexdel >= INV_SLOTS) {
        printf("\nОшибка! Такого слота не существует\n");
        return;
    }

    p->inventory[indexdel] = 0;
    printf("\nСлот %d очищен!\n", indexdel);
}

void fav_item(struct Player* p)
{
    int counts[MAX_ITEMS] = { 0 };
    int bestId = 0;

    for (int i = 0; i < INV_SLOTS; i++) {
        int id = p->inventory[i];
        if (id == 0) continue;
        counts[id]++;
        if (counts[id] > counts[bestId]) bestId = id;
    }

    if (bestId == 0) {
        printf("\nИнвентарь пуст.\n");
    }
    else {
        printf("\nСамый частый предмет: [%d] - %s, занимает слотов: %d\n",
            bestId, item_names[bestId], counts[bestId]);
    }
}

void search_item(struct Player* p)
{
    char item_choice[MAX_NAME_LEN];
    printf("Введите название предмета: ");
    readLine(item_choice, sizeof(item_choice));

    if (item_choice[0] == '\0') {
        printf("Нужно было что-то ввести...\n");
        return;
    }

    int id = -1;
    for (int i = 0; i < MAX_ITEMS; i++)
        if (strcmp(item_names[i], item_choice) == 0) { id = i; break; }

    if (id == -1) {
        printf("Предмета: \"%s\" - нет в каталоге!\n", item_choice);
        return;
    }

    int count = 0;
    for (int num = 0; num < INV_SLOTS; num++)
        if (p->inventory[num] == id) count++;

    if (count == 0) {
        printf("Предмета: \"%s\" - нет в инвентаре.\n", item_choice);
        return;
    }

    if (count == 1) printf("Предмет: \"%s\" - содержится в слоте: ", item_choice);
    else            printf("Предмет: \"%s\" - содержится в слотах: ", item_choice);

    int printed = 0;
    for (int num = 0; num < INV_SLOTS; num++) {
        if (p->inventory[num] != id) continue;
        if (printed > 0) printf(", ");
        printf("%d", num);
        printed++;
    }
    printf("\n");
}

void write_diary(struct Player* p, int day, int hour)
{
    FILE* f = fopen("diary.txt", "a");
    if (f == NULL) {
        printf("Ошибка открытия файла\n");
        return;
    }

    fprintf(f, "Фермер: %s\n", p->name);
    fprintf(f, "Время: День %d, %d:00\n", day, hour);
    fprintf(f, "HP: %d/%d | Выносливость: %d/%d | Золото: %d\n",
        p->hp, p->max_hp, p->stamina, p->max_stamina, p->gold);
    fprintf(f, "Атака: %d | Защита: %d\n", p->attack, p->defense);
    fprintf(f, "Инвентарь:\n");

    for (int i = 0; i < INV_SLOTS; i++) {
        int id = p->inventory[i];
        if (id >= 0 && id < MAX_ITEMS)
            fprintf(f, "  Слот %d: %s\n", i, item_names[id]);
    }

    fprintf(f, "\n");
    fclose(f);

    printf("Запись добавлена\n");
    printf("Фермер: %s\nВремя: День %d, %d:00\n", p->name, day, hour);
    for (int i = 0; i < INV_SLOTS; i++) {
        int id = p->inventory[i];
        if (id >= 0 && id < MAX_ITEMS)
            printf("  Слот %d: %s\n", i, item_names[id]);
    }
}

void restPlayer(struct Player* p)
{
    p->hp = p->max_hp;
    p->stamina = p->max_stamina;
    printf("Фермер отдохнул: HP %d/%d, выносливость %d/%d\n",
        p->hp, p->max_hp, p->stamina, p->max_stamina);
}

void showTime(struct Player* p)
{
    if (p == NULL) return;
    printf("\nТекущее время: День %d, %d : 00 \n", p->current_day, p->current_hour);
}

/* Ждать: промотать вперёд, но не дальше ближайших 02:00 */
void waitTime(struct Player* p)
{
    if (p == NULL) return;

    printf("\nСколько часов ждать? (минимум 1)\n");
    int hours = safeInt();
    if (hours < 1) {
        printf("Нужно подождать хотя бы 1 час.\n");
        return;
    }

    int now = p->current_hour;
    int maxWait;
    if (now < 2) {
        maxWait = 2 - now;
    }
    else if (now >= 2 && now < 8) {
        printf("Сейчас ночь, фермер должен спать!\n");
        return;
    }
    else {
        maxWait = (24 - now) + 2;
    }

    if (hours > maxWait) {
        printf("Нельзя ждать дальше 02:00 ночи! Максимум можно подождать %d ч.\n", maxWait);
        hours = maxWait;
    }

    int dayBefore = p->current_day;
    p->current_hour += hours;
    while (p->current_hour >= 24) {
        p->current_hour -= 24;
        p->current_day++;
    }

    if (p->current_day != dayBefore) {
        extern struct Weather g_weather;
        changeWeather(&g_weather);
    }

    printf("\nТекущее время: День %d, %d : 00 \n", p->current_day, p->current_hour);
    {
        extern struct Weather g_weather;
        printWeather(&g_weather);
    }
}

/* Лечь спать: следующий день, 8:00, полное восстановление */
void sleepPlayer(struct Player* p)
{
    if (p == NULL) return;

    p->current_day++;
    p->current_hour = 8;

    {
        extern struct Weather g_weather;
        changeWeather(&g_weather);
    }

    restPlayer(p);
    printf("\nФермер проснулся! День %d, 8:00\n", p->current_day);
    {
        extern struct Weather g_weather;
        printWeather(&g_weather);
    }
}

void initStats(struct Stats* s)
{
    if (s == NULL) return;
    s->total_steps = 0;
    s->resources_collected = 0;
    s->monsters_defeated = 0;
    s->max_floor = 0;
    s->max_damage_dealt = 0;
    s->max_damage_taken = 0;
    s->min_floor_time = -1.0;
    s->total_time = 0.0;
    s->created_at = time(NULL);
    s->session_start = time(NULL);
}

void showStats(struct Player* p)
{
    if (p == NULL) {
        printf("Персонаж ещё не создан!\n");
        return;
    }

    struct Stats* s = &p->stats;

    /* Время текущей запущенной сессии + накопленное за прошлые запуски */
    double session = difftime(time(NULL), s->session_start);
    s->total_time += session;
    s->session_start = time(NULL);

    printf("\n==== Статистика ====\n");
    printf("Имя: %s\n", p->name);
    printf("Всего шагов в походах: %d\n", s->total_steps);
    printf("Добыто ресурсов (B/P/+): %d\n", s->resources_collected);
    printf("Побеждено монстров (M): %d\n", s->monsters_defeated);
    printf("Максимальный этаж: %d\n", s->max_floor);
    printf("Макс. нанесённый урон: %d\n", s->max_damage_dealt);
    printf("Макс. полученный урон: %d\n", s->max_damage_taken);

    if (s->min_floor_time < 0.0)
        printf("Мин. время этажа: (ещё не проходили)\n");
    else
        printf("Мин. время этажа: %.1f сек\n", s->min_floor_time);

    printf("Суммарное время в игре: %.1f сек (%.1f мин)\n",
        s->total_time, s->total_time / 60.0);
}