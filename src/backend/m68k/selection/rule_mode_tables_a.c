#include "compiler_abi.h"
extern char *btst_bit_test_rule_slot;
extern char btst_bit_test_rule;
void __cdecl rule_mode_tables_a(int mode);

void __cdecl rule_mode_tables_a(int mode)
{
  if ( mode )
    btst_bit_test_rule_slot = 0;
  else
    btst_bit_test_rule_slot = &btst_bit_test_rule;
}
