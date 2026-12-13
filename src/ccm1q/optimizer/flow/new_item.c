#include "compiler_abi.h"
extern unsigned int __cdecl allocate_item(unsigned int **);
extern int diagnostic_position;
unsigned int *__cdecl new_item(int owner_block, int owner_action);

unsigned int *__cdecl new_item(int owner_block, int owner_action)
{
  SdsSourceStatement *item;
  unsigned int *allocated_item;

  allocate_item(&allocated_item);
  item = (SdsSourceStatement *)allocated_item;
  item->statement_index = (unsigned int)-1;
  item->owner_block = (void *)owner_block;
  item->action_or_context = (void *)owner_action;
  item->diagnostic_position = diagnostic_position;
  return allocated_item;
}
