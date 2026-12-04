#include "patient.h"
#include <stdio.h>

#define DB_FILE "hospital.txt"

static void clear_input(void) {
    	int c;
    	while ((c = getchar()) != '\n' && c != EOF) {}
}

int main(void) {
    	PatientDB db;
    	db_init(&db);
    	db_load(&db, DB_FILE);

    	int running = 1;
    	while (running) {
        	printf("\n1. Show all\n");
        	printf("2. Add\n");
        	printf("3. Search by diagnosis\n");
        	printf("4. Search by ward\n");
        	printf("5. Edit\n");
        	printf("6. Delete\n");
        	printf("7. Save & exit\n");
        	printf("> ");

        	int choice;
        	if (scanf("%d", &choice) != 1) { clear_input(); continue; }

        	switch (choice) {
            		case 1: db_print(&db); break;
            		case 2: db_add(&db); break;
            		case 3: {
                		char q[DIAG_LEN];
                		printf("Diagnosis: "); scanf(" %99[^\n]", q);
                		db_search_by_diagnosis(&db, q);
                		break;
            	}
            	case 4: {
                	int w;
                	printf("Ward: "); scanf("%d", &w);
                	db_search_by_ward(&db, w);
                	break;
            	}
            	case 5: {
                	int id;
                	printf("ID: "); scanf("%d", &id);
                	db_edit(&db, id);
                	break;
            	}
            	case 6: {
                	int id;
                	printf("ID: "); scanf("%d", &id);
                	db_remove(&db, id);
                	break;
            	}
            	case 7:
                	db_save(&db, DB_FILE);
                	running = 0;
                	break;
            	default: printf("No such item.\n");
        	}
    	}
    	db_free(&db);
    	return 0;
}
