#include "compiler_abi.h"
#include "options_file.h"
#include "compiler_operators.h"
extern int __cdecl switch_range(int, unsigned int *);
extern int __cdecl copy_words8(unsigned int *, unsigned int *);
extern SdsExpression *__cdecl backend_copy_expression_node(const void *);
extern SdsExpression *__cdecl make_typed_constant(unsigned int, unsigned int *);
extern SdsExpression *__cdecl make_node(unsigned char, unsigned int, unsigned int, unsigned int *);
extern unsigned int int_type_header[2];
extern int lib_sprintf(char *const Buffer, const char *const Format, ...);
extern char str_case_0x[];
extern void __cdecl emit_conditional_branch(SdsTypeHeader *, unsigned int, char *Source);
extern void __cdecl emit_jump_to_label(int, unsigned int, char *Source);
extern int branch_always_code;
extern char str_default[];
extern int __cdecl falls_into(unsigned int *, int);
void __cdecl switch_linear(int case_table, unsigned int *switch_action, unsigned int *range);

void __cdecl switch_linear(int case_table, unsigned int *switch_action, unsigned int *range)
{
  SdsExpression *case_constant;
  unsigned int rest_start;
  unsigned int rest_index;
  unsigned int *rest_chunk;
  char rest_default;
  unsigned int case_label;
  char case_text[68];
  unsigned int case_value;
  unsigned int *selector;
  unsigned int case_index;
  SdsTypeHeader *selector_type[2];
  SdsTypeHeader *case_compare;
  int value_shift;
  unsigned int *case_chunk;
  unsigned int *chunk_cursor;

  value_shift = switch_range((int)switch_action, range);
  selector = (unsigned int *)switch_action[12];
  copy_words8(selector_type, selector);
  for ( case_chunk = *(unsigned int **)(case_table + 4); case_chunk; case_chunk = (unsigned int *)*case_chunk )
  {
    for ( case_index = 0; case_chunk[1] > case_index; ++case_index )
    {
      chunk_cursor = case_chunk;
      case_label = *(unsigned int *)(case_chunk[2 * case_index + 3] + 12);
      case_value = case_chunk[2 * case_index + 2] >> value_shift;
      if ( compiler_options.fold_branches )
      {
        if ( *(unsigned int *)(switch_action[10] + 12) == case_label )
        {
          rest_start = case_index + 1;
          rest_default = 1;
          for ( rest_chunk = case_chunk; rest_default && rest_chunk; rest_chunk = (unsigned int *)*rest_chunk )
          {
            for ( rest_index = rest_start; rest_default && rest_chunk[1] > rest_index; ++rest_index )
            {
              if ( rest_chunk[2 * rest_index + 3] != switch_action[10] )
                rest_default = 0;
            }
            rest_start = 0;
          }
          if ( rest_default )
            break;
        }
      }
      case_compare = (SdsTypeHeader *)backend_copy_expression_node(selector);
      case_constant = make_typed_constant(case_value, selector_type);
      case_compare = (SdsTypeHeader *)make_node(EXPR_EQUAL, (unsigned int)case_compare, (unsigned int)case_constant, int_type_header);
      lib_sprintf(case_text, str_case_0x, case_value << value_shift, case_value << value_shift);
      emit_conditional_branch(case_compare, case_label, case_text);
    }
  }
  if ( !compiler_options.fold_branches || !falls_into(switch_action, switch_action[10]) )
    emit_jump_to_label(branch_always_code, *(unsigned int *)(switch_action[10] + 12), str_default);
}
