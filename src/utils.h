#ifndef UTILS_H
#define UTILS_H

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define CLI_NAME_LEN 32

struct CliOptions {
    const char* load_file;      /* --load <файл> или просто путь */
    int         has_seed;       /* передан --seed */
    unsigned int seed;          /* значение --seed */
    int         godmode;        /* --godmode */
    int         has_name;       /* передан --name */
    char        name[CLI_NAME_LEN]; /* значение --name */
    int         want_help;      /* --help */
};

int  rand_in_range(int min, int max);
void readLine(char* buf, size_t size);
int  safeInt(void);
void clearscreen(void);

/* Разбор аргументов командной строки */
int  parseCli(int argc, char* argv[], struct CliOptions* opt);
void printCliHelp(void);

#endif