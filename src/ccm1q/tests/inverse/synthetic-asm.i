int counter;
int table[4];
void f1(void)
{
  asm(" NOP");
  asm(" MOVE.L D0,D1", " ADDQ.L #1,D1");
  asm(" MOVE.L {counter},D0");
  asm(" LEA {table},A0", " MOVE.L (A0),D0");
  asm(" DC.W \\{1,2\\}");
  asm(" ; brace {not a name!} and {unknown_but_long_name_that_ends");
  asm(" TRAP #0\\");
}
