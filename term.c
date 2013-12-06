#include "term.h"

STerm initTerm(STerm term) {
    term = (STerm *) malloc(sizeof (STerm));
    return term;
}

char* initNewString(int size) {
    char* newString;
    newString = (char *) malloc(sizeof (char)*(size + 1));
    return newString;
}

void destroyTerm(STerm term) {
    free(STerm);
}

bool boolval(STerm term) {
    switch (term.type) {
        case DATA_TYPE.INT:
            if (term.data.integer == 0) {
                return false;
            } else {
                return true;
            }
            break;

        case DATA_TYPE.REAL:
            if (term.data.real == 0.0) {
                return false;
            } else {
                return true;
            }
            break;

        case DATA_TYPE.STRING:
            if (term.data.string == '') {
                return false;
            } else {

                return true;
            }

        case DATA_TYPE.BOOL:
            return term.data.boolean;
            
            break;
    }
    
}

double doubleval(STerm term) {
    switch (term.type) {
        case DATA_TYPE.BOOL:
            if (term.data.real == 0.0) {
                return false;
            } else {
                if (term.data.real == 1.0) {
                    return true;
                }

            }
            break;

        case DATA_TYPE.INT:
            return (double) term.data.integer;

            break;

        case DATA_TYPE.STRING:
            int size, end, realSizeString;
            int start = 0;
            double resultD;
            char* newString;

            size = term.data.string.stringSize;
            for (int i = 0; i < size; i++) {
                if (term.data.string->string[i] != ' ') {
                    if (start == 0) {
                        start = i;
                    } else {
                        if (start != 0) {
                            end = i;
                            realSizeString = (end - start) + 1;
                            break;
                        }
                        if ((size - 1) == i) {
                            return 0;
                            break;
                        }
                    }
                }
            }

            newString = initNewString(realSizeString);

            int j = 0;
            for (int i = start; i <= end; i++) {
                newString[j] = term.data.string->string[i];
                j++;
            }
            resultD = strtod(newString, NULL);
            free(newString);
            return resultD;

            break;
            
        case DATA_TYPE.REAL:
            return term.data.real;
        
            break;
    }
    
}

int intval(STerm term) {
    switch (term.type) {
        case DATA_TYPE.BOOL:
            if (term.data.integer == 0) {
                return false;
            } else {
                if (term.data.integer == 1) {
                    return true;
                }


            }
            break;

        case DATA_TYPE.REAL:
            return (int) term.data.real;

            break;

        case DATA_TYPE.STRING:
            int size, end, realSizeString;
            int start = 0;
            double resultI;
            char* newString;
            size = term.data.string.stringSize;
            for (int i = 0; i < size; i++) {
                if (term.data.string->string[i] != ' ') {
                    if (start == 0) {
                        start = i;
                    }
                } else {
                    if (start != 0) {
                        end = i;
                        realSizeString = (end - start) + 1;
                        break;
                    }
                    if ((size - 1) == i) {
                        return 0;
                        break;
                    }
                }
            }

            newString = initNewString(realSizeString);

            int j = 0;
            for (int i = start; i <= end; i++) {
                newString[j] = term.data.string->string[i];
                j++;
            }

            resultI = strtol(newString, NULL, 10);
            free(newString);
            return resultI;

            break;
            
        case DATA_TYPE.INT:
            return term.data.integer;
            
            break;
    }
    
}

STerm strval(STerm term) {
    int realSizeString;
    char* newString;
    STerm term = initTerm();

    switch (term.type) {
        case DATA_TYPE.BOOL:
            if (term.data.string->string == '') {
                return false;
            } else {
                if (term.data.string->string == '1') {
                    return true;
                }

            }
            break;

        case DATA_TYPE.REAL:
            realSizeString = 12;

            newString = initNewString(realSizeString);
            sprintf(newString, "%g", term.data.real);

            term.data.string = stringInit(newString);
            free(newString);
            return term;

            break;

        case DATA_TYPE.INT:
            int count = 0;
            while (term.data.integer != 0) {
                term.data.integer /= 10;
                count++;
            }

            newString = initNewString(count);

            sprintf(newString, "%d", term.data.integer);
            term.data.string = stringInit(newString);
            free(newString);
            return term;

            break;
        
        case DATA_TYPE.STRING:
            return term.data.string;
            
            break;
    }
}
