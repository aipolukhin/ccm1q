/* Inverse of allocate_rule_register (004340d0), from its code: the first rule of
   register_rules with the wanted register (any when negative) and the type class's bit
   whose register mask misses busy | taken; its register is taken and returned (-1 when
   none; the home-register note it prints with its debug flags is not inverted).  So
   registers_taken before is the one after without that mask, and the type classes giving
   the register are found in one pass over the rules: each free rule decides the classes of
   its mask not decided by an earlier one (32 classes as bits).  -1: the classes no free
   rule decides. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern unsigned char **register_rules_inverse __asm__("DAT_004bc610");
extern unsigned int register_masks_allocate[24] __asm__("DAT_004bc490");
extern unsigned int busy_registers_allocate __asm__("DAT_004bdc48");
extern int registers_taken_allocate __asm__("DAT_004bdc24");

unsigned int inv_allocate_rule_register_classes(int chosen, int wanted, unsigned int used);

unsigned int inv_allocate_rule_register(int chosen, int wanted, int *taken_before)
{
  *taken_before = chosen >= 0 ? registers_taken_allocate & (int)~register_masks_allocate[chosen] : registers_taken_allocate;
  return inv_allocate_rule_register_classes(chosen, wanted, busy_registers_allocate | (unsigned int)*taken_before);
}

/* the classes (bits) for which the first rule free under `used` gives `chosen` (-1: none) */
unsigned int inv_allocate_rule_register_classes(int chosen, int wanted, unsigned int used)
{
  unsigned char **rule;
  unsigned int undecided = 0xffffffffu, classes = 0;
  for ( rule = &register_rules_inverse; *rule; ++rule )
  {
    unsigned int matched;
    if ( wanted >= 0 && (*rule)[6] != wanted )
      continue;
    matched = *(unsigned int *)*rule & undecided;
    if ( !matched || (register_masks_allocate[(*rule)[6]] & used) )
      continue;
    if ( (*rule)[6] == chosen )
      classes |= matched;
    undecided &= ~matched;
  }
  return chosen < 0 ? undecided : classes;
}
