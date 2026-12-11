/* Inverse of absorb_increment (0046922f), from its code: an increment item's step (the
   owner's) absorbed into a neighbouring use: along the items after it (+4; backward: before,
   +8) each not the last of a kind-7 block: a class use aliasing the owner's class (+0x28,
   chkalias) refuses (0); a plain use of the owner: a definition (+0x21) refuses, then by
   the owner's flag 4 (+0x14) its +0x20 count, else its +0x24 count: above 1 refuses, 1
   absorbs there: the indirection of the owner in that item's tree (find_indirect_of of the
   size's magnitude): one, not yet post/pre (+8 flags 0x30): a 36-byte record (the block,
   the item, the owner, that item, the use, the indirection, 0, the size, the direction)
   chained (append_chain_24), the indirection flagged post (0x10, backward) or pre (0x20);
   two, for an assignment (51) into a flagged variable indirection (is_flagged_variable_
   indirection) occurring once in the block's last item's tree (find_single_occurrence): the
   indirection rewritten in place (48 bytes) as an ADD (72) of a copy of the step and the
   negated constant of the step's right side, typed as it was; else refuses; then the
   increment's action kind 29, both items' objects found (find_obj_an) and sets repaired
   (lv_repair_action): 1; no such use: 0.  So a candidate before (the walked items' uses:
   class, owner, bytes +0x20, +0x21, +0x24) and the trace of the calls made
   (find_indirect_of with its value and indirection, append_chain_24, find_obj_an,
   lv_repair_action) are a member when the code run on them gives the trace and the state
   now (inv_absorb_increment_member: 1, or 0; -1 past the candidate). */
#include "ccm1q_raw.h"
#include "inverse.h"

extern int __cdecl chkalias_absorb(int first, int second) __asm__("FUN_00483ea9");

static const InvDriverCall *trace;
static int trace_count, trace_at;

static const InvDriverCall *next_call(int kind)
{
  if ( trace_at >= trace_count || trace[trace_at].kind != kind )
    return 0;
  return &trace[trace_at++];
}

static unsigned int tree_of(const unsigned int *item)
{
  const unsigned char *action = (const unsigned char *)item[4], *block = (const unsigned char *)item[3];
  unsigned int tree = 0;
  if ( action[21] && action[21] <= 3 )
    tree = *(const unsigned int *)(action + 24);
  else if ( action[21] == 23 && block[36] >= 3 && (block[36] <= 5 || block[36] == 7) )
    tree = *(const unsigned int *)(block + 48);
  return tree;
}

/* the four closing calls */
static int closing(const unsigned int *block, const unsigned int *item, const unsigned int *other)
{
  const InvDriverCall *c;
  return ((const unsigned char *)item[4])[21] == 29
         && (c = next_call(INV_DRIVER_OBJ_AN)) && c->a == (unsigned int)block && c->b == item[4]
         && (c = next_call(INV_DRIVER_OBJ_AN)) && c->a == (unsigned int)block && c->b == other[4]
         && (c = next_call(INV_DRIVER_LV_ACTION)) && c->a == (unsigned int)item
         && (c = next_call(INV_DRIVER_LV_ACTION)) && c->a == (unsigned int)other && trace_at == trace_count;
}

int inv_absorb_increment_member(const unsigned int *block, const unsigned int *item, const unsigned int *owner, int size, int backward, const InvNode *step,
                                int value, const InvAbsorbItem *items, int item_count, const InvAbsorbUse *uses, const InvDriverCall *calls, int count)
{
  const unsigned int *other;
  int k = 0;
  trace = calls, trace_count = count, trace_at = 0;
  for ( other = (const unsigned int *)item[backward ? 2 : 1]; other; other = (const unsigned int *)other[backward ? 2 : 1], ++k )
  {
    int u;
    if ( k >= item_count || items[k].item != other )
      return -1;
    if ( !other[1] && ((const unsigned char *)other[3])[36] == 7 )
      continue;
    for ( u = items[k].first_use; u < items[k].first_use + items[k].use_count; ++u )
    {
      const InvAbsorbUse *x = &uses[u];
      int count_byte;
      if ( x->alias_class )
      {
        if ( owner[10] && chkalias_absorb((int)x->alias_class, (int)owner[10]) )
          return !value && !count;
        continue;
      }
      if ( x->owner != (unsigned int)owner )
        continue;
      if ( x->b33 )
        return !value && !count;
      count_byte = ((const unsigned char *)owner)[20] & 4 ? x->b32 : x->b36;
      if ( count_byte > 1 )
        return !value && !count;
      if ( !count_byte )
        continue;
      /* absorbed here */
      {
        const InvNode *tree = (const InvNode *)tree_of(other);
        const InvDriverCall *found = next_call(INV_DRIVER_FIND_INDIRECT);
        InvNode *indirection;
        if ( !found || found->a != (unsigned int)tree || found->b != (unsigned int)owner || (int)found->c != (size < 0 ? -size : size) )
          return 0;
        indirection = (InvNode *)found->out;
        if ( found->value == 1 && indirection && (indirection->flags_08 & 0x30) == (backward ? 0x10 : 0x20) )
        {
          const InvDriverCall *appended = next_call(INV_DRIVER_APPEND);
          const unsigned int *record = appended ? (const unsigned int *)appended->a : 0;
          if ( !record || record[0] != (unsigned int)block || record[1] != (unsigned int)item || record[2] != (unsigned int)owner || record[3] != (unsigned int)other
               || record[4] != (unsigned int)x->use || (int)record[7] != size || ((const unsigned char *)record)[32] != (backward ? 1 : 0) || record[5] != (unsigned int)indirection || record[6] )
            return 0;
          return value == 1 && closing(block, item, other);
        }
        if ( found->value == 2 && tree->opcode_0a == 51 && inv_is_flagged_variable_indirection_holds((const InvNode *)tree->left_1c, 1) == 1 )
        {
          /* (the indirection rewritten: the single occurrence read on the tree now, the left
             side not touched) */
          const InvDriverCall *last = next_call(INV_DRIVER_ITEM_TREE), *single;   /* (the block's last item's tree, the occurrence's record) */
          const InvNode *constant;
          int nodes;
          if ( !last || last->a != block[7] || !(single = next_call(INV_DRIVER_FIND_SINGLE)) || single->a != last->value || single->b != tree->left_1c )
            return 0;
          if ( !single->value )
            return !value && trace_at == trace_count;
          if ( indirection->opcode_0a != 72 || inv_copy_expression_tree((const InvNode *)indirection->left_1c, &nodes) != 1
               || ((const InvNode *)indirection->left_1c)->opcode_0a != step->opcode_0a )
            return 0;
          constant = (const InvNode *)indirection->right_20;
          if ( constant->opcode_0a != 8 || constant->left_1c != (unsigned int)-(int)((const InvNode *)step->right_20)->left_1c
               || memcmp(&constant->type, &indirection->type, sizeof(InvType)) )
            return 0;
          {
            const InvDriverCall *made = next_call(INV_DRIVER_TYPED_CONSTANT), *copied, *sum;   /* (the negated step's constant, 123; the step's copy, 129; the sum's node, 124) */
            if ( !made || made->a != constant->left_1c || made->value != (unsigned int)constant || !(copied = next_call(INV_DRIVER_COPY_TREE))
                 || copied->a != (unsigned int)step || !(sum = next_call(INV_DRIVER_MAKE_NODE)) || sum->a != 0x48 || sum->b != copied->value || sum->c != made->value )
              return 0;
          }
          return value == 1 && closing(block, item, other);
        }
        return !value && trace_at == trace_count;
      }
    }
  }
  return k == item_count && !value && !count;
}

/* The generating direction (the decompiler, Phase 12 task 12): scrub_expressions 00468dff (opt_67) gives absorb_increment
   a pointer variable's `p += c` after a use of p (remove_sides 00457e30 splits `*p++` into the read and `p += c`; a
   separate `p += c;` is absorbed alike: traced, the original compiler trace analysis/phase12/traces/
   auto-increment-v1.txt).  Absorbed, the use reads through the step: one indirection (post/pre, flag 0x10 / 0x20 on
   it) for a register variable, the matcher's (An)+: 72(52(REG r, c), -c), the read at r, then r += c; two, an
   assignment into a flagged variable's indirection (is_flagged_variable_indirection 004557da, a variable in memory):
   the indirection rewritten above as the ADD (72) of the step's copy and the negated constant, 72(52(19(v), c), -c), v
   the variable's symbol or opt_freq's temporary of its address (switch absorb_increment_regular; traced:
   the original compiler trace analysis/phase12/traces/postinc-store-v1.txt, `*raw_pt++ = g1`).  The
   constant first: make_binary_folded's order above the threshold.  So the tree with the variable in the step's place
   (the register, or the read 19(v)), the increments its effects after it (at most max: MOVE (A1)+,(A0)+ two).  The
   count.  O(nodes) */
int inv_absorb_increment_generate(InvGenTree *t, InvAbsorbedIncrement *e, int max)
{
  int k, n = 0;
  for ( k = 0; k < t->count && n < max; ++k )
  {
    InvGenNode *a = &t->node[k], *l, *c, *v, *w, *y;
    int regular;
    if ( a->opcode != 72 || a->left < 0 || a->right < 0 )
      continue;
    l = &t->node[a->left], w = &t->node[a->right];
    if ( l->opcode == 8 )
      l = &t->node[a->right], w = &t->node[a->left];
    if ( l->opcode != 52 || l->left < 0 || l->right < 0 || w->opcode != 8 || w->form != '0' )
      continue;
    v = &t->node[l->left], c = &t->node[l->right];
    if ( c->opcode != 8 || c->form != '0' || c->value <= 0 || w->value != -c->value )
      continue;
    y = v->opcode == 19 && v->left >= 0 ? &t->node[v->left] : 0;
    regular = y && (y->opcode == 12 || y->opcode == 13 || y->opcode == 10) && y->left < 0 && y->right < 0 && !inv_rules_off("absorb_increment_regular");
    if ( !(v->opcode == 10 && v->value >= 8 && v->value <= 14) && !regular )
      continue;
    e[n].delta = c->value, e[n].count = 1, e[n].node[0] = *v;
    if ( regular )
      e[n].node[1] = *y, e[n].node[0].left = 1, e[n].node[0].right = -1, e[n].count = 2;
    ++n;
    *a = *v;   /* (the read through the variable itself) */
  }
  return n;
}
/* the front end's own `p += c` of an absorbed increment: ADD_ASSIGN(the variable, CONST c), a register's classes all
   (its home's type decides).  The root, -1 full.  O(1) */
int inv_absorb_increment_effect(const InvAbsorbedIncrement *e, InvGenTree *out)
{
  InvGenNode r, c, a;
  out->count = 0, out->after = -1, out->root = -1;
  memset(&c, 0, sizeof(c)), memset(&a, 0, sizeof(a));
  c.opcode = 8, c.form = '0', c.value = e->delta, c.classes = 0xffffffffu, c.sign = -1, c.left = c.right = -1;
  a.opcode = 52, a.classes = 0xffffffffu, a.sign = -1, a.right = -1;
  if ( e->count == 1 )
  {
    memset(&r, 0, sizeof(r));
    r.opcode = 10, r.value = e->node[0].value, r.classes = 0xffffffffu, r.sign = -1, r.left = r.right = -1;
    a.left = inv_gen_add(out, &r);
  }
  else
  {
    r = e->node[0];
    if ( (r.left = inv_gen_add(out, &e->node[1])) < 0 )
      return -1;
    a.left = inv_gen_add(out, &r);
  }
  if ( a.left < 0 || (a.right = inv_gen_add(out, &c)) < 0 )
    return -1;
  return out->root = inv_gen_add(out, &a);
}
