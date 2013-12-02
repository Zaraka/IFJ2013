#ifndef EXTENSTACK_H
#define	EXTENSTACK_H


#include "scanner.h"
#include "sstring.h"


#ifdef	__cplusplus
extern "C" {
#endif

   typedef struct SExtenStack {
        SToken *data;
	int top;
    } SExtenStack;
  
  int sizeOfBlocks = 128;

  SExtenStack* stackInit();
  
  void stackPrint( SExtenStack* ptrstack);
  
  void stackDestroy(SExtenStack* stack);
  
  void stackPush(SExtenStack* stack, SToken token);

  SToken* stackTop(SExtenStack* stack);
  
  SToken* stackPop(SExtenStack* stack);
 
  SToken* stackGetFirstTerm(SExtenStack* stack);


#ifdef	__cplusplus
}
#endif

#endif	/* EXTENSTACK_H */