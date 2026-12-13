#pragma srcfile 1 1 "main.c"
int f(void){return 1;}
#pragma srcfile 1 1 "header.c"
int g(void){return 2;}
#pragma srcfile 0 2 "main.c"
int h(void){return 3;}
