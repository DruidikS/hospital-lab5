#include <stdio.h>
#include "hospital.h"

int main(void) {
	hospital h = {NULL, NULL, 0};
	loadFromFile(&h, DB_FILE);
	int choice;

	while (1) {
		printMenu();

		if (scanf("%d", &choice) != 1) {
			printf("Ошибка ввода. Введите число.\n");
			cleanInputBuffer();
			continue;
		}

		cleanInputBuffer();

		switch (choice) {

			case 1:
				printf("\n--- Текущая база ---\n");
				printHospital(&h);
				break;

			case 2: {
				int id, age, ward;
				char name[50];
				char diagnosis[50];
				char date[11];

				printf("Введите ID пациента: ");
				if (scanf("%d", &id) != 1) {
					cleanInputBuffer();
					break;
				}
				cleanInputBuffer();

				readLine("Введите ФИО: ", name, sizeof(name));

				printf("Введите возраст: ");
				if (scanf("%d", &age) != 1) {
					cleanInputBuffer();
					break;
				}
				cleanInputBuffer();

				readLine("Введите диагноз: ", diagnosis, sizeof(diagnosis));
				printf("Введите номер палаты: ");

				if (scanf("%d", &ward) != 1) {
					cleanInputBuffer();
					break;
				}
				cleanInputBuffer();

				readLine("Введите дату поступления (ДД.ММ.ГГГГ): ", date, sizeof(date));

				appendPatient(&h, id, name, age, diagnosis, ward, date);
				saveToFile(&h, DB_FILE);
				printf("Пациент \"%s\" добавлен\n", name);
				break;
			}

			case 3: {
				int index;
				printf("Введите индекс пациента для удаления: ");

				if (scanf("%d", &index) == 1) {
					delPatient(&h, index);
					saveToFile(&h, DB_FILE);
				}
				else {
					printf("Ошибка ввода индекса\n");
					cleanInputBuffer();
				}
				break;
			}

			case 4:
				printf("Количество пациентов: %d\n", lengthHospital(&h));
				break;

			case 5: {
				char searchDiagnosis[50];
				int searchWard;

				readLine("Введите диагноз для поиска: ", searchDiagnosis, sizeof(searchDiagnosis));
				printf("Введите номер палаты: ");
				if (scanf("%d", &searchWard) != 1) {
					cleanInputBuffer();
					break;
				}
				cleanInputBuffer();

				searchPatient(&h, searchDiagnosis, searchWard);
				break;
			}

			case 6: {
				int index;
				printf("Введите индекс пациента для редактирования: ");

				if (scanf("%d", &index) != 1) {
					cleanInputBuffer();
					break;
				}
				cleanInputBuffer();

				patient* p = getPatient(&h, index);

				if (!p) {
					printf("Пациент с таким индексом не найден\n");
					break;
				}

				printf("Редактируем: %s (ID: %d, %d лет, %s, палата %d, %s)\n",
				p->name, p->id, p->age, p->diagnosis, p->ward, p->date);

				printf("Введите новый ID: ");
				if (scanf("%d", &p->id) != 1) {
					printf("Некорректный ID. Оставлено старое значение\n");
				}
				cleanInputBuffer();

				readLine("Введите новое ФИО: ", p->name, sizeof(p->name));

				printf("Введите новый возраст: ");
				if (scanf("%d", &p->age) != 1) {
					printf("Некорректный возраст. Оставлено старое значение\n");
				}
				cleanInputBuffer();

				readLine("Введите новый диагноз: ", p->diagnosis, sizeof(p->diagnosis));

				printf("Введите новый номер палаты: ");
				if (scanf("%d", &p->ward) != 1) {
					printf("Некорректная палата. Оставлено старое значение\n");
				}
				cleanInputBuffer();

				readLine("Введите новую дату: ", p->date, sizeof(p->date));

				saveToFile(&h, DB_FILE);
				printf("Пациент изменён!\n");
				break;
			}

			case 0:
				saveToFile(&h, DB_FILE);
				freeHospital(&h);
				printf("Выход из программы...\n");
				return 0;

			default:
                		printf("Неизвестный пункт меню\n");
		}
	}
}
