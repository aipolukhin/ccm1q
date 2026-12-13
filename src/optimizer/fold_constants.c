#include "compiler_abi.h"
#include "options_file.h"
#include "compiler_operators.h"
extern SdsSourceRewriteUse *__cdecl find_rewrite_use(void *context_handle, void *owner_identity, int create_if_missing);
extern int __cdecl item_tree(int);
extern int __cdecl copy_words8(unsigned int *, unsigned int *);
extern char backend_normalized_opcodes[];
extern int __cdecl ccm_template_error(char *Source);
extern char str_fold_constants_bad_aop[];
extern SdsExpression *__cdecl copy_expression_tree(unsigned int *);
extern SdsExpression *__cdecl make_node(unsigned char, unsigned int, unsigned int, unsigned int *);
extern int lib_printf(const char *const Format, ...);
extern char str_folding_constant_0[];
extern int __cdecl print_hex_word(FILE *Stream, int);
extern FILE debug_output_file;
extern char str_into[];
extern char fold_constant_operand_trace_end[];
extern int __cdecl push_diagnostic_position(int);
extern int __cdecl eval_en(int);
extern int pop_diagnostic_position();
extern int __cdecl refind_item_objects(void *, SdsExpression *);
extern void __cdecl lv_repair_action(int);
extern int __cdecl header_is_pointer(SdsTypeHeader *type_header);
extern int __cdecl is_foldable_leaf(int);
extern int __cdecl find_first_same_expression(SdsExpression *node, int);
extern SdsExpression *__cdecl backend_copy_expression_node(const void *);
extern SdsExpression *__cdecl backend_convert_expression_type(SdsExpression *node, SdsTypeHeader *target_type);
extern void __cdecl copy_words48(ccm1q_expression_view *destination, const ccm1q_expression_view *source);
extern char str_folding_constant[];
extern char str_into_3[];
extern char fold_constant_result_trace_end[];
int __cdecl fold_constants(int block, int fold_item, int assignment, unsigned int *changed);

int __cdecl fold_constants(int block, int fold_item, int assignment, unsigned int *changed)
{
  SdsExpression *constant_copy;
  SdsExpression *constant_node_copy;
  SdsExpression *right_copy;
  SdsTypeHeader target_type;
  SdsExpression *converted_constant;
  int replaced;
  int occurrence;
  SdsExpression *use_tree;
  int normalized_opcode;
  unsigned int constant_type[2];
  unsigned int assignment_type[2];
  SdsExpression *rebuilt_node;
  void *read_identity;
  unsigned int read_node;
  int tree_node;
  int tree_opcode;
  SdsSourceRewriteUse *rewrite_use;
  SdsSourceRewriteUse *use_view;
  void *owner_identity;
  int assigned_variable;
  void *context_handle;
  int stop;
  int folded;
  int assigned_constant;

  folded = 0;
  stop = 0;
  owner_identity = *(void **)(fold_item + 16);
  assigned_variable = *(unsigned int *)(assignment + 28);
  assigned_constant = *(unsigned int *)(assignment + 32);
  for ( context_handle = *(void **)(block + 4); !stop && context_handle; context_handle = *((void **)context_handle + 1) )
  {
    rewrite_use = find_rewrite_use(context_handle, owner_identity, 0);
    if ( rewrite_use )
    {
      use_view = rewrite_use;
      if ( rewrite_use->definition_count )
      {
        if ( use_view->use_count )
        {
          tree_node = item_tree((int)context_handle);
          tree_opcode = (char)((const SdsExpression *)tree_node)->opcode;
          if ( (backend_opcode_class_flags[tree_opcode] & EXPR_CLASS_ASSIGNMENT) != 0 && tree_opcode != EXPR_ASSIGN )
          {
            if ( is_foldable_leaf(*(unsigned int *)(tree_node + 32)) )
            {
              if ( !header_is_pointer(*(SdsTypeHeader **)(tree_node + 28)) && *(unsigned char *)(*(unsigned int *)(tree_node + 28) + 10) == 19 )
              {
                read_node = *(unsigned int *)(tree_node + 28);
                read_identity = *(void **)(*(unsigned int *)(read_node + 28) + 12);
                if ( read_identity )
                {
                  if ( owner_identity == read_identity )
                  {
                    copy_words8(assignment_type, (unsigned int *)tree_node);
                    for ( normalized_opcode = 0; normalized_opcode < EXPRESSION_OPCODE_COUNT && (normalized_opcode == EXPR_MULTIPLY_BYTES || normalized_opcode == EXPR_MULTIPLY_WORDS || backend_normalized_opcodes[normalized_opcode] != tree_opcode); ++normalized_opcode )
                      ;
                    if ( normalized_opcode >= EXPRESSION_OPCODE_COUNT )
                      ccm_template_error(str_fold_constants_bad_aop);
                    copy_words8(constant_type, (unsigned int *)assigned_constant);
                    right_copy = copy_expression_tree(*(unsigned int **)(tree_node + 32));
                    constant_copy = copy_expression_tree((unsigned int *)assigned_constant);
                    rebuilt_node = make_node(normalized_opcode, (unsigned int)constant_copy, (unsigned int)right_copy, constant_type);
                    rebuilt_node = make_node(EXPR_ASSIGN, read_node, (unsigned int)rebuilt_node, assignment_type);
                    ccm_copy_bytes_forward((void *)tree_node, rebuilt_node, 0x30u);
                    if ( compiler_options.dump_function_passes )
                    {
                      lib_printf(str_folding_constant_0);
                      print_hex_word(&debug_output_file, assigned_constant);
                      lib_printf(str_into);
                      print_hex_word(&debug_output_file, tree_node);
                      lib_printf(fold_constant_operand_trace_end);
                    }
                    push_diagnostic_position(*(unsigned int *)context_handle);
                    if ( eval_en(tree_node) )
                    {
                      if ( !*((unsigned int *)context_handle + 1) )
                        *changed = 1;
                    }
                    pop_diagnostic_position();
                    refind_item_objects(context_handle, (SdsExpression *)tree_node);
                    lv_repair_action((int)context_handle);
                    folded = 1;
                  }
                }
              }
            }
          }
        }
        stop = 1;
      }
      else if ( use_view->use_count )
      {
        use_tree = (SdsExpression *)item_tree((int)context_handle);
        if ( use_tree )
        {
          for ( replaced = 0; ; replaced = 1 )
          {
            occurrence = find_first_same_expression(use_tree, assigned_variable);
            if ( !occurrence )
              break;
            copy_words8(&target_type, (unsigned int *)occurrence);
            constant_node_copy = backend_copy_expression_node((const void *)assigned_constant);
            converted_constant = backend_convert_expression_type(constant_node_copy, &target_type);
            copy_words48((ccm1q_expression_view *)occurrence, (const ccm1q_expression_view *)converted_constant);
            if ( compiler_options.dump_function_passes )
            {
              lib_printf(str_folding_constant);
              print_hex_word(&debug_output_file, assigned_constant);
              lib_printf(str_into_3);
              print_hex_word(&debug_output_file, occurrence);
              lib_printf(fold_constant_result_trace_end);
            }
          }
          if ( replaced )
          {
            push_diagnostic_position(*(unsigned int *)context_handle);
            if ( eval_en((int)use_tree) && !*((unsigned int *)context_handle + 1) )
              *changed = 1;
            pop_diagnostic_position();
            refind_item_objects(context_handle, use_tree);
            lv_repair_action((int)context_handle);
            folded = 1;
          }
        }
      }
    }
  }
  return folded;
}
