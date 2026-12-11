/* 004681a0 init_parent_rule_tables (READ: backend_parent_rules_by_opcode cleared, 38 slots set to their rule tables (load_rule_table, parent_rules_for_opcode_53, ...), the ones whose table is empty cleared) */
#include "ccm1q_raw.h"
extern SdsRuleCandidate **backend_parent_rules_by_opcode __asm__("DAT_004bd260");
extern int load_rule_table __asm__("DAT_004bd32c");
extern _UNKNOWN *assign_rules __asm__("PTR_DAT_004b38e8");
extern int ccm1q_ref_004bd330 __asm__("DAT_004bd330");
extern _UNKNOWN *add_assign_rules __asm__("PTR_DAT_004b0768");
extern int parent_rules_for_opcode_53 __asm__("DAT_004bd334");
extern _UNKNOWN *sub_assign_rules __asm__("PTR_DAT_004b0b00");
extern int ccm1q_ref_004bd348 __asm__("DAT_004bd348");
extern _UNKNOWN *ccm1q_ref_004b1f20 __asm__("PTR_DAT_004b1f20");
extern int ccm1q_ref_004bd360 __asm__("DAT_004bd360");
extern _UNKNOWN *test_value_rules __asm__("PTR_DAT_004b0d60");
extern int ccm1q_ref_004bd364 __asm__("DAT_004bd364");
extern _UNKNOWN ccm1q_ref_004b0e5c __asm__("DAT_004b0e5c");
extern int ccm1q_ref_004bd338 __asm__("DAT_004bd338");
extern _UNKNOWN *mul_assign_rules __asm__("PTR_DAT_004b0ef0");
extern int ccm1q_ref_004bd33c __asm__("DAT_004bd33c");
extern _UNKNOWN *div_assign_rules __asm__("PTR_DAT_004b1050");
extern int ccm1q_ref_004bd340 __asm__("DAT_004bd340");
extern _UNKNOWN *ccm1q_ref_004b11b8 __asm__("PTR_DAT_004b11b8");
extern int ccm1q_ref_004bd370 __asm__("DAT_004bd370");
extern _UNKNOWN *ccm1q_ref_004b1348 __asm__("PTR_DAT_004b1348");
extern int ccm1q_ref_004bd36c __asm__("DAT_004bd36c");
extern _UNKNOWN *ccm1q_ref_004b14c8 __asm__("PTR_DAT_004b14c8");
extern int ccm1q_ref_004bd374 __asm__("DAT_004bd374");
extern _UNKNOWN *ccm1q_ref_004b16d0 __asm__("PTR_DAT_004b16d0");
extern int ccm1q_ref_004bd37c __asm__("DAT_004bd37c");
extern _UNKNOWN *ccm1q_ref_004b18e8 __asm__("PTR_DAT_004b18e8");
extern int ccm1q_ref_004bd378 __asm__("DAT_004bd378");
extern _UNKNOWN *ccm1q_ref_004b1ab8 __asm__("PTR_DAT_004b1ab8");
extern int ccm1q_ref_004bd2d0 __asm__("DAT_004bd2d0");
extern _UNKNOWN *neg_in_place_rules __asm__("PTR_DAT_004b1b90");
extern int ccm1q_ref_004bd2d4 __asm__("DAT_004bd2d4");
extern _UNKNOWN *ccm1q_ref_004b1c10 __asm__("PTR_DAT_004b1c10");
extern int ccm1q_ref_004bd2e8 __asm__("DAT_004bd2e8");
extern _UNKNOWN *test_rules __asm__("PTR_DAT_004b0228");
extern int parent_rules_for_opcode_66 __asm__("DAT_004bd368");
extern _UNKNOWN *ccm1q_ref_004b0460 __asm__("PTR_DAT_004b0460");
extern int ccm1q_ref_004bd2e4 __asm__("DAT_004bd2e4");
extern _UNKNOWN *push_rules __asm__("PTR_DAT_004b22a8");
extern int parent_rules_for_opcode_30 __asm__("DAT_004bd2d8");
extern _UNKNOWN *extend_in_place_rules __asm__("PTR_DAT_004b1d70");
extern int ccm1q_ref_004bd2dc __asm__("DAT_004bd2dc");
extern _UNKNOWN *ccm1q_ref_004b1f88 __asm__("PTR_DAT_004b1f88");
extern int ccm1q_ref_004bd34c __asm__("DAT_004bd34c");
extern _UNKNOWN *ccm1q_ref_004b1fc8 __asm__("PTR_DAT_004b1fc8");
extern int ccm1q_ref_004bd380 __asm__("DAT_004bd380");
extern _UNKNOWN *ccm1q_ref_004b3b88 __asm__("PTR_DAT_004b3b88");
extern int parent_rules_for_opcode_73 __asm__("DAT_004bd384");
extern _UNKNOWN *ccm1q_ref_004b3be8 __asm__("PTR_DAT_004b3be8");
extern int ccm1q_ref_004bd388 __asm__("DAT_004bd388");
extern _UNKNOWN *ccm1q_ref_004b3c48 __asm__("PTR_DAT_004b3c48");
extern int ccm1q_ref_004bd390 __asm__("DAT_004bd390");
extern _UNKNOWN *mul_bytes_rules __asm__("PTR_DAT_004b3cc8");
extern int ccm1q_ref_004bd394 __asm__("DAT_004bd394");
extern _UNKNOWN *mul_words_rules __asm__("PTR_DAT_004b3d48");
extern int ccm1q_ref_004bd38c __asm__("DAT_004bd38c");
extern _UNKNOWN *ccm1q_ref_004b3da8 __asm__("PTR_DAT_004b3da8");
extern int ccm1q_ref_004bd3a0 __asm__("DAT_004bd3a0");
extern _UNKNOWN ccm1q_ref_004b3db4 __asm__("DAT_004b3db4");
extern int ccm1q_ref_004bd3a8 __asm__("DAT_004bd3a8");
extern _UNKNOWN ccm1q_ref_004b3db8 __asm__("DAT_004b3db8");
extern int ccm1q_ref_004bd3a4 __asm__("DAT_004bd3a4");
extern _UNKNOWN ccm1q_ref_004b3dbc __asm__("DAT_004b3dbc");
extern int ccm1q_ref_004bd3ac __asm__("DAT_004bd3ac");
extern _UNKNOWN ccm1q_ref_004b3dc0 __asm__("DAT_004b3dc0");
extern int ccm1q_ref_004bd3b4 __asm__("DAT_004bd3b4");
extern _UNKNOWN ccm1q_ref_004b3dc4 __asm__("DAT_004b3dc4");
extern int ccm1q_ref_004bd3b0 __asm__("DAT_004bd3b0");
extern _UNKNOWN ccm1q_ref_004b3dc8 __asm__("DAT_004b3dc8");
extern int ccm1q_ref_004bd2a0 __asm__("DAT_004bd2a0");
extern _UNKNOWN ccm1q_ref_004b3e24 __asm__("DAT_004b3e24");
extern int ccm1q_ref_004bd2a4 __asm__("DAT_004bd2a4");
extern _UNKNOWN ccm1q_ref_004b3dcc __asm__("DAT_004b3dcc");
extern int ccm1q_ref_004bd344 __asm__("DAT_004bd344");
extern _UNKNOWN ccm1q_ref_004b3dd0 __asm__("DAT_004b3dd0");
extern int ccm1q_ref_004bd2c4 __asm__("DAT_004bd2c4");
extern _UNKNOWN *ccm1q_ref_004b42c0 __asm__("PTR_DAT_004b42c0");
SdsRuleCandidate **init_parent_rule_tables() __asm__("FUN_004681a0");

SdsRuleCandidate **init_parent_rule_tables()
{
  SdsRuleCandidate **result; // eax
  int i; // [esp+Ch] [ebp-4h]
  int j; // [esp+Ch] [ebp-4h]

  for ( i = 0; i < 98; ++i )
  {
    result = (SdsRuleCandidate **)i;
    (&backend_parent_rules_by_opcode)[i] = nullptr;
  }
  load_rule_table = (int)&assign_rules;
  ccm1q_ref_004bd330 = (int)&add_assign_rules;
  parent_rules_for_opcode_53 = (int)&sub_assign_rules;
  ccm1q_ref_004bd348 = (int)&ccm1q_ref_004b1f20;
  ccm1q_ref_004bd360 = (int)&test_value_rules;
  ccm1q_ref_004bd364 = (int)&ccm1q_ref_004b0e5c;
  ccm1q_ref_004bd338 = (int)&mul_assign_rules;
  ccm1q_ref_004bd33c = (int)&div_assign_rules;
  ccm1q_ref_004bd340 = (int)&ccm1q_ref_004b11b8;
  ccm1q_ref_004bd370 = (int)&ccm1q_ref_004b1348;
  ccm1q_ref_004bd36c = (int)&ccm1q_ref_004b14c8;
  ccm1q_ref_004bd374 = (int)&ccm1q_ref_004b16d0;
  ccm1q_ref_004bd37c = (int)&ccm1q_ref_004b18e8;
  ccm1q_ref_004bd378 = (int)&ccm1q_ref_004b1ab8;
  ccm1q_ref_004bd2d0 = (int)&neg_in_place_rules;
  ccm1q_ref_004bd2d4 = (int)&ccm1q_ref_004b1c10;
  ccm1q_ref_004bd2e8 = (int)&test_rules;
  parent_rules_for_opcode_66 = (int)&ccm1q_ref_004b0460;
  ccm1q_ref_004bd2e4 = (int)&push_rules;
  parent_rules_for_opcode_30 = (int)&extend_in_place_rules;
  ccm1q_ref_004bd2dc = (int)&ccm1q_ref_004b1f88;
  ccm1q_ref_004bd34c = (int)&ccm1q_ref_004b1fc8;
  ccm1q_ref_004bd380 = (int)&ccm1q_ref_004b3b88;
  parent_rules_for_opcode_73 = (int)&ccm1q_ref_004b3be8;
  ccm1q_ref_004bd388 = (int)&ccm1q_ref_004b3c48;
  ccm1q_ref_004bd390 = (int)&mul_bytes_rules;
  ccm1q_ref_004bd394 = (int)&mul_words_rules;
  ccm1q_ref_004bd38c = (int)&ccm1q_ref_004b3da8;
  ccm1q_ref_004bd3a0 = (int)&ccm1q_ref_004b3db4;
  ccm1q_ref_004bd3a8 = (int)&ccm1q_ref_004b3db8;
  ccm1q_ref_004bd3a4 = (int)&ccm1q_ref_004b3dbc;
  ccm1q_ref_004bd3ac = (int)&ccm1q_ref_004b3dc0;
  ccm1q_ref_004bd3b4 = (int)&ccm1q_ref_004b3dc4;
  ccm1q_ref_004bd3b0 = (int)&ccm1q_ref_004b3dc8;
  ccm1q_ref_004bd2a0 = (int)&ccm1q_ref_004b3e24;
  ccm1q_ref_004bd2a4 = (int)&ccm1q_ref_004b3dcc;
  ccm1q_ref_004bd344 = (int)&ccm1q_ref_004b3dd0;
  ccm1q_ref_004bd2c4 = (int)&ccm1q_ref_004b42c0;
  for ( j = 0; j < 98; ++j )
  {
    result = (SdsRuleCandidate **)j;
    if ( (&backend_parent_rules_by_opcode)[j] )
    {
      result = (&backend_parent_rules_by_opcode)[j];
      if ( !*result )
      {
        result = (SdsRuleCandidate **)j;
        (&backend_parent_rules_by_opcode)[j] = nullptr;
      }
    }
  }
  return result;
}
