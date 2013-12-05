#ifndef TACODE_H
#define	TACODE_H

#include <stdio.h>

#define TAB_SIZE 128

#ifdef	__cplusplus
extern "C" {
#endif
    
    //struct of three adress code
    typedef struct tAdressCode{
        count name;
        int destination;
        int paramF;
        int paramS;
    }tAdressCode;
    
     enum name{
        mul,div,add,sub,con,ls,gr,lse,gre,eq,neq,push,call,pop,ret,Goto,If;
    }count;
    
    typedef struct {
        unsigned size;
        tableTac **tables;
    }table;
    
    typedef tableTac tableTac;
    
    //struct of table
    typedef struct tableTac{
        tAdressCode item;
    };
    
    //inicialization of table 
    tableTac* table_Init();
    
    //dealocation table & set table to NULL
    void table_Destroy();
    
    //insert new member to table 
    void tAdressCode_Insert();

#ifdef	__cplusplus
}
#endif

#endif	/* TACODE_H */

