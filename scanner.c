#include <stdio.h>

#include "scanner.h"


FILE *file;

SToken getToken(){
    SToken resultToken;
    char c = fgetc(file);
    return resultToken;
}