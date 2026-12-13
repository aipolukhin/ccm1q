#include "compiler_abi.h"
#include "options_file.h"
extern void __cdecl set_jump_target(int, int);
extern int current_block;
extern int __cdecl cxx_resolve_goto_scope_mark(const void *label_record, const void *pending_goto, int statement_flags);
int __cdecl define_label_here(int label_record, int statement_flags);

int __cdecl define_label_here(int label_record, int statement_flags)
{
  unsigned int *pending_goto;

  for ( pending_goto = *(unsigned int **)(label_record + 12); pending_goto; pending_goto = (unsigned int *)*pending_goto )
  {
    if ( (statement_flags & 0x200) == 0 )
      set_jump_target(pending_goto[1], current_block);
    if ( compiler_options.dialect )
      statement_flags = cxx_resolve_goto_scope_mark((const void *)label_record, pending_goto, statement_flags);
  }
  *(unsigned int *)(label_record + 12) = current_block;
  *(unsigned char *)(label_record + 8) = 1;
  return label_record;
}
