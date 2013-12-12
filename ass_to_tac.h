#ifndef ASSTOTAC_H
#define	ASSTOTAC_H

#include "parser.h"
#include "ta_code.h"

#ifdef	__cplusplus
extern "C" {
#endif

  int convASS2TAC(STacTable *tacTable, SMapTable * mapTable, SHashtTable *function, SASSItem *tree, int lastIdent);
  
  int convRekRun(STacTable *tacTable, SMapTable * mapTable, SHashtTable *function, SASSItem *tree, int actualTable);

  int convRekParam(STacTable *tacTable, SMapTable * mapTable, SHashtTable *function, SASSItem *tree, int actualTable);
  
  int convRekParamCall(STacTable *tacTable, SMapTable * mapTable, SHashtTable *function, SASSItem *tree, int actualTable);


#ifdef	__cplusplus
}
#endif

#endif	/* ASSTOTAC_H */

 
