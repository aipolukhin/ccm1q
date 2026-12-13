#include "compiler_abi.h"
extern char pending_mode_flag;
int take_pending_mode_flag();

int take_pending_mode_flag()
{
  int pending_flag;

  pending_flag = pending_mode_flag;
  pending_mode_flag = 0;
  return pending_flag;
}
