#include "karting.h"

int main() {
    KartDB db;
    init_db(&db);
    load_db(&db, "karting.dat");

    int choice;
    do {
        menu();
        scanf("%d", &choice);

        switch (choice) {
            case 1: print_db(&db); break;
            case 2: add_kart(&db); break;
            case 3: delete_kart(&db); break;
            case 4: edit_kart(&db); break;
            case 5: search_kart(&db); break;
        }
    } while (choice != 0);

    save_db(&db, "karting.dat");
    free_db(&db);
    return 0;
}

