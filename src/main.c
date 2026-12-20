#include <windows.h>
#include <locale.h>
#include <time.h>
#include "map.h"
#include "player.h"
#include "utils.h"

#define MAX_NPCS 50
#define LINE_LEN 128

/* Перечисление пунктов меню */
enum MenuOption {
    MENU_EXIT = 0,
    MENU_CREATE = 1,
    MENU_CARD = 2,
    MENU_CLOCK = 3,
    MENU_WAIT = 4,
    MENU_SLEEP = 5,
    MENU_INVENTORY = 6,
    MENU_PUT = 7,
    MENU_THROW = 8,
    MENU_FAV = 9,
    MENU_SEARCH = 10,
    MENU_DIARY = 11,
    MENU_VILLAGERS = 12,
    MENU_ADVENTURE = 13
};

int current_day = 1;
int current_hour = 8;
struct Weather g_weather;
/* ---------- Время ---------- */

static void showTime(void)
{
    printf("\nТекущее время: День %d, %d : 00 \n", current_day, current_hour);
}

/* Ждать: промотать вперёд, но не дальше ближайших 02:00 */
static void waitTime(void)
{
    printf("\nСколько часов ждать? (минимум 1)\n");
    int hours = safeInt();
    if (hours < 1) {
        printf("Нужно подождать хотя бы 1 час.\n");
        return;
    }

    /* Сколько часов осталось до 02:00 */
    int now = current_hour;
    int maxWait;
    if (now < 2) {
        maxWait = 2 - now;            /* до 02:00 сегодня */
    }
    else if (now >= 2 && now < 8) {
        printf("Сейчас ночь, фермер должен спать!\n");
        return;
    }
    else {
        maxWait = (24 - now) + 2;     /* до 02:00 следующего дня */
    }

    if (hours > maxWait) {
        printf("Нельзя ждать дальше 02:00 ночи! Максимум можно подождать %d ч.\n", maxWait);
        hours = maxWait;
    }

    int dayBefore = current_day;
    current_hour += hours;
    while (current_hour >= 24) {
        current_hour -= 24;
        current_day++;
    }
    if (current_day != dayBefore)
        changeWeather(&g_weather);

    printf("\nТекущее время: День %d, %d : 00 \n", current_day, current_hour);
    printWeather(&g_weather);
}

/* Лечь спать: следующий день, 8:00, полное восстановление */
static void sleepPlayer(struct Player* p)
{
    current_day++;
    current_hour = 8;
    changeWeather(&g_weather);
    restPlayer(p);
    printf("\nФермер проснулся! День %d, 8:00\n", current_day);
    printWeather(&g_weather);
}

/* ---------- Жители ---------- */

static void checkVillagers(void)
{
    FILE* f = fopen("input.txt", "r");
    if (f == NULL) {
        printf("\nОшибка: не удалось открыть файл input.txt\n");
        return;
    }

    char npc_names[MAX_NPCS][MAX_NAME_LEN];
    char npc_locations[MAX_NPCS][MAX_NAME_LEN];
    int npc_count = 0;

    char line[LINE_LEN];
    while (fgets(line, sizeof(line), f) != NULL) {
        line[strcspn(line, "\r\n")] = '\0';
        if (line[0] == '\0') continue;

        char name_buf[MAX_NAME_LEN];
        int start_h, end_h;
        char loc_buf[MAX_NAME_LEN];

        if (sscanf(line, "%31[^;];%d;%d;%31[^\n]", name_buf, &start_h, &end_h, loc_buf) != 4)
            continue;

        int idx = -1;
        for (int i = 0; i < npc_count; i++) {
            if (strcmp(npc_names[i], name_buf) == 0) { idx = i; break; }
        }

        if (idx == -1) {
            if (npc_count >= MAX_NPCS) continue;
            idx = npc_count++;
            strncpy(npc_names[idx], name_buf, MAX_NAME_LEN - 1);
            npc_names[idx][MAX_NAME_LEN - 1] = '\0';
            strcpy(npc_locations[idx], "[Спит дома]");
        }

        int is_active = 0;
        if (start_h <= end_h) {
            if (current_hour >= start_h && current_hour < end_h) is_active = 1;
        }
        else {
            if (current_hour >= start_h || current_hour < end_h) is_active = 1;
        }

        if (is_active) {
            strncpy(npc_locations[idx], loc_buf, MAX_NAME_LEN - 1);
            npc_locations[idx][MAX_NAME_LEN - 1] = '\0';
        }
    }
    fclose(f);

    FILE* fout = fopen("output.txt", "w");
    if (fout == NULL) {
        printf("\nОшибка: не удалось создать файл output.txt\n");
        return;
    }

    fprintf(fout, "Сводка по деревне (День %d, %d:00):\n", current_day, current_hour);
    printf("Сводка по деревне (День %d, %d:00):\n", current_day, current_hour);
    for (int i = 0; i < npc_count; i++) {
        fprintf(fout, "%s — %s\n", npc_names[i], npc_locations[i]);
        printf("%s — %s\n", npc_names[i], npc_locations[i]);
    }
    fclose(fout);

    printf("\nРасписание жителей успешно сохранено в output.txt!\n");
}

/* ---------- Меню ---------- */

static void printMenu(struct Player* p)
{
    printf("\n==== Меню ====\n");
    if (p != NULL)
        printf("Здравствуйте, %s!\n", p->name);
    else
        printf("Персонаж ещё не создан.\n");
    printf("Введите номер действия:\n");
    printf(" 1. Создать / пересоздать персонажа.\n");
    printf(" 2. Карточка персонажа.\n");
    printf(" 3. Посмотреть на часы.\n");
    printf(" 4. Пропустить время (Ждать).\n");
    printf(" 5. Лечь спать (Отдых).\n");
    printf(" 6. Посмотреть инвентарь.\n");
    printf(" 7. Положить предмет в слот.\n");
    printf(" 8. Выбросить предмет.\n");
    printf(" 9. Любимый ресурс.\n");
    printf("10. Поиск предмета в инвентаре.\n");
    printf("11. Записать состояние в дневник фермера.\n");
    printf("12. Проверить расположение жителей.\n");
    printf("13. Отправиться в приключение.\n");
    printf(" 0. Выход.\n\n");
}

int main(void)
{
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);

    loadItemNames(item_names, "items.txt");
    srand((unsigned int)time(NULL));
    initWeather(&g_weather);

    struct Player* player = NULL;
    int choice;

    do {
        printMenu(player);
        choice = safeInt();

        switch (choice) {

        case MENU_EXIT:
            printf("\nВыход...\n");
            break;

        case MENU_CREATE:
            if (player != NULL) {
                printf("Персонаж уже существует! Точно удалить его и создать нового? (1 - да, 0 - нет): ");
                int ans = safeInt();
                if (ans != 1) {
                    printf("Отмена создания.\n");
                    break;
                }
                destroyPlayer(&player);
            }
            player = createPlayer();
            break;

        case MENU_CARD:
            if (player == NULL) {
                printf("Персонаж ещё не создан!\n");
                break;
            }
            showPlayerCard(player, current_day, current_hour);
            break;

        case MENU_CLOCK:
            showTime();
            break;

        case MENU_WAIT:
            if (player == NULL) { printf("Персонаж ещё не создан!\n"); break; }
            waitTime();
            break;

        case MENU_SLEEP:
            if (player == NULL) { printf("Персонаж ещё не создан!\n"); break; }
            sleepPlayer(player);
            break;

        case MENU_INVENTORY:
            if (player == NULL) { printf("Персонаж ещё не создан!\n"); break; }
            show_inventory(player);
            break;

        case MENU_PUT:
            if (player == NULL) { printf("Персонаж ещё не создан!\n"); break; }
            put_item(player);
            break;

        case MENU_THROW:
            if (player == NULL) { printf("Персонаж ещё не создан!\n"); break; }
            throw_item(player);
            break;

        case MENU_FAV:
            if (player == NULL) { printf("Персонаж ещё не создан!\n"); break; }
            fav_item(player);
            break;

        case MENU_SEARCH:
            if (player == NULL) { printf("Персонаж ещё не создан!\n"); break; }
            search_item(player);
            break;

        case MENU_DIARY:
            if (player == NULL) { printf("Персонаж ещё не создан!\n"); break; }
            write_diary(player, current_day, current_hour);
            break;

        case MENU_VILLAGERS:
            checkVillagers();
            break;

        case MENU_ADVENTURE:
            if (player == NULL) {
                printf("Сначала создайте персонажа!\n");
                break;
            }
            startAdventure(player, &current_day, &current_hour, &g_weather);
            break;

        default:
            printf("Нет такого пункта меню.\n");
            break;
        }

    } while (choice != MENU_EXIT);

    if (player != NULL)
        destroyPlayer(&player);

    return 0;
}