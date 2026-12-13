#include "compiler_abi.h"
extern char current_mode;
extern char unit_mode;
int reset_current_mode();

int reset_current_mode()
{
  int mode;

  mode = current_mode;
  current_mode = unit_mode;
  return mode;
}
