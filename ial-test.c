#include <stdio.h>
#include <stdlib.h>
#include "sstring.h"
#include "ial.h"

#define father 10
#define son 5
#define lenght 5
#define actlenght 10

void testBoyerMoore(SString source, SString look);
void testHeapSort(SString string);

int main() {
    SString string = stringInit("Pack my box with five dozen liquor jugs");
    SString source = stringInit("Pack my box with five dozen liquor jugs");
    SString look = stringInit("liquor");
    int a=0;
    while (a!=1) {
        printf("zadajte\na) boyerMoore\nb) heapSort\nc) koniec\n");
        char c;
        c = getchar();
        switch (c) {
            case 'a':
                testBoyerMoore(source, look);
                break;
            case 'b':
                testHeapSort(string);
                break;
            case 'c':
                a = 1;
                break;
        }
        printf("chcete pokracovat?\nY/N\n");
        c = getchar();c = getchar();
        if (c == 'N') {
            a = 1;
        }
    }
    return 0;
}

void testBoyerMoore(SString source, SString look) {
    int s = find_string(source, look);
    printf("retezec nalezen na:%d. pozici\n", s);
}

void testHeapSort(SString string) {
    printf("pred serazenim: '%s'\n", string.string);
    string = sort_string(string);
    printf("po serazeni: '%s'\n", string.string);
}
