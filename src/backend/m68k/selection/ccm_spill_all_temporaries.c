#include "compiler_abi.h"
#include "m68k_selection.h"

void ccm_spill_all_temporaries(void)
{
  ccm_walk_temporary_register_nodes(
    codegen_expression_root,
    backend_materialize_expression,
    0);
}
