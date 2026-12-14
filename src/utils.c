#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "utils.h"


int rand_in_range(int min_num, int max_num)
{
	return min_num + rand() % (max_num - min_num + 1);
}


int safeInt() //Защита от дурака для ввода чисел
{
	int x;
	while (scanf("%d", &x) != 1) {
		printf("Ошибка, введите число: \n");
		int c;
		while (c = getchar() != '\n' && c != EOF);
	}
	int c;
	while (c = getchar() != '\n' && c != EOF); //дополнительная очистка от \n
	return x;
}


void readLine(char* buf, size_t size)
{
	if (fgets(buf, (int)size, stdin) == NULL)
	{
		buf[0] = '\0';
		return;
	}

	size_t len = strcspn(buf, "\n");
	if (buf[len] == '\n')
		buf[len] = '\0';

	else
	{
		int c;
		while ((c = getchar()) != '\n' && c != EOF);
	}
}