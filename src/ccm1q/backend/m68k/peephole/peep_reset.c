#include "compiler_abi.h"
extern char peep_label_dangling;
extern int peep_window_state;
void peep_reset();

void peep_reset()
{
  peep_label_dangling = 0;
  peep_window_state = 0;
}
