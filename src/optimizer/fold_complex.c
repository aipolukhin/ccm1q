#include "compiler_abi.h"
#include "options_file.h"
extern SdsExpression *__cdecl backend_copy_expression_node(const void *);
extern int __cdecl copy_words8(unsigned int *, unsigned int *);
extern SdsExpression *__cdecl backend_convert_expression_type(SdsExpression *node, SdsTypeHeader *target_type);
extern int __cdecl ccm_same_expression(int, int);
extern void __cdecl copy_words48(ccm1q_expression_view *destination, const ccm1q_expression_view *source);
extern int __cdecl push_diagnostic_position(int);
extern int __cdecl item_tree(int);
extern int __cdecl eval_en(int);
extern int pop_diagnostic_position();
extern int lib_printf(const char *const Format, ...);
extern char str_fold_complex_constant_en[];
extern int __cdecl print_hex_word(FILE *Stream, int);
extern FILE debug_output_file;
extern char fold_complex_input_trace_end[];
extern int *__cdecl mark_label_flag2(int, int);
extern char str_fold_complex_en[];
extern char str_into_folden[];
extern char fold_complex_result_trace_end[];
int __cdecl fold_complex(int block, int fold_item, int fold_expression, ccm1q_expression_view *folded_destination, unsigned int *changed);

int __cdecl fold_complex(int block, int fold_item, int fold_expression, ccm1q_expression_view *folded_destination, unsigned int *changed)
{
  int plain_constant;
  SdsTypeHeader target_type;
  SdsExpression *node;
  int *source_item;
  int assigned_value;

  source_item = *(int **)(*(unsigned int *)(block + 20) + 12);
  if ( *(unsigned char *)(fold_expression + 10) == 51
    && ((assigned_value = *(unsigned int *)(fold_expression + 32), *(unsigned char *)(assigned_value + 10) != 8) || (*(unsigned short *)(assigned_value + 8) & 8) != 0 ? (plain_constant = 0) : (plain_constant = 1),
        plain_constant) )
  {
    node = backend_copy_expression_node(*(const void **)(fold_expression + 32));
    copy_words8(&target_type, folded_destination);
    node = backend_convert_expression_type(node, &target_type);
    if ( ccm_same_expression((int)folded_destination, (int)node) )
      return 0;
    copy_words48(folded_destination, (const ccm1q_expression_view *)node);
    push_diagnostic_position(*source_item);
    node = (SdsExpression *)item_tree((int)source_item);
    *changed |= eval_en((int)node);
    pop_diagnostic_position();
    if ( compiler_options.dump_function_passes )
    {
      lib_printf(str_fold_complex_constant_en);
      print_hex_word(&debug_output_file, (int)folded_destination);
      lib_printf(fold_complex_input_trace_end);
    }
  }
  else
  {
    copy_words48(folded_destination, (const ccm1q_expression_view *)fold_expression);
    *(unsigned char *)(*(unsigned int *)(fold_item + 16) + 21) = 29;
    mark_label_flag2(block, fold_item);
    if ( compiler_options.dump_function_passes )
    {
      lib_printf(str_fold_complex_en);
      print_hex_word(&debug_output_file, fold_expression);
      lib_printf(str_into_folden);
      print_hex_word(&debug_output_file, (int)folded_destination);
      lib_printf(fold_complex_result_trace_end);
    }
  }
  return 1;
}
