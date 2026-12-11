/* 004211db ccm_spill_all_temporaries (READ: crunch spec) */
#include "ccm1q_raw.h"
extern void __cdecl ccm_walk_temporary_register_nodes(int, void (__cdecl *)(int, int), int) __asm__("FUN_00420edd");
extern SdsTypeHeaderCandidate *codegen_expression_root __asm__("DAT_004bdca0");
extern void __cdecl backend_materialize_expression(SdsNodeCandidate *node, int mode) __asm__("FUN_0042101d");
void ccm_spill_all_temporaries() __asm__("FUN_004211db");

void ccm_spill_all_temporaries()
{
  ccm_walk_temporary_register_nodes(
    (int)codegen_expression_root,
    (void (__cdecl *)(int, int))backend_materialize_expression,
    0);
}
