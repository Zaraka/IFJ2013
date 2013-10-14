 #include "sstring.h"
 #include "error_codes.h"
 #include <stdio.h>
 #include <stdarg.h>
 #include <stdlib.h>
 #include <string.h>

#define SPACE 32
#define TILDE 126
#define ALLOCATED 10

    typedef struct s{
        char* string;
        int stringSize;
    } SString;

    int sstrlen(char* character);
    SString stringInit(char* character);
    void stringDestroy(SString string);
    SString stringAddChar(SString string, char character);
    SString stringRemoveChar(SString string);
    SString get_string();
    SString get_substring(SString string, int start, int stop);
    int put_string(SString string, ...);
    


int main(void) {
        return 0;
}
int sstrlen(char* character){
        int i=0;
        while((character[i]>=SPACE)&&(character[i]<=TILDE)){
                i++;
        }
        return i;
    }
SString stringInit(char* character){
        SString string;
        string.stringSize=sstrlen(character);
        string.string= (char*)malloc(sizeof(char*)*ALLOCATED*(string.stringSize/ALLOCATED+1));
        
        if (string.string == NULL) {
            stringDestroy(string);
            return ERR_CODES.ERR_INTERNAL;
        }
        strcpy(string.string,character);
        return string;
        
    }
void stringDestroy(SString string){
        free(string.string);
    }   
SString stringAddChar(SString string, char character){
        string.stringSize += 1;
        if((string.stringSize%ALLOCATED)==0){
            string.string = (char*) realloc(string.string,sizeof(char)*(ALLOCATED*(string.stringSize/ALLOCATED+1)));
        }
        
        if (string.string == NULL){
            stringDestroy(string);
            return ERR_CODES.ERR_INTERNAL;
        }
        string.string[string.stringSize-1] = character;
	string.string[string.stringSize] = '\0';
        return string;
        
    }
SString stringRemoveChar(SString string){
        string.stringSize -= 1;
        string.string[string.stringSize]='\0';
        if (string.string == NULL){
                stringDestroy(string);
                return ERR_CODES.ERR_INTERNAL;
        }
        return string;
    }
SString get_string(){
        SString string;
        string.string= (char*) malloc(sizeof(char)*ALLOCATED);
        if (string.string == NULL){
            stringDestroy(string);
        }
        int i=0;
        while((string.string[i]=getchar()) != '\n'){
            if(string.string[i] == EOF){
                break;
                }
                i++;
            if((i%ALLOCATED)==0){
                string.string = (char*) realloc(string.string,sizeof(char)*(i+ALLOCATED));
                if (string.string == NULL){
                        stringDestroy(string);
                        return ERR_CODES.ERR_INTERNAL;
                }
            }
        }
        string.string[i]='\0';
        string.stringSize=i;
        return string; 
}
SString get_substring(SString string, int start, int stop){
        if((start<0)||(stop<0)||(start>stop)||(start>=string.stringSize)||(stop>string.stringSize)){
            return ERR_CODES.ERR_SEMAN_OTHERS;
        }
        SString substring;
        substring.stringSize=stop-start+1;
        substring.string= (char*) malloc(sizeof(char)*(ALLOCATED*(substring.stringSize/ALLOCATED+1)));
        if (substring.string == NULL) {
                stringDestroy(substring);
                return ERR_CODES.ERR_INTERNAL;
        }
        for(int i=0;i<substring.stringSize;i++){
                substring.string[i]=string.string[start+i];
        }
        substring.string[substring.stringSize]='\0';
        return substring;
        
}
int put_string(SString string, ...){
        int paramCount=0;
        SString oneString=string;
        va_list paramString;
        va_start(paramString, string);
        for(;oneString.string!=NULL;paramCount++){
                printf("%s", oneString.string);
                oneString=va_arg(paramString, SString);
        }
        va_end(paramString);
        return paramCount;        
}