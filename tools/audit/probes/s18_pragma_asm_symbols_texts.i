int value;
int other;
#pragma asm_symbols("[]")
void s2(void) { asm(" move.l #1,[value]"); }
#pragma asm_symbols("<>!")
void s3(void) { asm(" move.l #2,<other>"); asm(" dc.b '!<'"); }
#pragma asm_symbols("$")
void s1(void) { asm(" move.l #3,$value$"); }
#pragma asm_symbols()
void s0(void) { asm(" move.l #4,{value}"); }
#pragma asm_symbols("")
void s00(void) { asm(" move.l #5,{other}"); asm(" dc.b '\\{'"); }
