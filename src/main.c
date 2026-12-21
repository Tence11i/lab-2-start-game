#include <windows.h>
#include <locale.h>
#include <time.h>
#include <stdlib.h>
#include "map.h"
#include "player.h"
#include "utils.h"
#include "entity.h"
#include "save.h"

#define MAX_NPCS 50
#define LINE_LEN 128

/* Перечисление пунктов меню */

enum CharMenu {
    MENU_CREATE = 1,
    MENU_LOAD = 2,
    MENU_SAVE = 3,
    MENU_SHOWCARD = 4,
    MENU_SHOWSTATS = 5
};

enum MenuOption {
    MENU_EXIT = 0,
    MENU_CHAR = 1,
    MENU_TIME = 2,
    MENU_INVENTORY = 3,
    MENU_DIARY = 4,
    MENU_VILLAGERS = 5,
    MENU_ADVENTURE = 6
};

enum InvMenu {
    MENU_SHOWINVENTORY = 1,
    MENU_PUTITEM = 2,
    MENU_THROWITEM = 3,
    MENU_FAVITEM = 4,
    MENU_SEARCHITEM = 5
};

enum TimeMenu {
    MENU_SHOWTIME = 1,
    MENU_WAIT = 2,
    MENU_REST = 3
};

struct Weather g_weather;


/* ---------- Жители ---------- */

static void checkVillagers(struct Player* p)
{
    if (p == NULL) {
        printf("Персонаж ещё не создан!\n");
        return;
    }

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
            if (p->current_hour >= start_h && p->current_hour < end_h) is_active = 1;
        }
        else {
            if (p->current_hour >= start_h || p->current_hour < end_h) is_active = 1;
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

    fprintf(fout, "Сводка по деревне (День %d, %d:00):\n", p->current_day, p->current_hour);
    printf("Сводка по деревне (День %d, %d:00):\n", p->current_day, p->current_hour);
    for (int i = 0; i < npc_count; i++) {
        fprintf(fout, "%s — %s\n", npc_names[i], npc_locations[i]);
        printf("%s — %s\n", npc_names[i], npc_locations[i]);
    }
    fclose(fout);

    printf("\nРасписание жителей успешно сохранено в output.txt!\n");
}

/* ---------- Меню ---------- */

static void printCharMenu()
{
    printf("\n==== Меню Персонажа ====\n");
    printf(" 1. Создать / Пересоздать персонажа.\n");
    printf(" 2. Загрузить персонажа.\n");
    printf(" 3. Сохранить персонажа.\n");
    printf(" 4. Карточка персонажа.\n");
    printf(" 5. Показать статистику.\n");
}

static void printInvMenu()
{
    printf("\n==== Меню Управления Инвентарём ====\n");
    printf(" 1. Посмотреть инвентарь.\n");
    printf(" 2. Положить предмет в слот.\n");
    printf(" 3. Выбросить предмет.\n");
    printf(" 4. Любимый ресурс.\n");
    printf(" 5. Поиск предмета в инвентаре.\n");
}

static void printTimeMenu()
{
    printf("\n==== Меню Управления Временем ====\n");
    printf(" 1. Посмотреть на часы.\n");
    printf(" 2. Пропустить время(ждать)\n");
    printf(" 3. Отдых(лечь спать)\n");
}

static void printMenu(struct Player* p)
{
    printf("\n==== Меню ====\n");
    if (p != NULL)
        printf("Здравствуйте, %s!\n", p->name);
    else
        printf("Персонаж ещё не создан.\n");
    printf("Введите номер действия:\n");
    printf(" 1. Меню Персонажа.\n");
    printf(" 2. Меню Управления Временем.\n");
    printf(" 3. Меню Управления Инвентарём.\n");
    printf(" 4. Записать состояние в дневник фермера.\n");
    printf(" 5. Проверить расположение жителей.\n");
    printf(" 6. Отправиться в приключение.\n");
    printf(" 0. Выход.\n\n");
}

int main(int argc, char* argv[])
{
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);

    struct CliOptions cli;
    if (!parseCli(argc, argv, &cli)) {
        printf("\nЗапуск отменён. Используйте --help для справки.\n");
        return 1;
    }
    if (cli.want_help) {
        printCliHelp();
        return 0;
    }

    loadItemNames(item_names, "items.txt");
    if (cli.has_seed) {
        srand(cli.seed);
        printf("Зерно генератора зафиксировано: %u\n", cli.seed);
    }
    else {
        srand((unsigned int)time(NULL));
    }
    initWeather(&g_weather);

    struct Player* player = NULL;

    if (cli.load_file != NULL) {
        printf("Загружаем профиль из файла: %s\n", cli.load_file);
        player = loadPlayerFromFile(cli.load_file);
        if (player == NULL)
            printf("Не удалось загрузить профиль, запуск в обычном режиме.\n");
        else if (cli.godmode)
            player->godmode = 1;
    }

    int choice;

    do {
        printMenu(player);
        choice = safeInt();

        switch (choice) {

        case MENU_EXIT:
            printf("\nВыход...\n");  
            break;

        case MENU_CHAR:
        {
            clearscreen();
            printCharMenu();
            int choice_char = safeInt();

            switch (choice_char)
            {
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
                if (cli.has_name)
                    player = createPlayerNamed(cli.name);
                else
                    player = createPlayer();
                if (player != NULL && cli.godmode) {
                    player->godmode = 1;
                    printf("Режим --godmode активен: бесконечные HP/выносливость, рекорды не сохраняются.\n");
                }
                break;

            case MENU_LOAD:
                clearscreen();
                {
                    struct Player* loaded = loadPlayer();
                    if (loaded != NULL) {
                        if (player != NULL)
                            destroyPlayer(&player);
                        player = loaded;
                        if (cli.godmode)
                            player->godmode = 1;
                    }
                }
                break;

            case MENU_SAVE:
                clearscreen();
                if (player == NULL) {
                    printf("Персонаж ещё не создан! Сохранять нечего.\n");
                    break;
                }
                savePlayer(player);
                break;

            case MENU_SHOWCARD:
                clearscreen();
                if (player == NULL) {
                    printf("Персонаж ещё не создан!\n");
                    break;
                }
                showPlayerCard(player, player->current_day, player->current_hour);
                break;

            case MENU_SHOWSTATS:
                clearscreen();
                if (player == NULL) { printf("Персонаж ещё не создан!\n"); break; }
                showStats(player);
                break;

            default:
                clearscreen();
                printf("Нет такого пункта меню.\n");
                break;
            }
            break;
        }

        case MENU_TIME:
        {
            clearscreen();
            printTimeMenu();
            int choice_time = safeInt();
            switch (choice_time)
            {
            case MENU_SHOWTIME:
                clearscreen();
                showTime(player);
                break;
            case MENU_WAIT:
                clearscreen();
                if (player == NULL) { printf("Персонаж ещё не создан!\n"); break; }
                waitTime(player);
                break;
            case MENU_REST:
                clearscreen();
                if (player == NULL) { printf("Персонаж ещё не создан!\n"); break; }
                sleepPlayer(player);
                break;
            }
            break;
        }

        case MENU_INVENTORY:
        {
            clearscreen();
            printInvMenu();
            int choice_inv = safeInt();
            switch (choice_inv)
            {
            case MENU_SHOWINVENTORY:
                clearscreen();
                if (player == NULL) { printf("Персонаж ещё не создан!\n"); break; }
                show_inventory(player);
                break;
            case MENU_PUTITEM:
                clearscreen();
                if (player == NULL) { printf("Персонаж ещё не создан!\n"); break; }
                put_item(player);
                break;
            case MENU_THROWITEM:
                clearscreen();
                if (player == NULL) { printf("Персонаж ещё не создан!\n"); break; }
                throw_item(player);
                break;
            case MENU_FAVITEM:
                clearscreen();
                if (player == NULL) { printf("Персонаж ещё не создан!\n"); break; }
                fav_item(player);
                break;
            case MENU_SEARCHITEM:
                clearscreen();
                if (player == NULL) { printf("Персонаж ещё не создан!\n"); break; }
                search_item(player);
                break;
            }
            break;
        }

        case MENU_DIARY:
            clearscreen();
            if (player == NULL) { printf("Персонаж ещё не создан!\n"); break; }
            write_diary(player, player->current_day, player->current_hour);
            break;

        case MENU_VILLAGERS:
            clearscreen();
            checkVillagers(player);
            break;

        case MENU_ADVENTURE:
            clearscreen();
            if (player == NULL) {
                printf("Сначала создайте персонажа!\n");
                break;
            }
            startAdventure(player, &player->current_day, &player->current_hour, &g_weather);
            break;

        default:
            clearscreen();
            printf("Нет такого пункта меню.\n");
            break;
        }

    } while (choice != MENU_EXIT);

    if (player != NULL)
        destroyPlayer(&player);

    return 0;
}