/* @expect preimage_print gp gp = "%c"
   a string literal stored to a pointer (the firmware build: the recorded example's sprintf(Gstr, "%c", 124), PEA of
   the literal's label): parse_postfix_expression 0043e553's string token makes a label and its data in region string;
   the code names the label, A0's bytes its address (no symbol there): the literal's characters print, not the number.
   Traced: the original compiler trace analysis/phase12/traces/string-literal-v1.txt */
char *gp;
void string_store(void)
{
    gp = "%c";
}
