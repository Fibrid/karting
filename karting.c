#include "karting.h"
#include <stdlib.h>
#include <string.h>

void init_db(KartDB *db) {
    db->data = NULL;
    db->size = 0;
}

void free_db(KartDB *db) {
    free(db->data);
}

void load_db(KartDB *db, const char *filename) {
    FILE *f = fopen(filename, "rb");
    if (!f) return;

    fread(&db->size, sizeof(size_t), 1, f);
    db->data = malloc(db->size * sizeof(Kart));
    fread(db->data, sizeof(Kart), db->size, f);
    fclose(f);
}

void save_db(KartDB *db, const char *filename) {
    FILE *f = fopen(filename, "wb");
    if (!f) return;

    fwrite(&db->size, sizeof(size_t), 1, f);
    fwrite(db->data, sizeof(Kart), db->size, f);
    fclose(f);
}

void print_db(const KartDB *db) {
    if (db->size == 0) {
        printf("База данных пуста\n");
        return;
    }

    for (size_t i = 0; i < db->size; i++) {
        printf("%zu) Модель: %s | Цена: %.2f | Скорость: %d км/ч\n",
               i + 1, db->data[i].name,
               db->data[i].price,
               db->data[i].max_speed);
    }
}

void add_kart(KartDB *db) {
    db->data = realloc(db->data, (db->size + 1) * sizeof(Kart));

    Kart *k = &db->data[db->size];
    printf("Введите название: ");
    scanf("%49s", k->name);
    printf("Введите цену: ");
    scanf("%f", &k->price);
    printf("Введите максимальную скорость: ");
    scanf("%d", &k->max_speed);

    db->size++;
}

void delete_kart(KartDB *db) {
    size_t index;
    print_db(db);
    printf("Введите номер для удаления: ");
    scanf("%zu", &index);

    if (index == 0 || index > db->size) return;

    for (size_t i = index - 1; i < db->size - 1; i++) {
        db->data[i] = db->data[i + 1];
    }

    db->size--;
    db->data = realloc(db->data, db->size * sizeof(Kart));
}

void edit_kart(KartDB *db) {
    size_t index;
    print_db(db);
    printf("Введите номер для редактирования: ");
    scanf("%zu", &index);

    if (index == 0 || index > db->size) return;

    Kart *k = &db->data[index - 1];
    printf("Новое название: ");
    scanf("%49s", k->name);
    printf("Новая цена: ");
    scanf("%f", &k->price);
    printf("Новая скорость: ");
    scanf("%d", &k->max_speed);
}

void search_kart(const KartDB *db) {
    float max_price;
    int min_speed;

    printf("Максимальная цена: ");
    scanf("%f", &max_price);
    printf("Минимальная скорость: ");
    scanf("%d", &min_speed);

    for (size_t i = 0; i < db->size; i++) {
        if (db->data[i].price <= max_price &&
            db->data[i].max_speed >= min_speed) {
            printf("Найдено: %s | %.2f | %d км/ч\n",
                   db->data[i].name,
                   db->data[i].price,
                   db->data[i].max_speed);
        }
    }
}

void menu() {
    printf("\n--- КАРТИНГ БАЗА ДАННЫХ ---\n");
    printf("1. Показать все машины\n");
    printf("2. Добавить машину\n");
    printf("3. Удалить машину\n");
    printf("4. Редактировать машину\n");
    printf("5. Поиск\n");
    printf("0. Выход\n");
    printf("Выберите пункт: ");
}

