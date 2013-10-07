

#ifndef SSTRING_H
#define	SSTRING_H

#ifdef	__cplusplus
extern "C" {
#endif

    typedef struct s{
        char* string;
        int stringSize;
    } SString;

    SString initString(char ch);
    void destroyString(SString string);
    
    SString addChar(char ch);
    SString removeChar(SString string);
    
    SString get_string();
    
    void put_string(...);
    
    int strlen(SString string);
    
    SString get_substring(SString string, int start, int stop);
    
    int find_string(SString source, SString look);
    
    SString sort_string(SString string);

#ifdef	__cplusplus
}
#endif

#endif	/* SSTRING_H */

