#include "compiler_abi.h"
extern int diagnostic_position_alternate;
extern int saved_diagnostic_position;
extern int diagnostic_position;
extern char position_saved;
int pop_diagnostic_position();

int pop_diagnostic_position()
{
  if ( position_saved )
    diagnostic_position_alternate = saved_diagnostic_position;
  else
    diagnostic_position = saved_diagnostic_position;
  return saved_diagnostic_position;
}
