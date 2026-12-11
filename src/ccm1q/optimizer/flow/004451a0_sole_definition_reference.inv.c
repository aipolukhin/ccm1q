/* Inverse of sole_definition_reference (004451a0), from its code: along the item's uses
   (+0x1c): one with a class (+0x0c) and +0x26 gives none; the uses without a class whose
   +0x21 is above +0x23 and without +0x20: a second gives none; of an owner flagged 6 the
   item's tree (item_tree) must exist without side effects in its right (has_side_effects),
   its left's type not volatile (ccm_qualifier_test 0x80, 2), opt_2f set: else none; that
   use the value.  So the value is read by the same tests
   (inv_sole_definition_reference_holds). */
#include "ccm1q_raw.h"
#include "inverse.h"

extern char opt_2f_sole __asm__("DAT_004be66f");
extern int __cdecl qualifier_test_sole(const void *header, unsigned int qualifiers, unsigned int kinds) __asm__("FUN_00485dc3");

int inv_sole_definition_reference_holds(const unsigned int *item, const unsigned int *value)
{
  const unsigned int *use, *found = 0;
  for ( use = (const unsigned int *)item[7]; use; use = (const unsigned int *)use[0] )
  {
    const unsigned char *b = (const unsigned char *)use;
    if ( use[3] && b[38] )
      return !value;
    if ( !use[3] && b[33] > b[35] && !b[32] )
    {
      if ( found )
        return !value;
      if ( (((const unsigned char *)use[4])[20] & 6) == 6 )
      {
        unsigned int tree = 0;
        const unsigned char *action = (const unsigned char *)item[4], *item_block = (const unsigned char *)item[3];
        if ( action[21] && action[21] <= 3 )
          tree = *(const unsigned int *)(action + 24);
        else if ( action[21] == 23 && item_block[36] >= 3 && (item_block[36] <= 5 || item_block[36] == 7) )
          tree = *(const unsigned int *)(item_block + 48);
        if ( !tree || inv_has_side_effects_holds(*(const InvNode *const *)((const unsigned char *)tree + 32), 1) == 1
             || qualifier_test_sole(*(const void *const *)((const unsigned char *)tree + 28), 0x80, 2) || !opt_2f_sole )
          return !value;
        found = use;
      }
    }
  }
  return value == found;
}

/* The generating direction.  sole_definition_reference refuses a definition whose tree has side effects in its right
   (has_side_effects 0040b7cf: a volatile read among them); one it gives fold_expressions 004431f6 folds into its use
   (fold_exp) or, unread, deadcode removes.  So a register variable's definition the code keeps although no code reads
   the register after it (its web the definition alone: the value only its flags' test, the recorded example's
   MOVE.L D6,A0 / MOVE.B (A0),D7 / BNE) has effects in its right: a preimage ASSIGN(register, R) whose R has none but
   reads memory reads it volatile (the root's rule mode mark 2: inv_gen_reads_realize makes R's first cast read
   volatile).  The use fold_expressions folds so is a block exit's test (find_fold_use 00443b70's kind 4, can_fold_complex
   004448fb): `exit` the line after the sole use (no use: after the definition, its flags tested), the conditional
   branch ending its statement (an unread volatile read's definition the code drops: TST.B 0x206F3C, no register), or
   RTS for a returned value (the read the statement's last line, the function left: exit 4, `b = *p; return b;` gives
   MOVE.B 0x206F3C,D0).  Traced: the original compiler trace (`b = *p; if (!b)` and
   `if (!(b = *p))` give TST.B, the volatile read MOVE.B ...,D1 / BNE; a use in the next assignment `Q = b + 1` keeps
   a plain read's definition: the same code).  The trees marked.  O(trees x nodes) */
extern char backend_opcode_class_flags_sole[98] __asm__("DAT_004bd5a0");
static int gen_effects_sole(const InvGenTree *t, int i, int *reads)
{
  const InvGenNode *n;
  int f;
  if ( i < 0 )
    return 0;
  n = &t->node[i];
  if ( n->opcode < 0 || n->opcode >= 98 )
    return 1;   /* (an open node: no claim) */
  f = backend_opcode_class_flags_sole[n->opcode];
  if ( f & 0x10 )
    return 0;
  if ( (f & 0x86) || n->opcode == 32 || n->opcode == 33 || n->opcode == 92 || n->opcode == 93 )
    return 1;
  *reads |= n->opcode == 19;
  return gen_effects_sole(t, n->left, reads) || gen_effects_sole(t, n->right, reads);
}
/* (the rule above on each tree: its root ASSIGN(the register, R) with R reading memory without effects marked 2.
   O(trees x nodes)) */
int inv_sole_definition_reference_kept(InvGenTree *trees, int n, int reg, const char *exit)
{
  int q, marked = 0, cc;
  char label[64];
  if ( inv_rules_off("sole_definition_kept_volatile") || !exit || (strcmp(exit, "\tRTS\n") && (!inv_lines_branch(exit, &cc, label) || cc > 10)) )
    return 0;
  for ( q = 0; q < n; ++q )
  {
    InvGenTree *t = &trees[q];
    InvGenNode *a = t->root >= 0 ? &t->node[t->root] : 0;
    int reads = 0;
    if ( !a || a->opcode != 51 || a->left < 0 || a->right < 0 || t->node[a->left].opcode != 10 || t->node[a->left].value != reg
         || a->reads || gen_effects_sole(t, a->right, &reads) || !reads )
      continue;
    a->reads = 2, ++marked;
  }
  return marked;
}
