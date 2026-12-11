/* a variable read before any assignment (the recorded example's int_buff): find_vars 00450f00 gives the read no definition
   reaches a binding at its statement alone (statement_binding 0045154a), the allocator the register the parameter i's
   byte held there (D7, i dead); the long reads (CMP.L, TST.L, MOVE.L) reach i's byte definition in the low part and
   only the function's entry above it: an uninitialized variable's, a web of its own (the original compiler's notes:
   "; D7 <- i", "; dead <- i", then "; D7 <- int_buff")
   @expect owners_line_notes any
   @expect owners_wrong 0 */
extern void put(int);
extern unsigned char sel;
void uninitialized_read(unsigned char i)
{
    int int_buff;
    put(i);
    put(i + 1);
    put(i + 2);
    if (sel == 2)
    {
        if (int_buff < 100 && int_buff >= 0)
            put(int_buff);
    }
}
