#ifndef HOSPITAL_H
#define HOSPITAL_H

#include <stddef.h>

#define DB_FILE "hospital.bin"

typedef struct patient {
 	int id;
	char name[50];
 	int age;
	char diagnosis[50];
	int ward;
	char date[11];
	struct patient* next;
} patient;

typedef struct hospital {
	patient* first;
	patient* last;
	int n;
} hospital;

int lengthHospital(hospital* list);

patient* getPatient(hospital* list, int index);

void delPatient(hospital* list, int index);
void appendPatient(hospital* list, int id, const char* name, int age, const char* diagnosis, int ward, const char* date);
void printHospital(hospital* list);
void searchPatient(hospital* list, const char* diagnosis, int ward);
void freeHospital(hospital* list);

void saveToFile(hospital* list, const char* filename);
void loadFromFile(hospital* list, const char* filename);

void printMenu(void);
void cleanInputBuffer(void);
void readLine(const char* prompt, char* buffer, size_t size);

#endif
