/* 
 * File:   garbage_collector.h
 * Author: zaraka
 *
 * Created on 9. prosinec 2013, 21:35
 */

#ifndef GARBAGE_COLLECTOR_H
#define	GARBAGE_COLLECTOR_H

#include <stdlib.h>

#include "sstring.h"

#ifdef	__cplusplus
extern "C" {
#endif

    typedef struct SStringCollector{
        SString **collection;
        int size;
    }SStringCollector;

    SStringCollector* initCollection();
    void insertToCollector(SString *string);
    void flushCollector(SStringCollector *collector);
    void destroyFromCollector(SString *string);
    

#ifdef	__cplusplus
}
#endif

#endif	/* GARBAGE_COLLECTOR_H */

