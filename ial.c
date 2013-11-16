#include "ial.h"

int checkStr(int lenght, int actlenght, SString source, SString look);

int find_string(SString source, SString look) {
    int l;
    int lenghtString = (strlen(source));
    int lenghtSearch = (strlen(look)) - 1;
    int i = lenghtSearch;
    int j = lenghtSearch;
    while (1) {
        if (lenghtString >= i) {
            if (look[i] == source[i]) {
                if ((l = checkStr(lenghtSearch, i, source, look)) >= 0) {
                    //printf("retazec je na pozici %d - %d", l, i);
                    break;
                } else {
                    for (; j >= 0; j--) {
                        look[j + 1] = look[j];
                    }
                    look[j + 1] = ' ';
                    i++;
                    j = i;
                }
            } else {
                for (; j >= 0; j--) {
                    look[j + 1] = look[j];
                }
                look[j + 1] = ' ';
                i++;
                j = i;
            }
        }
        else return -1;

    }
    return l;
}

int checkStr(int lenght, int actlenght, SString source, SString look) {
    int place = actlenght - lenght;
    for (; place <= actlenght; actlenght--) {
        if (look[actlenght] != source[actlenght]) {
            return -1;
        }
    }
    return actlenght + 1;
}