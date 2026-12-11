/* Inverse of assigns_memory_result (0043da51), from its code: an assignment (51) whose
   right is of class 2: the type its left's (for 31) or right's, one level down
   (ccm_header_base_step), not void (header_is_void), its class's result rule needing the
   non-register path (backend_select_result_rule).  So the value is read by the same tests
   (inv_assigns_memory_result_holds). */
#include "ccm1q_raw.h"
#include "inverse.h"

extern char backend_opcode_class_flags_memory[98] __asm__("DAT_004bd5a0");
extern void __cdecl base_step_memory(const void *source, void *destination) __asm__("FUN_00486a80");
extern int __cdecl header_is_void_memory(const void *header) __asm__("FUN_00485a2e");
extern int __cdecl backend_type_class_memory(const void *header) __asm__("FUN_00486135");
extern void *__cdecl select_result_rule_memory(int type_class, int *requires_nonregister_path) __asm__("FUN_0047054a");

int inv_assigns_memory_result_holds(const InvNode *node, int value)
{
  const InvNode *right = (const InvNode *)node->right_20;
  InvType source, destination;
  int op, requires = 0;
  if ( (signed char)node->opcode_0a != 51 )
    return value == 0;
  op = (signed char)right->opcode_0a;
  if ( !(backend_opcode_class_flags_memory[op] & 2) )
    return value == 0;
  memcpy(&source, (const void *)(op == 31 ? right->left_1c : right->right_20), sizeof(source));
  base_step_memory(&source, &destination);
  if ( header_is_void_memory(&destination) )
    return value == 0;
  select_result_rule_memory(backend_type_class_memory(&destination), &requires);
  return (requires != 0) == (value != 0);
}
