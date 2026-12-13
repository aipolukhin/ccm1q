#include "compiler_abi.h"
#include "options_file.h"
extern int __cdecl item_tree(int);
extern int __cdecl ccm_template_error(char *Source);
extern char str_fold_exp[];
extern int __cdecl find_single_occurrence(SdsExpression *node, int);
extern int __cdecl same_type_class(SdsTypeHeader *first, SdsTypeHeader *second);
extern int __cdecl copy_words8(unsigned int *, unsigned int *);
extern SdsExpression *__cdecl convert_for_address(SdsExpression *node, SdsTypeHeader *target_type);
extern int __cdecl eval_en(int);
extern int lib_printf(const char *const Format, ...);
extern char str_fold_exp_action[];
extern int __cdecl print_hex_word(FILE *Stream, int);
extern FILE debug_output_file;
extern char fold_exp_trace_separator[];
extern char str_into_5[];
extern char fold_exp_trace_end[];
int __cdecl fold_exp(int block, int fold_item, int use_record);

int __cdecl fold_exp(int block, int fold_item, int use_record)
{
  int use_tree;
  int action;
  SdsTypeHeader target_type;
  SdsTypeHeader *assigned_value;
  SdsTypeHeader *second;
  SdsTypeHeader *first;
  int use_item;

  second = (SdsTypeHeader *)item_tree(fold_item);
  use_item = *(unsigned int *)(use_record + 4);
  first = (SdsTypeHeader *)item_tree(use_item);
  if ( !second || !first )
    ccm_template_error(str_fold_exp);
  first = (SdsTypeHeader *)find_single_occurrence((SdsExpression *)first, (int)second[3].derivation_table);
  if ( !first || !same_type_class(first, second) )
    return 0;
  assigned_value = *(SdsTypeHeader **)&second[4].kind_qualifiers;
  copy_words8(&target_type, first);
  if ( !same_type_class(&target_type, assigned_value) )
    assigned_value = (SdsTypeHeader *)convert_for_address((SdsExpression *)assigned_value, &target_type);
  ccm_copy_bytes_forward(first, assigned_value, 0x30u);
  use_tree = item_tree(use_item);
  eval_en(use_tree);
  *(unsigned char *)(*(unsigned int *)(fold_item + 16) + 21) = 29;
  if ( compiler_options.dump_function_passes )
  {
    action = *(unsigned int *)(fold_item + 16);
    lib_printf(str_fold_exp_action);
    print_hex_word(&debug_output_file, action);
    lib_printf(fold_exp_trace_separator);
    print_hex_word(&debug_output_file, *(unsigned int *)&second[4].kind_qualifiers);
    lib_printf(str_into_5);
    print_hex_word(&debug_output_file, (int)first);
    lib_printf(fold_exp_trace_end);
  }
  return 1;
}
