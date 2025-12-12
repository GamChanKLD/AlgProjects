#include "../include/first.h"
#include "../include/second.h"
#include "../include/third.h" 
#include "../include/fourth.h"
#include "../include/fifth.h"

int main() {
    int menu; 

    while (1) {
        printf("\nВыберите лабораторную работу:\n");
        printf("1. Подчеркивание выражений в консоли\n");
        printf("2. Сортировка одноммерных массивов\n");
        printf("3. Линейные списки\n");
        printf("4. Двоичное дерево поиска\n");
        printf("5. Поиск кратчайших путей в ориентированном графе\n");
        printf("0. Выход\n");
        printf("Ввод > ");

        if (scanf("%d", &menu) != 1) {
            printf("Ошибка: нужно ввести число!\n");
            while (getchar() != '\n'); 
            continue;
        }

        while (getchar() != '\n');

        switch(menu) {
        case 1: 
            FIRSTLAB();
            break;
        case 2:
            SECONDLAB();
            break;
        case 3:
            THIRDLAB();
            break;
        case 4:
            FOURTHLAB();
            break;
        case 5:
            FIFTHLAB();
            break;
        case 0:
            return 0;
        default:
            printf("Неверный номер задания.\n");
        }
    }
}
