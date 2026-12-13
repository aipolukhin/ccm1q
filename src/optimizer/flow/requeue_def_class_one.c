#include "compiler_abi.h"
extern int __cdecl queue_by_def_class(int);
int __cdecl requeue_def_class_one(int flow_block);

int __cdecl requeue_def_class_one(int flow_block)
{
  int result;
  int statement_record;

  result = *(unsigned int *)(flow_block + 24);
  for ( statement_record = result; statement_record; statement_record = result )
  {
    if ( *(unsigned char *)(statement_record + 72) == 1 )
      queue_by_def_class(statement_record);
    result = *(unsigned int *)(statement_record + 4);
  }
  return result;
}
