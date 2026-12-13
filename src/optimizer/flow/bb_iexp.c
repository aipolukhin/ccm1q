#include "compiler_abi.h"
#include "options_file.h"
#include "ir_action_codes.h"
extern SdsAction **alloc_action(SdsAction **output);
extern int lib_printf(const char *const Format, ...);
extern char str_adding_expression_in_bb_iexp_to_a[];
extern int print_hex_word(FILE *Stream, int);
extern FILE debug_output_file;
extern char bb_iexp_trace_end[];
extern int dump_expression_node(int);
extern int return_third(int, int, int);
extern unsigned int *new_item(int, int);
extern int insert_action_before_tail(unsigned int *, int, unsigned short);
SdsAction *bb_iexp(unsigned int *block, int expression)
{
  SdsAction *expression_action;
  SdsAction *output;

  alloc_action(&output);
  if ( compiler_options.dump_expression_rewrites )
  {
    lib_printf(str_adding_expression_in_bb_iexp_to_a);
    print_hex_word(&debug_output_file, (int)output);
    lib_printf(bb_iexp_trace_end);
    dump_expression_node(expression);
  }
  expression_action = output;
  output->kind = SDS_ACTION_EXPRESSION;
  expression_action->payload = return_third((int)block, (int)output, expression);
  expression_action->source_statement = (SdsSourceStatement *)new_item((int)block, (int)output);
  insert_action_before_tail(block, (int)output, 0x18u);
  return output;
}
