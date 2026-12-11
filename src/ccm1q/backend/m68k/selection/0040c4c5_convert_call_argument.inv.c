/* Inverse of convert_call_argument (0040c4c5), from its code and its own recursion (a direct
   call: its records inline), parsed once in the code's order.  An argument list (COMMA 50):
   its first then its second operand converted, stored swapped (the second's result left, the
   first's right), retyped as the second's; the list the value.  An argument: with a formal
   cursor the next formal (next_parameter_record); an ellipsis-like end (class 115) clears the
   cursor and reports "too many arguments" unless its flag 1 (diagnostic_context_text -1,
   report_format_0x12); a formal converts the argument as an assignment to its type
   (convert_for_assignment with the argument's ordinal; none: a 0 constant).  Then promoted
   (argument_promotion_code: converted to that kind) or, with no promotion, a void a trap
   (header_is_void); its bytes counted on the stack (allocate_member_offset mode 3: the count
   before and after); the ordinal advanced; a member pointer (derivation_has_kind16) a C++ trap;
   an ARG node (make_unary_node 0x21) of its type.  So the argument, the three states' pointers
   and the trace give the value and the states before: the ordinal (its value after less the
   arguments, checked against the conversions' ordinals), the byte count (the first count
   before; the last after checked), the cursor's first formal (a start the wrapper checks with
   inv_next_parameter_record_starts) and after, a list's operands before (bound by their records)
   (inv_convert_call_argument_member: 1, 0, or -1 for a trap's path and the C++ dialect). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern char opt_50_dialect_argument __asm__("DAT_004be690");
extern char str_too_many_arguments_argument[] __asm__("s_%stoo_many_arguments_004a1aa0");

typedef struct
{
  unsigned int bytes_pointer, cursor_pointer;
  int ordinal, ordinal_known, leaves, bytes, bytes_known, cursor_known, first_formal_known;
  unsigned int cursor, first_formal;
  int bytes_before;
} ArgumentState;

static int record_is(const InvDriverCall *calls, int count, int k, int kind, unsigned int a)
{
  return k < count && calls[k].kind == kind && calls[k].a == a;
}

static int bound(unsigned int *pointer, unsigned int value)
{
  if ( !*pointer )
    *pointer = value;
  return *pointer == value;
}

/* an argument (0: one its records bind, or a list by its value, the hint) converted; the node bound and a list's operands' (inputs[0..2]) */
static int argument(unsigned int node, unsigned int hint, ArgumentState *state, const InvDriverCall *calls, int count, int *at, unsigned int *value,
                    unsigned int *inputs)
{
  unsigned int tree = node, formal, inner, code, inner_inputs[3], argument_type = 0;   /* (this call's work type on the stack: bound by its first record) */
  int k = *at, got;
  if ( !tree && hint && ((const InvNode *)hint)->opcode_0a == 50 )
    tree = hint;
  if ( tree && ((const InvNode *)tree)->opcode_0a == 50 )
  {
    unsigned int first_after = ((const InvNode *)tree)->right_20, rest_after = ((const InvNode *)tree)->left_1c;   /* (stored swapped) */
    if ( (got = argument(0, first_after, state, calls, count, &k, &inner, inner_inputs)) != 1 )
      return got;
    inputs[1] = inner_inputs[0];
    if ( (got = argument(0, rest_after, state, calls, count, &k, &inner, inner_inputs)) != 1 )
      return got;
    inputs[2] = inner_inputs[0];
    *at = k, *value = tree, inputs[0] = tree;
    return 1;
  }
  if ( record_is(calls, count, k, INV_DRIVER_NEXT_PARAMETER, state->cursor_pointer) )
  {
    if ( (state->cursor_known && !state->cursor) || calls[k].value != state->cursor_pointer || !(formal = calls[k].b) )
      return 0;   /* (a cleared cursor scans no more) */
    if ( !state->cursor_known )
      state->first_formal = formal, state->first_formal_known = 1;
    state->cursor = formal, state->cursor_known = 1, ++k;
    if ( ((const SdsNominalRecordCandidate *)formal)->record_class_14 == 115 )
    {
      state->cursor = 0;
      if ( !(((const SdsNominalRecordCandidate *)formal)->flags_04 & 1) )
      {
        if ( !record_is(calls, count, k, INV_DRIVER_DIAG_CONTEXT, 0xffffffffu)
             || !record_is(calls, count, k + 1, INV_DRIVER_FORMAT12, (unsigned int)str_too_many_arguments_argument) || calls[k + 1].b != calls[k].value )
          return 0;
        k += 2;
      }
    }
    else
    {
      if ( k >= count || calls[k].kind != INV_DRIVER_ASSIGNMENT_CONVERSION || !bound(&argument_type, calls[k].a) || (tree && calls[k].b != tree) )
        return 0;
      if ( state->ordinal_known && (int)calls[k].c != state->ordinal )
        return 0;
      state->ordinal = (int)calls[k].c, state->ordinal_known = 1;
      inputs[0] = calls[k].b, inner = calls[k++].value;
      if ( !inner )
      {
        if ( !record_is(calls, count, k, INV_DRIVER_INT_CONSTANT, 0) )
          return 0;
        inner = calls[k++].value;
      }
      tree = inner;
      goto promote;
    }
  }
  else if ( state->cursor_known && state->cursor )
    return 0;   /* (a cursor left: its scan's record) */
  else
    state->cursor_known = 1;
  if ( k >= count || calls[k].kind != INV_DRIVER_PROMOTION || (tree && calls[k].a != tree) )
    return 0;
  tree = calls[k].a, inputs[0] = tree;
promote:
  if ( !record_is(calls, count, k, INV_DRIVER_PROMOTION, tree) )
    return 0;
  code = calls[k++].value & 0xff;
  if ( code )
  {
    if ( !record_is(calls, count, k, INV_DRIVER_CONVERT, tree) || !bound(&argument_type, calls[k].b) || (calls[k].d & 0xffff) != code )
      return 0;
    tree = calls[k++].value;
  }
  else
  {
    if ( !record_is(calls, count, k, INV_DRIVER_IS_VOID, tree) )
      return 0;
    if ( calls[k++].value )
      return -1;   /* (argument cannot be void: ccm_raw_template_message) */
  }
  if ( !record_is(calls, count, k, INV_DRIVER_ALLOCATE_OFFSET, state->bytes_pointer) || !bound(&argument_type, calls[k].b) || calls[k].c != 3 || calls[k].d )
    return 0;
  if ( state->bytes_known && (int)calls[k].e != state->bytes )
    return 0;
  if ( !state->bytes_known )
    state->bytes_before = (int)calls[k].e;
  state->bytes = (int)calls[k].out, state->bytes_known = 1, ++k;
  if ( state->ordinal_known )
    ++state->ordinal;
  ++state->leaves;
  if ( !record_is(calls, count, k, INV_DRIVER_KIND16, argument_type) )
    return 0;
  if ( calls[k++].value )
    return -1;   /* (cxx_member_pointer_argument) */
  if ( !record_is(calls, count, k, INV_DRIVER_MAKE_UNARY, 0x21) || calls[k].b != tree || calls[k].c != argument_type )
    return 0;
  *value = calls[k].value, *at = k + 1;
  return !hint || *value == hint;
}

int inv_convert_call_argument_member(const void *tree, const int *argument_bytes, void *const *formal_cursor, const int *argument_ordinal, const void *value,
                                     const InvDriverCall *calls, int count, InvArgumentEntry *entry)
{
  ArgumentState state = {0};
  unsigned int got, inputs[3] = {0, 0, 0};
  int k = 0, result;
  if ( opt_50_dialect_argument )
    return -1;
  state.bytes_pointer = (unsigned int)argument_bytes, state.cursor_pointer = (unsigned int)formal_cursor;
  result = argument((unsigned int)tree, 0, &state, calls, count, &k, &got, inputs);
  if ( result != 1 )
    return result;
  entry->list = ((const InvNode *)tree)->opcode_0a == 50, entry->first_before = inputs[1], entry->rest_before = inputs[2];
  entry->first_formal = state.first_formal, entry->first_formal_known = state.first_formal_known, entry->bytes_before = state.bytes_before;
  entry->ordinal_before = *argument_ordinal - state.leaves;   /* (each argument advances it once) */
  return k == count && got == (unsigned int)value && state.bytes == *argument_bytes && (!state.ordinal_known || state.ordinal == *argument_ordinal)
         && (unsigned int)*formal_cursor == state.cursor;
}

/* the generating direction: an argument's conversions.  convert_call_argument converts an argument to its formal's
   type (convert_for_assignment) only with a formal, then promotes it (argument_promotion_code 00487e73: the arithmetic
   conversion of its type with itself, a float a double); the core's skeleton declares the callees without formals, so
   no conversion but the promotion is the call's: under a PUSH whose operand is `operand`, a conversion other than its
   operand's promotion is the source's cast (`(unsigned) f` of a float: the promotion a double), and below the promotion
   a conversion of its family to a smaller type (`(unsigned char) (v >> 8)` pushed: MOVEQ #0,D1 / MOVE.B D0,D1 /
   MOVE.L D1,D0; `(short) f`: the promotion an int; inv_make_assignment_explicit's test, the promotion one conversion
   as an assignment's is; traced: the original compiler trace analysis/phase12/traces/narrow-argument-v1.txt).
   With a formal of that type the cast adds no node.  The node to mark, -1 none.  O(1) */
int inv_convert_call_argument_explicit(const InvTree *t, int operand)
{
  const InvTreeNode *x = operand >= 0 ? &t->node[operand] : 0;
  int promoted;
  if ( !x || x->opcode != OP_CONVERT || (x->flags & 0x100) || x->left < 0 || !inv_inst_kind_type(t->node[x->left].kind)
       || !inv_inst_kind_type(x->kind) || inv_inst_kind_type(x->kind)->derivation_count || inv_rules_off("convert_call_argument_cast") )
    return -1;
  promoted = inv_backend_convert_expression_type_promoted_kind(t->node[x->left].kind);
  if ( (promoted == 6 ? 7 : promoted) != (inv_inst_kind_type(x->kind)->kind_qualifiers & 0x2f) )
    return operand;   /* (not the promotion) */
  return inv_make_assignment_explicit(t, operand);
}
