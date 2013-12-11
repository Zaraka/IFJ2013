

#ifndef CONTROLLER_H
#define	CONTROLLER_H

#ifdef	__cplusplus
extern "C" {
#endif

#include "parser.h"  

    /**
     * Main controller function
     * @param filename to parse
     * @return 0 in case of success, ERR_CODES otherwise
     */
    int parse(const char *filename);

#ifdef	__cplusplus
}
#endif

#endif	/* CONTROLLER_H */

