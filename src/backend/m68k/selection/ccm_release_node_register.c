#include "m68k_selection.h"

void ccm_release_node_register(SdsExpression *node, int assignment_destination)
{
  (void)assignment_destination;
  ccm_release_register(node->register_id);
}
