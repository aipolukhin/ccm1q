/* Inverse of ccm_choose_temporaries (0042122f), from its code: slot by slot (lists of
   register rules), a pass over the rules whose register is not busy, then one over the
   busy ones; a rule is taken when its mask misses excluded | registers_taken and the
   slots after it can be filled (recursively, its mask excluded); the value counts the
   busy registers taken (-1: none fits).  Whether the slots after can be filled does not
   depend on the busy mask (the two passes together try every rule), only on the blocked
   registers X = excluded | taken.  So the states (X, busy B) giving an output are:
     X misses the chosen masks;  the chosen ones' busy classes add up to the value;
     every rule a slot's scan meets before its chosen one (in its pass order) is blocked,
     of the other busy class, or every way to fill the slots after it (a path of the
     static lists, pairwise disjoint) meets X.
   inv_ccm_choose_temporaries lists those paths' masks (closed form; a cap on the paths);
   inv_ccm_choose_temporaries_hold says whether a state (X, B) is one. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern unsigned int register_masks_choose[24] __asm__("DAT_004bc490");

static unsigned int rule_mask(void *rule)
{
  return register_masks_choose[((unsigned char *)rule)[6]];
}

/* the paths filling slots from `slot` on, disjoint from `used` and each other: their masks */
static int paths(void ***slots, int slot, unsigned int used, unsigned int so_far, InvTemporaries *t, int *overflow)
{
  void **rule;
  int n = 0;
  if ( !slots[slot] )
  {
    if ( t->npaths >= INV_TEMPORARY_PATHS )
      return *overflow = 1, 0;
    t->path_masks[t->npaths++] = so_far;
    return 1;
  }
  for ( rule = slots[slot]; *rule; ++rule )
  {
    unsigned int m = rule_mask(*rule);
    if ( !(m & used) )
      n += paths(slots, slot + 1, used | m, so_far | m, t, overflow);
  }
  return n;
}

int inv_ccm_choose_temporaries(void ***slots, void **output, int value, InvTemporaries *t)
{
  int i, k, overflow = 0;
  unsigned int prefix = 0;
  memset(t, 0, sizeof(*t));
  t->value = value, t->slots_base = slots, t->output = output;
  if ( !*slots )
    return value == 0;   /* (no slots: 0, any state) */
  if ( value == -1 )
  {
    /* none fits: every way to fill the slots meets X */
    t->failed = 1;
    paths(slots, 0, 0, 0, t, &overflow);
    return !overflow;
  }
  for ( i = 0; slots[i]; ++i )
  {
    void **rule;
    if ( i >= 9 )
      return 0;
    t->chosen[i] = rule_mask(output[i]);
    if ( t->chosen[i] & prefix )
      return 0;   /* (the chosen masks are disjoint) */
    for ( k = 0, rule = slots[i]; *rule && *rule != output[i]; ++rule, ++k )
      ;
    if ( !*rule )
      return 0;
    t->chosen_index[i] = k;
    /* the rules of the slot: the paths after each (the chosen prefix and its mask excluded) */
    for ( k = 0, rule = slots[i]; *rule; ++rule, ++k )
    {
      unsigned int m = rule_mask(*rule);
      if ( t->rules >= INV_TEMPORARY_RULES )
        return 0;
      t->rule_slot[t->rules] = i, t->rule_index[t->rules] = k, t->rule_mask[t->rules] = m;
      t->rule_first_path[t->rules] = t->npaths;
      t->rule_paths[t->rules] = m & prefix ? 0 : paths(slots, i + 1, prefix | m, 0, t, &overflow);
      ++t->rules;
      if ( overflow )
        return 0;
    }
    t->used |= t->chosen[i];
    prefix |= t->chosen[i];
    t->prefix[i + 1] = prefix;
  }
  t->slots = i;
  return 1;
}

int inv_ccm_choose_temporaries_hold(const InvTemporaries *t, unsigned int blocked, unsigned int busy)
{
  int i, r, passes = 0, pass[9];
  if ( t->failed )
  {
    for ( r = 0; r < t->npaths; ++r )
      if ( !(t->path_masks[r] & blocked) )
        return 0;
    return 1;
  }
  if ( blocked & t->used )
    return 0;
  for ( i = 0; i < t->slots; ++i )
    pass[i] = (busy & t->chosen[i]) != 0, passes += pass[i];
  if ( passes != t->value )
    return 0;
  for ( r = 0; r < t->rules; ++r )
  {
    int i2 = t->rule_slot[r], k = t->rule_index[r], p, q;
    unsigned int m = t->rule_mask[r];
    int busy_class = (busy & m) != 0;
    /* met before the chosen one: pass 0 before it (or all of pass 0 when it was taken
       busy), pass 1 before it when it was taken busy */
    for ( p = 0; p < 2; ++p )
    {
      int met = p == 0 ? (pass[i2] ? 1 : k < t->chosen_index[i2]) : pass[i2] && k < t->chosen_index[i2];
      int hit_all = 1;
      if ( !met || busy_class != p || (m & (blocked | t->prefix[i2])) )
        continue;
      for ( q = 0; q < t->rule_paths[r] && hit_all; ++q )
        hit_all = (t->path_masks[t->rule_first_path[r] + q] & blocked) != 0;
      if ( !hit_all )
        return 0;   /* (that rule would have been taken) */
    }
  }
  return 1;
}
