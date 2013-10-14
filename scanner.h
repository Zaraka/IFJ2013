
#ifndef SCANNER_H
#define	SCANNER_H

#include "sstring.h"

#ifdef	__cplusplus
extern "C" {
#endif

    /**
     * Stores all lexem types
     */
    typedef enum TOKEN_TYPE {
        LEX_START = 0,
        WORD_START,
        /**
         * Keyword
         * if, switch, for, while
         */
        KEYWORD,
        /**
         * data type Integer
         * <blockquote>
         * $foo = <b>10</b>;
         * </blockquote>
         */
        INT,
        /**
         * data type Double
         * <blockquote>
         * $foo = <b>2.5</b>;
         * </blockquote>
         */
        DOUBLE,
        /**
         * data type String
         * <blockquote>
         * $foo = <b>"hello"</b>;
         * </blockquote>
         */
        STRING,
        /**
         * intermediate state of identifier
         */
        IDENT_START,
        /**
         * Identifier
         * <blockquote>
         * <b>$foo</b> = "hello world";
         * </blockquote>
         */
        IDENT,
        /**
         * End of file
         */
        ENDOF,
        /**
         * ; Semicolon
         * <blockquote>
         * $foo = 10<b>;</b>
         * </blockquote>
         */
        SEMICOLON,
        /**
         * = Assign operator
         * <blockquote>
         * $foo <b>=</b> 10;
         * </blockquote>
         */
        ASSIGN,
        /**
         * += Assign plus operator
         * <blockquote>
         * $foo <b>+=</b> 10;
         * </blockquote>
         */
        ASSIGN_PLUS,
        /**
         * -= Assign minus operator
         * <blockquote>
         * $foo <b>-=</b> 10;
         * </blockquote>
         */
        ASSIGN_MINUS,
        /**
         * *= Assign multiply operator
         * <blockquote>
         * $foo <b>*=</b> 10;
         * </blockquote>
         */
        ASSIGN_MUL,
        /**
         * /= Assign divide operator
         * <blockquote>
         * $foo <b>/=</b> 10;
         * </blockquote>
         */
        ASSIGN_DIV,
        /**
         * + Plus operator
         * <blockquote>
         * $foo = 10 <b>+</b> $bar;
         * </blockquote>
         * @parser
         * <b>TRUE</b>
         */
        PLUS,
        /**
         * - Minus operator
         * <blockquote>
         * $foo = 10 <b>+</b> $bar;
         * </blockquote>
         * @parser
         * <b>TRUE</b>
         */
        MINUS,
        /**
         * * Multiplication operator
         * <blockquote>
         * $foo = 10 <b>*</b> $bar;
         * </blockquote>
         * @parser
         * <b>TRUE</b>
         */
        MUL,
        /**
         * / Divide operator
         * <blockquote>
         * $foo = 10 <b>/</b> $bar;
         * </blockquote>
         * @parser
         * <b>TRUE</b>
         */
        DIV,
        /**
         * % Modulo operator
         * <blockquote>
         * $foo = 10 <b>%</b> $bar;
         * </blockquote>
         * @parser
         * <b>TRUE</b>
         */
        MODULO,
        /**
         * , Comma operator
         * <b>ONLY IN EXPRESSIONS</b>
         * <blockquote>
         * for($foo = 0<b>,</b>$bar = 10; $foo < 50; $foo++<b>,</b> $bar++){
         * ...
         * </blockquote>
         * @parser
         * <b>TRUE</b>
         */
        COMMA,
        /**
         * == Equals expression
         * <blockquote>
         * if($foo <b>==</b> 10)
         * ...
         * </blockquote>
         * @parser
         * <b>TRUE</b>
         */
        EQUAL,
        /**
         * ! not operator
         * @parser
         * <b>TRUE</b>
         */
        NOT,
        /**
         * != Not equals expression
         * <blockquote>
         * if($foo <b>!=</b> 10)
         * ...
         * </blockquote>
         * @parser
         * <b>TRUE</b>
         */
        NOT_EQUAL,
        /**
         * less than expression
         * <blockquote>
         * if($foo <b><</b> 10)
         * ...
         * </blockquote>
         * @parser
         * <b>TRUE</b>
         */
        LESS_THAN,
        /**
         * more than expression
         * <blockquote>
         * if($foo <b>></b> 10)
         * ...
         * </blockquote>
         * @parser
         * <b>TRUE</b>
         */
        MORE_THAN,
        /**
         * less equals than expression
         * <blockquote>
         * if($foo <b><=</b> 10)
         * ...
         * </blockquote>
         * @parser
         * <b>TRUE</b>
         */
        LESS_E_THAN,
        /**
         * more equals than expression
         * <blockquote>
         * if($foo <b>>=</b> 10)
         * ...
         * </blockquote>
         * @parser
         * <b>TRUE</b>
         */
        MORE_E_THAN,
        /**
         * ++ Increment operator
         * <blockquote>
         * for($foo = 0,$bar = 10; $foo < 50; $foo<b>++</b>, $bar--){
         * ...
         * </blockquote>
         * @parser
         * <b>TRUE</b>
         */
        INC,
        /**
         * -- Decrement operator
         * <blockquote>
         * for($foo = 0,$bar = 10; $foo < 50; $foo++, $bar<b>--</b>){
         * ...
         * </blockquote>
         * @parser
         * <b>TRUE</b>
         */
        DEC,
        /**
         * ( rounded left bracket
         * @parser
         * <b>TRUE</b>
         */
        BRACKET_R_L,
        /**
         * ) rounded right bracket
         * @parser
         * <b>TRUE</b>
         */
        BRACKET_R_R,
        /**
         * [ squared left bracket
         * @parser
         * <b>TRUE</b>
         */
        BRACKET_S_L,
        /**
         * ] squared right bracket
         * @parser
         * <b>TRUE</b>
         */
        BRACKET_S_R,
        /**
         * { complex left bracket
         * @parser
         * <b>TRUE</b>
         */
        BRACKET_C_L,
        /**
         * } complex right bracket
         * @parser
         * <b>TRUE</b>
         */
        BRACKET_C_R,
        /**
         * @parser
         * <b>FALSE</b>
         */
        QUESTION,
        /**
         * @parser
         * <b>FALSE</b>
         */
        PHP_START1,
        PHP_START2,
        PHP_START3,
        PHP_START4,
        /**
         * <?php php start
         * @parser
         * <b>TRUE</b>
         */
        
        PHP_START,
        /**
         * ?> php end
         * @parser
         * <b>TRUE</b>
         */
        PHP_END,
        /**
         * Token doesn't make sense
         * @parser
         * <b>TRUE</b>
         */
        ERROR,
        /**
         * Internal error (e.g. malloc)
         * @parser
         * <b>TRUE</b>
         */
        ERROR_INTER,
        /**
         * @parser
         * <b>FALSE</b>
         */
        NEWLINE,
        /**
         * @parser
         * <b>FALSE</b>
         */
        LEX_END
    } TOKEN_TYPE;

    typedef struct SToken {
        int type;
        SString data;
        int row;
        int column;
    } SToken;


    /**
     * Will return next token in a file
     * @return SToken
     */
    SToken getToken();

    /**
     * will open file and setup data stream 
     * @return 
     */
    bool initScanner(const char* filename);

    /**
     * will destroy scanner and clean up 
     */
    void destroyScanner();


#ifdef	__cplusplus
}
#endif

#endif	/* SCANNER_H */

