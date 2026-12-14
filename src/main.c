#include <stdio.h>
#include <windows.h>
#include <locale.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NPCS 50
#define LINE_LEN 128
#define MAX_NAME_LEN 32
#define INV_SLOTS 10
#define MAX_ITEMS 10

const char names[MAX_ITEMS][MAX_NAME_LEN] = {"Пусто", "Дерево", "Камень", "Семена", "Железо",
							  "Золото", "Алмаз", "Монета", "Факел", "Коса"};
char item_names[MAX_ITEMS][MAX_NAME_LEN];

int current_day = 1;
int current_hour = 8;
int inventory[INV_SLOTS] = { 0, 1, 1, 0, 0, 0, 0, 0, 0, 0 };		// Инициализация основных переменных

char name[MAX_NAME_LEN];


int rand_in_range(int min_num, int max_num)
{
	return min_num + rand() % (max_num - min_num + 1);	
}

void fillDefaultNames(char item_names[MAX_ITEMS][MAX_NAME_LEN])
{
	for (int i = 0; i < MAX_ITEMS; i++) // Перебор строк
	{
		strncpy(item_names[i], names[i], MAX_NAME_LEN - 1);
		item_names[i][MAX_NAME_LEN - 1] = '\0'; // В конце добавляем '\0'
	}
}

int loadItemNames(char item_names[MAX_ITEMS][MAX_NAME_LEN], const char* filename)
{
	// Сначала заполняем стандартными (names) - так программа не упадет ни при каких проблемах с файлом
	fillDefaultNames(item_names);

	FILE *f = fopen(filename, "r");
	if (f == NULL) 
	{
		printf("Предупреждение: файл %s не найден. Используются названия по умолчанию.\n", filename);
		return 0;
	}

	char line[LINE_LEN];
	int line_no = 0; // Для ошибок

	while (fgets(line, sizeof(line), f) != NULL)
	{
		line_no++;
		line[strcspn(line, "\r\n")] = '\0'; // Убираем '\n' и '\r' (если файл с Windows) 

		if (line[0] == '\0') continue; // Пропускаем пустые строки

		int id;
		char name[MAX_NAME_LEN];

		// %d - ID, потом пробел, потом всё до конца строки (максимум 31 символ)
		if (sscanf(line, "%d %31[^\n]", &id, name) != 2 || id < 0 || id >= MAX_ITEMS)
			// != 2 - пока считываются 2 значения (id и names). id < 0 || id >= MAX_ITEMS - пока id (0-9)
		{
			printf("Ошибка: строка %d в %s не считана - пропущена.\n", line_no, filename);
			continue;
		}

		strncpy(item_names[id], name, MAX_NAME_LEN - 1); // Закидываем
		item_names[id][MAX_NAME_LEN - 1] = '\0'; // В конце добавляем '\0'
	}

	fclose(f); // Закрываем файл
	return 1;
	printf("Текст взят из файла");
}

void items_id()
{
	printf("0 - Ничего \n1 - Дерево \n2 - Камень \n3 - Семена \n4 - Железо \n5 - Золото \n6 - Алмаз \n7 - Монета \n8 - Факел \n9 - Коса \n\n");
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

void print_menu()
{
	printf("\nЗдравствуйте, %s!\n", name);
	printf("\n====Меню====\n");
	printf("Введите номер действия:\n");
	printf("1. Посмотреть на часы.\n");
	printf("2. Поработать.\n");
	printf("3. Посмотреть инвентарь.\n");
	printf("4. Положить предмет в слот.\n");
	printf("5. Выбросить предмет.\n");
	printf("6. Любимый ресурс.\n");
	printf("7. Поиск предмета в инвентаре.\n");
	printf("8. Записать состояние в дневник фермера.\n");
	printf("9. Проверить расположение жителей.\n");
	printf("10. Отправиться в приключение.\n");
	printf("0. Выход\n\n");
}

void show_time()
{
	printf("\nТекущее время: День %d, %d : 00 \n", current_day, current_hour);
}

void work()
{
	int hours;
	printf("\nСколько часов работать?\n");
	hours = safeInt();
	current_day = current_day + (current_hour + hours) / 24;
	current_hour = (current_hour + hours) % 24;
	printf("\nТекущее время: День %d, %d : 00 \n", current_day, current_hour);
}

void show_inventory()
{
	printf("\n====Инвентарь====\n");
	for (int i = 0; i < INV_SLOTS; i++) {
		printf("Слот %d: [%d] - %s\n", i, inventory[i], item_names[inventory[i]]);
	}
}

void put_item()
{
	printf("\nВыберите индекс слота 0-%d\n\n", INV_SLOTS - 1);

	int index = safeInt();

	if (index < 0 || index >= INV_SLOTS)
	{
		printf("\nОшибка! Такого слота не существует\n");
		return;
	}

	printf("\nВыберите предмет\n\n");
	items_id();
	int id = safeInt();

	if (id == 0)
	{
		printf("\nЗачем ложить в слот \"Ничего\", если можно выкинуть предмет, ты дурак?\n");
		return;
	}
	if (id < 0 || id >= MAX_ITEMS)
	{
		printf("\nНеверный ID предмета\n");
		return;
	}

	inventory[index] = id;
	printf("\nПредмет \"%s\" положен в слот [%d]\n", item_names[id], index);
	return;
}

void throw_item()
{
	printf("\nВыберите индекс слота 0-%d\n\n", INV_SLOTS - 1);

	int indexdel = safeInt();

	if (indexdel < 0 || indexdel >= INV_SLOTS)
	{
		printf("\nОшибка! Такого слота не существует\n");
		return;
	}

	inventory[indexdel] = 0;
	printf("\nСлот %d очищен!\n", indexdel);
}

void fav_item() 
{
	int counts[MAX_ITEMS] = { 0 };
	int bestId = 0;

	for (int i = 0; i < INV_SLOTS; i++) {
		int id = inventory[i];
		if (id == 0) continue;               // пустые слоты не считаем
		counts[id]++;
		if (counts[id] > counts[bestId]) bestId = id;
	}

	if (bestId == 0) {
		printf("\nИнвентарь пуст.\n");
	}
	else {
		printf("\nСамый частый предмет: [%d] - %s, занимает слотов: %d\n", bestId, item_names[bestId], counts[bestId]);
	}
}

void ask_name()
{
	do {
		printf("Ваше имя: ");
		readLine(name, sizeof(name));
		if (strlen(name) == 0)
			printf("Имя не должно быть пустым!\n");
	} while (strlen(name) == 0 && !feof(stdin));
}

void search_item()
{
	char item_choice[MAX_NAME_LEN];
	printf("Введите название предмета: ");
	readLine(item_choice, sizeof(item_choice));

	if (item_choice[0] == '\0') { printf("Нужно было что-то ввести...\n"); return;}

	int id = -1; // пока перебираем варианты
	for (int i = 0; i < MAX_ITEMS; i++)
		if (strcmp(item_names[i], item_choice) == 0) { id = i; break; }

	if (id == -1) { printf("Предмета: \"%s\" - нет в каталоге!\n", item_choice); return; }

	int count = 0;
	for (int num = 0; num < INV_SLOTS; num++)
		if (inventory[num] == id) count++;

	
	if (count == 1) printf("Предмет: \"%s\" - содержится в слоте: ", item_choice);
	else printf("Предмет: \"%s\" - содержится в слотах: ", item_choice);

	// Вывод номеров
	int printed = 0;
	for (int num = 0; num < INV_SLOTS; num++)
	{
		if (inventory[num] != id) continue; 

		if (printed > 0) printf(", "); 
		printf("%d", num);
		printed++;
	}
	printf("\n");
}

void write_diary()
{
	FILE* f = fopen("diary.txt", "a");

	if (f == NULL) { printf("Ошибка открытия файла\n"); return; }

	fprintf(f, "Фермер: % s \n", name);
	fprintf(f, "Время: День %d, %d:00\n", current_day, current_hour);
	fprintf(f, "Инвентарь:\n");

	// Выводим инвентарь
	for (int i = 0; i < INV_SLOTS; i++) // Перебор слотов
	{
		int id = inventory[i];
		if (id >= 0 && id < MAX_ITEMS)
			fprintf(f, "  Слот %d: %s\n", i, item_names[id]);
	}

	fprintf(f, "\n"); // Пустая строка между записями
	fclose(f);
	printf("Запись добавлена\n");
	printf("Фермер: % s \nВремя: День %d, %d:00\nИнвентарь:\n", name, current_day, current_hour);
	for (int i = 0; i < INV_SLOTS; i++)
	{
		int id = inventory[i];
		if (id >= 0 && id < MAX_ITEMS)
			printf("  Слот %d: %s\n", i, item_names[id]);
	}
}

void check_villagers()
{
	FILE* f = fopen("input.txt", "r");
	if (f == NULL)
	{
		printf("\nОшибка: не удалось открыть файл input.txt\n");
		return;
	}

	char npc_names[MAX_NPCS][MAX_NAME_LEN];      // Список уникальных жителей
	char npc_locations[MAX_NPCS][MAX_NAME_LEN];   // Их текущие локации
	int npc_count = 0;

	char line[LINE_LEN];
	while (fgets(line, sizeof(line), f) != NULL)
	{
		line[strcspn(line, "\r\n")] = '\0';
		if (line[0] == '\0') continue;

		char name_buf[MAX_NAME_LEN];
		int start_h, end_h;
		char loc_buf[MAX_NAME_LEN];

		
		if (sscanf(line, "%31[^;];%d;%d;%31[^\n]", name_buf, &start_h, &end_h, loc_buf) != 4)
		{
			continue; // Пропускаем некорректные строки
		}

		// Ищем, встречался ли этот житель раньше в файле
		int idx = -1;
		for (int i = 0; i < npc_count; i++)
		{
			if (strcmp(npc_names[i], name_buf) == 0)
			{
				idx = i;
				break;
			}
		}

		// Если житель встретился впервые — добавляем в список со статусом по умолчанию
		if (idx == -1)
		{
			if (npc_count >= MAX_NPCS) continue; // Защита от переполнения
			idx = npc_count++;
			strncpy(npc_names[idx], name_buf, MAX_NAME_LEN - 1);
			npc_names[idx][MAX_NAME_LEN - 1] = '\0';
			strcpy(npc_locations[idx], "[Спит дома]");
		}

		// Проверяем, попадает ли current_hour в интервал [start_h, end_h)
		int is_active = 0;
		if (start_h <= end_h)
		{
			// Обычный дневной интервал (например, с 8 до 16)
			if (current_hour >= start_h && current_hour < end_h)
				is_active = 1;
		}
		else
		{
			// Ночной переход через полночь (например, с 22 до 4)
			if (current_hour >= start_h || current_hour < end_h)
				is_active = 1;
		}

		// Если время совпало — обновляем локацию жителя
		if (is_active)
		{
			strncpy(npc_locations[idx], loc_buf, MAX_NAME_LEN - 1);
			npc_locations[idx][MAX_NAME_LEN - 1] = '\0';
		}
	}
	fclose(f);

	// Записываем итоговую сводку в output.txt
	FILE* fout = fopen("output.txt", "w");
	if (fout == NULL)
	{
		printf("\nОшибка: не удалось создать файл output.txt\n");
		return;
	}

	fprintf(fout, "Сводка по деревне (День %d, %d:00):\n", current_day, current_hour);
	printf("Сводка по деревне (День %d, %d:00):\n", current_day, current_hour);
	for (int i = 0; i < npc_count; i++)
	{
		fprintf(fout, "%s — %s\n", npc_names[i], npc_locations[i]);
		printf("%s — %s\n", npc_names[i], npc_locations[i]);
	}
	fclose(fout);

	printf("\nРасписание жителей успешно сохранено в output.txt!\n");
}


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
		if (cell != '#' && cell != 'T' && cell != 'R')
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
							map[y][x] = (rand_in_range(0, 1) == 0) ? 'T' : 'R';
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
			printf("Под ногами: [%c] | U - вверх | D - выход (Q) | ^ - руна\n", underPlayer);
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

			if (target == '#' || target == 'T' || target == 'R')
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

/* =========== Мейн(основа программы) =========== */

int main()
{	
	SetConsoleOutputCP(65001); //Без этого вместо русских букв консоль пугает страшными символами
	SetConsoleCP(65001);
	ask_name();
	loadItemNames(item_names, "items.txt");
	int choice;
	srand((unsigned int)time(NULL));

	do {
		print_menu();

		choice = safeInt();

		switch (choice) {

		case 0:
			printf("\nВыход...");
			break;

		case 1:		//Посмотреть на часы
			show_time();
			break;

		case 2:		//Поработать
			work();
			break;

		case 3:		//Посмотреть инвентарь
			show_inventory();
			break;

		case 4:		//Положить предмет в слот
			put_item();
			break;

		case 5:		//Выбросить предмет
			throw_item();
			break;

		case 6:		//Любимый ресурс Вариант 7
			fav_item();
			break;
		
		case 7:		//Поиск предмета в инвентаре по названию
			search_item();
			break;

		case 8:
			write_diary();	//Сделать записку в дневник
			break;

		case 9:
			check_villagers(); //Проверить расположение жителей и записать в output.txt
			break;

		case 10:
			startAdventure();  //Отправиться в приключение
			break;

		default:
			printf("Нет такого пункта меню.\n"); //На случай введения цифры не соответствующей какому-либо пункту меню
			break;

		}
	} while (choice != 0);


	return 0;
}