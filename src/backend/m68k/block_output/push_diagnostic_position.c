#include "compiler_abi.h"
extern int diagnostic_position_alternate;
extern int saved_diagnostic_position;
extern int diagnostic_position;
extern char position_saved;
int __cdecl push_diagnostic_position(int new_position);

int __cdecl push_diagnostic_position(int new_position)
{
  int result;

  if ( position_saved )
  {
    result = diagnostic_position_alternate;
    saved_diagnostic_position = diagnostic_position_alternate;
    if ( new_position )
    {
      result = new_position;
      diagnostic_position_alternate = new_position;
    }
  }
  else
  {
    result = diagnostic_position;
    saved_diagnostic_position = diagnostic_position;
    if ( new_position )
    {
      diagnostic_position = new_position;
      return new_position;
    }
  }
  return result;
}
