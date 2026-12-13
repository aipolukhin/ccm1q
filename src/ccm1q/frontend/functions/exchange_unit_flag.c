#include "compiler_abi.h"
extern char current_unit_flag;
int __cdecl exchange_unit_flag(char unit_flag);

int __cdecl exchange_unit_flag(char unit_flag)
{
  int previous_flag;

  previous_flag = current_unit_flag;
  current_unit_flag = unit_flag;
  return previous_flag;
}
