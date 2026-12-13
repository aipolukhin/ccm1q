#include "compiler_abi.h"
#include "options_file.h"
extern void __cdecl copy_words48(ccm1q_expression_view *destination, ccm1q_expression_view *source);
extern int *__cdecl mark_label_flag2(int, int);
extern int lib_printf(const char *const Format, ...);
extern char str_fold_intermediate_en[];
extern int __cdecl print_hex_word(FILE *Stream, int);
extern FILE debug_output_file;
extern char str_into_folden_3[];
extern char fold_intermediate_trace_end[];
extern int __cdecl push_diagnostic_position(int);
extern int __cdecl item_tree(int);
extern int __cdecl eval_en(ccm1q_expression_view *destination);
extern int __cdecl has_side_effects(int);
extern int pop_diagnostic_position();
int __cdecl fold_intermediate(int block, int fold_item, int fold_expression, ccm1q_expression_view *destination, unsigned int *changed);

int __cdecl fold_intermediate(int block, int fold_item, int fold_expression, ccm1q_expression_view *destination, unsigned int *changed)
{
  int *source_item;
  ccm1q_expression_view *source;

  copy_words48(destination, *(ccm1q_expression_view **)(fold_expression + 32));
  *(unsigned char *)(*(unsigned int *)(fold_item + 16) + 21) = 29;
  mark_label_flag2(block, fold_item);
  if ( compiler_options.dump_function_passes )
  {
    lib_printf(str_fold_intermediate_en);
    print_hex_word(&debug_output_file, fold_expression);
    lib_printf(str_into_folden_3);
    print_hex_word(&debug_output_file, (int)destination);
    lib_printf(fold_intermediate_trace_end);
  }
  source_item = *(int **)(block + 28);
  push_diagnostic_position(*source_item);
  source = (ccm1q_expression_view *)item_tree((int)source_item);
  if ( !has_side_effects((int)source) )
    *changed |= eval_en(source);
  return pop_diagnostic_position();
}
