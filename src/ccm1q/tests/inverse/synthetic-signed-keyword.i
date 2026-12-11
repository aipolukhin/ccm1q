/* a cast to an int printed without `signed` (parse_operator's inverse, print_signed_keyword_char: a short's, an int's and a
   long's keyword only spelling; traced: the original compiler trace one code each pair), a char's kept
   @expect preimage_print J (int) P */
char *P;
int J;
void p1(void) { J = 2730 | (int) P; }
