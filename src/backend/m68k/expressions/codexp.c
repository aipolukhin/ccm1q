#include "compiler_abi.h"
#include "options_file.h"
#include "compiler_operators.h"
extern unsigned int ccm_busy_register_mask;
extern SdsTypeHeader *codegen_expression_root;
extern int __cdecl crunch(SdsExpression *node, SdsInstructionRule *rule, int, int *, int, int *);
extern int __cdecl load(SdsInstructionRule *rule, SdsExpression *node, int);
extern int __cdecl backend_type_class(SdsTypeHeader *type_header);
extern SdsInstructionRule *__cdecl backend_select_result_rule(int type_class, int *requires_nonregister_path);
extern int __cdecl copy_words8(unsigned int *, unsigned int *);
extern int __cdecl allocate_frame_slot(SdsTypeHeader *type_header, char *Source);
extern ccm1q_expression_view *__cdecl frame_off(unsigned int, SdsTypeHeader *);
extern SdsExpression *__cdecl make_indirection(SdsExpression *);
extern SdsExpression *__cdecl make_node(unsigned char, unsigned int, unsigned int, unsigned int *);
extern SdsDerivationEntry *__cdecl condition_code(SdsTypeHeader *, int *);
extern void __cdecl ccm_release_tree_registers(int);
extern int __cdecl ccm_template_error(char *Source);
extern char str_codexp[];
void __cdecl codexp(SdsInstructionRule *wanted_rule, SdsTypeHeader *expression_tree);

void __cdecl codexp(SdsInstructionRule *wanted_rule, SdsTypeHeader *expression_tree)
{
  int result_type_class;
  unsigned int temporary_frame_offset;
  SdsExpression *temporary_object;
  SdsExpression *temporary_address;
  SdsTypeHeader temporary_type;
  int requires_nonregister_path;
  SdsExpression *store_node;

  if ( compiler_options.skip_expression_codegen )
  {
    ccm_busy_register_mask = 0;
  }
  else
  {
    codegen_expression_root = expression_tree;
    if ( wanted_rule )
    {
      crunch(
        (SdsExpression *)codegen_expression_root,
        wanted_rule,
        0,
        0,
        0,
        0);
      load(wanted_rule, (SdsExpression *)codegen_expression_root, 0);
    }
    else if ( CCM1Q_LOW_U8(codegen_expression_root[1].derivation_index) == 19 )
    {
      result_type_class = backend_type_class(codegen_expression_root);
      backend_select_result_rule(result_type_class, &requires_nonregister_path);
      if ( requires_nonregister_path )
      {
        copy_words8(&temporary_type, expression_tree);
        temporary_frame_offset = allocate_frame_slot(&temporary_type, 0);
        temporary_address = (SdsExpression *)frame_off(temporary_frame_offset, &temporary_type);
        temporary_object = make_indirection(temporary_address);
        store_node = make_node(EXPR_ASSIGN, (unsigned int)temporary_object, (unsigned int)expression_tree, &temporary_type);
        codexp(0, &store_node->type_header);
      }
      else
      {
        condition_code(expression_tree, 0);
      }
    }
    else
    {
      crunch(
        (SdsExpression *)codegen_expression_root,
        0,
        0,
        0,
        4,
        0);
    }
    ccm_release_tree_registers((int)codegen_expression_root);
    if ( ccm_busy_register_mask )
      ccm_template_error(str_codexp);
  }
}
