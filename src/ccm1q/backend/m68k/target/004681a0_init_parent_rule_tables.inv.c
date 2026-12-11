/* Inverse of init_parent_rule_tables (004681a0), from its code: the 98 slots of
   backend_parent_rules_by_opcode cleared, 38 of them (load_rule_table at 51, ...) set to their
   rule tables, then the slots whose table begins with no rule cleared again; the value the
   last loop's, 97.  So the slots before are lost (any): the slots after hold
   (inv_init_parent_rule_tables_holds: 1, or 0). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern unsigned int *parent_rules_init[98] __asm__("DAT_004bd260");
extern unsigned int rule_table_004b38e8_init[] __asm__("PTR_DAT_004b38e8");
extern unsigned int rule_table_004b0768_init[] __asm__("PTR_DAT_004b0768");
extern unsigned int rule_table_004b0b00_init[] __asm__("PTR_DAT_004b0b00");
extern unsigned int rule_table_004b1f20_init[] __asm__("PTR_DAT_004b1f20");
extern unsigned int rule_table_004b0d60_init[] __asm__("PTR_DAT_004b0d60");
extern unsigned int rule_table_004b0e5c_init[] __asm__("DAT_004b0e5c");
extern unsigned int rule_table_004b0ef0_init[] __asm__("PTR_DAT_004b0ef0");
extern unsigned int rule_table_004b1050_init[] __asm__("PTR_DAT_004b1050");
extern unsigned int rule_table_004b11b8_init[] __asm__("PTR_DAT_004b11b8");
extern unsigned int rule_table_004b1348_init[] __asm__("PTR_DAT_004b1348");
extern unsigned int rule_table_004b14c8_init[] __asm__("PTR_DAT_004b14c8");
extern unsigned int rule_table_004b16d0_init[] __asm__("PTR_DAT_004b16d0");
extern unsigned int rule_table_004b18e8_init[] __asm__("PTR_DAT_004b18e8");
extern unsigned int rule_table_004b1ab8_init[] __asm__("PTR_DAT_004b1ab8");
extern unsigned int rule_table_004b1b90_init[] __asm__("PTR_DAT_004b1b90");
extern unsigned int rule_table_004b1c10_init[] __asm__("PTR_DAT_004b1c10");
extern unsigned int rule_table_004b0228_init[] __asm__("PTR_DAT_004b0228");
extern unsigned int rule_table_004b0460_init[] __asm__("PTR_DAT_004b0460");
extern unsigned int rule_table_004b22a8_init[] __asm__("PTR_DAT_004b22a8");
extern unsigned int rule_table_004b1d70_init[] __asm__("PTR_DAT_004b1d70");
extern unsigned int rule_table_004b1f88_init[] __asm__("PTR_DAT_004b1f88");
extern unsigned int rule_table_004b1fc8_init[] __asm__("PTR_DAT_004b1fc8");
extern unsigned int rule_table_004b3b88_init[] __asm__("PTR_DAT_004b3b88");
extern unsigned int rule_table_004b3be8_init[] __asm__("PTR_DAT_004b3be8");
extern unsigned int rule_table_004b3c48_init[] __asm__("PTR_DAT_004b3c48");
extern unsigned int rule_table_004b3cc8_init[] __asm__("PTR_DAT_004b3cc8");
extern unsigned int rule_table_004b3d48_init[] __asm__("PTR_DAT_004b3d48");
extern unsigned int rule_table_004b3da8_init[] __asm__("PTR_DAT_004b3da8");
extern unsigned int rule_table_004b3db4_init[] __asm__("DAT_004b3db4");
extern unsigned int rule_table_004b3db8_init[] __asm__("DAT_004b3db8");
extern unsigned int rule_table_004b3dbc_init[] __asm__("DAT_004b3dbc");
extern unsigned int rule_table_004b3dc0_init[] __asm__("DAT_004b3dc0");
extern unsigned int rule_table_004b3dc4_init[] __asm__("DAT_004b3dc4");
extern unsigned int rule_table_004b3dc8_init[] __asm__("DAT_004b3dc8");
extern unsigned int rule_table_004b3e24_init[] __asm__("DAT_004b3e24");
extern unsigned int rule_table_004b3dcc_init[] __asm__("DAT_004b3dcc");
extern unsigned int rule_table_004b3dd0_init[] __asm__("DAT_004b3dd0");
extern unsigned int rule_table_004b42c0_init[] __asm__("PTR_DAT_004b42c0");
static const struct { int slot; unsigned int *table; } assigned[] = {
  {51, rule_table_004b38e8_init},
  {52, rule_table_004b0768_init},
  {53, rule_table_004b0b00_init},
  {58, rule_table_004b1f20_init},
  {64, rule_table_004b0d60_init},
  {65, rule_table_004b0e5c_init},
  {54, rule_table_004b0ef0_init},
  {55, rule_table_004b1050_init},
  {56, rule_table_004b11b8_init},
  {68, rule_table_004b1348_init},
  {67, rule_table_004b14c8_init},
  {69, rule_table_004b16d0_init},
  {71, rule_table_004b18e8_init},
  {70, rule_table_004b1ab8_init},
  {28, rule_table_004b1b90_init},
  {29, rule_table_004b1c10_init},
  {34, rule_table_004b0228_init},
  {66, rule_table_004b0460_init},
  {33, rule_table_004b22a8_init},
  {30, rule_table_004b1d70_init},
  {31, rule_table_004b1f88_init},
  {59, rule_table_004b1fc8_init},
  {72, rule_table_004b3b88_init},
  {73, rule_table_004b3be8_init},
  {74, rule_table_004b3c48_init},
  {76, rule_table_004b3cc8_init},
  {77, rule_table_004b3d48_init},
  {75, rule_table_004b3da8_init},
  {80, rule_table_004b3db4_init},
  {82, rule_table_004b3db8_init},
  {81, rule_table_004b3dbc_init},
  {83, rule_table_004b3dc0_init},
  {85, rule_table_004b3dc4_init},
  {84, rule_table_004b3dc8_init},
  {16, rule_table_004b3e24_init},
  {17, rule_table_004b3dcc_init},
  {57, rule_table_004b3dd0_init},
  {25, rule_table_004b42c0_init},
};
int inv_init_parent_rule_tables_holds(int value)
{
  unsigned int *want[98];
  int k;
  memset(want, 0, sizeof(want));
  for ( k = 0; k < (int)(sizeof(assigned) / sizeof(assigned[0])); ++k )
    want[assigned[k].slot] = assigned[k].table[0] ? assigned[k].table : 0;
  return !memcmp(want, parent_rules_init, sizeof(want)) && value == 97;
}
