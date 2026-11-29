#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "netflix.h"

void init_db(DB *db) {
    db->count = 0;
    db->capacity = 2;
    db->items = (Movie*) malloc(db->capacity * sizeof(Movie));
}

void free_db(DB *db) {
    free(db->items);
}

void add_movie(DB *db) {
    if (db->count == db->capacity) {
        db->capacity = db->capacity * 2;
        db->items = (Movie*) realloc(db->items, db->capacity * sizeof(Movie));
    }

    Movie m;
    printf("Введите название: "); scanf(" %[^\n]", m.title);
    printf("Введите жанр: "); scanf(" %[^\n]", m.genre);
    printf("Введите рейтинг: "); scanf("%f", &m.rating);

    db->items[db->count] = m;
    db->count++;
    printf("Фильм добавлен!\n");
}

void print_movies(DB *db) {
    if (db->count == 0) {
        printf("База пуста.\n");
        return;
    }
    printf("\nНазвание\t\tЖанр\t\tРейтинг\n");
    for (int i = 0; i < db->count; i++) {
        printf("%s\t\t%s\t\t%.1f\n", db->items[i].title, db->items[i].genre, db->items[i].rating);
    }
}

void edit_movie(DB *db) {
    char name[MAX_STR];
    printf("Введите название фильма для редактирования: "); scanf(" %[^\n]", name);
    
    for (int i = 0; i < db->count; i++) {
        if (strcmp(db->items[i].title, name) == 0) {
            printf("Введите новое название: "); scanf(" %[^\n]", db->items[i].title);
            printf("Введите новый жанр: "); scanf(" %[^\n]", db->items[i].genre);
            printf("Введите новый рейтинг: "); scanf("%f", &db->items[i].rating);
            printf("Обновлено!\n");
            return;
        }
    }
    printf("Фильм не найден.\n");
}

void delete_movie(DB *db) {
    char name[MAX_STR];
    printf("Введите название фильма для удаления: "); scanf(" %[^\n]", name);
    
    for (int i = 0; i < db->count; i++) {
        if (strcmp(db->items[i].title, name) == 0) {
            // Сдвигаем все элементы влево
            for (int j = i; j < db->count - 1; j++) {
                db->items[j] = db->items[j + 1];
            }
            db->count--;
            printf("Удалено!\n");
            return;
        }
    }
    printf("Фильм не найден.\n");
}

void search_movies(DB *db) {
    int choice;
    printf("1. Поиск по названию\n2. Поиск по жанру\nВыбор: ");
    scanf("%d", &choice);

    char query[MAX_STR];
    int found = 0;

    if (choice == 1) {
        printf("Введите название: "); scanf(" %[^\n]", query);
        for (int i = 0; i < db->count; i++) {
            if (strstr(db->items[i].title, query) != NULL) { // Поиск подстроки
                printf("%s | %s | %.1f\n", db->items[i].title, db->items[i].genre, db->items[i].rating);
                found = 1;
            }
        }
    } else if (choice == 2) {
        printf("Введите жанр: "); scanf(" %[^\n]", query);
        for (int i = 0; i < db->count; i++) {
            if (strcmp(db->items[i].genre, query) == 0) { // Точное совпадение
                printf("%s | %s | %.1f\n", db->items[i].title, db->items[i].genre, db->items[i].rating);
                found = 1;
            }
        }
    }
    
    if (!found) printf("Ничего не найдено.\n");
}

void load_from_file(DB *db, char *filename) {
    FILE *f = fopen(filename, "r");
    if (f == NULL) return;

    Movie m;
    while (fscanf(f, "%[^|]|%[^|]|%f\n", m.title, m.genre, &m.rating) == 3) {
        if (db->count == db->capacity) {
            db->capacity *= 2;
            db->items = (Movie*) realloc(db->items, db->capacity * sizeof(Movie));
        }
        db->items[db->count] = m;
        db->count++;
    }
    fclose(f);
}

void save_to_file(DB *db, char *filename) {
    FILE *f = fopen(filename, "w");
    for (int i = 0; i < db->count; i++) {
        fprintf(f, "%s|%s|%.1f\n", db->items[i].title, db->items[i].genre, db->items[i].rating);
    }
    fclose(f);
}
