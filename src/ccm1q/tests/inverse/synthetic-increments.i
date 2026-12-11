/* an expression statement's v += 1 / v -= 1 printed v++ / v-- (parse_operator's inverse, print_statement_increment):
   make_increment 0048b8e7 gives ++v and v++ the code of v += 1 (traced: the original compiler trace
   analysis/phase12/traces/increment-v1.txt); a step other than 1 stays an op-assignment
   @expect statement_increment IC IC++|IC--|ICP++|ICP--|ICB++|ICS--|ICR.n++|ICR.q++|IC += 2 */
int IC, *ICP;
char ICB;
short ICS;
struct ICr { int n; char *q; } ICR;
void inc_post(void) { IC++; }
void inc_pre(void) { ++IC; }
void inc_assign(void) { IC += 1; }
void dec_post(void) { IC--; }
void dec_assign(void) { IC -= 1; }
void inc_pointer(void) { ICP++; }
void dec_pointer(void) { ICP -= 1; }
void inc_char(void) { ICB += 1; }
void dec_short(void) { ICS--; }
void inc_member(void) { ICR.n++; }
void inc_member_pointer(void) { ICR.q += 1; }
void inc_two(void) { IC += 2; }
