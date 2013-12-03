#ifndef EXTENSTACK_H
#define	EXTENSTACK_H


#include "scanner.h"
#include "sstring.h"
#include "parser.h"

#ifdef	__cplusplus
extern "C" {
#endif

    typedef struct SASSItem {
        SToken token;
        //TODO data
        int type;
        SASSItem *lItem;
        SASSItem *rItem;
    }SASSItem;
  
    typedef struct SExtenStackData {
        SToken token;
	SASSItem *tree;
	int top;
    } SExtenStackData;
  
   typedef struct SExtenStack {
        SExtenStackData *data;
	int top;
    } SExtenStack;
  
  int sizeOfBlocks = 128;

  SExtenStack* stackInit();
  
  void stackPrint( SExtenStack* ptrstack);
  
  void stackDestroy(SExtenStack* stack);
  
  void stackPush(SExtenStack* stack, SExtenStackData token);

  SExtenStackData stackTop(SExtenStack* stack);
  
  SExtenStackData stackPop(SExtenStack* stack);
 
  SExtenStackData stackGetFirstTerm(SExtenStack* stack);


#ifdef	__cplusplus
}
#endif

#endif	/* EXTENSTACK_H */