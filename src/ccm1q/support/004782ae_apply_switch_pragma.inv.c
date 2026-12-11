/* Inverse of apply_switch_pragma (004782ae), from its code: the scope word, compared without
   case, "all" or "next" (else 0); the setting "freq" (frequency mode 1), "nofreq" (2) or
   "force_<name>" (the unit's mode kept) with name one of switch_strategy_table's five (else 0);
   "next" sets current_mode to the mode and pending_mode_flag to the strategy's index + 1 (0
   without force); "all" refuses force (0) and sets unit_mode and current_mode to the mode; 1
   when applied.  So the value and the state before and after give the pairs of words: for 1
   next with the forced strategy (the current mode the unit's), next with freq or nofreq (the
   pending flag 0), all with freq or nofreq (the unit's and the current mode equal, the flag
   kept) (inv_apply_switch_pragma: the families, up to 2; 0 another state); for 0 the state as
   it was and every pair the code rejects (a family without a scope); a pair is a member when
   its words fold so (inv_apply_switch_pragma_holds, glibc strcasecmp and strncasecmp: zero
   exactly when compare_folded and compare_folded_n are). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern unsigned int switch_strategy_table_asp[60] __asm__("PTR_s_linearu_004ae1e8");

static int put(InvSwitchPragma *out, int n, int max, const char *scope, int setting, int strategy)
{
  if ( n >= max )
    return n;
  out[n].scope = scope, out[n].setting = setting, out[n].strategy = strategy;
  return n + 1;
}

int inv_apply_switch_pragma(int value, const InvSwitchModes *before, const InvSwitchModes *after, InvSwitchPragma *out, int max)
{
  int n = 0;
  if ( !value )
    return before->unit == after->unit && before->current == after->current && before->pending == after->pending ? put(out, n, max, 0, 0, -1) : 0;
  if ( value != 1 )
    return 0;
  if ( after->unit == before->unit )   /* (next: the unit's mode kept) */
  {
    if ( after->pending >= 1 && after->pending <= 5 )
    {
      if ( after->current == before->unit )
        n = put(out, n, max, "next", 3, after->pending - 1);
    }
    else if ( !after->pending && (after->current == 1 || after->current == 2) )
      n = put(out, n, max, "next", after->current, -1);
  }
  if ( after->unit == after->current && (after->unit == 1 || after->unit == 2) && after->pending == before->pending )
    n = put(out, n, max, "all", after->unit, -1);
  return n;
}

/* the pair the code applies (1) or rejects (0), by its comparisons */
static int accepted(const char *scope, const char *setting)
{
  int next = !strcasecmp(scope, "next"), k;
  if ( strcasecmp(scope, "all") && !next )
    return 0;
  if ( !strcasecmp(setting, "freq") || !strcasecmp(setting, "nofreq") )
    return 1;
  if ( strncasecmp(setting, "force_", 6) || !next )
    return 0;
  for ( k = 0; k < 5 && strcasecmp(setting + 6, (const char *)switch_strategy_table_asp[12 * k]); ++k )
    ;
  return k < 5;
}

int inv_apply_switch_pragma_holds(const InvSwitchPragma *family, const char *scope, const char *setting)
{
  if ( !family->scope )
    return !accepted(scope, setting);
  if ( strcasecmp(scope, family->scope) )
    return 0;
  if ( family->setting == 1 )
    return !strcasecmp(setting, "freq");
  if ( family->setting == 2 )
    return !strcasecmp(setting, "nofreq");
  return !strncasecmp(setting, "force_", 6) && !strcasecmp(setting + 6, (const char *)switch_strategy_table_asp[12 * family->strategy]);
}
