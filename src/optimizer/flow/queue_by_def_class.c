#include "compiler_abi.h"
extern unsigned int __cdecl uses_def_class(int, unsigned int);
extern int __cdecl append_block_list(unsigned int *, int);
extern int loop_definitions_worklist;
extern int ccm1q_ref_list;
int __cdecl queue_by_def_class(int def_record);

int __cdecl queue_by_def_class(int def_record)
{
  int def_class;
  int queued;

  queued = 0;
  def_class = uses_def_class(def_record, *(unsigned int *)(def_record + 28));
  switch ( def_class )
  {
    case 1:
      append_block_list(&loop_definitions_worklist, def_record);
      *(unsigned char *)(def_record + 72) = 1;
      break;
    case 2:
      append_block_list(&ccm1q_ref_list, def_record);
      *(unsigned char *)(def_record + 72) = 2;
      return 1;
    case 3:
      *(unsigned char *)(def_record + 72) = 3;
      break;
  }
  return queued;
}
