#include "controller.h" 
#include "scanner.h"

void writeUsage(){
    fprintf(stderr, "USAGE:\nifj <filename.php>\n");
}

/*
 * 
 */
int main(int argc, char** argv) {
    
    if(argc < 2){
        fprintf(stderr, "Not enough parameters\n");
        writeUsage();
        return 99;
    }
    
    //call controller to do all magic
    int result = parse(argv[1]);    
    return (result);
    
}
