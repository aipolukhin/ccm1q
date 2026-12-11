/* Assignment context for a constant whose store fold_constants discarded.
   The former core formatter missed this context; typed front tests did not.
   Known-C byte/word pairs: cast_store_fields_literals.c, trace-v1.txt.
   O(1) time/memory. */
#include "ccm1q_raw.h"
#include "inverse.h"
extern int init_opcode_classes(void) __asm__("FUN_00454350");
int test_main(int argc, const char **argv, const char **envp) __asm__("FUN_00418282");
int test_main(int argc, const char **argv, const char **envp)
{
  InvType type;
  char text[192];
  (void)argc, (void)argv, (void)envp;
  init_opcode_classes();
  memset(&type, 0, sizeof(type));
  type.kind_qualifiers = 0x22;
  if ( !inv_parse_operator_c_assignment_literal(&type, 0xfffffc0eu, text, sizeof(text)) || strcmp(text, "14") )
    return 1;
  type.kind_qualifiers = 0x23;
  if ( !inv_parse_operator_c_assignment_literal(&type, 0x81f4u, text, sizeof(text)) || strcmp(text, "33268") )
    return 2;
  type.kind_qualifiers = 0x13;
  if ( !inv_parse_operator_c_assignment_literal(&type, 0x81f4u, text, sizeof(text)) || strcmp(text, "(short) 0x81F4u") )
    return 3;
  return 0;
}
