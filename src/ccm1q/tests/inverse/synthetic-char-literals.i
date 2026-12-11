/* a plain char's printable constant printed as its character (parse_operator's inverse, print_char_literal: the lexer's
   '4' an int 52, one tree; traced: the original compiler trace an unsigned char's code kept
   @expect statement_char CL CL[3] = ' '|== '4'|!= '.' */
char CL[8];
unsigned char CU;
int CG, CH;
void ch_assign(void) { CL[3] = ' '; }
void ch_compare(void) { CG = (CL[1] == '4'); }
void ch_differ(void) { CH = (CL[2] != '.'); }
void ch_code(void) { CG = (CU == 37); }
