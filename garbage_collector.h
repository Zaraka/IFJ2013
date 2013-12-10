/* 
 * File:   garbage_collector.h
 * Author: zaraka
 *
 * Created on 9. prosinec 2013, 21:35
 */

#ifndef GARBAGE_COLLECTOR_H
#define	GARBAGE_COLLECTOR_H

#include <stdlib.h>

#ifdef	__cplusplus
extern "C" {
#endif

    typedef struct STokenCollector{
        SToken **collection;
    }STokenCollector;

    STokenCollector* initCollection();
    void insertToCollector(SToken *token);
    void flushCollector(STokenCollector *collector);
    

#ifdef	__cplusplus
}
#endif

#endif	/* GARBAGE_COLLECTOR_H */

