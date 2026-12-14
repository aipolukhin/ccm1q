#include "compiler_abi.h"
#include "flow_labels.h"
#include "ir_actions.h"
#include "ir_action_codes.h"

SdsAction **alloc_action(SdsAction **output);

SdsAction *add_label_action_at_head(SdsSourceFlowBlock *block, SdsSymbol *label_symbol)
{
  SdsAction *label_action;
  SdsAction *output;

  alloc_action(&output);
  label_action = output;
  output->kind = SDS_ACTION_SOURCE_LABEL;
  label_action->source_label = label_symbol;
  insert_action_at_head((SdsBasicBlock *)block, output, 0);
  return output;
}
