/* an interrupt function's asm statements (the recorded example, the recorded example's RESET): a line writing a
   register the prologue does not save (dofunc saves every scratch register an interrupt function's code uses) and a
   mnemonic alone but endfrm's RTS / RTE are the source's own; t2's C code uses A0, t4's D0 and D1 (the recorded example),
   saved, their lines no asm
   @expect asm_read 5 */
extern int trap[10];
extern int *where;
#pragma interrupt()
void t1(void)
{
    asm(" LEA _trap,A0");
    asm(" MOVE.L (A6),(A0)+");
    asm(" MOVE.L 4(A6),(A0)+");
    if (((signed char) trap[2]) != 96)
        asm(" RESET");
}
#pragma interrupt()
void t2(void)
{
    where[3] = trap[1];
    asm(" RESET");
}
void t3(void)
{
    where[1] = trap[0];
}
#pragma interrupt()
void t4(void)
{
    trap[3] = trap[1] * trap[2] + 7;
}
