#include "patient.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define INITIAL_CAPACITY 4

void db_init(PatientDB *db) {
    	db->data = NULL;
    	db->size = 0;
    	db->capacity = 0;
}

void db_free(PatientDB *db) {
    	free(db->data);
    	db_init(db);
}

static void db_ensure_capacity(PatientDB *db, size_t needed) {
    	if (needed <= db->capacity) {
        	return;
    	}
    	size_t new_cap = db->capacity ? db->capacity * 2 : INITIAL_CAPACITY;
    	while (new_cap < needed) {
        	new_cap *= 2;
    	}
    	Patient *tmp = realloc(db->data, new_cap * sizeof(Patient));
    	if (!tmp) {
        	fprintf(stderr, "no memory\n");
        	exit(1);
    	}
    	db->data = tmp;
    	db->capacity = new_cap;
}

void db_load(PatientDB *db, const char *filename) {
    	FILE *f = fopen(filename, "r");
    	if (!f) {
        	return;
    	}
    	char line[512];
    	while (fgets(line, sizeof(line), f)) {
        	size_t len = strlen(line);
        	while (len > 0 && (line[len - 1] == '\n' || line[len - 1] == '\r')) {
        	    	line[--len] = '\0';
        	}
        	if (len == 0) {
            		continue;
        	}
        	Patient p;
        	if (sscanf(line, "%d|%99[^|]|%d|%99[^|]|%d|%10s",
                	&p.id, p.fullName, &p.age,
               		p.diagnosis, &p.wardNumber, p.admissionDate) == 6) {
            	db_ensure_capacity(db, db->size + 1);
            	db->data[db->size++] = p;
        	}
    	}
    	fclose(f);
}

void db_save(const PatientDB *db, const char *filename) {
    	FILE *f = fopen(filename, "w");
    	if (!f) {
        	fprintf(stderr, "cannot write\n");
        	return;
    	}
    	for (size_t i = 0; i < db->size; i++) {
        	const Patient *p = &db->data[i];
        	fprintf(f, "%d|%s|%d|%s|%d|%s\n",
                	p->id, p->fullName, p->age,
                	p->diagnosis, p->wardNumber, p->admissionDate);
    	}
    	fclose(f);
}

void db_print(const PatientDB *db) {
    	if (db->size == 0) {
    		printf("Empty.\n");
        	return;
    	}
    	printf("%-4s %-20s %-4s %-20s %-6s %-12s\n", "ID", "Name", "Age", "Diagnosis", "Ward", "Date");
    	for (size_t i = 0; i < db->size; i++) {
        	const Patient *p = &db->data[i];
        	printf("%-4d %-20s %-4d %-20s %-6d %-12s\n", p->id, p->fullName, p->age, p->diagnosis, p->wardNumber, p->admissionDate);
    	}
}

static int db_next_id(const PatientDB *db) {
    	int maxId = 0;
    	for (size_t i = 0; i < db->size; i++) {
        	if (db->data[i].id > maxId) {
            		maxId = db->data[i].id;
        	}
    	}
    	return maxId + 1;
}

void db_add(PatientDB *db) {
    	Patient p;
    	p.id = db_next_id(db);

    	printf("Name: ");
    	scanf(" %99[^\n]", p.fullName);
    	printf("Age: ");
    	scanf("%d", &p.age);
    	printf("Diagnosis: ");
    	scanf(" %99[^\n]", p.diagnosis);
    	printf("Ward: ");
    	scanf("%d", &p.wardNumber);
    	printf("Date: ");
    	scanf(" %10s", p.admissionDate);

    	db_ensure_capacity(db, db->size + 1);
    	db->data[db->size++] = p;
    	printf("Added, id=%d\n", p.id);
}

int db_find_by_id(const PatientDB *db, int id) {
    	for (size_t i = 0; i < db->size; i++) {
        	if (db->data[i].id == id) {
            	return (int)i;
        	}
    	}
    	return -1;
}

void db_remove(PatientDB *db, int id) {
    	int idx = db_find_by_id(db, id);
    	if (idx < 0) {
        	printf("Not found.\n");
        	return;
    	}
    	for (size_t i = (size_t)idx; i < db->size - 1; i++) {
        	db->data[i] = db->data[i + 1];
    	}
    	db->size--;
    	printf("Deleted id=%d\n", id);
}

void db_edit(PatientDB *db, int id) {
    	int idx = db_find_by_id(db, id);
    	if (idx < 0) {
        	printf("Not found.\n");
        	return;
    	}
    	Patient *p = &db->data[idx];

    	printf("Name: ");
    	scanf(" %99[^\n]", p->fullName);
    	printf("Age: ");
    	scanf("%d", &p->age);
    	printf("Diagnosis: ");
    	scanf(" %99[^\n]", p->diagnosis);
    	printf("Ward: ");
    	scanf("%d", &p->wardNumber);
    	printf("Date: ");
    	scanf(" %10s", p->admissionDate);
    	printf("Updated.\n");
}

void db_search_by_diagnosis(const PatientDB *db, const char *diagnosis) {
    	int found = 0;
    	for (size_t i = 0; i < db->size; i++) {
        	if (strstr(db->data[i].diagnosis, diagnosis)) {
            	printf("%d | %s | %s\n",
                   	db->data[i].id, db->data[i].fullName, db->data[i].diagnosis);
            	found++;
        	}
    	}
    	if (!found) {
        	printf("Not found.\n");
    	}
}

void db_search_by_ward(const PatientDB *db, int ward) {
    	int found = 0;
    	for (size_t i = 0; i < db->size; i++) {
        	if (db->data[i].wardNumber == ward) {
            	printf("%d | %s | %s\n",
                   	db->data[i].id, db->data[i].fullName, db->data[i].diagnosis);
            	found++;
        	}
    	}
    	if (!found) {
        	printf("Not found.\n");
    	}
}
