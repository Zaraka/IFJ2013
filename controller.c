#include "controller.h"
#include "error_codes.h"     

int parse(const char *filename) {
#ifdef DEBUG_CONTROLLER
    printf("start parser %s %s\n", __DATE__, __TIME__);
#endif


#ifdef DEBUG_CONTROLLER
    printf("initialize maps and trees\n");
#endif
    //Initialization
    //Controller should define Symbol table for functions and global symbol table
    if (initializeGlobals() == ERR_INTERNAL) {
        return ERR_INTERNAL;
    }

    //Let us create global table!
    if (insertSMap(_map) == ERR_INTERNAL) {
        return ERR_INTERNAL;
    }

    SASS *tree;
    tree = (SASS*) malloc(sizeof (SASS));
    if (tree == NULL) {
        freeGlobals();
        return ERR_INTERNAL;
    }
    tree->root = NULL;

    int result = getASS(filename, tree);
    
    
    freeGlobals();
    free(tree);
    return result;
}