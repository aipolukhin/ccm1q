/* Inverse of bb_aen_blk (00407e21), from its code and its own recursion (a direct call: its
   records inline), parsed once in the code's order over the trace: a statement tree added to
   a block (its slot the current block's, current_block, when it is the current one): none
   nothing; a conditional value (96, 97: in the current block only) split into blocks
   (conditional_statement_value); else, effects split (remove_sides, then eval_en when it
   changed), the tree's effects (effects_of) hoisted out of its COMMAs (hoist_comma_effects
   into the slot's block); a volatile read (19) whose effects use it (ispvol, no side effects,
   count_expression_occurrences) dropped; a hoisted conditional value (no effects split off)
   split; a cast (33) of a conditional value (the current block, no effects) branched on its
   test (make_logical_not, bb_ebcc), its then and else values cast (make_unary_node 0x21 of
   the cast's type) added in new blocks joined by recorded jumps; any other tree an expression
   action (bb_iexp); the effects split off then added the same way; the value the action.  The
   hoisted tree's opcode, operand and operand's opcode are its record's; the effects' opcode
   remove_sides' record's; the current block after each callee its record's.  So the trace
   gives the value (inv_bb_aen_blk_member: 1, 0, or -1 for the internal errors and opt_5e). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern char opt_5e_aen __asm__("DAT_004be69e");
extern unsigned int current_block_aen __asm__("DAT_004bd66c");

typedef struct
{
  const InvDriverCall *calls;
  int count, k;
  unsigned int current;
} AenState;

static const InvDriverCall *take(AenState *s, int kind, unsigned int a, int any)
{
  if ( s->k >= s->count || s->calls[s->k].kind != kind || (!any && s->calls[s->k].a != a) )
    return 0;
  return &s->calls[s->k++];
}

static int begun(AenState *s)
{
  const InvDriverCall *c = take(s, INV_DRIVER_BB_BEG, s->current, 0);
  if ( !c )
    return 0;
  s->current = c->value;
  return 1;
}

static int added(AenState *s, unsigned int block, unsigned int tree, int split, int opcode, unsigned int *value)
{
  const InvDriverCall *c;
  unsigned int effects = 0, action = 0, hoisted;
  int slot_current = block == s->current, effects_opcode = 0, hoisted_opcode, left_opcode;
  if ( !tree )
    return *value = 0, 1;
  if ( opt_5e_aen )
    return -1;   /* (opt_5e: the dump) */
  if ( opcode == 96 || opcode == 97 )
  {
    if ( block != s->current )
      return -1;   /* (bb_aen_blk: ccm_template_error) */
    if ( !(c = take(s, INV_DRIVER_COND_VALUE, tree, 0)) )
      return 0;
    s->current = c->out;
    return *value = 0, 1;
  }
  if ( split )
  {
    if ( !(c = take(s, INV_DRIVER_REMOVE_SIDES, tree, 0)) || c->c != 4 || c->d )
      return 0;
    effects = c->out, effects_opcode = (signed char)c->e;
    if ( c->value && !take(s, INV_DRIVER_EVAL_EN, tree, 0) )
      return 0;
  }
  if ( !(c = take(s, INV_DRIVER_EFFECTS_OF, tree, 0)) )
    return 0;
  hoisted = c->value;
  if ( hoisted )
  {
    if ( !(c = take(s, INV_DRIVER_HOIST, slot_current ? (unsigned int)&current_block_aen : 0, !slot_current)) || c->b != hoisted || c->c != 4 )
      return 0;
    hoisted = c->value, s->current = c->out;
  }
  hoisted_opcode = hoisted ? (signed char)c->e : 0, left_opcode = hoisted ? (signed char)(c->e >> 8) : 0;
  {
    unsigned int left = hoisted ? c->d : 0;
    if ( hoisted && effects && hoisted_opcode == 19 )
    {
      if ( !(c = take(s, INV_DRIVER_ISPVOL, left, 0)) )
        return 0;
      if ( c->value )
      {
        if ( !(c = take(s, INV_DRIVER_HAS_SIDE_EFFECTS, left, 0)) )
          return 0;
        if ( !c->value )
        {
          if ( !(c = take(s, INV_DRIVER_COUNT_OCC, effects, 0)) || c->b != hoisted )
            return 0;
          if ( c->value )
            hoisted = 0;
        }
      }
    }
    if ( hoisted )
    {
      unsigned int slot_block = slot_current ? s->current : block;
      if ( hoisted_opcode == 96 || hoisted_opcode == 97 )
      {
        if ( slot_block != s->current || effects )
          return -1;   /* (bb_aen_blk2, bad side: ccm_template_error) */
        if ( !(c = take(s, INV_DRIVER_COND_VALUE, hoisted, 0)) )
          return 0;
        s->current = c->out;
        return *value = 0, 1;
      }
      if ( hoisted_opcode == 33 && (left_opcode == 96 || left_opcode == 97) )
      {
        const InvNode *conditional = (const InvNode *)left;
        const InvDriverCall *type;
        unsigned int false_jump, end_jump;
        if ( block != s->current || effects )
          return -1;   /* (bb_aen_blk-2, bad side: ccm_template_error) */
        if ( !(type = take(s, INV_DRIVER_COPY8, 0, 1)) || type->b != hoisted )
          return 0;
        if ( !(c = take(s, INV_DRIVER_LOGICAL_NOT, conditional->left_1c, 0)) || !(c = take(s, INV_DRIVER_BB_EBCC, c->value, 0)) )
          return 0;
        false_jump = c->value, s->current = c->out;
        if ( !begun(s) || !(c = take(s, INV_DRIVER_MAKE_UNARY, 0x21, 0)) || c->b != conditional->right_20 || c->c != type->a
             || !(c = take(s, INV_DRIVER_ADD_STMT, c->value, 0)) )
          return 0;
        s->current = c->out;
        if ( !(c = take(s, INV_DRIVER_RECORD_EXISTING, s->current, 0)) )
          return 0;
        end_jump = c->value;
        if ( !begun(s) || !(c = take(s, INV_DRIVER_JUMP_TARGET, false_jump, 0)) || c->b != s->current )
          return 0;
        if ( !(c = take(s, INV_DRIVER_MAKE_UNARY, 0x21, 0)) || c->b != conditional->third_24 || c->c != type->a || !(c = take(s, INV_DRIVER_ADD_STMT, c->value, 0)) )
          return 0;
        s->current = c->out;
        if ( !begun(s) || !(c = take(s, INV_DRIVER_JUMP_TARGET, end_jump, 0)) || c->b != s->current )
          return 0;
        return *value = 0, 1;
      }
      if ( !(c = take(s, INV_DRIVER_BB_IEXP, slot_block, 0)) || c->b != hoisted )
        return 0;
      action = c->value;
    }
  }
  if ( effects )
    return added(s, slot_current ? s->current : block, effects, 1, effects_opcode, value);
  return *value = action, 1;
}

int inv_bb_aen_blk_member(unsigned int block, const void *tree, int split, int opcode, unsigned int value, unsigned int current_before,
                          unsigned int current_after, const InvDriverCall *calls, int count)
{
  AenState s;
  unsigned int got = 0;
  int result;
  s.calls = calls, s.count = count, s.k = 0, s.current = current_before;
  if ( (result = added(&s, block, (unsigned int)tree, split, opcode, &got)) != 1 )
    return result;
  return s.k == count && got == value && s.current == current_after;
}
