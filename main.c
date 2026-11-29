#include <stdio.h>
#include "netflix.h"

int main() {
    DB db;
    init_db(&db);
    char filename[] = "netflix_db.txt";

    load_from_file(&db, filename);

    int choice;
    while (1) {
        printf("\n--- МЕНЮ ---\n");
        printf("1. Вывести все\n");
        printf("2. Добавить\n");
        printf("3. Редактировать\n");
        printf("4. Удалить\n");
        printf("5. Поиск\n");
        printf("0. Выход\n");
        printf("Введите номер: ");
        scanf("%d", &choice);

        if (choice == 1) print_movies(&db);
        else if (choice == 2) add_movie(&db);
        else if (choice == 3) edit_movie(&db);
        else if (choice == 4) delete_movie(&db);
        else if (choice == 5) search_movies(&db);
        else if (choice == 0) {
            save_to_file(&db, filename);
            printf("Сохранено. Выход.\n");
            break;
        }
        else printf("Неверный ввод!\n");
    }

    free_db(&db);
    return 0;
}

