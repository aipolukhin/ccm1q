/* Inverse of select_fpu_assign_rules (004812c6), from its code: assign_rules slots 46 and 47
   set to fmovecr_x_0f_assign_rule's and fmovecr_x_32_assign_rule's addresses when
   target_option_word has 0x20 (FMOVECR's constant ROM: 0.0, 1.0), else both to
   fmove_s_load_assign_rule's; slots 48-55 to the FMOVE.S load, store and immediate, the
   FMOVE.D load and store, FMOVE.X and the two through-D0 rules; the value the option word.
   So the slots before are lost (any); the ones now and the value are those of the word
   (inv_select_fpu_assign_rules_holds: 1 when so, 0 not). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern short target_option_word_inv __asm__("DAT_004bd3f4");
extern unsigned char *assign_rules_slots_inv[10] __asm__("DAT_004b39a0");
extern unsigned char fmovecr_x_0f_assign_rule_inv __asm__("DAT_004b3a00");
extern unsigned char fmovecr_x_32_assign_rule_inv __asm__("DAT_004b3a18");
extern unsigned char fmove_s_load_assign_rule_inv __asm__("DAT_004b3a30");
extern unsigned char fmove_s_store_assign_rule_inv __asm__("DAT_004b3a48");
extern unsigned char fmove_s_immediate_assign_rule_inv __asm__("DAT_004b3a60");
extern unsigned char fmove_d_load_assign_rule_inv __asm__("DAT_004b3a78");
extern unsigned char fmove_d_store_assign_rule_inv __asm__("DAT_004b3a90");
extern unsigned char fmove_x_assign_rule_inv __asm__("DAT_004b3aa8");
extern unsigned char fmove_s_through_d0_assign_rule_inv __asm__("DAT_004b3ac0");
extern unsigned char fmove_d_through_d0_assign_rule_inv __asm__("DAT_004b3ad8");
int inv_select_fpu_assign_rules_holds(short value)
{
  unsigned char *const want[10] = {target_option_word_inv & 0x20 ? &fmovecr_x_0f_assign_rule_inv : &fmove_s_load_assign_rule_inv,
                                   target_option_word_inv & 0x20 ? &fmovecr_x_32_assign_rule_inv : &fmove_s_load_assign_rule_inv,
                                   &fmove_s_load_assign_rule_inv, &fmove_s_store_assign_rule_inv, &fmove_s_immediate_assign_rule_inv,
                                   &fmove_d_load_assign_rule_inv, &fmove_d_store_assign_rule_inv, &fmove_x_assign_rule_inv,
                                   &fmove_s_through_d0_assign_rule_inv, &fmove_d_through_d0_assign_rule_inv};
  return value == target_option_word_inv && !memcmp(assign_rules_slots_inv, want, sizeof(want));
}
