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
  
#ifdef	__cplusplus
}
#endif

#endif	/* EXTENSTACK_H */