#ifndef PARSER_H
#define	PARSER_H

#include "scanner.h"

#ifdef	__cplusplus
extern "C" {
#endif

    typedef struct SASSItem SASSItem;

    enum ASS_TYPE {
        LEAF,
        TREE
    };




    char preced_table[15][15] = {
        {'>', '>', '>', '>', '>', '>', '>', '>', '>', '>', '>', '<', '>', '<', '>'},
        {'>', '>', '>', '>', '>', '>', '>', '>', '>', '>', '>', '<', '>', '<', '>'},
        {'<', '<', '>', '>', '>', '>', '>', '>', '>', '>', '>', '<', '>', '<', '>'},
        {'<', '<', '>', '>', '>', '>', '>', '>', '>', '>', '>', '<', '>', '<', '>'},
        {'<', '<', '>', '>', '>', '>', '>', '>', '>', '>', '>', '<', '>', '<', '>'},
        {'<', '<', '<', '<', '<', '>', '>', '>', '>', '>', '>', '<', '>', '<', '>'},
        {'<', '<', '<', '<', '<', '>', '>', '>', '>', '>', '>', '<', '>', '<', '>'},
        {'<', '<', '<', '<', '<', '>', '>', '>', '>', '>', '>', '<', '>', '<', '>'},
        {'<', '<', '<', '<', '<', '>', '>', '>', '>', '>', '>', '<', '>', '<', '>'},
        {'<', '<', '<', '<', '<', '<', '<', '<', '<', '>', '>', '<', '>', '<', '>'},
        {'<', '<', '<', '<', '<', '<', '<', '<', '<', '>', '>', '<', '>', '<', '>'},
        {'<', '<', '<', '<', '<', '<', '<', '<', '<', '<', '<', '<', '=', '<', ' '},
        {'>', '>', '>', '>', '>', '>', '>', '>', '>', '>', '>', '=', '>', ' ', '>'},
        {'>', '>', '>', '>', '>', '>', '>', '>', '>', '>', '>', ' ', '>', ' ', '>'},
        {'<', '<', '<', '<', '<', '<', '<', '<', '<', '<', '<', '<', ' ', '<', ' '}
    };

    struct SASSItem {
        SToken token;
        //TODO data
        int type;
        SASSItem *lItem;
        SASSItem *rItem;
    };

    typedef struct SASS {
        SASSItem *root;
    } SASS;

    /**
     * Will create Leaf for ASS tree
     * @param token
     * @return 
     */
    SASSItem* createLeaf(SToken token);

    /**
     * Will create Tree for ASS tree
     * @param token
     * @param left
     * @param right
     * @return 
     */
    SASSItem* createTree(SToken token, SASSItem* left, SASSItem* right);

    //Will this be enough?
    int precAnalytics(SToken *inputResulToken, SASSItem *resultTree);

    int parse(const char* filename);

    /**
     * Wrapper for getToken() 
     * THIS SHOULD BE CALLED INSTEAD OF getToken()
     * 
     * @return 
     */
    SToken advGetToken();

    /**
     * Well I don't really use this
     */
    enum NON_TERM {
        START,
        ST_LIST,
        STAT,
        IF_LIST,
        FUNC_LIST,
        ID_LIST,
        ASSIGN_LIST,
        IDID_LIST
    };

#ifdef	__cplusplus
}
#endif

#endif	/* PARSER_H */

