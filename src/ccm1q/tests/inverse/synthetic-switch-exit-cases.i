/* a switch in an if's then part whose breaks and default jump the function's end through the if / else's join
   (inv_statement_switch_generate, statement_switch_exit_cases: its body up to the else part; the recorded example;
   traced: the original compiler trace
   @expect switches f 2 */
char dir[4]; double num[4];
void f(int k)
{
  if (num[k] < 0.0) {
    switch (dir[k]) {
    case 'E': dir[k] = 'W'; break;
    case 'N': dir[k] = 'S'; break;
    }
  } else {
    switch (dir[k]) {
    case 'W': dir[k] = 'E'; break;
    case 'S': dir[k] = 'N'; break;
    }
  }
}
