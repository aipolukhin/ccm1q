/* a jump to an absolute address (the recorded example `JMP 0x277000`): no C construct prints it (a call through the
   address is JSR), the source's own asm statement
   @expect asm_read 2 */
int r;
void a1(void) { asm(" JMP 0x277000"); }
void a2(int k) { if (k) asm(" JMP 0x8000"); r = k; }
