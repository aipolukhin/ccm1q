/* Inverse of eval_en (0043dc2b), from its code and its own recursion (a direct call: its
   records inline), parsed once in its order over the tree BEFORE the call (it rebuilds nodes in
   place: copy_words48 of each rebuilt node's conversion, so the tree after has lost them; the
   tree before is the input, given sorted by node for bsearch): a null node 0; a leaf (class
   0x10) fold_constant_node of it; else its type copied on the stack and tested void
   (header_is_void; the C++ reference test refused); a unary node (0x20 without 0x84): its
   operand evaluated, a constant one rebuilt (16 make_negate, 17 make_complement, 18
   make_logical_not once with +0x24 set, else twice; 25 the operand itself; 19, 28..34, 40
   not; others an internal error), converted to the type (backend_convert_expression_type),
   copied in, +0x0c cleared, folded (fold_constant_node); a binary node (0x40 without 0x84):
   both evaluated, with a constant one (and not void unless a COMMA) rebuilt by
   ccm1q_node_construct (49, 72..75, 80..85) or ccm1q_construct_86_91 (86..91), the others
   not; an assignment (0x40 with 4): both evaluated, a constant right side of a compound
   assignment to a reference (is_reference_expression) rebuilt by make_assignment and
   converted, then folded; a conditional (96, 97): all three evaluated, a constant condition
   rebuilt by make_conditional and folded.  So the tree before and the trace give the value
   (inv_eval_en_member: 1, 0, or -1 for the internal errors and the C++ dialect). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern char opt_50_dialect_eval __asm__("DAT_004be690");
extern unsigned char backend_opcode_class_flags_eval[98] __asm__("DAT_004bd5a0");

typedef struct { const InvNodeBefore *before; int before_count; const InvDriverCall *calls; int count; } EvalState;

static int record_is(const InvDriverCall *calls, int count, int k, int kind, unsigned int a)
{
  return k < count && calls[k].kind == kind && calls[k].a == a;
}

static int compare_pointer(const void *key, const void *entry)
{
  unsigned int a = *(const unsigned int *)key, b = ((const InvNodeBefore *)entry)->pointer;
  return (a > b) - (a < b);
}

/* the rebuilt node converted to the stack type (bound), the fold of the node */
static int rebuilt(const EvalState *s, int *at, unsigned int node, unsigned int built, unsigned int *work, int *value)
{
  int k = *at;
  if ( !record_is(s->calls, s->count, k, INV_DRIVER_CONVERT, built) || (*work && s->calls[k].b != *work)
       || !record_is(s->calls, s->count, k + 1, INV_DRIVER_FOLD_CONSTANT_NODE, node) )
    return 0;
  *work = s->calls[k].b, *value = (int)s->calls[k + 1].value, *at = k + 2;
  return 1;
}

static int evaluated(const EvalState *s, unsigned int node, int *at, int *value)
{
  const InvNodeBefore *entry;
  const InvNode *b;
  unsigned int work = 0, built = 0;
  int k = *at, opcode, flags, is_void, left, right, third, got;
  *value = 0;
  if ( !node )
    return 1;
  if ( !(entry = bsearch(&node, s->before, (unsigned int)s->before_count, sizeof(*s->before), compare_pointer)) )
    return 0;
  b = &entry->node, opcode = (signed char)b->opcode_0a, flags = backend_opcode_class_flags_eval[opcode];
  if ( flags & 0x10 )
  {
    if ( !record_is(s->calls, s->count, k, INV_DRIVER_FOLD_CONSTANT_NODE, node) )
      return 0;
    *value = (int)s->calls[k].value, *at = k + 1;
    return 1;
  }
  if ( k >= s->count || s->calls[k].kind != INV_DRIVER_IS_VOID )
    return 0;
  work = s->calls[k].a, is_void = (int)s->calls[k++].value;   /* (the type copied on the stack) */
  if ( !(flags & 0x20) || (flags & 0x84) )
  {
    if ( !(flags & 0x40) || (flags & 0x84) )
    {
      if ( (flags & 0x40) && (flags & 4) )
      {
        if ( (got = evaluated(s, b->left_1c, &k, &left)) != 1 || (got = evaluated(s, b->right_20, &k, &right)) != 1 )
          return got;
        if ( !right || is_void )
          return *at = k, 1;
        switch ( opcode )
        {
          case 52: case 53: case 54: case 55: case 56: case 67: case 68: case 69: case 70: case 71:
            if ( !record_is(s->calls, s->count, k, INV_DRIVER_IS_REFERENCE, b->left_1c) )
              return 0;
            if ( s->calls[k++].value )
            {
              if ( !record_is(s->calls, s->count, k, INV_DRIVER_MAKE_ASSIGNMENT, (unsigned int)opcode) || s->calls[k].b != b->left_1c
                   || s->calls[k].c != b->right_20 || !record_is(s->calls, s->count, k + 1, INV_DRIVER_CONVERT, s->calls[k].value) || s->calls[k + 1].b != work )
                return 0;
              k += 2;
            }
            if ( !record_is(s->calls, s->count, k, INV_DRIVER_FOLD_CONSTANT_NODE, node) )
              return 0;
            *value = (int)s->calls[k].value, *at = k + 1;
            return 1;
          default:
            return *at = k, 1;
        }
      }
      if ( opcode == 96 || opcode == 97 )
      {
        if ( (got = evaluated(s, b->left_1c, &k, &left)) != 1 || (got = evaluated(s, b->right_20, &k, &right)) != 1
             || (got = evaluated(s, b->third_24, &k, &third)) != 1 )
          return got;
        if ( !left || is_void )
          return *at = k, 1;
        if ( !record_is(s->calls, s->count, k, INV_DRIVER_CONDITIONAL_NODE, b->left_1c) || s->calls[k].b != b->right_20 || s->calls[k].c != b->third_24
             || !record_is(s->calls, s->count, k + 1, INV_DRIVER_FOLD_CONSTANT_NODE, node) )
          return 0;
        *value = (int)s->calls[k + 1].value, *at = k + 2;
        return 1;
      }
      return *at = k, 1;
    }
    if ( (got = evaluated(s, b->left_1c, &k, &left)) != 1 || (got = evaluated(s, b->right_20, &k, &right)) != 1 )
      return got;
    if ( (!left && !right) || (opcode != 49 && is_void) )
      return *at = k, 1;
    switch ( opcode )
    {
      case 48: case 50: case 51: case 52: case 53: case 54: case 55: case 56: case 57: case 58: case 59: case 64: case 65: case 66: case 67: case 68:
      case 69: case 70: case 71: case 76: case 77: case 92: case 93:
        return *at = k, 1;
      case 49: case 72: case 73: case 74: case 75: case 80: case 81: case 82: case 83: case 84: case 85:
        if ( !record_is(s->calls, s->count, k, INV_DRIVER_NODE_CONSTRUCT, (unsigned int)opcode) || s->calls[k].b != b->left_1c || s->calls[k].c != b->right_20 )
          return 0;
        built = s->calls[k++].value;
        break;
      case 86: case 87: case 88: case 89: case 90: case 91:
        if ( !record_is(s->calls, s->count, k, INV_DRIVER_CONSTRUCT, 0x40dc5e) || s->calls[k].b != (unsigned int)opcode || s->calls[k].c != b->left_1c
             || s->calls[k].d != b->right_20 )
          return 0;
        built = s->calls[k++].value;
        break;
      default:
        return -1;   /* (unknown binary op: ccm_template_error) */
    }
    if ( !rebuilt(s, &k, node, built, &work, value) )
      return 0;
    *at = k;
    return 1;
  }
  if ( (got = evaluated(s, b->left_1c, &k, &left)) != 1 )
    return got;
  if ( !left || is_void )
    return *at = k, 1;
  switch ( opcode )
  {
    case 16:
      if ( !record_is(s->calls, s->count, k, INV_DRIVER_MAKE_NEGATE, b->left_1c) )
        return 0;
      built = s->calls[k++].value;
      break;
    case 17:
      if ( !record_is(s->calls, s->count, k, INV_DRIVER_COMPLEMENT, b->left_1c) )
        return 0;
      built = s->calls[k++].value;
      break;
    case 18:
      if ( !record_is(s->calls, s->count, k, INV_DRIVER_LOGICAL_NOT, b->left_1c) )
        return 0;
      built = s->calls[k++].value;
      if ( !b->third_24 )
      {
        if ( !record_is(s->calls, s->count, k, INV_DRIVER_LOGICAL_NOT, built) )
          return 0;
        built = s->calls[k++].value;
      }
      break;
    case 19: case 28: case 29: case 30: case 31: case 32: case 33: case 34: case 40:
      return *at = k, 1;
    case 25:
      built = b->left_1c;
      break;
    default:
      return -1;   /* (unknown unary op) */
  }
  if ( !rebuilt(s, &k, node, built, &work, value) )
    return 0;
  *at = k;
  return 1;
}

int inv_eval_en_member(const void *node, const InvNodeBefore *before, int before_count, int value, const InvDriverCall *calls, int count)
{
  EvalState s;
  int k = 0, got, result;
  if ( opt_50_dialect_eval )
    return -1;
  s.before = before, s.before_count = before_count, s.calls = calls, s.count = count;
  if ( (result = evaluated(&s, (unsigned int)node, &k, &got)) != 1 )
    return result;
  return k == count && (got != 0) == (value != 0);
}
