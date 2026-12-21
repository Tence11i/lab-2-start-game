#include "utils.h"

void clearscreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

int rand_in_range(int min_num, int max_num)
{
    return min_num + rand() % (max_num - min_num + 1);
}

int safeInt(void)
{
    int x;
    while (scanf("%d", &x) != 1) {
        printf("Ошибка, введите число: \n");
        int c;
        while ((c = getchar()) != '\n' && c != EOF);
    }
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
    return x;
}

void readLine(char* buf, size_t size)
{
    if (fgets(buf, (int)size, stdin) == NULL) {
        buf[0] = '\0';
        return;
    }

    size_t len = strcspn(buf, "\n");
    if (buf[len] == '\n')
        buf[len] = '\0';
    else {
        int c;
        while ((c = getchar()) != '\n' && c != EOF);
    }
}

/* ---------- CLI ---------- */

void printCliHelp(void)
{
    printf("Использование: game [ключи] [файл_сохранения]\n\n");
    printf("Ключи:\n");
    printf("  --load <файл>   загрузить указанное сохранение;\n");
    printf("  --seed <число>  зафиксировать зерно генератора srand(число);\n");
    printf("  --godmode       бесконечная выносливость и HP, рекорды не сохраняются;\n");
    printf("  --name <имя>    имя для создаваемого персонажа;\n");
    printf("  --help          вывести эту справку и завершить работу.\n\n");
    printf("Пример:\n  game --load save.txt --seed 42 --name Фермер\n");
}

int parseCli(int argc, char* argv[], struct CliOptions* opt)
{
    if (opt == NULL) return 0;

    memset(opt, 0, sizeof(*opt));

    for (int i = 1; i < argc; i++) {
        const char* a = argv[i];

        if (strcmp(a, "--help") == 0 || strcmp(a, "-h") == 0) {
            opt->want_help = 1;
            return 1;
        }
        else if (strcmp(a, "--load") == 0) {
            if (i + 1 >= argc) {
                printf("Ошибка: после --load нужно указать имя файла.\n");
                return 0;
            }
            opt->load_file = argv[++i];
        }
        else if (strncmp(a, "--load=", 7) == 0) {
            opt->load_file = a + 7;
        }
        else if (strcmp(a, "--seed") == 0) {
            if (i + 1 >= argc) {
                printf("Ошибка: после --seed нужно указать число.\n");
                return 0;
            }
            opt->has_seed = 1;
            opt->seed = (unsigned int)strtoul(argv[++i], NULL, 10);
        }
        else if (strncmp(a, "--seed=", 7) == 0) {
            opt->has_seed = 1;
            opt->seed = (unsigned int)strtoul(a + 7, NULL, 10);
        }
        else if (strcmp(a, "--godmode") == 0) {
            opt->godmode = 1;
        }
        else if (strcmp(a, "--name") == 0) {
            if (i + 1 >= argc) {
                printf("Ошибка: после --name нужно указать имя.\n");
                return 0;
            }
            opt->has_name = 1;
            strncpy(opt->name, argv[++i], CLI_NAME_LEN - 1);
            opt->name[CLI_NAME_LEN - 1] = '\0';
        }
        else if (strncmp(a, "--name=", 7) == 0) {
            opt->has_name = 1;
            strncpy(opt->name, a + 7, CLI_NAME_LEN - 1);
            opt->name[CLI_NAME_LEN - 1] = '\0';
        }
        else if (a[0] != '-') {
            /* Совместимость: одиночный путь без ключа = файл загрузки */
            if (opt->load_file == NULL)
                opt->load_file = a;
            else {
                printf("Ошибка: лишний аргумент \"%s\".\n", a);
                return 0;
            }
        }
        else {
            printf("Ошибка: неизвестный ключ \"%s\".\n", a);
            return 0;
        }
    }

    return 1;
}