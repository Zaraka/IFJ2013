#include "sstring.h"
#include "error_codes.h"

#define SPACE 32
#define TILDE 126
#define ALLOCATED 10

int sstrlen(char* character) {
    int i = 0;
    while ((character[i] >= SPACE)&&(character[i] <= TILDE)) {
        i++;
    }
    return i;
}

int stringStrlen(SString string) {
    return string.stringSize;
}

SString stringInit(char* str) {
    SString string;
    string.stringSize = sstrlen(str);
    string.string = (char*) malloc(ALLOCATED * (string.stringSize / ALLOCATED + 1));

    if (string.string == NULL) {
        stringDestroy(&string);
        return string;
    }
    strcpy(string.string, str);
    if (string.string[string.stringSize] != '\0') {
#ifdef WHINY_STRING
        fprintf(stderr, "Warning. string does not have end! corrected.\n");
#endif
        string.string[string.stringSize] = '\0';
    }
    return string;

}

void stringDestroy(SString *string) {
    if (string->string != NULL) {
        free(string->string);
    }
}

int stringAddChar(SString *string, char character) {
    string->stringSize += 1;
    if ((string->stringSize % ALLOCATED) == 0) {
        string->string = (char*) realloc(string->string, sizeof (char)*(ALLOCATED * (string->stringSize / ALLOCATED + 1)));
    }

    if (string->string == NULL) {
        stringDestroy(string);
        return ERR_INTERNAL;
    }
    string->string[string->stringSize - 1] = character;
    string->string[string->stringSize] = '\0';
    return 0;
}

int stringRemoveChar(SString *string) {
    string->stringSize -= 1;
    string->string[string->stringSize] = '\0';
    return 0;
}

SString get_string(int *err_code) {
    SString string;
    string.string = (char*) malloc(sizeof (char)*ALLOCATED);
    if (string.string == NULL) {
        stringDestroy(&string);
        *err_code = ERR_INTERNAL;
        return string;
    }

    int i = 0;
    while ((string.string[i] = getchar()) != '\n') {
        if (string.string[i] == EOF) {
            break;
        }
        i++;
        if ((i % ALLOCATED) == 0) {
            string.string = (char*) realloc(string.string, sizeof (char)*(i + ALLOCATED));
            if (string.string == NULL) {
                stringDestroy(&string);
                //return ERR_INTERNAL;
            }
        }
    }
    string.string[i] = '\0';
    string.stringSize = i;
    return string;
}

int get_substring(SString string, SString *outString, int start, int stop) {
    if ((start < 0) || (stop < 0) || (start > stop) || (start >= string.stringSize) || (stop > string.stringSize)) {
        return ERR_SEMAN_OTHERS;
    }
    /*
    SString *substring = (SString*) malloc(sizeof(SString));
    substring->stringSize = stop - start + 1;
    substring->string = (char*) malloc(ALLOCATED * (substring->stringSize / ALLOCATED + 1));
    if (substring->string == NULL) {
        stringDestroy(substring);
        return ERR_INTERNAL;
    }
    for (int i = 0; i < substring->stringSize; i++) {
        substring->string[i] = string.string[start + i];
    }
    substring->string[substring->stringSize] = '\0';

    if(outString->string != NULL)
        stringDestroy(outString);

    outString = substring;
     */

    //lets store our source!
    char *store = (char*) malloc(ALLOCATED * (string.stringSize / ALLOCATED + 1));
    strcpy(store, string.string);
    //now KILL SUBSTRING MUHAHAHAHA!!!
    free(outString->string);
    outString->stringSize = stop - start + 1;
    outString->string = (char*) malloc(ALLOCATED * (outString->stringSize / ALLOCATED + 1));
    for (int i = 0; i < outString->stringSize; i++) {
        outString->string[i] = store[start + i];
    }
    outString->string[outString->stringSize] = '\0';

    //fuck of store!
    free(store);
    //my work here is done!
    return 0;
}

int put_string(SString string, ...) {
    int paramCount = 0;
    SString oneString = string;
    va_list paramString;
    va_start(paramString, string);
    for (; oneString.string != NULL; paramCount++) {
        printf("%s", oneString.string);
        oneString = va_arg(paramString, SString);
    }
    va_end(paramString);
    return paramCount;
}

<<<<<<< HEAD
=======

int compare_strings(SString fir,SString sec){
    return strcmp(fir.string,sec.string);
}

>>>>>>> f992eae1bf2ac58fcaa4c2658a68348b596913fd
SString concate_string(SString fir,SString sec){
    int size = fir.stringSize + sec.stringSize;
    SString string;
    string.string = (char*) malloc(ALLOCATED * (size / ALLOCATED + 1));
    int i = 0;
    int lenF = stringStrlen(fir);
    int length = lenF+stringStrlen(sec);
    while(i<length){
        if(lenF>i){
            string.string[i]=fir.string[i];
        }else{
            string.string[i]=sec.string[i-lenF];
        }
        i++;
    }
    
    return string;
<<<<<<< HEAD
}
int compare_strings(SString fir, SString sec) {
    return strcmp(fir.string, sec.string);

}
=======
}
>>>>>>> f992eae1bf2ac58fcaa4c2658a68348b596913fd
