#include "compiler_abi.h"
#include "assembly_output.h"
#include "switch_strategy.h"

int falls_into(unsigned int *, int);
extern int branch_always_code;
extern char str_default[];
void switch_binary(SdsSourceBranchTable *table, SdsSourceFlowBlock *switch_node, const SdsSwitchNarrowing *range_info)
{
  SdsSwitchCaseIterator first_case;
  SdsSwitchCaseIterator last_case;
  int default_label;
  int range_shift;

  range_shift = switch_range(switch_node, range_info);
  default_label = switch_node->branch_target->emission_label;
  if ( table->sorted_case_count )
  {
    make_chunk_iterator(&first_case, table, 0);
    make_chunk_iterator(&last_case, table, table->sorted_case_count - 1);
    emit_binary_tree(table, switch_node->branch_expression,
                            first_case, last_case, default_label, 0, -1, range_shift);
  }
  else if (!falls_into((unsigned int *)switch_node, (int)switch_node->branch_target))
  {
    emit_jump_to_label(branch_always_code, default_label, str_default);
  }
}
