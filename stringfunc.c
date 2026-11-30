#include <stdio.h>
#define MAX_TEXT 100000
#include "stringfunc.h"

//Рабочие функции

static int cyril(unsigned char c) { // определение кириллицы
    return (c >= 192) || c == 163 || c == 179;
}

static unsigned char ToLower(unsigned char c) { // переведение в нижний регистр
    if (c >= 192) {
        return c - 32;
    } else if (c == 179) {
        return 163;
    }
    return c;
}

static int Else(unsigned char c) { //не кириллица/знак препинания
    //пробел, \n, \r, \t
    if (c == 32 || c == 10 || c == 13 || c == 9) return 1;
    // цифры
    if (c >= 48 && c <= 57) return 1;
    // пунктуация ASCII
    if ((c >= 33 && c <= 47) || (c >= 58 && c <= 64) || (c >= 91 && c <= 96) || (c >= 123 && c <= 126)) return 1;
    return 0;
}

static void BFT(const char *table[256]) { //таблица транслита
    for (int i = 0; i < 256; i++) {
        table[i] = 0;
    }
    table[192] = "yu";  table[193] = "a";   table[194] = "b";   table[195] = "ts";
    table[196] = "d";   table[197] = "e";   table[198] = "f";   table[199] = "g";
    table[200] = "kh";  table[201] = "i";   table[202] = "y";   table[203] = "k";
    table[204] = "l";   table[205] = "m";   table[206] = "n";   table[207] = "o";
    table[208] = "p";   table[209] = "ya";  table[210] = "r";   table[211] = "s";
    table[212] = "t";   table[213] = "u";   table[214] = "zh";  table[215] = "v";
    table[216] = "";    table[217] = "y";   table[218] = "z";   table[219] = "sh";
    table[220] = "e";   table[221] = "shch";table[222] = "ch";  table[223] = "";
    table[224] = "Yu";  table[225] = "A";   table[226] = "B";   table[227] = "Ts";
    table[228] = "D";   table[229] = "E";   table[230] = "F";   table[231] = "G";
    table[232] = "Kh";  table[233] = "I";   table[234] = "Y";   table[235] = "K";
    table[236] = "L";   table[237] = "M";   table[238] = "N";   table[239] = "O";
    table[240] = "P";   table[241] = "Ya";  table[242] = "R";   table[243] = "S";
    table[244] = "T";   table[245] = "U";   table[246] = "Zh";  table[247] = "V";
    table[248] = "";    table[249] = "Y";   table[250] = "Z";   table[251] = "Sh";
    table[252] = "E";   table[253] = "Shch";table[254] = "Ch";  table[255] = "";
    table[163] = "yo";
    table[179] = "Yo";
}

int IsEqual(const char *str1, const char *str2) { //сравнение аргументов для маршрута
    while (*str1 && (*str1 == *str2)) {
        str1++;
        str2++;
    }
    return (*str1 == '\0' && *str2 == '\0');
}

void Way1(void) { // путь 1
    char txt[MAX_TEXT];
    int end = 0;
    while(fgets(txt + end, sizeof(txt) - end, stdin) != 0) {
        while(txt[end] != '\0')
            end++;
    }

    char ver_char[100] = {'0'};
    int i_ver_char = 0;
    int rep_char;
    int cnt_rep;
    for(int ind = 0; ind < end; ind++) {

        rep_char = 0;
        for(int index_ver_char = 0; index_ver_char < 100; index_ver_char++)
            if (txt[ind] == ver_char[index_ver_char]) {
                rep_char = 1;
                break;
            }
        
        if (!rep_char) {
            ver_char[i_ver_char++] = txt[ind];
            cnt_rep = 0;

            if (txt[ind] == '\n')
                printf("\\n\t");
            else if (txt[ind] == '\t')
                printf("\\t\t");
            else if (txt[ind] == '\r')
                printf("\\r\t");
            else
                printf("%c\t", txt[ind]);

            for(int i = 0; i < end; i++) {
                if (txt[ind] == txt[i])
                    cnt_rep++;
            }
            printf("%d\n", cnt_rep);
        }
    }   
}

int Way2(int *sum) { // путь 2/6
    char txt[MAX_TEXT];
    int end = 0;
    while(fgets(txt + end, sizeof(txt) - end, stdin) != 0) {
        while(txt[end] != '\0')
            end++;
    }

    for(int i = 0; i < end; i++) {
        unsigned char c = (unsigned char)txt[i];

        if (c >= '0' && c <= '9') sum += c -'0';
        if (c <= 127) continue;
    }
    return *sum;
}

int Way3(int *count) { //путь 3/1
    char txt[MAX_TEXT];
    int end = 0;
    while(fgets(txt + end, sizeof(txt) - end, stdin) != 0) {
        while(txt[end] != '\0')
            end++;
    }

    int first = 0;
    unsigned char target = 0;
    int i = 0;

    while (i < end) {
        unsigned char c = (unsigned char)txt[i];

        unsigned char first_let = ToLower(c);
        unsigned char last_let = first_let;
        
        if (cyril(c)) {
            while (i < end && cyril((unsigned char)txt[i])) {
                last_let = ToLower((unsigned char)txt[i]);
                i++;
            }

            if (!first) {
                target = last_let;
                first = 1;
            }

            if (first_let == target) {
                (*count)++;
            }
        } else if (Else(c)) {
            i++;
        } else {
            return -1;
        }
    }
    return 0;
}

void Way4(void) { //путь 4/10
    const char *table[256];
    BFT(table);

    char txt[MAX_TEXT];
    while (fgets(txt, sizeof(txt), stdin) != 0) {
        for (int i = 0; txt[i] != '\0'; i++) {
            unsigned char c = (unsigned char)txt[i];
            if (table[c] != 0) {
                printf("%s", table[c]);
            } else {
                putchar(c);
            }
        }
    }
}

/* //всякие функции
int StrLen(void) { //определение длины строки
    char txt[MAX_TEXT];
    int end = 0;
    while(fgets(txt + end, sizeof(txt) - end, stdin) != 0) {
        while(txt[end] != '\0')
            end++;
    }
    int i = 0;
    while ((txt[i]) != '\n') {
        printf("%c", txt[i]);
        i++;
    }
    printf("%d", i);
    return 0;
}


int CopyStr(void) { //Копирование строки 
    char txt[MAX_TEXT];
    int end = 0;
    while(fgets(txt + end, sizeof(txt) - end, stdin) != 0) {
        while(txt[end] != '\0')
            end++;
    }
    int i = 0;
    char copy[MAX_TEXT];
    for (i = 0; txt[i] != '\n'; i++) {
        copy[i] = txt[i];
    }
    copy[i] = '\0';
    printf("%s", copy);
    return 0;
}

int Check(unsigned char c) {
    if ((c >= 192) || c == 163 || c == 179) return 1; //кириллица
    if (c >= 48 && c <= 57) return 2; //цифры
    if ((c >= 33 && c <= 47) || (c >= 58 && c <= 64) || (c >= 91 && c <= 96) || (c >= 123 && c <= 126)) return 3; //пунктуация
    return 0;
}
*/