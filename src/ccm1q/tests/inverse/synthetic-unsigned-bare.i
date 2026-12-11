/* a constant beside an unsigned int operand printed with no suffix, `8 + strlen (S) != X` (parse_operator's inverse,
   print_unsigned_bare: the usual arithmetic conversions make the int literal unsigned, one tree; traced:
   the original compiler trace the condition printed the branch's, from the truth's tree)
   @expect compared_pointer strlen strlen() + 8 != */
unsigned int strlen(char *);
char S[20]; unsigned int X; int H;
void a3(void) { if (strlen(S) + 8 == X) H = 1; }
