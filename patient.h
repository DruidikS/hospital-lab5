#ifndef PATIENT_H
#define PATIENT_H

#include <stddef.h>

#define NAME_LEN 100
#define DIAG_LEN 100
#define DATE_LEN 11

struct Patient {
	int  id;
 	char fullName[NAME_LEN];
    	int  age;
    	char diagnosis[DIAG_LEN];
    	int  wardNumber;
    	char admissionDate[DATE_LEN];
};

typedef struct Patient Patient;

struct PatientDB {
    	struct Patient *data;
    	size_t size;
	size_t capacity;
};

typedef struct PatientDB PatientDB;

void db_init(PatientDB *db);
void db_free(PatientDB *db);
void db_load(PatientDB *db, const char *filename);
void db_save(const PatientDB *db, const char *filename);

void db_print(const PatientDB *db);
void db_add(PatientDB *db);
int  db_find_by_id(const PatientDB *db, int id);
void db_remove(PatientDB *db, int id);
void db_edit(PatientDB *db, int id);

void db_search_by_diagnosis(const PatientDB *db, const char *diagnosis);
void db_search_by_ward(const PatientDB *db, int ward);

#endif
