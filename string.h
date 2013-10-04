

#ifndef STRING_H
#define	STRING_H

#ifdef	__cplusplus
extern "C" {
#endif

    typedef struct s{
        char* string;
        int stringSize;
    } Sstring;

    //Put all string functions here!

    
    Sstring get_string();
    
    void put_string(...);
    
    int strlen(Sstring string);
    
    Sstring get_substring(Sstring string, int start, int stop);
    
    int find_string(Sstring source, Sstring look);
    
    Sstring sort_string(Sstring string);

#ifdef	__cplusplus
}
#endif

#endif	/* STRING_H */

