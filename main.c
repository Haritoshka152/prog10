/* ENCODING: KOI8-R */

/*
4
6 1 10
блоки
6 - Найти сумму всех цифр в тексте.
1 - Подсчитать, сколько базовых слов начинается с последней буквы первого
10- Преобразовать русский текст в транслит.
слова.
*/

#include <stdio.h>
#include "stringfunc.h"

int main(int argc, char * argv[]) {
    if (argc < 2) {
        printf("Ошибка, не указан маршрут");
        return 1;
    }

    const char* route = argv[1];

    if (IsEqual(route, "1")) { 
        /* Задача 1: Посчитать, сколько раз каждый символ встречается во входном тексте. Вывести таблицу частот символов.*/
        Way1();
    } else if (IsEqual(route, "2/6")) {
        int sum = 0;
        /*Задача 2/6: Найти сумму всех цифр в тексте. */
        Way2(&sum);  
        printf("%d\n", sum);
    } else if (IsEqual(route, "3/1")) {
        int count = 0;
        /*Задача 3/1: Подсчитать, сколько базовых слов начинается с последней буквы первого*/
        if (Way3(&count) == -1) {
            printf("Ошибка, неправильный ввод");
            return 1;
        } 
        printf("%d\n", count);
    } else if (IsEqual(route, "4/10")) {
        /*Задача 4/10: Преобразовать русский текст в транслит*/
        Way4();
        printf("\n");
    } else {
        printf("Используйте: ./main <маршрут> [параметр] < input > output");
        return 1;
    }
    return 0;
}