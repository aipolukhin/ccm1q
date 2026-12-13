#include "compiler_abi.h"
#include "peephole_state.h"
extern char peep_label_dangling;
extern enum PeepholeState peephole_state;
void peep_reset();

void peep_reset()
{
  peep_label_dangling = 0;
  peephole_state = PEEPHOLE_IDLE;
}
