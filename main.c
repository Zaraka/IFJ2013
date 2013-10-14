#include "controller.h" 
#include "scanner.h"

void writeUsage(){
    
}

/*
 * 
 */
int main(int argc, char** argv) {
    
    if(argc < 2){
        fprintf(stderr, "Not enough parameters");
        writeUsage();
        return 99;
    }
    
    //call controller to do all magic
    //int result = coffee(argv[1]);    
    //return (result);
    
    /*
    initScanner(argv[1]);
    
    SToken token = getToken();
    
    printf("TYPE %d ROW %d COLUMN %d", token.type, token.row, token.column);
    */
    
    
    
    destroyScanner();
}
