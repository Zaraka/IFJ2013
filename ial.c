#include "ial.h"
#include "sstring.h"

int boyerMoore(SString source, SString look) {
    int l;
    int lenghtString = (sstrlen(source.string));
    int lenghtSearch = (sstrlen(look.string)) - 1;
    int i = lenghtSearch;
    int j = lenghtSearch;
    while (1) {
        if (lenghtString >= i) {
            if (look.string[i] == source.string[i]) {
                if ((l = checkStr(lenghtSearch, i, source, look)) >= 0) {
                    
                    break;
                } else {
                    for (; j >= 0; j--) {
                        look.string[j + 1] = look.string[j];
                    }
                    look.string[j + 1] = ' ';
                    i++;
                    j = i;
                }
            } else {
                for (; j >= 0; j--) {
                    look.string[j + 1] = look.string[j];
                }
                look.string[j + 1] = ' ';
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
        if (look.string[actlenght] != source.string[actlenght]) {
            return -1;
        }
    }
    return actlenght + 1;
}

SString heapSort(SString string){
    string=makeHeap(string);
    int i=string.stringSize;
    while(string.stringSize>0){
        string=swap(string,0,string.stringSize-1);
        string.stringSize--;
        string=makeHeap(string);
    }
    string.stringSize=i;
    return string;
}

SString makeHeap(SString string) {
    for (int i = string.stringSize / 2 - 1; i >= 0; i--) {
        string = maxHeapify(string, i);
    }
    return string;
}

SString maxHeapify(SString string, int father) {
    int son = father * 2 + 1;
    while (son < string.stringSize) {        
        if (son + 1 < string.stringSize && string.string[son + 1] > string.string[son])
            son++;
        if (string.string[son] > string.string[father])
            string = swap(string, father, son);
        father = son;
        son = father * 2;
    }
    return string;
}

SString swap(SString string, int father, int son) {
    char ass = string.string[father];
    string.string[father] =string.string[son];
    string.string[son] = ass;
    return string;
}
