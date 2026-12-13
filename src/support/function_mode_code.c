#include "compiler_abi.h"
extern unsigned int compare_folded(char *, int);
extern char str_called[];
extern char str_calling[];
int function_mode_code(int name)
{
  if ( !compare_folded(str_called, name) )
    return 2;
  if ( compare_folded(str_calling, name) )
    return -1;
  return 0;
}
