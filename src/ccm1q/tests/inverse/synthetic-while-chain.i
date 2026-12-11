/* whiles whose tests are || and && chains (statement's inverse, statement_while_chain: inv_statement_while_test_last; traced:
   the original compiler trace
   @expect whiles a1 1
   @expect whiles a2 1 */
char T[20];
int letter, N;
void a1(void) { letter = 0; while (T[letter] == ' ' && T[letter]) letter++; N = letter; }
void a2(void) { while (N < 5 || T[N] == 'x') N++; letter = N; }
