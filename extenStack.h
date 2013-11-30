#ifndef EXTENSTACK_H
#define	EXTENSTACK_H




#ifdef	__cplusplus
extern "C" {
#endif

   typedef struct SExtenStack {
        SToken *data;
	int top;
    } SExtenStack;
  
  int sizeOfBlocks;

  SExtenStack* stackInit();
  
  void stackPrint( SExtenStack* ptrstack);
  
  void stackDestroy(SExtenStack* stack);
  
  void stackPush(SToken token);

  SToken* stackTop(SExtenStack* stack);
  
  SToken* stackPop(SExtenStack* stack);
 
  SToken* stackGetFirstTerm(SExtenStack* stack);


#ifdef	__cplusplus
}
#endif

#endif	/* EXTENSTACK_H */