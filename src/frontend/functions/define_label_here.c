#include "compiler_abi.h"
#include "flow_blocks.h"
#include "goto_labels.h"
#include "options_file.h"

void set_jump_target(int block, int destination);

void define_label_here(SdsGotoLabel *label, int statement_flags)
{
  for ( SdsPendingGoto *pending = label->pending; pending; pending = pending->next )
  {
    if ( (statement_flags & 0x200) == 0 )
      set_jump_target((int)pending->source, (int)current_block);
    if ( compiler_options.dialect )
      statement_flags = cxx_resolve_goto_scope_mark(label, pending, statement_flags);
  }
  label->target = current_block;
  label->state = SDS_GOTO_LABEL_DEFINED;
}
