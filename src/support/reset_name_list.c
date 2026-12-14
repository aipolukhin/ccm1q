#include "compiler_abi.h"

extern SdsSymbol *name_list_head;
extern char name_list_kept;
void reset_name_list(void)
{
  name_list_head = 0;
  name_list_kept = 1;
}
