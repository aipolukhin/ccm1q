/* a call or jump to an assembler label (the recorded example `JSR ZERO_RAM`, the recorded example `JMP START`): a C external's
   linker name is "_" and its name (genasm 00405f4c), so no C names a label without it: the source's own asm statement
   @expect asm_read 3 */
int r;
void a1(void) { asm(" JSR ZERO_RAM"); asm(" JSR INIT_VAR"); }
void a2(int k) { if (k) asm(" JMP START"); r = k; }
