#include "compiler_abi.h"
#include "ir_actions.h"
#include "options_file.h"
#include "ir_action_codes.h"

int lib_printf(const char *const Format, ...);
extern char str_inserting_expression_in_bb_iexp[];
int print_hex_word(FILE *Stream, int);
extern FILE debug_output_file;
extern char bb_iexp_an_trace_end[];
int dump_expression_node(int);
int push_diagnostic_position(int);
SdsAction **alloc_action(SdsAction **output);

int pop_diagnostic_position(void);
SdsAction *bb_iexp_an(SdsSourceFlowBlock *block, SdsAction *anchor, SdsExpression *expression)
{
  const SdsSourceStatement *anchor_statement;
  SdsAction *output;

  if ( compiler_options.dump_expression_rewrites )
  {
    lib_printf(str_inserting_expression_in_bb_iexp);
    print_hex_word(&debug_output_file, (int)anchor);
    lib_printf(bb_iexp_an_trace_end);
    dump_expression_node((int)expression);
  }
  anchor_statement = anchor->source_statement;
  if ( anchor_statement )
    push_diagnostic_position(anchor_statement->diagnostic_position);
  alloc_action(&output);
  output->kind = SDS_ACTION_EXPRESSION;
  output->expression = expression;
  output->source_statement = new_item(block, output);
  insert_action_before((SdsBasicBlock *)block, anchor, output, 0x18u);
  if ( anchor_statement )
    pop_diagnostic_position();
  return output;
}
