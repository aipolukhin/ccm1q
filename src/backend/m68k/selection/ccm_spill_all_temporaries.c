#include "compiler_abi.h"

void ccm_walk_temporary_register_nodes(int, void (*)(int, int), int);
extern SdsTypeHeader *codegen_expression_root;
void backend_materialize_expression(SdsExpression *node, int mode);
void ccm_spill_all_temporaries(void)
{
  ccm_walk_temporary_register_nodes(
    (int)codegen_expression_root,
    (void (*)(int, int))backend_materialize_expression,
    0);
}
