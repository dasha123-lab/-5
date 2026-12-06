#ifndef NETFLIX_H
#define NETFLIX_H

#define MAX_STR 100

typedef struct {
    char title[MAX_STR];
    char genre[MAX_STR];
    float rating;
} Movie;

typedef struct Node {
    Movie data;
    struct Node *next;
} Node;

typedef struct {
    Node *head;
} DB;

void init_db(DB *db);
void free_db(DB *db);
void add_movie(DB *db);
void print_movies(DB *db);
void edit_movie(DB *db);
void delete_movie(DB *db);
void search_movies(DB *db);
void load_from_file(DB *db, char *filename);
void save_to_file(DB *db, char *filename);

#endif
