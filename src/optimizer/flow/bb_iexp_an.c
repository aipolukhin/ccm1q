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
int return_third(int, int, int);
unsigned int *new_item(int, int);

int pop_diagnostic_position(void);
SdsAction *bb_iexp_an(int block, int anchor_action, int expression)
{
  SdsAction *expression_action;
  const SdsSourceStatement *anchor_statement;
  SdsAction *output;

  if ( compiler_options.dump_expression_rewrites )
  {
    lib_printf(str_inserting_expression_in_bb_iexp);
    print_hex_word(&debug_output_file, anchor_action);
    lib_printf(bb_iexp_an_trace_end);
    dump_expression_node(expression);
  }
  anchor_statement = ((const SdsAction *)anchor_action)->source_statement;
  if ( anchor_statement )
    push_diagnostic_position(anchor_statement->diagnostic_position);
  alloc_action(&output);
  expression_action = output;
  output->kind = SDS_ACTION_EXPRESSION;
  expression_action->payload = return_third(block, (int)output, expression);
  expression_action->source_statement = (SdsSourceStatement *)new_item(block, (int)output);
  insert_action_before((SdsBasicBlock *)block, (SdsAction *)anchor_action, output, 0x18u);
  if ( anchor_statement )
    pop_diagnostic_position();
  return output;
}
