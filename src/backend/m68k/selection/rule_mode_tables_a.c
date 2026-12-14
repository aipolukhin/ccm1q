#include "compiler_abi.h"

extern char *btst_bit_test_rule_slot;
extern char test_word_low_byte_bit_in_memory_rule;
void rule_mode_tables_a(int mode)
{
  if ( mode )
    btst_bit_test_rule_slot = 0;
  else
    btst_bit_test_rule_slot = &test_word_low_byte_bit_in_memory_rule;
}
