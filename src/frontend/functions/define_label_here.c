#include "compiler_abi.h"
#include "goto_labels.h"
#include "options_file.h"

void set_jump_target(int block, int destination);
extern int current_block;

void define_label_here(SdsGotoLabel *label, int statement_flags)
{
  for ( SdsPendingGoto *pending = label->pending; pending; pending = pending->next )
  {
    if ( (statement_flags & 0x200) == 0 )
      set_jump_target((int)pending->source, current_block);
    if ( compiler_options.dialect )
      statement_flags = cxx_resolve_goto_scope_mark(label, pending, statement_flags);
  }
  label->target = (SdsSourceFlowBlock *)current_block;
  label->state = SDS_GOTO_LABEL_DEFINED;
}
