#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "hospital.h"

int lengthHospital(hospital* list) {
	int n = 0;
	patient* current = list->first;
	while (current) {
		current = current->next;
		n++;
	}
	return n;
}

patient* getPatient(hospital* list, int index) {
	if (index < 0 || index >= list->n) return NULL;

	patient* current = list->first;
	for (int i = 0; i < index; i++) {
		current = current->next;
	}
	return current;
}

void delPatient(hospital* list, int index) {
	if (!list->first || index < 0 || index >= list->n) return;

	if (index == 0) {
		patient* temp = list->first;
		list->first = temp->next;
		if (list->first == NULL) {
			list->last = NULL;
		}
		list->n--;
		free(temp);
		return;
	}

	patient* prev = getPatient(list, index - 1);
	if (!prev) return;

	patient* current = prev->next;
	prev->next = current->next;

	if (current == list->last) {
		list->last = prev;
	}
	list->n--;
	free(current);
}

void appendPatient(hospital* list, int id, const char* name, int age, const char* diagnosis, int ward, const char* date) {
	patient* new = (patient*)calloc(1, sizeof(patient));
	if (!new) return;

	new->id = id;
 	strncpy(new->name, name, sizeof(new->name) - 1);
	new->age = age;
	strncpy(new->diagnosis, diagnosis, sizeof(new->diagnosis) - 1);
 	new->ward = ward;
	strncpy(new->date, date, sizeof(new->date) - 1);
	new->next = NULL;

	if (!list->first) {
		list->first = new;
		list->last = new;
	}
	else {
		list->last->next = new;
		list->last = new;
	}
	list->n++;
}

void printHospital(hospital* list) {
	if (!list->first) {
		printf("База пуста\n");
		return;
	}
	patient* current = list->first;
	int index = 0;
	while (current) {
		printf("[%d] ID: %d | %s | %d лет | %s | палата %d | %s\n", index, current->id, current->name, current->age, current->diagnosis, current->ward, current->date);
		current = current->next;
		index++;
	}
}

void printMenu(void) {
	printf("\n=== БОЛЬНИЦА ===\n");
	printf("----- База пациентов -----\n");
	printf("1. Показать всех пациентов\n");
	printf("2. Добавить пациента\n");
	printf("3. Удалить пациента\n");
	printf("4. Узнать количество пациентов\n");
	printf("5. Найти по диагнозу и палате\n");
	printf("6. Редактировать пациента\n");
	printf("0. Выход\n");
}

void saveToFile(hospital* list, const char* filename) {
	FILE* file = fopen(filename, "wb");
	if (!file) return;

	fwrite(&list->n, sizeof(int), 1, file);

	if (list->n > 0) {
		patient* arr = (patient*)malloc(list->n * sizeof(patient));

		if (!arr) {
			fclose(file);
			return;
		}
		patient* current = list->first;
		for (int i = 0; i < list->n && current != NULL; i++) {
			arr[i] = *current;
			arr[i].next = NULL;
			current = current->next;
		}
		fwrite(arr, sizeof(patient), list->n, file);
		free(arr);
	}
	fclose(file);
}

void loadFromFile(hospital* list, const char* filename) {
	FILE* file = fopen(filename, "rb");
	if (!file) return;

	int count = 0;
	if (fread(&count, sizeof(int), 1, file) != 1 || count <= 0) {
		fclose(file);
		return;
	}

	patient* arr = (patient*)malloc(count * sizeof(patient));
	if (!arr) {
		fclose(file);
		return;
	}

	size_t readCount = fread(arr, sizeof(patient), count, file);
	for (size_t i = 0; i < readCount; i++) {
		appendPatient(list, arr[i].id, arr[i].name, arr[i].age, arr[i].diagnosis, arr[i].ward, arr[i].date);
	}

	free(arr);
	fclose(file);
}

void cleanInputBuffer(void) {
	int c;
	while ((c = getchar()) != '\n' && c != EOF) { }
}

void readLine(const char* prompt, char* buffer, size_t size) {
	printf("%s", prompt);
	if (fgets(buffer, size, stdin)) {
		buffer[strcspn(buffer, "\n")] = '\0';
	}
}

void searchPatient(hospital* list, const char* diagnosis, int ward) {
	if (!list->first) {
		printf("База пуста\n");
		return;
	}

	patient* current = list->first;
	int index = 0;
	int found = 0;

	while (current) {
		if (strcmp(current->diagnosis, diagnosis) == 0 && current->ward == ward) {
			printf("[%d] ID: %d | %s | %d лет | %s | палата %d | %s\n", index, current->id, current->name, current->age, current->diagnosis, current->ward, current->date);
			found++;
		}
	current = current->next;
	index++;
	}

	if (found == 0) {
		printf("Пациент не найден\n");
	}
}

void freeHospital(hospital* list) {
	patient* current = list->first;

	while (current) {
		patient* next = current->next;
		free(current);
		current = next;
	}
	list->first = NULL;
	list->last = NULL;
	list->n = 0;
}
