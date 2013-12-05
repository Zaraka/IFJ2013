#include "parser.h"

#include "error_codes.h"
#include "symbol_table.h"
#include "term.h"

//---------------------LL RULES HERE----------------------------
int ruleStart(SToken token, SASSItem *tree);
int ruleStList(SToken token, SASSItem *tree);
int ruleStat(SToken token, SASSItem *tree);
int ruleIfList(SToken token, SASSItem *tree);
int ruleFuncList(SToken token, SASSItem *tree);
int ruleIdList(SToken token, SASSItem *tree);
int ruleAssignList(SToken token, SASSItem *tree);
int ruleIdidList(SToken token, SASSItem *tree);
int ruleItemList(SToken token, SASSItem *tree);

SHashtTable *_functionsTable;
STable *_globalTable;


int parse(const char* filename) {
    //Setup Scanner
    if (!initScanner(filename)) {
        return ERR_INTERNAL;
    }
    
    //Initialization
    //Parser should define Symbol table for functions and global symbol table
    _functionsTable = htableInit(HASH_TABLE_SIZE, NULL);
    _globalTable = sTableInit();
    sTablePush(_globalTable);
    
    SASS *tree;
    tree->root = NULL;
    
    
    SToken token = advGetToken();
    int result = ruleStart(token, tree->root);
    if (result != 0) {
        return ERR_SYNTAX;
    }

    //Scanner should be no required after this line
    destroyScanner();
    return 0;
}

/**
 * Test if token is start of Exppression
 * @param token
 * @param tree
 * @return TRUE if token is exprresion, FALSE otherwise
 */
int testExpr(SToken token) {
    if (token.type == LEX_IDENT || token.type == LEX_BRACKET_R_L) {
        return 1;
    } else {
        return 0;
    }
}

/**
 * Rule for nonterm START
 * @param token
 * @param tree
 * @return 
 */
int ruleStart(SToken token, SASSItem *tree) {
    if (token.type == LEX_PHP_START) {
        SToken token = advGetToken();
        return ruleStList(token, tree);
    } else {
        return -1;
    }
}

/**
 * Rule for nonterm ST-LIST
 * @param token
 * @param tree
 * @return 
 */
int ruleStList(SToken token, SASSItem *tree) {
    if (token.type == LEX_ENDOF) {
        return 0;
    } else if (token.type == LEX_KEYWORD && strcmp(token.data.string, "function") == 0) {
        SToken token = advGetToken();
        if (token.type == LEX_WORD) {
            //Now I can do something!
            //I can create Tree but, will it be good?
            token.type = LEX_FUNCTION;
            tree = createTree(token, NULL, NULL);
            token = advGetToken();
            if (token.type == LEX_BRACKET_R_L) {
                token = advGetToken();
                return ruleIdList(token, tree);
            } else {
                return -1;
            }
        } else {
            return -1;
        }
    } else if (token.type == LEX_IDENT || token.type == LEX_SEMICOLON || (token.type == LEX_KEYWORD && (strcmp(token.data.string, "return") == 0 || strcmp(token.data.string, "if") == 0 || strcmp(token.data.string, "while") == 0))) {
        int result = ruleStat(token);
        if (result == 0) {
            SToken token = advGetToken();
            ruleStList(token);
        } else {
            return result;
        }
    } else {
        return -1;
    }
    return 0;
}

/**
 * Rule for nonterm STAT
 * @param token
 * @param tree
 * @return 
 */
int ruleStat(SToken token, SASSItem *tree) {
    if (token.type == LEX_KEYWORD && strcmp(token.data.string, "if") == 0) {
        token = advGetToken();
        if (token.type == LEX_BRACKET_R_L) {
            token = advGetToken();
            if (testExpr(token)) {
                //Call prec.
            } else {
                return -1;
            }
        } else {
            return -1;
        }
    } else if (token.type == LEX_KEYWORD && strcmp(token.data.string, "while") == 0) {
        token = advGetToken();
        if (token.type == LEX_BRACKET_R_L) {
            if (testExpr(token)) {
                //Call prec.
            } else {
                return -1;
            }
        } else {
            return -1;
        }
    } else if (token.type == LEX_IDENT) {
        token = advGetToken();
        if (token.type == LEX_ASSIGN) {
            token = advGetToken();
            return ruleAssignList(token);
        } else {
            return -1;
        }
    } else if (token.type == LEX_SEMICOLON) {
        token = advGetToken();
        return ruleStList(token);
    } else if (token.type == LEX_WORD) {
        token = advGetToken();
        if (token.type == LEX_BRACKET_R_L) {
            token = advGetToken();
            return ruleItemList(token);
        }
    } else {
        return -1;
    }
    return 0;
}

/**
 * Rule for nonterm IF-LIST
 * @param token
 * @param tree
 * @return 
 */
int ruleIfList(SToken token, SASSItem *tree) {
    if (token.type == LEX_BRACKET_C_R) {
        return 0;
    } else if (token.type == LEX_SEMICOLON) {
        SToken token = advGetToken();
        return ruleIfList(token);
    } else if (token.type == LEX_IDENT || token.type == LEX_SEMICOLON || (token.type == LEX_KEYWORD && (strcmp(token.data.string, "return") == 0 || strcmp(token.data.string, "if") == 0 || strcmp(token.data.string, "while") == 0))) {
        return ruleStat(token);
    } else {
        return -1;
    }
    return 0;
}

/**
 * Role for nonterm FUNC-LIST
 * @param token
 * @param tree
 * @return 
 */
int ruleFuncList(SToken token, SASSItem *tree) {
    if (token.type == LEX_WORD) {
        SToken token = advGetToken();
        if (token.type == LEX_BRACKET_R_L) {
            token = advGetToken();
            return ruleItemList(token);
        } else {
            return -1;
        }
    } else {
        return -1;
    }
}

/**
 * Rule for nonterm ID-LIST
 * @param token
 * @param tree
 * @return 
 */
int ruleIdList(SToken token, SASSItem *tree) {
    if (token.type == LEX_IDENT) {
        return 0;
    } else {
        return -1;
    }
}


/**
 * Rule for nonterm ASSIGN-LIST
 * @param token
 * @param tree
 * @return 
 */
int ruleAssignList(SToken token, SASSItem *tree) {
    if (testExpr(token)) {
        //Call prec.
    } else {
        return -1;
    }
}

/**
 * Rule for nonterm IDID-List
 * @param token
 * @param tree
 * @return 
 */
int ruleIdidList(SToken token, SASSItem *tree) {
    if (token.type == LEX_COMMA) {
        SToken token = advGetToken();
        if (token.type == LEX_BRACKET_R_L) {
            return 0;
        } else {
            return -1;
        }
    } else {
        return -1;
    }
}

/**
 * Rule for nonterm ITEM-LIST
 * @param token
 * @param tree
 * @return 
 */
int ruleItemList(SToken token, SASSItem *tree) {
    if (testExpr(token)) {
        //Call prec.
    } else if (token.type == LEX_COMMA) {
        SToken token = advGetToken();
        return ruleItemList(token);
    } else if (token.type == LEX_BRACKET_R_R) {
        return 0;
    } else {
        return -1;
    }
}

SASSItem* createLeaf(SToken token) {
    SASSItem* leaf = (SASSItem*) malloc(sizeof SASSItem);
    if(leaf == NULL){
        return NULL;
    } else {
        leaf->token = token;
        leaf->lItem = NULL;
        leaf->rItem = NULL;
        leaf->type = LEAF;
        return leaf;
    }
}

SASSItem* createTree(SToken token, SASSItem* left, SASSItem* right) {
    SASSItem* tree = (SASSItem*) malloc(sizeof SASSItem);
    if(tree == NULL){
        return NULL;
    } else {
        tree->token = token;
        tree->lItem = left;
        tree->rItem = right;
        tree->type = TREE;
        return tree;
    }
}

/**
 * Destroy ASS Item
 * @param item
 */
void destroySASSItem(SASSItem *item){
    if(item != NULL){
        //Destroy Token?
        free(item);
        item = NULL;
    }
}

SToken advGetToken(){
    SToken token = getToken();
    
    static int variablesNum = 0;
    
    SHashtTable* topTable = sTableTop(_globalTable);
    
    if(token.type == LEX_IDENT){
        //Handle Idents!
        SHTableItem *item = htableLookup(topTable, token.data.string);
        item->data.type = EMPTY;
    } else if (token.type == LEX_WORD){
        //Handle functions
    } else if(token.type == LEX_INT) {
        //convert int to string
        char name[10];
        variablesNum++;
        sprintf(name, "%d", variablesNum);
        SHTableItem *item = htableLookup(topTable, name);
        item->data.type = INT;
        item->data.data.integer = atoi(token.data.string);
        //convert token to IDENT and return it
        stringDestroy(&token.data);
        token.type = LEX_IDENT;
        token.data = stringInit(name);
    } else if(token.type == LEX_DOUBLE){
        char name[10];
        variablesNum++;
        sprintf(name, "%d", variablesNum);
        SHTableItem *item = htableLookup(topTable, name);
        item->data.type = REAL;
        item->data.data.real = strtod(token.data.string);
        stringDestroy(&token.data);
        token.type = LEX_IDENT;
        token.data = stringInit(name);
    } else if(token.type == LEX_STRING){
        char name[10];
        variablesNum++;
        sprintf(name, "%d", variablesNum);
        SHTableItem *item = htableLookup(topTable, name);
        item->data.type = STRING;
        item->data.data.string = stringInit(token.data.string);
        stringDestroy(&token.data);
        token.type = LEX_IDENT;
        token.data = stringInit(name);
    }
    return token;
}

int precAnalytics(SToken *inputResulToken, SASSItem *resultTree){
    SToken input = *inputResulToken;
    SExtenStackData top, current, current2, current3, opener;
    
    top.token = tokenInit(LEX_SEMICOLON, " ", 0, 0);
    top.tree = NULL;
    
    opener.token = tokenInit(NON_TERM, "<", 0, 0);
    opener.tree = NULL;
    
    SExtenStack* stack;
    stackInit(stack);
    
    stackPush(stack, top);
    
    do{	
	switch (preced_table[top.token.type][input.type]) {
        case '=':
	    current.token = input;
	    current.tree = NULL;
            stackPush(stack, current);
	    input = advGetToken();
            break;
        case '<':
	    stackPush(stack, opener);
	    current.tree = NULL;
	    current.token = input;	    
            stackPush(stack, current);
	    input = advGetToken();	    
            break;
	case '>':
            if(stack->data[stack->top-1].token.data.string[0] == '<' && stack->data[stack->top-1].token.type == LEX_IDENT){
		current = stackPop(stack);
		stackPop(stack);
		current.tree = createLeaf(current.token);
		current.token.type = NON_TERM;
		stackPush(stack, current);
            }else if(stack->data[stack->top-3].token.data.string[0] == '<' && stack->data[stack->top-1].token.type < 12){
		current = stackPop(stack);
		current2 = stackPop(stack);			
		current3 = stackPop(stack);
		stackPop(stack);
		
		current.tree = createTree(current2.token, current3.tree, current.tree);
		current.token.type = NON_TERM;
		stackPush(stack, current);
            }else{
		return ERR_SYNTAX;
            }
            break;    
	default:
	    return ERR_SYNTAX;
	    break;
	}
	
      top= stackGetFirstTerm(stack);
    }while(top.token.type == LEX_SEMICOLON && (input.type == LEX_SEMICOLON || input.type == LEX_BRACKET_R_R));
    
    inputResulToken->type = input.type;
    inputResulToken->data = input.data;
    inputResulToken->row = input.row;
    inputResulToken->column = input.column;
    
    resultTree = top.tree;
    
    tokenDestroy(top.token);
    stackDestroy(stack);
    return 0;
}