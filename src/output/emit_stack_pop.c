#include "compiler_abi.h"
#include "options_file.h"
#include "compiler_operators.h"
extern int requested_stack_pop_bytes;
extern int pending_stack_pop_bytes;
extern int __cdecl select_section(int);
extern int stack_pop_region_begin;
extern int __cdecl begin_drop_region();
extern int stack_pop_drop_limit;
extern SdsExpression *__cdecl make_typed_constant(unsigned int, unsigned int *);
extern SdsExpression *__cdecl backend_copy_expression_node(const void *);
extern SdsExpression stack_pointer_node;
extern SdsExpression *__cdecl make_assignment(int, SdsExpression *, SdsExpression *node);
extern SdsTypeHeader *codegen_expression_root;
extern char crunching_stack_pop;
extern int __cdecl crunch(SdsExpression *node, SdsInstructionRule *rule, int, int *, int, int *);
extern void __cdecl ccm_release_tree_registers(int);
extern int stack_pop_region_end;
extern int __cdecl end_drop_region();
extern int emitted_stack_pop_bytes;
extern void __cdecl backend_begin_saved_codegen_context();
void __cdecl emit_stack_pop(int pop_bytes);

void __cdecl emit_stack_pop(int pop_bytes)
{
  SdsExpression *stack_pointer_copy;
  SdsExpression *pop_constant;
  SdsTypeHeader *saved_expression_root;
  char saved_crunching_stack_pop;
  SdsExpression *adjust_assignment;
  char pop_type[8];

  if ( pop_bytes )
  {
    requested_stack_pop_bytes += pop_bytes;
    pending_stack_pop_bytes += pop_bytes;
    if ( compiler_options.defer_small_stack_pops && pending_stack_pop_bytes < (unsigned int)stack_pop_drop_limit )
    {
      select_section(0);
      stack_pop_region_begin = begin_drop_region();
    }
    pop_type[0] = 2;
    pop_type[1] = 1;
    *(unsigned short *)&pop_type[2] = -4;
    pop_constant = make_typed_constant(pending_stack_pop_bytes, pop_type);
    stack_pointer_copy = backend_copy_expression_node(&stack_pointer_node);
    adjust_assignment = make_assignment(EXPR_ADD_ASSIGN, stack_pointer_copy, pop_constant);
    saved_expression_root = codegen_expression_root;
    saved_crunching_stack_pop = crunching_stack_pop;
    codegen_expression_root = &adjust_assignment->type_header;
    crunching_stack_pop = 1;
    crunch(adjust_assignment, 0, 0, 0, 4, 0);
    ccm_release_tree_registers((int)adjust_assignment);
    crunching_stack_pop = saved_crunching_stack_pop;
    codegen_expression_root = saved_expression_root;
    if ( compiler_options.defer_small_stack_pops && pending_stack_pop_bytes < (unsigned int)stack_pop_drop_limit )
    {
      stack_pop_region_end = end_drop_region();
    }
    else
    {
      emitted_stack_pop_bytes += pending_stack_pop_bytes;
      backend_begin_saved_codegen_context();
    }
  }
}
