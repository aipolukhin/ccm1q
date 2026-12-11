/* 00474913 emit_stack_pop (READ: adds the bytes to the requested and pending stack pop bytes and crunches sp = sp + pending (assignment 52 to stack_pointer_node) with crunching_stack_pop set; under opt_28 below stack_pop_drop_limit inside a drop region, else counted as emitted) */
#include "ccm1q_raw.h"
extern int requested_stack_pop_bytes __asm__("DAT_004bccec");
extern int pending_stack_pop_bytes __asm__("DAT_004bcce0");
extern int __cdecl select_section(int) __asm__("FUN_00454ad8");
extern int stack_pop_region_begin __asm__("DAT_004bcce4");
extern int __cdecl begin_drop_region() __asm__("FUN_00466670");
extern char opt_28 __asm__("DAT_004be668");
extern int stack_pop_drop_limit __asm__("DAT_004addcc");
extern SdsNodeCandidate *__cdecl make_typed_constant(unsigned int, _DWORD *) __asm__("FUN_004553a0");
extern SdsNodeCandidate *__cdecl backend_copy_expression_node(const void *) __asm__("FUN_00455323");
extern _UNKNOWN stack_pointer_node __asm__("DAT_004bc720");
extern SdsNodeCandidate *__cdecl make_assignment(int, SdsNodeCandidate *, SdsNodeCandidate *node) __asm__("FUN_0040f033");
extern SdsTypeHeaderCandidate *codegen_expression_root __asm__("DAT_004bdca0");
extern char crunching_stack_pop __asm__("DAT_004bc460");
extern int __cdecl crunch(SdsNodeCandidate *node, SdsRuleCandidate *rule, int, int *, int, int *) __asm__("FUN_00421eaf");
extern void __cdecl ccm_release_tree_registers(int) __asm__("FUN_00420fc8");
extern int stack_pop_region_end __asm__("DAT_004bcce8");
extern int __cdecl end_drop_region() __asm__("FUN_004666c1");
extern int emitted_stack_pop_bytes __asm__("DAT_004bccd4");
extern void __cdecl backend_begin_saved_codegen_context() __asm__("FUN_00474a42");
void __cdecl emit_stack_pop(int pop_bytes) __asm__("FUN_00474913");

void __cdecl emit_stack_pop(int pop_bytes)
{
  SdsNodeCandidate *stack_pointer_copy; // eax
  SdsNodeCandidate *pop_constant; // [esp-4h] [ebp-24h]
  SdsTypeHeaderCandidate *saved_expression_root; // [esp+Ch] [ebp-14h]
  char saved_crunching_stack_pop; // [esp+10h] [ebp-10h]
  SdsNodeCandidate *adjust_assignment; // [esp+14h] [ebp-Ch]
  char pop_type[8]; // [esp+18h] [ebp-8h] BYREF

  if ( pop_bytes )
  {
    requested_stack_pop_bytes += pop_bytes;
    pending_stack_pop_bytes += pop_bytes;
    if ( opt_28 && pending_stack_pop_bytes < (unsigned int)stack_pop_drop_limit )
    {
      select_section(0);
      stack_pop_region_begin = begin_drop_region();
    }
    pop_type[0] = 2;
    pop_type[1] = 1;
    *(_WORD *)&pop_type[2] = -4;
    pop_constant = make_typed_constant(pending_stack_pop_bytes, pop_type);
    stack_pointer_copy = backend_copy_expression_node(&stack_pointer_node);
    adjust_assignment = make_assignment(52, stack_pointer_copy, pop_constant);
    saved_expression_root = codegen_expression_root;
    saved_crunching_stack_pop = crunching_stack_pop;
    codegen_expression_root = &adjust_assignment->type_header;
    crunching_stack_pop = 1;
    crunch(adjust_assignment, nullptr, 0, nullptr, 4, nullptr);
    ccm_release_tree_registers((int)adjust_assignment);
    crunching_stack_pop = saved_crunching_stack_pop;
    codegen_expression_root = saved_expression_root;
    if ( opt_28 && pending_stack_pop_bytes < (unsigned int)stack_pop_drop_limit )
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
