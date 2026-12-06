#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "netflix.h"

void init_db(DB *db) {
    db->head = NULL;
}

void free_db(DB *db) {
    Node *current = db->head;
    while (current != NULL) {
        Node *next = current->next;
        free(current);
        current = next;
    }
    db->head = NULL;
}

void add_movie(DB *db) {
    Node *new_node = (Node*) malloc(sizeof(Node));
    if (new_node == NULL) {
        printf("Ошибка памяти!\n");
        return;
    }

    printf("Введите название: "); scanf(" %[^\n]", new_node->data.title);
    printf("Введите жанр: "); scanf(" %[^\n]", new_node->data.genre);
    printf("Введите рейтинг: "); scanf("%f", &new_node->data.rating);
    new_node->next = NULL;

    if (db->head == NULL) {
        db->head = new_node;
    } else {
        Node *current = db->head;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = new_node;
    }
    printf("Фильм добавлен!\n");
}

void print_movies(DB *db) {
    if (db->head == NULL) {
        printf("База пуста.\n");
        return;
    }

    printf("\nНазвание\t\tЖанр\t\tРейтинг\n");
    Node *current = db->head;
    while (current != NULL) {
        printf("%s\t\t%s\t\t%.1f\n", current->data.title, current->data.genre, current->data.rating);
        current = current->next;
    }
}

void edit_movie(DB *db) {
    char name[MAX_STR];
    printf("Введите название для редактирования: "); scanf(" %[^\n]", name);

    Node *current = db->head;
    while (current != NULL) {
        if (strcmp(current->data.title, name) == 0) {
            printf("Введите новое название: "); scanf(" %[^\n]", current->data.title);
            printf("Введите новый жанр: "); scanf(" %[^\n]", current->data.genre);
            printf("Введите новый рейтинг: "); scanf("%f", &current->data.rating);
            printf("Обновлено!\n");
            return;
        }
        current = current->next;
    }
    printf("Фильм не найден.\n");
}

void delete_movie(DB *db) {
    char name[MAX_STR];
    printf("Введите название для удаления: "); scanf(" %[^\n]", name);

    Node *current = db->head;
    Node *prev = NULL;

    while (current != NULL) {
        if (strcmp(current->data.title, name) == 0) {
            if (prev == NULL) {
                db->head = current->next;
            } else {
                prev->next = current->next;
            }
            free(current);
            printf("Удалено!\n");
            return;
        }
        prev = current;
        current = current->next;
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
        Node *current = db->head;
        while (current != NULL) {
            if (strstr(current->data.title, query) != NULL) {
                printf("%s | %s | %.1f\n", current->data.title, current->data.genre, current->data.rating);
                found = 1;
            }
            current = current->next;
        }
    } else if (choice == 2) {
        printf("Введите жанр: "); scanf(" %[^\n]", query);
        Node *current = db->head;
        while (current != NULL) {
            if (strcmp(current->data.genre, query) == 0) {
                printf("%s | %s | %.1f\n", current->data.title, current->data.genre, current->data.rating);
                found = 1;
            }
            current = current->next;
        }
    }

    if (!found) printf("Ничего не найдено.\n");
}

void load_from_file(DB *db, char *filename) {
    FILE *f = fopen(filename, "r");
    if (f == NULL) return;

    char line[256];
    while (fgets(line, sizeof(line), f)) {
        Node *new_node = (Node*) malloc(sizeof(Node));
        if (new_node == NULL) break;

        char *token = strtok(line, "|");
        if (token == NULL) { free(new_node); continue; }
        strncpy(new_node->data.title, token, MAX_STR - 1);
        new_node->data.title[MAX_STR - 1] = '\0';

        token = strtok(NULL, "|");
        if (token == NULL) { free(new_node); continue; }
        strncpy(new_node->data.genre, token, MAX_STR - 1);
        new_node->data.genre[MAX_STR - 1] = '\0';

        token = strtok(NULL, "|\n");
        if (token == NULL) { free(new_node); continue; }
        new_node->data.rating = atof(token);

        new_node->next = NULL;

        if (db->head == NULL) {
            db->head = new_node;
        } else {
            Node *current = db->head;
            while (current->next != NULL) current = current->next;
            current->next = new_node;
        }
    }
    fclose(f);
}

void save_to_file(DB *db, char *filename) {
    FILE *f = fopen(filename, "w");
    Node *current = db->head;
    while (current != NULL) {
        fprintf(f, "%s|%s|%.1f\n", current->data.title, current->data.genre, current->data.rating);
        current = current->next;
    }
    fclose(f);
}
