/* Inverse of ccm_spill_all_temporaries (004211db), from its code: the temporary register
   nodes of codegen_expression_root walked (ccm_walk_temporary_register_nodes) with
   backend_materialize_expression as the callback and 0.  So the trace is that one walk's
   pre-order record (inv_ccm_spill_all_temporaries_member: 1, or 0; the walk's effects are
   its inverse's). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern void *codegen_expression_root_spill __asm__("DAT_004bdca0");
extern void __cdecl backend_materialize_expression_spill(void *node, int mode) __asm__("FUN_0042101d");
int inv_ccm_spill_all_temporaries_member(const void *root_before, const InvDriverCall *calls, int count)
{
  return count == 1 && calls[0].kind == INV_DRIVER_WALK_TEMPS && calls[0].a == (unsigned int)root_before
         && calls[0].b == (unsigned int)backend_materialize_expression_spill && calls[0].c == 0;
}

/* The generating direction (the decompiler, Phase 12 task 12): a spill taken back.  crunch 00421eaf calls
   ccm_spill_all_temporaries before a call's code: a busy register holding an operand computed before the call (a call's
   own result, `bcd_hex(rtc.h) * 3600`) is stored to a frame slot (ccm_spill_if_conflicting 004211fb,
   backend_materialize_expression 0042101d), the operation reading the slot after the call.  The core's emissions end at
   that store (split_calls_spill_store), the slot an anonymous temporary: ASSIGN(INDIRECT(VAR temporary), value) whose
   value holds a call.  1 for that form (inv_remove_sides_merge puts the value back at its one reader), else 0.  Traced:
   the original compiler trace analysis/phase12/traces/call-spill-v1.txt.  (A call below i.  O(the value's nodes)) */
static int spill_holds_call(const InvTree *t, int i)
{
  return i >= 0 && (t->node[i].opcode == OP_CALL || t->node[i].opcode == OP_ARGUMENT_SEQUENCE || spill_holds_call(t, t->node[i].left)
                    || spill_holds_call(t, t->node[i].right));
}
/* (the form above: 1, else 0.  O(the value's nodes)) */
int inv_ccm_spill_all_temporaries_value(const InvTree *t)
{
  const InvTreeNode *a, *l;
  if ( inv_rules_off("spill_all_temporaries_merge") || t->root < 0 || (a = &t->node[t->root])->opcode != OP_ASSIGN || a->left < 0
       || a->right < 0 )
    return 0;
  l = &t->node[a->left];
  return l->opcode == OP_INDIRECT && l->left >= 0 && t->node[l->left].opcode == OP_VARIABLE
         && (t->node[l->left].value & 0xff000000) == INV_TEMPORARY && t->node[a->right].opcode != OP_CALL
         && t->node[a->right].opcode != OP_ARGUMENT_SEQUENCE && spill_holds_call(t, a->right);
}

/* the spilled operand's place: crunch spills the operand it crunched first (the left one; a constant left one is loaded
   after: crunch at 491-506), and inst takes a commutative operation's slot as its other operand (`ADD.L slot,D1`); so in
   the reader a commutative operation (+, *, &, |, ^) reading the spill's slot as its right operand had it left: the
   operands swapped back in place.  1 when swapped.  O(the reader's nodes) */
int inv_ccm_spill_all_temporaries_order(InvTree *reader, int at)
{
  int i;
  if ( inv_rules_off("spill_all_temporaries_order") )
    return 0;
  for ( i = 0; i < reader->count; ++i )
  {
    InvTreeNode *p = &reader->node[i];
    if ( p->right == at && p->left >= 0 && (p->opcode == OP_ADD || p->opcode == OP_MUL || p->opcode == OP_AND || p->opcode == OP_OR || p->opcode == OP_XOR)
         && reader->node[p->left].opcode != OP_CONST )
    {
      p->right = p->left, p->left = at;
      return 1;
    }
  }
  return 0;
}
