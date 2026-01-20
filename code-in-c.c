//The recursive Descent Parser with code generation in
//C programming language

/*This program is  a recursive descent parser with code generation */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define    NORESERVED    4 // number of reserved words
#define    MAXTABLE     10 // length of the symbol table
#define    MAXINTEGER     4 // max. INTEGER in the integer
#define    IDLENGTH     10 // max. length of the IDENTIFIER
#define    MAXADDR    1023 // max. address
#define    MAXCODE     300 // max. code size
#define    STACKSIZE   500 // max. stack size

typedef enum
    {  NAME, INTEGER, PLUS, MINUS, LPAREN,RPAREN, COMMA, SEMI,
                DOLLAR,VARSYM, EQL,BEGINSYM, ENDSYM, PRINTSYM
    } SYMBOL;

typedef enum
    {  INS, LIT, OPR, LOD, STO, OUT } FONCTION;

typedef char ALFA[10];

typedef struct
    {   FONCTION  FC;
        int  AD;
    } INSTRUCTION;

typedef struct
    {
        ALFA  NAME;
        int  VALUE;
    } TABLE_ENTRY;

/*    INS X   :insert the variable in address x in the symbol table               	LIT n  : load the constant n on top of the stack
      OPR x  : perform operation x on topmost two entries of the stack
      LOD x  : load the contents of address x on top of the stack
      STO x  : store the top of the stack in address x
      OUT x  : print the value at address x    */

char CH;
SYMBOL SYM;
ALFA ID,WD;
int NUM;
int CHCOUNT;
int CX;
INSTRUCTION   CODE[MAXCODE+1];
ALFA   RES_WORD[NORESERVED];
SYMBOL   RES_SYM[NORESERVED];
char   MNEMONIC[6][5];
SYMBOL  CH_SYM[8];
TABLE_ENTRY   TABLE[MAXTABLE+1];
int TBX;
int TBXI;
int CXI;
int LINENUM;
SYMBOL ADDOP;
FILE * INFL,* OUTFL;

/*functions prototypes*/
void INTERPRET ();
void LIST_CODE ();
void PROG ();
void VARDEC ();
void COMPD_STMT ();
void STMTS ();
void STATEMENT ();
void PRINT_STMT ();
void ASS_STMT ();
void EXPRESSION ();
void FACTOR ();
void ADDOPER ();
void INSERT ();
int FIND_IT (ALFA ID);
void GENERATE (FONCTION F, int N);
void GETSYM ();
void GETNUMBER ();
void IDENTIFIER ();
void GETNONBLANK ();
void GETCHAR ();
void INITIALIZE ();
void ERROR (int n);

      /*   *********************************************************

      CH: the character read
      SYM: the symbol read
      NUM: has the input number
      CHCOUNT: has the number of characters in the line read,inorder to
               assign the position of the error
      CX: code index
      CODE: contains the generated code
      RES_WORD: contains the reserved words
      RES_SYM:  contains the reserved symbols
      MNEMONIC: contains the list of CODE commands(instructions)
      CH_SYM: contains the symbol that corresponds to the character
      TABLE: contains the IDENTIFIERs (costants,variables)
      TBX: table index
      TBXI: initial table index
      CXI:initial code index
      LINENUM: has the line number
      ADDOP:addition and subtraction


       OPR TYPES:
         0: return
         1:negation
         2:addition
         3:subtraction
        12:NOOP     ****************************************************    */


/*                      *****************
                        *  INFORMATION  *
                        *****************

       The grammar of the language is defined as folows:

Production Rules

program   var-decl     compd-stmt    $
var-decl      VAR     ID   ( , ID)*     |     λ   ;
compd-stmt     BEGIN    stmts    END
stmts     statement    ( ;  statement )*     |     λ
statement      ass-stmt    |    print-stmt    |    λ
ass-stmt     ID   =    exp
print-stmt     PRINT   ID
exp     factor  (add-oper     factor)*
factor      (   exp  )     |     ID    |      INT-LITERAL
add-sign       +    |     -

Production Rules with Semantic Actions

program     #START#  var-decl     compd-stmt    $   #FINISH#
var-decl      VAR     ID  #INSERT#    ( ,  ID   #INSERT# )*    |     λ   ;
compd-stmt     BEGIN    stmts    END
stmts     statement    ( ;  statement )*    |     λ
statement      ass-stmt   |    print-stmt  |    λ
ass-stmt     ID   =    exp    #ASSIGN#
print-stmt     PRINT   ID   #DISPLAY#
exp     factor  (add-oper     factor    #GENERATE-INFIX-OPER# )*
factor      (   exp  )     |     ID   #PROCESS-ID#    |      INT-LITERAL   #PROCESS-LITERAL#
add-sign       +    |     -

*/

void main ()
{
    INITIALIZE();
    GETSYM();
    PROG();
    LIST_CODE();
    INTERPRET();
    fclose(INFL);
    fclose(OUTFL);
 }

void ERROR (int n)
{   // printf("\n %d ERROR \n",(CHCOUNT-1+22));

    printf("\n error \n");

    switch(n){
	case 1: printf("PREMATURE END OF OF FILE \n");              break;
      case 2: printf("= EXPEXTED \n");                          break;
      case 3: printf("THE NUMBER IS TOO LONG \n");              break;
      case 4: printf("THE PROGRAM IS TOO LONG \n");             break;
      case 5: printf("THE IDENTIFIER IS DECLARED BEFORE \n");   break;
      case 6: printf("+, -, (, IDEN, NUMBER  EXPECTED \n");     break;
      case 7: printf("+, - EXPECTED \n");                       break;
      case 8: printf("PRINT  EXPECTED \n");                     break;
      case 10: printf("IDENTIFIER IS NOT DECLARED \n");         break;
      case 11: printf(") EXPECTED \n");                         break;
      case 12: printf("VARIABLE IDEN EXPECTED \n");             break;
      case 13: printf("=  EXPECTED \n");                        break;
      case 18: printf("STAT. BEGINS WITH IDEN,READ,WRITE ,BEGIN  EXPECTED \n");   break;
      case 19: printf("IDEN ,BEGIN  ;  EXPECTED \n");           break;
      case 20: printf("BEGIN  EXPECTED \n");                    break;
      case 21: printf("END  EXPECTED \n");                      break;
      case 22: printf("VAR, BEGIN  EXPECTED \n");               break;
      case 23: printf("IDENTFIER  EXPECTED \n");                break;
      case 24: printf("=  EXPECTED \n");                        break;
      case 25: printf("NUMBER  EXPECTED \n");                   break;
      case 26: printf(";  EXPECTED \n");                        break;
      case 27: printf("VAR, BEGIN  EXPECTED \n");               break;
      case 29: printf("PROGRAM MUST END WITH A PERIOD \n");     break;
      case 30: printf("ILLEGAL CHARACTER \n");                  break;

   }
   fclose(INFL);
   fclose(OUTFL);
   exit(0);
}

void INITIALIZE ()
{
    int i;
    INFL = fopen("insdt.txt","r");
    OUTFL = fopen("outsdt.txt","w");
    strcpy(WD,"          ");

    for(i=0;i <= MAXTABLE;i++)
    {
      strcpy(TABLE[i].NAME , WD);
      TABLE[i].VALUE = 0;
    }
    strcpy(RES_WORD[0],"BEGIN");
    strcpy(RES_WORD[1],"END");
    strcpy(RES_WORD[2],"PRINT");
    strcpy(RES_WORD[3],"VAR");
    RES_SYM[0] = BEGINSYM;
    RES_SYM[1] = ENDSYM;
    RES_SYM[2] = PRINTSYM;
    RES_SYM[3] = VARSYM;
    CH_SYM[0] = PLUS;
    CH_SYM[1] = MINUS;
    CH_SYM[2] = LPAREN;
    CH_SYM[3] = RPAREN;
    CH_SYM[4] = EQL;
    CH_SYM[5] = COMMA;
    CH_SYM[6] = DOLLAR;
    CH_SYM[7] = SEMI;
    strcpy(MNEMONIC[INS] , "INS");
    strcpy(MNEMONIC[OPR] , "OPR");
    strcpy(MNEMONIC[LOD] , "LOD");
    strcpy(MNEMONIC[LIT] , "LIT");
    strcpy(MNEMONIC[STO] , "STO");
    strcpy(MNEMONIC[OUT] , "OUT");
    CHCOUNT = 0;
    CX = 0;
    LINENUM = 1;
    TBX = 0;
    CH = ' ';
    fprintf(OUTFL,"\n               THE INPUT FILE\n");
    fprintf(OUTFL,"               ==============\n");
    fprintf(OUTFL,"\n LINE NO.  \n");
    fprintf(OUTFL," --------  \n");
    fprintf(OUTFL,"( %d )       ", LINENUM);
}



void GETCHAR ()
{
    if ( feof(INFL) )
       ERROR(1);
    else{
       fscanf(INFL,"%c",&CH);
       if (CH == '\n')
       {
          LINENUM = LINENUM+1;
          CHCOUNT = 0;
          CH = ' ';
          fprintf(OUTFL ,"\n( %d )      ", LINENUM);
       }
       else{
          CHCOUNT = CHCOUNT+1;
          fprintf(OUTFL,"%c",CH);
       }
    }

}

void GETNONBLANK ()
{
    while(CH==' ')
      GETCHAR();
}


void IDENTIFIER ()
{
    int I,J,K;
    int  WORDLEN;   /*IDENTIFIER LENGTH */
    WORDLEN = 0;

    while( isalpha(CH) )
    {
       if( WORDLEN<IDLENGTH )
       {    WD[WORDLEN] = CH;
          WORDLEN = WORDLEN+1;
       }
       WD[WORDLEN] = '\0';
       GETCHAR();
    }

 /*The following code is a binary search for IDENTIFIER in the reserved
    words table RES_WORD */

    strcpy(ID,WD);
    I = 0;
    K = NORESERVED;

    do  {
        if (strcmp(ID,RES_WORD[I])==0)
            { K=I;
              break;
            }
        I++;
        } while( I< NORESERVED);

    if (K<NORESERVED)
      SYM = RES_SYM[K];
    else
      SYM = NAME;
}

void GETNUMBER ()
{
    int I;
    I = 0;
    NUM = 0;
    SYM = INTEGER;
    while( isdigit(CH) )
    {
       NUM = 10*NUM + ((int)(CH)-(int)('0'));
       I = I+1;
       GETCHAR();
    }

    if (I > MAXINTEGER)
    ERROR(3);
}

void GETSYM ()
{
    GETNONBLANK ();
    if( isalpha(CH) )
       IDENTIFIER();
    else{
       if( isdigit(CH) )
         GETNUMBER();
       else{
         if(CH=='+'|| CH=='-'|| CH=='('|| CH=='('|| CH==')'|| CH=='='|| CH==','|| CH==';'|| CH=='$')
         {
           switch(CH)
           {
             case '+' : SYM = CH_SYM[0];  break;
             case '-' : SYM = CH_SYM[1];  break;
             case '(' : SYM = CH_SYM[2];  break;
             case ')' : SYM = CH_SYM[3];  break;
             case '=' : SYM = CH_SYM[4];  break;
             case ',' : SYM = CH_SYM[5];  break;
             case '$' : SYM = CH_SYM[6];  break;
             case ';' : SYM = CH_SYM[7];  break;
           }
           GETCHAR();
         }
         else
            ERROR(30);
       }
    }
}

 /* This procedure stores the generated code in the CODE array */
void GENERATE (FONCTION F, int N)
{
    if (CX > MAXCODE)
      ERROR(4);
    CODE[CX].FC = F;
    CODE[CX].AD = N;
    CX = CX+1;
}

/*This procedure locates the IDENTIFIER in the symbol table TABLE
      by returning the index of the IDENTIFIER in the table, and if it
      is not there it returns 0 */

int FIND_IT (ALFA ID)
{
    int I;
    strcpy(TABLE[0].NAME , ID);
   I = TBX;
    while (strcmp(TABLE[I].NAME , ID)!=0)
       I = I-1;
    return I;
}

/* This procedure stores the IDENTIFIER in the symbol table,
       meanwhile it generates the code required */
void INSERT ()
{
    int I;
    TBX = TBX+1;
    strcpy(TABLE[TBX].NAME , ID);
    TABLE[TBX].VALUE = 0;
    GENERATE(INS, TBX);

/* The following code checks whether the IDENTIFIER is declared before */

    I = TBX - 1;
    while (strcmp(TABLE[I].NAME , ID)!=0 && (I > TBXI))
      I =I-1;
    if (strcmp(TABLE[I].NAME , ID) == 0 )
      ERROR(5);

}

void ADDOPER ()
{
    if (SYM == PLUS || SYM == MINUS)
    {
       ADDOP = SYM;
       GETSYM();
    }
    else
      ERROR(7);
}

void FACTOR ()
{
   int I;

   if (SYM == NAME)
   {
     I = FIND_IT(ID);
     if (I == 0)
       ERROR(10);
     else
      GENERATE(LOD,I);
     GETSYM();
   }
   else
     if(SYM == INTEGER)
     {
       if (NUM > MAXADDR)
         ERROR(3);
       GENERATE(LIT,NUM);
       GETSYM();
     }
     else
       if(SYM == LPAREN)
        {
          GETSYM();
          EXPRESSION();
          if (SYM == RPAREN)
            GETSYM();
          else
            ERROR(11);
        }
}


void EXPRESSION ()
{
    FACTOR();
    while(SYM == PLUS || SYM == MINUS)
    {
       ADDOPER();
       FACTOR();
       if (ADDOP == PLUS)
        GENERATE(OPR,2);
       else
        GENERATE(OPR,3);
    }
}

void ASS_STMT ()
{
/* ass-stmt---->NAME =    exp
      [NAME] = FIRST(ASS_STMT)    */

    int I;
    if(SYM == NAME)
    {
       I = FIND_IT(ID);
       if (I == 0)
        ERROR(10);
       GETSYM();
       if (SYM == EQL)
        GETSYM();
       else
        ERROR(13);
       EXPRESSION();
       GENERATE(STO,I);
    }
    else
       ERROR(23);
}


void PRINT_STMT ()
{
    int I;
    if(SYM == PRINTSYM)
      GETSYM();
    else
      ERROR(8);
    if(SYM == NAME)
    {
       I = FIND_IT(ID);
       if (I == 0)
         ERROR(10);
       GETSYM();
       GENERATE(OUT,I);
    }
    else
      ERROR(23);
}

void STATEMENT ()
{
    if(SYM == NAME)
       ASS_STMT();
    else
      if(SYM == PRINTSYM)
         PRINT_STMT();
      else
        if(SYM != SEMI && SYM != ENDSYM)
           ERROR(18);
}
void STMTS ()
{
    if(SYM == NAME || SYM == BEGINSYM || SYM == SEMI)
    {
       STATEMENT();
       while (SYM == SEMI)
       {
         GETSYM();
         STATEMENT();
       }
    }
    else
      if(SYM != ENDSYM)
         ERROR(19);
}


void COMPD_STMT ()
{
    if(SYM == BEGINSYM)
       GETSYM();
    else
       ERROR(20);
    STMTS();
    if(SYM == ENDSYM)
       GETSYM();
    else
       ERROR(21);
}

void VARDEC ()
{
    if(SYM == VARSYM)
    {
       GETSYM();
       if(SYM == NAME)
       { INSERT();
         GETSYM();
       }
       else
         ERROR(23);
       while(SYM == COMMA)
       {
         GETSYM();
         if(SYM == NAME)
         {  INSERT();
            GETSYM();
         }
         else
            ERROR(23);
       }
       if(SYM == SEMI)
         GETSYM();
       else
         ERROR(26);
    }
    else
     if (SYM != BEGINSYM)
        ERROR(27);
}

void PROG ()
{
    TBXI = TBX;
    CODE[0].AD  = CX;
    CXI  = CX;
    VARDEC();
    COMPD_STMT();
    GENERATE(OPR,0);
    if (SYM != DOLLAR)
       ERROR(29);
}

void LIST_CODE ()
{
    int I;
    char SFC[5];
    fprintf(OUTFL,"\n                    THE CODE GENERATED\n");
    fprintf(OUTFL,"                    ******************\n\n");
    for(I=CXI;I<CX;I++)
    {
      if(CODE[I].FC == INS)         strcpy(SFC , "INS");
      if(CODE[I].FC == OPR)         strcpy(SFC , "OPR");
      if(CODE[I].FC == LOD)         strcpy(SFC , "LOD");
      if(CODE[I].FC == LIT)         strcpy(SFC , "LIT");
      if(CODE[I].FC == STO)         strcpy(SFC , "STO");
      if(CODE[I].FC == OUT)         strcpy(SFC , "OUT");

      fprintf(OUTFL,"%d   %s   %d\n",I,SFC,CODE[I].AD);
    }
   fprintf(OUTFL,"\n");
}

void INTERPRET ()
{
    int P, B, T;
    int S[STACKSIZE+1];
    fprintf(OUTFL," START INTERPRETER\n");
    T  = 0;
    B  = 1;
    P  = 0;
    S[0]  = 0;
    fprintf(OUTFL,"\n THE EXECUTION PART\n");
    fprintf(OUTFL,"==================\n");
    fprintf(OUTFL,"\n          CODES GENERATED          STACK\n");
    fprintf(OUTFL,"          ===============          ==========\n");
    fprintf(OUTFL,"\n PRG CNT    INST.    ADD    INDEX    VALUE\n");
    fprintf(OUTFL," -------    -----    ---    -----    -----\n\n");
    do{
        fprintf(OUTFL," %d         %s       %d\n",P,MNEMONIC[CODE[P].FC], CODE[P].AD);
        P  = P + 1;
        switch(CODE [P - 1].FC)
        {
          case LIT: T  = T + 1;
                    S[T]  = CODE [P - 1].AD;
                    fprintf(OUTFL,"\t\t\t      %d      %d\n",T,S[T]);
                    break;
          case OPR:     switch(CODE [P - 1].AD)
                    {
                      case 0:T  = B - 1;
                             P  = S[T];
                             fprintf(OUTFL,"\n");
                             break;
                      case 2:T = T - 1;
                             S[T] = S[T] + S[T + 1];
                             fprintf(OUTFL,"\t\t\t      %d      %d\n",T,S[T]);
                             break;
                      case 3:T = T - 1;
                             S[T] = S[T] - S[T + 1];
                             fprintf(OUTFL,"\t\t\t      %d      %d\n",T,S[T]);
                             break;
                    }
                    break;
          case LOD: T = T + 1;
                    S[T] = TABLE[CODE [P - 1].AD].VALUE;
                    fprintf(OUTFL,"\t\t\t      %d      %d\n",T,S[T]);
                    break;
          case STO: TABLE[CODE [P - 1].AD].VALUE = S[T];
                    fprintf(OUTFL,"\t\t\t      %d      %d\n", CODE [P - 1].AD,S[T]);
                    T = T - 1;
                    break;
          case OUT: printf("ANSWER IS = %d\n ",TABLE[CODE [P - 1].AD].VALUE);
                    fprintf(OUTFL,"ANSWER IS = %d\n", TABLE[CODE [P - 1].AD].VALUE);
                    T = T - 1;
                    break;
        }
      }while(P != 0);
      fprintf(OUTFL," END  INTERPRETER \n");
}