#ifndef KARTING_H
#define KARTING_H

#include <stdio.h>

#define NAME_LEN 50

typedef struct {
    char name[NAME_LEN];
    float price;
    int max_speed;
} Kart;

typedef struct {
    Kart *data;
    size_t size;
} KartDB;

/* Работа с базой */
void init_db(KartDB *db);
void free_db(KartDB *db);

/* Файл */
void load_db(KartDB *db, const char *filename);
void save_db(KartDB *db, const char *filename);

/* Операции */
void print_db(const KartDB *db);
void add_kart(KartDB *db);
void delete_kart(KartDB *db);
void edit_kart(KartDB *db);
void search_kart(const KartDB *db);

/* Меню */
void menu();

#endif
