#include "compiler_abi.h"
#include "expression_listing.h"
#include "driver_streams.h"
#include "ir_actions.h"
#include "options_file.h"
#include "ir_action_codes.h"

SdsAction **alloc_action(SdsAction **output);
int lib_printf(const char *const Format, ...);
extern char str_adding_expression_in_bb_iexp_to_a[];
extern FILE debug_output_file;
extern char bb_iexp_trace_end[];

SdsAction *bb_iexp(SdsSourceFlowBlock *block, SdsExpression *expression)
{
  SdsAction *output;

  alloc_action(&output);
  if ( compiler_options.dump_expression_rewrites )
  {
    lib_printf(str_adding_expression_in_bb_iexp_to_a);
    print_debug_address(&debug_output_file, output);
    lib_printf(bb_iexp_trace_end);
    dump_expression_node(expression);
  }
  output->kind = SDS_ACTION_EXPRESSION;
  output->expression = expression;
  output->source_statement = new_item(block, output);
  insert_action_before_tail((SdsBasicBlock *)block, output, 0x18u);
  return output;
}
