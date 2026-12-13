#include "compiler_abi.h"
extern int name_list_head;
extern char name_list_kept;
void reset_name_list();

void reset_name_list()
{
  name_list_head = 0;
  name_list_kept = 1;
}
