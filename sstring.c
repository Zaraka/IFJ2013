 #include "sstring.h"

int strlen(char* ch){
        int i=0;
        while((ch[i]>=32)&&(ch[i]<=126)){
                i++;
        }
        return i;
    }
    SString stringInit(char* ch){
        SString string;
        string.stringSize=strlen(ch); 
        string->string= (char*) malloc(sizeof(char *)*string.stringSize);
        string->string=ch;
        if (string->string == NULL) {
            stringDestroy(string);
            return 99;
        }
    }
    void stringDestroy(SString string){
        free(string->string);
    }    
    SString stringAddChar(SString string, char ch){
        string.stringSize += 1;
        string->string = (char*) realloc(string->string, string.stringSize);
        if (string->string == NULL){
            stringDestroy(string);
            return 99;
        }
        string->string[string.stringSize-1] = ch;
        return string;
        
    }
    SString stringRemoveChar(SString string){
        string.stringSize -= 1;
        string->string[string.stringSize]=NULL;
        string->string = (char*) realloc(string->string, string.stringSize);
        if (string->string == NULL){
                stringDestroy(string);
                return 99;
        }
        return string;
    }
    SString get_string(){
    }
    SString get_substring(SString string, int start, int stop){
        if((start<0)||(stop<0)||(start>stop)||(start>=string.stringSize)||(stop>string.stringSize)){
            return 13;
        }
        else{
            SString substring;
            substring.stringSize=stop-start;
            substring->string= (char*) malloc(sizeof(char *)*substring.stringSize);
            if (string->string == NULL) {
                stringDestroy(string);
                return 99;
            }
            for(int i=0;i<substring.stringSize;i++){
                substring->string[i]=string->string[start];
                start++;
            }
            return substring;
        }
        
    }
    int put_string(SString string, ...){
        va_list paramString;
        char* oneString=string->string;     
        int paramCount=0;
        if (!string->string) return paramCount;
        va_start(paramString, string->string);
        
        for(;oneString!=NULL;paramCount++){
            
            printf("%s", oneString);
            oneString=va_arg(paramString, char*);
        }
        va_end(p);
        return paramCount;
    }
    
int main()
{
    
}