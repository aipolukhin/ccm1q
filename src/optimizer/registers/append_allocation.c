#include "compiler_abi.h"

extern SdsSourceBinding *allocation_list_tail;
extern SdsSourceBinding *allocation_list_head;
int append_allocation(int binding)
{
  SdsSourceBinding *entry = (SdsSourceBinding *)binding;
  entry->pending_next = 0;
  if ( allocation_list_tail )
    allocation_list_tail->pending_next = entry;
  else
    allocation_list_head = entry;
  allocation_list_tail = entry;
  return binding;
}
