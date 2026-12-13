#include "compiler_abi.h"
extern void __cdecl ccm_walk_temporary_register_nodes(int, void (__cdecl *)(int, int), int);
extern SdsTypeHeader *codegen_expression_root;
extern void __cdecl backend_materialize_expression(SdsExpression *node, int mode);
void ccm_spill_all_temporaries();

void ccm_spill_all_temporaries()
{
  ccm_walk_temporary_register_nodes(
    (int)codegen_expression_root,
    (void (__cdecl *)(int, int))backend_materialize_expression,
    0);
}
