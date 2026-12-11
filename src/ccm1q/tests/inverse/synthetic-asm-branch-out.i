/* a branch to a C external (the recorded example's last line `BRA _Task_Mngr`, a function of another module): no goto leaves a
   function, so the source's own asm statement; the adapter names a branch target outside the function by its symbol
   @expect asm_read 2 */
extern void f1(void);
int r;
void b1(void) { r = 1; asm(" BRA _f1"); }
void b2(int k) { if (k) asm(" BRA _f1"); r = k; }
