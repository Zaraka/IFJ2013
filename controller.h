

#ifndef CONTROLLER_H
#define	CONTROLLER_H

#ifdef	__cplusplus
extern "C" {
#endif
    
#include "parser.h"       

    /**
     * parser controller
     * @param filename string
     * @return returns ERR_CODES
     */
    int coffee(char* filename);


#ifdef	__cplusplus
}
#endif

#endif	/* CONTROLLER_H */

