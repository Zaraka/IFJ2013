#ifndef TACODE_H
#define	TACODE_H

#include <stdio.h>

#ifdef	__cplusplus
extern "C" {
#endif
    
    //struct of three adress code
    typedef struct tAdressCode{
        char name;
        int destination;
        int paramF;
        int paramS;
    }tAdressCode;
    
    typedef tableTac tableTac;
    
    //struct of table
    typedef struct tableTac{
        unsigned num;
        tAdressCode *item[];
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

