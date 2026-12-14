#include "compiler_abi.h"
#include "ir_actions.h"
#include "options_file.h"
#include "ir_action_codes.h"

SdsAction **alloc_action(SdsAction **output);
int lib_printf(const char *const Format, ...);
extern char str_adding_expression_in_bb_iexp_to_a[];
int print_hex_word(FILE *Stream, int);
extern FILE debug_output_file;
extern char bb_iexp_trace_end[];
int dump_expression_node(int);

SdsAction *bb_iexp(SdsSourceFlowBlock *block, SdsExpression *expression)
{
  SdsAction *output;

  alloc_action(&output);
  if ( compiler_options.dump_expression_rewrites )
  {
    lib_printf(str_adding_expression_in_bb_iexp_to_a);
    print_hex_word(&debug_output_file, (int)output);
    lib_printf(bb_iexp_trace_end);
    dump_expression_node((int)expression);
  }
  output->kind = SDS_ACTION_EXPRESSION;
  output->expression = expression;
  output->source_statement = new_item(block, output);
  insert_action_before_tail((SdsBasicBlock *)block, output, 0x18u);
  return output;
}
