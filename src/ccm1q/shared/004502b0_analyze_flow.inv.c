/* Inverse of analyze_flow (004502b0), from its code: until the flow is stable, the blocks'
   predecessors (find_block_predecessors), depth-first order (find_dfst) and local liveness sets
   (lv_local_sets), then liveness propagated (lv_propagate) while it stays valid and code
   changes: with opt_59 the dead code removed (deadcode_removal, its emptied flag) or else the
   expressions folded (fold_expressions_all, mode 0) or scrubbed (scrub_expressions); without
   it the dead code removed and the expressions folded (fold_expressions, mode 0, uses allowed
   while nothing changed) and scrubbed while they change, a branch fold needed (the flags)
   folding the branches (fold_branches 1, 0: a change invalidates the liveness); after the
   iterations a needed branch fold; the whole again while touched and fold_branches(1, 1)
   changes; then reaching definitions (rd_local_sets, rd_propagate), dominators
   (find_dominators, order_dominator_tree), loops (find_loops), loop invariants
   (find_loop_invariants), the indexed actions' indexes (assign_indexed_action_indexes),
   variant and invariant lifetimes (find_vars, find_inv_lives); the value opt_5b (0; its dumps
   and opt_65's phase timing trap stubs: refused -1).  So the trace (the phases' records with
   their values and flags) gives the value (inv_analyze_flow_member: 1, 0, or -1). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern char opt_59_flow __asm__("DAT_004be699");
extern char opt_5b_flow __asm__("DAT_004be69b");
extern char opt_65_flow __asm__("DAT_004be6a5");

typedef struct
{
  const InvDriverCall *calls;
  int count, k;
  unsigned int first;
} FlowState;

/* a phase's step record of the first block: its value (*value), 0 a mismatch */
static const InvDriverCall *phase(FlowState *s, unsigned int address)
{
  if ( s->k >= s->count || s->calls[s->k].kind != INV_DRIVER_FOLD_STEP || s->calls[s->k].a != address || s->calls[s->k].b != s->first )
    return 0;
  return &s->calls[s->k++];
}

static const InvDriverCall *recorded(FlowState *s, int kind)
{
  if ( s->k >= s->count || s->calls[s->k].kind != kind || s->calls[s->k].a != s->first )
    return 0;
  return &s->calls[s->k++];
}

/* fold_branches of the first block: its value */
static int branches(FlowState *s, int mode, int tail, int *value)
{
  const InvDriverCall *c = recorded(s, INV_DRIVER_FOLD_BRANCHES);
  if ( !c || c->b != (unsigned int)mode || c->c != (unsigned int)tail )
    return 0;
  *value = (int)c->value;
  return 1;
}

int inv_analyze_flow_member(const void *first_block, int value, const InvDriverCall *calls, int count)
{
  FlowState s;
  const InvDriverCall *c;
  int touched, changed, valid, nothing, code, folded, fold_needed, any_needed;
  static const unsigned int tail_phases[9] = {0x46cfa0, 0x46d641, 0x43a1c0, 0, 0, 0x455890, 0x449a51, 0x450f00, 0x4508b0};
  int j;
  if ( opt_65_flow )
    return -1;   /* (the phase timing: trap stubs) */
  s.calls = calls, s.count = count, s.k = 0, s.first = (unsigned int)first_block;
  do
  {
    touched = 0;
    do
    {
      changed = 0;
      if ( !phase(&s, 0x46a215) || !phase(&s, 0x439650) || !phase(&s, 0x456c20) )
        return 0;
      valid = 1, fold_needed = 0, any_needed = 0;
      do
      {
        if ( !phase(&s, 0x45750a) )
          return 0;
        nothing = 1;
        if ( opt_59_flow )
        {
          if ( !(c = phase(&s, 0x433cb0)) )
            return 0;
          code = (int)c->value, fold_needed = (int)c->out;
          if ( !code )
          {
            if ( !(c = recorded(&s, INV_DRIVER_FOLD_EXPRESSIONS_ALL)) || c->b != 0 )
              return 0;
            code = (int)c->value, fold_needed = (int)c->out;
            if ( !code )
            {
              if ( !(c = phase(&s, 0x468dff)) )
                return 0;
              code = (int)c->value;
            }
          }
          any_needed |= fold_needed;
        }
        else
        {
          int expressions;
          any_needed = 0;
          if ( !(c = phase(&s, 0x433cb0)) )
            return 0;
          code = (int)c->value, fold_needed = (int)c->out;
          if ( code )
            nothing = 0;
          any_needed |= fold_needed;
          do
          {
            if ( !(c = recorded(&s, INV_DRIVER_FOLD_EXPRESSIONS)) || c->b != 0 || c->d != (unsigned int)nothing )
              return 0;
            expressions = (int)c->value, fold_needed = (int)c->out;
            if ( expressions )
              nothing = 0;
            if ( nothing )
            {
              if ( !(c = phase(&s, 0x468dff)) )
                return 0;
              if ( (expressions = (int)c->value) )
                nothing = 0;
            }
            any_needed |= fold_needed;
            if ( fold_needed )
            {
              touched = 1;
              if ( !branches(&s, 1, 0, &folded) )
                return 0;
              if ( folded )
                changed = 1, valid = 0;
              nothing = 0;
            }
            code |= expressions;
          }
          while ( valid && expressions );
        }
        if ( any_needed )
        {
          if ( !branches(&s, 1, 0, &folded) )
            return 0;
          if ( folded )
            changed = 1, valid = 0;
          touched = 1;
        }
      }
      while ( valid && (!nothing || code) );
      if ( any_needed )
      {
        if ( !branches(&s, 1, 0, &folded) )
          return 0;
        changed |= folded, touched = 1;
      }
    }
    while ( !valid || changed );
    folded = 0;
    if ( touched && !branches(&s, 1, 1, &folded) )
      return 0;
  }
  while ( touched && folded );
  if ( opt_5b_flow )
    return -1;   /* (the dumps: trap stubs) */
  for ( j = 0; j < 9; ++j )
  {
    if ( j == 3 )
    {
      if ( !recorded(&s, INV_DRIVER_ORDER_DOMINATORS) )
        return 0;
    }
    else if ( j == 4 )
    {
      if ( !recorded(&s, INV_DRIVER_FIND_LOOPS) )
        return 0;
    }
    else if ( !phase(&s, tail_phases[j]) )
      return 0;
  }
  return s.k == count && value == 0;
}
