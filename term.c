#include "term.h"

bool boolval(STerm term){
    switch(term.type){
        case DATA_TYPE.INT:
            if(term.data.integer == 0){
                return false;
            } else {
                if(term.data.integer == 1){
                   return true; 
                }           
            }
            break;
            
        case DATA_TYPE.REAL:
            if(term.data.real == 0.0){
                return false;
            }
            else{
                if(term.data.real == 1.0){
                    return true;
                }
            }
            break;
            
        case DATA_TYPE.STRING:
            if(term.data.string == ""){
                return false;
            }
            else{
                if(term.data.string == "1"){
                    return true;
                }
            }
            break;
    }
  
}

double doubleval(STerm term){
    switch(term.type){
        case DATA_TYPE.BOOL:
            if(term.data.real == 0.0){
                return false;
            } else {
                return true;         
            }
            break;
            
        case DATA_TYPE.INT:
            return (int) term.data.real;
             
            break;
            
        case DATA_TYPE.STRING:
            int velkost,koniec,skutocnot;
            int zaciatok = 0;
                     
            velkost = strlen(term.data.string);
            
            for ( int i = 0;i < velkost;i++ ){
                if(term.data.string[i] != ' '){
                    if(zaciatok == 0){
                        zaciatok = i;
                    }
                    else{
                        if(zaciatok != 0){
                            koniec = i;
                            skutocnost = (koniec - zaciatok)+1;
                            break;
                        }
                        if((velkost - 1) == i){
                            return 0;
                            break;
                        }
                    }
                }
            }
            
            char retazec[skutocnost];
            char **ptr;
            double vysledok;
            int j=0;
            for ( int i = zaciatok; i <= koniec; i++ ){
                retazec[j] = term.data.string[i];
                j++;
            }
            vysledok = strtod(retazec, ptr);
            
            return vysledok;
            
            break;
    }
    
}

int intval(STerm term){
    switch(term.type){
        case DATA_TYPE.BOOL:
            if(term.data.integer == 0){
                return false;
            } else {
                return true;         
            }
            break;
            
        case DATA_TYPE.REAL:
            return (double) term.data.integer;
             
            break;
            
        case DATA_TYPE.STRING:
            int velkost,koniec,skutocnost;
            int zaciatok = 0;
            
            velkost = strlen(term.data.string);
            
            for ( int i = 0;i < velkost;i++ ){
                if(term.data.string[i] != ' '){
                    if(zaciatok == 0){
                        zaciatok = i;
                    }
                }
                else{
                    if(zaciatok != 0){
                        koniec = i;
                        skutocnost = (koniec - zaciatok)+1;
                        break;
                    }
                    if((velkost - 1) == i){
                        return 0;
                        break;
                    }
                }            
            }
            
            char retazec[skutocnost];
            char **ptr;
            long vysledok;
            int j=0;
            for (int i = zaciatok; i <= koniec; i++){
                retazec[j] = term.data.string[i];
                j++;
            }
            vysledok = strtol(retazec, ptr, 10);
            
            return vysledok;
            break;
    }
}

SString strval(STerm term){
    switch(term.type){
        case DATA_TYPE.BOOL:
            if(term.data.string == ""){
                return false;
            } else {
                return true;         
            }
            break;
            
        case DATA_TYPE.REAL:
            return (double) term.data.integer;
             
            break;
            
        case DATA_TYPE.INT:
            
            break;
    }
}
