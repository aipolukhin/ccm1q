#include "compiler_abi.h"
#include "options_file.h"
extern int __cdecl item_tree(int);
extern int __cdecl ccm_template_error(char *Source);
extern char str_fold_last[];
extern int __cdecl find_single_occurrence(SdsExpression *node, int);
extern int __cdecl same_type_class(SdsTypeHeader *first, SdsTypeHeader *second);
extern int *__cdecl mark_label_flag2(int, int);
extern int lib_printf(const char *const Format, ...);
extern char str_fold_last_action[];
extern int __cdecl print_hex_word(FILE *Stream, int);
extern FILE debug_output_file;
extern char fold_last_trace_separator[];
extern char str_into_7[];
extern char fold_last_trace_end[];
int __cdecl fold_last(int fold_block, int definition_item, int use_reference);

int __cdecl fold_last(int fold_block, int definition_item, int use_reference)
{
  int definition_action;
  SdsTypeHeader *assignment_node;
  SdsExpression *use_tree;
  SdsTypeHeader *target_occurrence;

  assignment_node = (SdsTypeHeader *)item_tree(definition_item);
  use_tree = (SdsExpression *)item_tree(*(unsigned int *)(use_reference + 4));
  if ( !assignment_node || !use_tree )
    ccm_template_error(str_fold_last);
  target_occurrence = (SdsTypeHeader *)find_single_occurrence(use_tree, (int)assignment_node[3].derivation_table);
  if ( !target_occurrence || !same_type_class(target_occurrence, assignment_node) )
    return 0;
  ccm_copy_bytes_forward(target_occurrence, assignment_node, 0x30u);
  mark_label_flag2(fold_block, definition_item);
  *(unsigned char *)(*(unsigned int *)(definition_item + 16) + 21) = 29;
  if ( compiler_options.dump_function_passes )
  {
    definition_action = *(unsigned int *)(definition_item + 16);
    lib_printf(str_fold_last_action);
    print_hex_word(&debug_output_file, definition_action);
    lib_printf(fold_last_trace_separator);
    print_hex_word(&debug_output_file, (int)assignment_node);
    lib_printf(str_into_7);
    print_hex_word(&debug_output_file, (int)target_occurrence);
    lib_printf(fold_last_trace_end);
  }
  return 1;
}
