%{
    #include <math.h>
%}

FNUM [0-9]+\.[0-9]+
INUM [0-9]+
VAR [a-zA-Z_][a-zA-Z0-9_]*
STRING \"[^"]*\" 

%%

{FNUM} { yylval.Float = atof(yytext); return FNUM; }
{INUM} { yylval.Int   = atoi(yytext); return INUM; }


"int"    { yylval.Int = T_INT;    return TYPE; }
"float"  { yylval.Int = T_FLOAT;  return TYPE; }
"string" { yylval.Int = T_STRING; return TYPE; }

"print" { return PRINT; }
"if"    { return IF; }
"else"  { return ELSE; }
"while" { return WHILE; }
"input" { return INPUT; }
"sqrt"  { return SQRT; }
"sin"   { return SIN; }
"cos"   { return COS; }
"tan"   { return TAN; }
"log"   { return LOG; }
"abs"   { return ABS; }

"pi"    { yylval.Float = M_PI; return FNUM; }
"euler" { yylval.Float = M_E;  return FNUM; }

">"  {yylval.Int = 1; return CMP; }
"<"  {yylval.Int = 2; return CMP; }
">=" {yylval.Int = 3; return CMP; }
"<=" {yylval.Int = 4; return CMP; }
"==" {yylval.Int = 5; return CMP; }
"!=" {yylval.Int = 6; return CMP; }

{VAR} {
    yylval.Str = strdup(yytext);
    return VAR;
}

{STRING} {
    yytext[strlen(yytext)-1] = '\0';
    yylval.Str = strdup(yytext + 1);
    return STRING;
}

[-+*/()=^,{}\[\]] {return *yytext;}

"//".*      {;}
[\ \n\t]+ {;}

%%