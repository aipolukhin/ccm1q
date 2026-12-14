#include "compiler_abi.h"
#include "m68k_selection.h"
#include "compiler_operators.h"

extern unsigned int register_masks[24];
extern int registers_taken;
bool ccm_is_temporary_register_node(const SdsExpression *node)
{
  return node->opcode == EXPR_REGISTER &&
         (node->register_id == (unsigned int)-1 ||
          (register_masks[node->register_id] & registers_taken) == 0);
}
