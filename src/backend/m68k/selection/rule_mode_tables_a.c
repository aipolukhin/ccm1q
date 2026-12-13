#include "compiler_abi.h"

extern char *btst_bit_test_rule_slot;
extern char rule_test_bit_forms_choice_5;
void rule_mode_tables_a(int mode)
{
  if ( mode )
    btst_bit_test_rule_slot = 0;
  else
    btst_bit_test_rule_slot = &rule_test_bit_forms_choice_5;
}
