#include "compiler_abi.h"
extern int saved_diagnostic_position;
extern int diagnostic_position_alternate;
extern int diagnostic_position;
extern char position_saved;
int __cdecl set_diagnostic_position(int position);

int __cdecl set_diagnostic_position(int position)
{
  int new_position;

  if ( position )
    new_position = position;
  else
    new_position = saved_diagnostic_position;
  if ( position_saved )
    diagnostic_position_alternate = new_position;
  else
    diagnostic_position = new_position;
  return new_position;
}
