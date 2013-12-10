#ifndef ASSTOTAC_H
#define	ASSTOTAC_H

#include "parser.h"
#include "taCode.h"

#ifdef	__cplusplus
extern "C" {
#endif

  int convASS2TAC(STacTable *tacTable, SMapTable * mapTable, SHashtTable *function, SASSItem *tree);
  
  int convRekRun(STacTable *tacTable, SMapTable * mapTable, SHashtTable *function, SASSItem *tree, int actualTable, int ip);


#ifdef	__cplusplus
}
#endif

#endif	/* ASSTOTAC_H */

 
