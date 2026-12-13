#include "compiler_abi.h"
#include "options_file.h"
#include "ir_action_codes.h"
extern int lib_printf(const char *const Format, ...);
extern char str_inserting_expression_in_bb_iexp[];
extern int __cdecl print_hex_word(FILE *Stream, int);
extern FILE debug_output_file;
extern char bb_iexp_an_trace_end[];
extern int __cdecl dump_expression_node(int);
extern int __cdecl push_diagnostic_position(int);
extern SdsAction **__cdecl alloc_action(SdsAction **output);
extern int __cdecl return_third(int, int, int);
extern unsigned int *__cdecl new_item(int, int);
extern int __cdecl insert_action_before(int, int, unsigned int *, unsigned short);
extern int pop_diagnostic_position();
SdsAction *__cdecl bb_iexp_an(int block, int anchor_action, int expression);

SdsAction *__cdecl bb_iexp_an(int block, int anchor_action, int expression)
{
  SdsAction *expression_action;
  int *anchor_diagnostic_position;
  SdsAction *output;

  if ( compiler_options.dump_expression_rewrites )
  {
    lib_printf(str_inserting_expression_in_bb_iexp);
    print_hex_word(&debug_output_file, anchor_action);
    lib_printf(bb_iexp_an_trace_end);
    dump_expression_node(expression);
  }
  anchor_diagnostic_position = *(int **)(anchor_action + 12);
  if ( anchor_diagnostic_position )
    push_diagnostic_position(*anchor_diagnostic_position);
  alloc_action(&output);
  expression_action = output;
  output->kind = SDS_ACTION_EXPRESSION;
  expression_action->payload = return_third(block, (int)output, expression);
  expression_action->source_statement = (SdsSourceStatement *)new_item(block, (int)output);
  insert_action_before(block, anchor_action, output, 0x18u);
  if ( anchor_diagnostic_position )
    pop_diagnostic_position();
  return output;
}
