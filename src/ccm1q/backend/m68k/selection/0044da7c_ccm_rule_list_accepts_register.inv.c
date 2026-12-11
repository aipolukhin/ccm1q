/* Inverse of ccm_rule_list_accepts_register (0044da7c), from its code: 1 when a rule of
   the list (the zero-terminated rules) meets the type mask, has the selector character
   (when one is given) in its type selector set, and is a REG rule (opcode 10) of the
   register or a list rule (40) whose sublist accepts it.  So for the list, mask and
   character the registers giving 1 are those of the REG rules reached through matching
   rules (a value set; 0: the rest). */
#include "ccm1q_raw.h"
#include "inverse.h"

extern char *type_selector_sets_accepts[] __asm__("PTR_DAT_004acff0");

static void reached(unsigned char **list, unsigned int type_mask, int selector, InvValueSet *registers, int depth)
{
  unsigned char *rule;
  int k, seen;
  for ( ; depth < 16 && (rule = *list); ++list )
  {
    if ( !(*(unsigned int *)rule & type_mask) || (selector && !strchr(type_selector_sets_accepts[rule[4]], selector)) )
      continue;
    if ( rule[5] == 10 )
    {
      for ( k = 0, seen = 0; k < registers->count; ++k )
        seen |= registers->value[k] == rule[6];
      if ( !seen && registers->count < INV_VALUES )
        registers->value[registers->count++] = rule[6];
    }
    else if ( rule[5] == 40 )
      reached(*(unsigned char ***)(rule + 8), type_mask, selector, registers, depth + 1);
  }
}

static int compare_ints(const void *a, const void *b)
{
  int x = *(const int *)a, y = *(const int *)b;
  return (x > y) - (x < y);
}

void inv_ccm_rule_list_accepts_register(unsigned char **list, unsigned int type_mask, int selector, int value, InvValueSet *registers)
{
  registers->count = 0, registers->except = !value;
  reached(list, type_mask, selector, registers, 0);
  qsort(registers->value, (unsigned int)registers->count, sizeof(int), compare_ints);
}
