/* Inverse of crunch (00421eaf), from its code and its own recursion (a direct call: its
   records inline), parsed once in the code's order over the nodes' words (a journal: the
   tree before, the constructors', copies' and conversions' results as made, the trees after
   the callees that rewrite or spill: crunch_node_operands, find_reused_register, inst, load,
   backend_materialize_expression, backend_clone_expression_form, tmpreg,
   ccm_spill_all_temporaries, test_condition, jump_on_condition, negate_in_place, the
   expression root's tree after the spilling ones) and poll_break_counter (a pseudo-object of
   the journal), the node's 48-byte snapshot on the stack (copy_words48: its address the
   first copy's) and the code's own writes: under opt_78 the rule mode set for a volatile
   read (get_state, reads_volatile, set_rule_mode); the reused register looked up
   (find_reused_register) unless the node is the call's hidden result slot; then until a
   leaf: the counter polled (poll_break at 50); a sum with a negation first swapped; for a
   condition (flag 1) an AND (83) and a comparison (class 8) of constants narrowed
   (backend_type_size_bytes, integer_class_of_size, the copy converted:
   backend_convert_expression_type); the AND rewritten 66 under its parent rules, a sum with a
   negation a subtraction (87); the type classes (backend_type_class); a normalized opcode
   whose conversion is needed (register_class_conversion, binary_float_conversion,
   unary_conversion_none) loaded into a register (crunch_node_operands,
   ccm_make_register_load); a register rule of an address register on a simple address
   loaded there (tmpreg, crunch again); a normalized opcode rewritten to its register form
   (an address-register assignment slot, operands swapped for a reused left, a constant left
   operand's right crunched, a temporary register reused or a register load made, the left
   operand crunched); constant compound assignments split (backend_clone_expression_form);
   unary float conversions and register assignments of an operation rewritten; a node with
   parent rules dispatched to inst (backend_match_parent_rule_list) after its operands are
   crunched (an assignment's right first, the same expression kept, a push in a saved
   context), constant conditions folded (make_logical_not, ccm1q_construct_86_91), a cast of a
   compatible type dropped (types_compatible), memory destinations swapped; a comparison
   lowered to a condition (64: backend_lower_condition_selector, the preparation rules,
   ccm_any_register_rule_free, ccm_spill_all_temporaries, crunch with flag 1); a test (18)
   its condition code (test_condition, the jump pair's labels); an address of (20) its
   operand's address (backend_materialize_expression); a call (class 2) its result rule
   (ccm_header_base_step, header_is_void, backend_select_result_rule, a hidden result slot
   cloned), its operand crunched in a saved context, inst, its registers released, the call
   clobbers (ccm_note_call_clobbers, invalidate_memory_class), the result a register (tmpreg),
   a memory result or nothing, the stack popped (ccm_function_descriptor, emit_stack_pop, the
   .STK note); a comma its head crunched and released, its tail the node; a conditional
   value (96, 97) lowered with jumps (ccm_new_internal_name_id, negate_in_place,
   jump_on_condition, clear_and_jump, emit_label_symbol, the arms crunched or loaded through
   their result rules: backend_select_arm_result_rule, load); a condition value (5) not under
   flag 1 its register loaded (condition_rule_list, backend_match_operand_rule_list, load,
   rputs) or made a conditional of 1 and 0 (make_int_constant, make_ternary_node); a value
   under flag 1 a comparison with 0 or a constant condition (constant_condition); a floating
   constant a symbol of its label (float_constant_label, make_symbol_value); the rule mode
   restored.  So the journal, the state and the trace give the value, the jump pair's labels
   after and the node's words after (inv_crunch_member: 1, 0, or -1 for the debug dump, the
   internal errors, the trap stubs spill_temporary_register and store_arm_through_rule, and a
   node the journal does not give). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern int inv_gen_depth;   /* (inverse_gen.inv.c: the generations nested, 1 the outermost) */
extern char opt_37_crunch __asm__("DAT_004be677");
extern char opt_78_crunch __asm__("DAT_004be6b8");
extern int rule_mode_crunch __asm__("DAT_004b81c4");
extern int __cdecl set_rule_mode_crunch(int mode) __asm__("FUN_004398e0");
extern char opt_58_crunch __asm__("DAT_004be698");
extern int poll_break_counter_crunch __asm__("DAT_004bedc0");
extern unsigned char class_flags_crunch[98] __asm__("DAT_004bd5a0");
extern char normalized_opcodes_crunch[98] __asm__("DAT_004bdb10");
extern void *parent_rules_crunch[98] __asm__("DAT_004bd260");
extern void *parent_rules_66_crunch __asm__("DAT_004bd368");
extern void *parent_rules_53_crunch __asm__("DAT_004bd334");
extern unsigned short register_classes_crunch[98] __asm__("DAT_004bd4d0");
extern unsigned short register_type_masks_crunch[] __asm__("DAT_004bc590");
extern unsigned int register_masks_crunch[24] __asm__("DAT_004bc490");
extern char split_compound_crunch __asm__("DAT_004ac118");
extern unsigned int int_type_header_crunch[2] __asm__("DAT_004b4b68");
extern int condition_code_map_crunch[] __asm__("DAT_004bd460");
extern int branch_always_crunch __asm__("DAT_004bc814");
extern int condition_never_crunch __asm__("DAT_004bc790");
extern unsigned int char_type_class_crunch __asm__("DAT_004bc454");
extern char literal_fold_mode_crunch __asm__("DAT_004ae81c");
extern void *asm_output_crunch __asm__("DAT_004a26c0");
extern char eqmark_text_crunch[] __asm__("s_EQMARK_found_in_tree_004a4cd8");
extern char inverted_jump_text_crunch[4] __asm__("DAT_004a4cf4");
extern char second_jump_text_crunch[4] __asm__("DAT_004a4cf8");
extern char always_jump_text_crunch[4] __asm__("DAT_004a4cfc");
extern char selected_jump_text_crunch[4] __asm__("DAT_004a4cf0");
extern char inverted_jump_text_2_crunch[4] __asm__("DAT_004a4d00");
extern char join_jump_text_crunch[4] __asm__("DAT_004a4d04");

typedef struct { unsigned int type_class_mask; unsigned char selector, node_opcode, aux, temporary; } CrRule;
typedef struct { unsigned int pointer; InvNode node; } CrNode;
typedef struct
{
  const InvNodeAt *journal;
  int journal_count, applied;
  void *root;
  CrNode *pool;
  int pool_count, pool_max;
  const InvDriverCall *calls;
  int count, k;
  unsigned int counter, taken, stack_adjustment, last_statement_symbol, symbol_marked;
  unsigned int pending_node, pending_rule, operand_text;   /* (the last match's published words) */
} CrState;
typedef struct
{
  InvNode snap;   /* (the node's snapshot on the stack) */
  unsigned int snap_at, conversion_at, source_at, aux_at, requires_at, work_at, probe_at, text_at;   /* (stack addresses as the records give them) */
  unsigned int conversion[2];
  int requires, right_class;
} CrFrame;

static int compare_pointer(const void *a, const void *b)
{
  unsigned int x = ((const CrNode *)a)->pointer, y = ((const CrNode *)b)->pointer;
  return (x > y) - (x < y);
}

static void kept(void *node)
{
  (void)node;
}

static int node_set(CrState *s, unsigned int pointer, const InvNode *node)
{
  CrNode **found;
  if ( s->pool_count >= s->pool_max )
    return 0;
  s->pool[s->pool_count].pointer = pointer;
  if ( !(found = tsearch(&s->pool[s->pool_count], &s->root, compare_pointer)) )
    return 0;
  if ( *found == &s->pool[s->pool_count] )
    ++s->pool_count;
  (*found)->node = *node;
  return 1;
}

static InvNode *node_of(CrState *s, unsigned int pointer)
{
  CrNode key, **found;
  key.pointer = pointer;
  return (found = tfind(&key, &s->root, compare_pointer)) ? &(*found)->node : 0;
}

/* the journal's words up to the trace position (its entries in record order; the counter's its pseudo-object) */
static int applied(CrState *s)
{
  for ( ; s->applied < s->journal_count && s->journal[s->applied].record <= s->k; ++s->applied )
    if ( s->journal[s->applied].pointer == (unsigned int)&poll_break_counter_crunch )
      s->counter = s->journal[s->applied].node.left_1c;
    else if ( !node_set(s, s->journal[s->applied].pointer, &s->journal[s->applied].node) )
      return 0;
  return 1;
}

/* the next record of the kind (of the first argument unless any); the journal applied after it */
static const InvDriverCall *take(CrState *s, int kind, unsigned int a, int any, int *status)
{
  const InvDriverCall *c;
  if ( s->k >= s->count || s->calls[s->k].kind != kind || (!any && s->calls[s->k].a != a) )
    return *status = 0, (const InvDriverCall *)0;
  c = &s->calls[s->k++];
  if ( !applied(s) )
    return *status = -1, (const InvDriverCall *)0;
  return c;
}

#define TAKE(kind, a) do { if ( !(c = take(s, (kind), (unsigned int)(a), 0, &status)) ) return status; } while ( 0 )
#define TAKE_ANY(kind) do { if ( !(c = take(s, (kind), 0, 1, &status)) ) return status; } while ( 0 )
#define NEED(x) do { if ( !(x) ) return 0; } while ( 0 )
#define KNOWN(n, pointer) do { if ( !((n) = node_of(s, (unsigned int)(pointer))) ) return -1; } while ( 0 )
#define RUN(x) do { if ( (status = (x)) != 1 ) return status; } while ( 0 )

/* a stack address of the frame: the first record's, then the same */
static int stack_at(unsigned int *at, unsigned int a)
{
  if ( !*at )
    *at = a;
  return *at == a;
}

static int opcode_of(CrState *s, unsigned int pointer)
{
  const InvNode *n = node_of(s, pointer);
  return n ? (signed char)n->opcode_0a : -1000;
}

/* the snapshot copied from a node (copy_words48 onto the stack) */
static int snapped(CrState *s, CrFrame *f, unsigned int node)
{
  const InvDriverCall *c;
  const InvNode *n;
  int status;
  TAKE_ANY(INV_DRIVER_COPY48);
  NEED(stack_at(&f->snap_at, c->a) && c->b == node);
  KNOWN(n, node);
  f->snap = *n;
  return 1;
}

/* a node's words those of another node (or of the snapshot) */
static int copied48(CrState *s, CrFrame *f, unsigned int destination, unsigned int source)
{
  const InvDriverCall *c;
  const InvNode *n;
  int status;
  TAKE(INV_DRIVER_COPY48, destination);
  NEED(c->b == source);
  if ( source == f->snap_at )
    n = &f->snap;
  else
    KNOWN(n, source);
  if ( !node_of(s, destination) )
    return -1;
  *node_of(s, destination) = *n;
  return 1;
}

/* a node's type words from 8 words (copy_words8): the record's source words */
static int typed(CrState *s, unsigned int destination, unsigned int source, const unsigned int *words)
{
  const InvDriverCall *c;
  InvNode *n;
  int status;
  TAKE(INV_DRIVER_COPY8, destination);
  NEED(c->b == source && (!words || (c->c == words[0] && c->d == words[1])));
  KNOWN(n, destination);
  ((unsigned int *)n)[0] = c->c, ((unsigned int *)n)[1] = c->d;
  return 1;
}

/* the conversion type (a stack word pair) the type of a node */
static int conversion_of(CrState *s, CrFrame *f, unsigned int source)
{
  const InvDriverCall *c;
  const InvNode *n;
  int status;
  TAKE_ANY(INV_DRIVER_COPY8);
  NEED(stack_at(&f->conversion_at, c->a) && c->b == source);
  KNOWN(n, source);
  NEED(c->c == ((const unsigned int *)n)[0] && c->d == ((const unsigned int *)n)[1]);
  f->conversion[0] = c->c, f->conversion[1] = c->d;
  return 1;
}

/* a copy of a node's words (or of the snapshot): its words but +0x18 */
static int copy_made(CrState *s, CrFrame *f, unsigned int source, unsigned int *copy)
{
  const InvDriverCall *c;
  const InvNode *n, *m;
  int status;
  TAKE(INV_DRIVER_COPY_NODE, source);
  if ( source == f->snap_at )
    n = &f->snap;
  else
    KNOWN(n, source);
  KNOWN(m, c->value);
  NEED(!memcmp(n, m, 0x18) && !memcmp((const char *)n + 0x1c, (const char *)m + 0x1c, sizeof(*n) - 0x1c));
  *copy = c->value;
  return 1;
}

/* a value record of the kind and first argument */
static int called(CrState *s, int kind, unsigned int a, unsigned int *value)
{
  const InvDriverCall *c;
  int status;
  TAKE(kind, a);
  if ( value )
    *value = c->value;
  return 1;
}

/* a conversion of a node to a type (the type's first half-word, -1 any) */
static int converted(CrState *s, unsigned int node, unsigned int *type_at, int low, unsigned int *value)
{
  const InvDriverCall *c;
  int status;
  TAKE(INV_DRIVER_CONVERT, node);
  NEED(stack_at(type_at, c->b) && (low < 0 || (c->d & 0xffff) == (unsigned int)low));
  *value = c->value;
  return 1;
}

/* the register load of a node's copy (ccm_make_register_load), the node its words */
static int register_loaded(CrState *s, CrFrame *f, unsigned int node, unsigned int source, unsigned int register_id)
{
  const InvDriverCall *c;
  unsigned int copy, load;
  int status;
  RUN(copy_made(s, f, source, &copy));
  TAKE(INV_DRIVER_MAKE_REGISTER_LOAD, copy);
  NEED(c->b == register_id);
  load = c->value;
  RUN(copied48(s, f, node, load));
  return snapped(s, f, node);
}

static int find_reused(CrState *s, unsigned int expression, unsigned int skip, unsigned int mode, int context, unsigned int in_place, unsigned int *value)
{
  const InvDriverCall *c;
  int status;
  TAKE(INV_DRIVER_FIND_REUSED, expression);
  NEED(c->b == skip && c->c == mode && c->d == (unsigned int)context && c->e == in_place);
  if ( value )
    *value = c->value;
  return 1;
}

/* no wanted rule unless the rule's register class fits the opcode */
static unsigned int wanted_for(unsigned int rule, int opcode)
{
  unsigned short allowed = register_classes_crunch[opcode];
  if ( !rule || !allowed || !(register_type_masks_crunch[((const CrRule *)rule)->aux] & allowed) )
    return 0;
  return rule;
}

/* a saved codegen context's begin and end */
static int saved_begin(CrState *s)
{
  int status;
  const InvDriverCall *c;
  TAKE_ANY(INV_DRIVER_BEGIN_SAVED);
  return 1;
}

static int saved_end(CrState *s)
{
  int status;
  const InvDriverCall *c;
  TAKE_ANY(INV_DRIVER_END_SAVED);
  return 1;
}

static int crunched(CrState *s, unsigned int node, unsigned int rule, unsigned int flags, int *jump_pair, unsigned int jump_pointer, int context_opcode,
                    unsigned int *slot, int *value);

/* a constant comparison under flag 1 narrowed: the AND (83) and the comparison (class 8) loops */
static int narrowed_and(CrState *s, CrFrame *f, unsigned int node, int *opcode)
{
  const InvDriverCall *c;
  const InvNode *v, *o;
  unsigned int view, other, size, kind, copy, conversion;
  int status;
  for ( ;; )
  {
    view = f->snap.left_1c, other = f->snap.right_20;
    KNOWN(v, view);
    if ( v->opcode_0a != 8 || (v->flags_08 & 8) )
    {
      KNOWN(o, other);
      if ( o->opcode_0a != 8 || (o->flags_08 & 8) )
        return 1;
      view = f->snap.right_20, other = f->snap.left_1c;
    }
    RUN(called(s, INV_DRIVER_TYPE_SIZE, f->snap_at, &size));
    KNOWN(v, view);
    if ( (int)size < 2 || ((0xffffffffu << ((4 * size) & 31)) & v->left_1c) )
      return 1;
    {
      unsigned int state;
      RUN(called(s, INV_DRIVER_GET_STATE, 0, &state));
      if ( state )
      {
        KNOWN(o, other);
        if ( o->opcode_0a != 10 && (o->opcode_0a != 25 || opcode_of(s, o->left_1c) != 10) )
        {
          if ( o->opcode_0a == 25 && opcode_of(s, o->left_1c) == -1000 )
            return -1;
          return 1;
        }
      }
    }
    RUN(called(s, INV_DRIVER_INTEGER_CLASS, (unsigned int)((int)size >> 1), &kind));
    kind &= 0xff;
    if ( !kind )
      return 1;
    if ( f->snap.type.kind_qualifiers & 0x20 )
      kind |= 0x20;
    RUN(copy_made(s, f, f->snap_at, &copy));
    RUN(converted(s, copy, &f->conversion_at, (int)kind, &conversion));
    RUN(copied48(s, f, node, conversion));
    RUN(snapped(s, f, node));
    if ( (signed char)f->snap.opcode_0a != *opcode )
    {
      *opcode = (signed char)f->snap.opcode_0a;
      return 1;
    }
  }
}

static int narrowed_comparison(CrState *s, CrFrame *f, unsigned int node)
{
  const InvDriverCall *c;
  const InvNode *v, *k, *nested, *nested_right;
  unsigned int view, constant, nested_at, nested_right_at, size, mask, kind;
  int status;
  for ( ;; )
  {
    view = f->snap.left_1c, constant = f->snap.right_20;
    KNOWN(v, view);
    if ( v->opcode_0a != 83 )
      view = f->snap.right_20, constant = f->snap.left_1c;
    KNOWN(v, view);
    KNOWN(k, constant);
    if ( v->opcode_0a != 83 || k->opcode_0a != 8 || (k->flags_08 & 8) )
      return 1;
    nested_at = v->left_1c, nested_right_at = v->right_20;
    KNOWN(nested, nested_at);
    if ( nested->opcode_0a != 8 || (nested->flags_08 & 8) )
    {
      KNOWN(nested_right, nested_right_at);
      if ( nested_right->opcode_0a != 8 || (nested_right->flags_08 & 8) )
        return 1;
      nested_at = v->right_20, nested_right_at = v->left_1c;
    }
    RUN(called(s, INV_DRIVER_TYPE_SIZE, f->snap_at, &size));
    if ( (int)size < 2 )
      return 1;
    mask = 0xffffffffu << ((4 * size) & 31);
    KNOWN(k, constant);
    KNOWN(nested, nested_at);
    if ( (k->left_1c & mask) || (nested->left_1c & mask) )
      return 1;
    {
      unsigned int state;
      RUN(called(s, INV_DRIVER_GET_STATE, 0, &state));
      if ( state )
      {
        KNOWN(nested_right, nested_right_at);
        if ( nested_right->opcode_0a != 10 && (nested_right->opcode_0a != 25 || opcode_of(s, nested_right->left_1c) != 10) )
        {
          if ( nested_right->opcode_0a == 25 && opcode_of(s, nested_right->left_1c) == -1000 )
            return -1;
          return 1;
        }
      }
    }
    RUN(called(s, INV_DRIVER_INTEGER_CLASS, (unsigned int)((int)size >> 1), &kind));
    kind &= 0xff;
    if ( !kind )
      return 1;
    kind |= 0x20;
    RUN(converted(s, f->snap.left_1c, &f->conversion_at, (int)kind, &f->snap.left_1c));
    RUN(converted(s, f->snap.right_20, &f->conversion_at, (int)kind, &f->snap.right_20));
    TAKE(INV_DRIVER_COPY8, f->snap_at);   /* (the snapshot's type the conversion's) */
    NEED(c->b == f->conversion_at && (c->c & 0xffff) == kind);
    ((unsigned int *)&f->snap)[0] = c->c, ((unsigned int *)&f->snap)[1] = c->d;
    TAKE(INV_DRIVER_COPY48, node);
    NEED(c->b == f->snap_at);
    if ( !node_of(s, node) )
      return -1;
    *node_of(s, node) = f->snap;
  }
}

/* the type classes of the snapshot and its operands */
static int classes(CrState *s, CrFrame *f, int opcode, unsigned int *own, unsigned int *first, int *register_id)
{
  const InvNode *l;
  unsigned int right;
  int status;
  RUN(called(s, INV_DRIVER_TYPE_CLASS, f->snap_at, own));
  RUN(called(s, INV_DRIVER_TYPE_CLASS, f->snap.left_1c, first));
  KNOWN(l, f->snap.left_1c);
  *register_id = l->opcode_0a == 10 ? (int)l->left_1c : -1;
  if ( class_flags_crunch[opcode] & 0x40 )
  {
    RUN(called(s, INV_DRIVER_TYPE_CLASS, f->snap.right_20, &right));
    f->right_class = (int)right;
  }
  return 1;
}

/* a conversion needed for the operands: register class (25), binary float, unary (with the value) */
static int conversion_needed(CrState *s, CrFrame *f, int opcode, unsigned int own, unsigned int first, int skip_register, unsigned int *value)
{
  const InvDriverCall *c;
  int status;
  *value = 0;
  if ( opcode == 25 && !skip_register )
  {
    TAKE(INV_DRIVER_REG_CONVERSION, first);
    NEED(c->b == own);
    if ( (*value = c->value) )
      return 1;
  }
  if ( class_flags_crunch[opcode] & 0x40 )
  {
    TAKE(INV_DRIVER_BINARY_FLOAT, (unsigned int)opcode);
    NEED(c->b == first && c->c == (unsigned int)f->right_class);
    if ( (*value = c->value) )
      return 1;
  }
  if ( class_flags_crunch[opcode] & 0x20 )
  {
    TAKE(INV_DRIVER_UNARY_NONE, (unsigned int)opcode);
    NEED(c->b == first);
    *value = c->value;
  }
  return 1;
}

/* a register test at an address-register rule: is_address_register_id */
static int address_register(CrState *s, int register_id, unsigned int *value)
{
  return called(s, INV_DRIVER_IS_ADDRESS_REGISTER, (unsigned int)register_id, value);
}

/* the normalized opcodes' register form (K) */
static int normalized(CrState *s, CrFrame *f, unsigned int node, unsigned int rule, unsigned int flags, int context_opcode, unsigned int *slot, int track,
                      int *opcode, int *children, int *stop)
{
  const InvDriverCall *c;
  const InvNode *l, *r;
  unsigned int got, rewritten;
  int status, ignored;
  *stop = 0;
  RUN(address_register(s, -1, &got));
  if ( got )
  {
    RUN(called(s, INV_DRIVER_SIMPLE_OPERAND, node, &got));
    if ( got && context_opcode == 51 && slot )
    {
      const InvNode *v;
      unsigned int view = *slot;
      KNOWN(v, view);
      if ( v->opcode_0a == 10 )
      {
        RUN(address_register(s, (int)v->left_1c, &got));
        if ( got )
        {
          unsigned int copy, assignment;
          RUN(conversion_of(s, f, view));
          RUN(copy_made(s, f, view, &copy));
          TAKE(INV_DRIVER_MAKE_NODE, 0x33);
          NEED(c->b == copy && c->c == node && c->d == f->conversion_at);
          assignment = c->value;
          RUN(crunched(s, assignment, 0, flags, 0, 0, 51, slot, &ignored));
          RUN(copied48(s, f, node, assignment));
          RUN(snapped(s, f, node));
          *opcode = (signed char)f->snap.opcode_0a, *children = 1;
          if ( class_flags_crunch[*opcode] & 0x10 )
            return *stop = 1, 1;
        }
      }
    }
  }
  if ( !normalized_opcodes_crunch[*opcode] && !(*opcode == 64 && (f->snap.third_24 & 2)) )
    return 1;
  if ( *opcode == 72 || *opcode == 74 || *opcode == 83 || *opcode == 84 || *opcode == 85 )
  {
    int other = opcode_of(s, f->snap.right_20);
    if ( other == -1000 )
      return -1;
    if ( other != 10 && other != 16 && other != 8 )
    {
      int swap;
      KNOWN(l, f->snap.left_1c);
      if ( l->opcode_0a == 10 )
        swap = 1;
      else if ( !track )
        swap = 0;
      else
      {
        RUN(find_reused(s, f->snap.left_1c, flags & 0x10, 1, (signed char)f->snap.opcode_0a, 1, &got));
        swap = got != 0xffffffffu;
      }
      if ( swap )
      {
        InvNode *n;
        KNOWN(n, node);
        n->left_1c = f->snap.right_20, n->right_20 = f->snap.left_1c;
        RUN(snapped(s, f, node));
      }
    }
  }
  if ( class_flags_crunch[*opcode] & 0x40 )
  {
    int left_opcode = opcode_of(s, f->snap.left_1c);
    if ( left_opcode == -1000 )
      return -1;
    if ( left_opcode == 8 || left_opcode == 12 )
    {
      RUN(crunched(s, f->snap.right_20, 0, 0, 0, 0, (signed char)f->snap.opcode_0a, &f->snap.left_1c, &ignored));
      if ( track )
        RUN(find_reused(s, f->snap.left_1c, flags & 0x10, 0, (signed char)f->snap.opcode_0a, 1, 0));
      *children = 1;
    }
  }
  RUN(called(s, INV_DRIVER_TEMPORARY_REGISTER, f->snap.left_1c, &got));
  if ( got )
    rewritten = f->snap.left_1c;
  else
  {
    got = 0;
    if ( *opcode == 72 || *opcode == 83 || *opcode == 85 || *opcode == 84 )
      RUN(called(s, INV_DRIVER_TEMPORARY_REGISTER, f->snap.right_20, &got));
    if ( got )
    {
      InvNode *n;
      rewritten = f->snap.right_20;
      KNOWN(n, node);
      n->right_20 = f->snap.left_1c;
    }
    else
    {
      TAKE(INV_DRIVER_MAKE_REGISTER_LOAD, f->snap.left_1c);
      NEED(c->b == 0xffffffffu);
      rewritten = c->value;
    }
  }
  *opcode = *opcode == 64 ? 65 : normalized_opcodes_crunch[*opcode];
  {
    InvNode *n;
    KNOWN(n, node);
    n->opcode_0a = (unsigned char)*opcode, n->flags_08 = 0, n->left_1c = rewritten;
  }
  RUN(snapped(s, f, node));
  if ( *children )
    RUN(crunched(s, f->snap.left_1c, wanted_for(rule, *opcode), 16, 0, 0, (signed char)f->snap.opcode_0a, 0, &ignored));
  (void)r;
  return 1;
}

/* the dispatch to inst under the opcode's parent rules (P); the value 2 when the snapshot is the left (same expression) */
static int dispatched(CrState *s, CrFrame *f, unsigned int node, unsigned int rule, unsigned int flags, int track, int *opcode, int children, int use_rhs)
{
  const InvDriverCall *c;
  const InvNode *l, *r;
  unsigned int class_flags, got;
  int status, ignored;
  if ( *opcode == 52 && parent_rules_53_crunch )
  {
    unsigned int second = f->snap.right_20;
    if ( opcode_of(s, second) == -1000 )
      return -1;
    if ( opcode_of(s, second) == 16 )
    {
      InvNode *n;
      unsigned int third;
      KNOWN(n, node);
      n->opcode_0a = 53, *opcode = 53;
      RUN(snapped(s, f, node));
      RUN(conversion_of(s, f, second));
      KNOWN(n, second);
      third = n->left_1c;
      RUN(copied48(s, f, second, third));
      RUN(typed(s, second, f->conversion_at, f->conversion));
    }
  }
  class_flags = flags & 0x51;
  if ( use_rhs )
  {
    int right_opcode = opcode_of(s, f->snap.right_20);
    if ( right_opcode == -1000 )
      return -1;
    TAKE(INV_DRIVER_INST, (unsigned int)parent_rules_crunch[right_opcode]);
    NEED(c->b == node && c->c == rule && c->d == (class_flags | 2));
  }
  else
  {
    int fold = *opcode == 34 || *opcode == 64, simple;
    unsigned int selection = 0, rhs_wanted = 0;
    simple = children;
    if ( !simple && (*opcode == 33 || *opcode == 51) )
    {
      simple = 1;
      if ( *opcode == 33 )
      {
        int left_opcode = opcode_of(s, f->snap.left_1c);
        if ( left_opcode == -1000 )
          return -1;
        simple = !(class_flags_crunch[left_opcode] & 2) && !(f->snap.flags_08 & 0x40);
      }
      else
      {
        RUN(address_register(s, -1, &got));
        if ( (simple = got != 0) )
        {
          RUN(called(s, INV_DRIVER_SIMPLE_OPERAND, f->snap.right_20, &got));
          simple = got != 0;
        }
      }
    }
    if ( simple )
    {
      if ( !children )
        selection = 256;
    }
    else
    {
      unsigned int lhs_wanted;
      KNOWN(l, f->snap.left_1c);
      rhs_wanted = *opcode == 51 && l->opcode_0a == 10 && l->left_1c == 0xffffffffu ? rule : 0;
      if ( *opcode == 51 )
      {
        int keep;
        TAKE(INV_DRIVER_QUALIFIER, f->snap_at);
        NEED(c->b == 0x80 && c->c == 2);
        keep = !c->value;
        if ( !keep )
        {
          TAKE(INV_DRIVER_SAME_EXPRESSION, f->snap.right_20);
          NEED(c->b == f->snap.left_1c);
          keep = !c->value;
        }
        RUN(crunched(s, f->snap.right_20, rhs_wanted, 0, 0, 0, (signed char)f->snap.opcode_0a, &f->snap.left_1c, &ignored));
        if ( keep )
        {
          TAKE(INV_DRIVER_SAME_EXPRESSION, f->snap.right_20);
          NEED(c->b == f->snap.left_1c);
          if ( c->value )
          {
            RUN(copied48(s, f, node, f->snap.left_1c));
            RUN(snapped(s, f, node));
            return 2;
          }
        }
      }
      lhs_wanted = wanted_for(rule, *opcode);
      if ( *opcode == 33 )
        RUN(saved_begin(s));
      RUN(crunched(s, f->snap.left_1c, lhs_wanted, fold ? 0 : 0x10, 0, 0, (signed char)f->snap.opcode_0a, 0, &ignored));
      if ( *opcode == 33 )
        RUN(saved_end(s));
      if ( *opcode != 51 && (class_flags_crunch[*opcode] & 0x40) )
        RUN(crunched(s, f->snap.right_20, rhs_wanted, 0, 0, 0, (signed char)f->snap.opcode_0a, &f->snap.left_1c, &ignored));
      if ( *opcode == 51 )
      {
        RUN(address_register(s, -1, &got));
        if ( got )
          RUN(called(s, INV_DRIVER_SIMPLE_OPERAND, f->snap.right_20, &got));
        if ( !got )
          selection = 256;
      }
    }
    KNOWN(l, f->snap.left_1c);
    if ( fold && l->opcode_0a == 8 && !(l->flags_08 & 8) )
    {
      int both = *opcode == 34;
      if ( !both )
      {
        KNOWN(r, f->snap.right_20);
        both = r->opcode_0a == 8 && !(r->flags_08 & 8);
      }
      if ( both )
      {
        unsigned int rewritten;
        const InvNode *m;
        InvNode *n;
        if ( *opcode == 34 )
        {
          TAKE(INV_DRIVER_LOGICAL_NOT, f->snap.left_1c);
          got = c->value;
          TAKE(INV_DRIVER_LOGICAL_NOT, got);
          rewritten = c->value;
        }
        else
        {
          TAKE(INV_DRIVER_CONSTRUCT, 0x40dc5e);
          NEED(c->b == (unsigned int)((int)f->snap.third_24 >> 8) && c->c == f->snap.left_1c && c->d == f->snap.right_20);
          rewritten = c->value;
        }
        KNOWN(m, rewritten);
        KNOWN(n, node);
        n->opcode_0a = 8, *opcode = 8, n->left_1c = m->left_1c;
      }
    }
    if ( *opcode == 30 )
    {
      TAKE(INV_DRIVER_TYPES_COMPATIBLE, f->snap_at);
      NEED(c->b == f->snap.left_1c);
      if ( c->value )
      {
        RUN(copied48(s, f, node, f->snap.left_1c));
        RUN(typed(s, node, f->snap_at, (const unsigned int *)&f->snap));
        return snapped(s, f, node);
      }
    }
    if ( *opcode != 8 )
    {
      if ( *opcode == 52 || *opcode == 54 || *opcode == 69 || *opcode == 71 || *opcode == 70 )
      {
        KNOWN(l, f->snap.left_1c);
        KNOWN(r, f->snap.right_20);
        if ( l->opcode_0a == 19 && (l->flags_08 & 1) && r->opcode_0a == 10 )
        {
          if ( r->left_1c >= 24 )
            return -1;
          if ( !(register_masks_crunch[r->left_1c] & s->taken) )
          {
            InvNode *n;
            KNOWN(n, node);
            n->left_1c = f->snap.right_20, n->right_20 = f->snap.left_1c;
            RUN(snapped(s, f, node));
          }
        }
      }
      if ( *opcode == 33 )
      {
        if ( track )
          RUN(find_reused(s, f->snap.left_1c, 0, 0, (signed char)f->snap.opcode_0a, 1, 0));
        RUN(saved_begin(s));
      }
      else if ( selection )
      {
        if ( *opcode != 51 )
          return -1;   /* (crunch - notcrunched: an internal error) */
        if ( track )
          RUN(find_reused(s, f->snap.right_20, flags & 0x10, 0, (signed char)f->snap.opcode_0a, 0, 0));
        KNOWN(l, f->snap.left_1c);
        if ( l->opcode_0a == 19 && track )
          RUN(find_reused(s, f->snap.left_1c, 1, 0, (signed char)f->snap.opcode_0a, 1, 0));
      }
      if ( *opcode != 33 || !(f->snap.flags_08 & 0x40) )
      {
        TAKE(INV_DRIVER_INST, (unsigned int)parent_rules_crunch[*opcode]);
        NEED(c->b == node && c->c == rule && c->d == (selection | class_flags));
      }
      if ( *opcode == 33 )
        RUN(saved_end(s));
    }
  }
  return snapped(s, f, node);
}

/* a conditional value (96, 97) lowered with jumps */
static int conditional_lowered(CrState *s, CrFrame *f, unsigned int node, unsigned int flags, int *jump_pair, unsigned int jump_pointer, int opcode)
{
  const InvDriverCall *c;
  const InvNode *v;
  unsigned int operand = f->snap.left_1c, second = f->snap.right_20, third = f->snap.third_24, label, got;
  int status, ignored;
  InvNode *n;
  if ( flags & 1 )
  {
    unsigned int third_code = 0xffffffffu, second_code = 0xffffffffu;
    KNOWN(v, second);
    if ( v->opcode_0a == 8 && !(v->flags_08 & 8) )
    {
      TAKE(INV_DRIVER_TEST_CONDITION, second);
      NEED(!c->b);
      second_code = c->value;
    }
    KNOWN(v, third);
    if ( v->opcode_0a == 8 && !(v->flags_08 & 8) )
    {
      TAKE(INV_DRIVER_TEST_CONDITION, third);
      NEED(!c->b);
      third_code = c->value;
    }
    if ( second_code == 0xffffffffu || third_code == 0xffffffffu )
    {
      if ( jump_pair )
      {
        if ( second_code == 0xffffffffu )
        {
          unsigned int negated;
          TAKE(INV_DRIVER_NEW_NAME_ID, 0);
          label = c->value;
          TAKE(INV_DRIVER_NEGATE_IN_PLACE, operand);
          negated = c->value;
          TAKE(INV_DRIVER_JUMP_ON_CONDITION, negated);
          NEED(c->b == label && c->c == (unsigned int)inverted_jump_text_crunch);
          RUN(saved_begin(s));
          TAKE(INV_DRIVER_JUMP_PAIR_FIRST, jump_pointer);
          NEED(c->c == (unsigned int)jump_pair[1]);
          jump_pair[0] = (int)c->b, got = c->value;
          TAKE(INV_DRIVER_JUMP_ON_CONDITION, second);
          NEED(c->b == got && c->c == (unsigned int)second_jump_text_crunch);
          RUN(saved_end(s));
          TAKE(INV_DRIVER_JUMP_PAIR_SECOND, jump_pointer);
          NEED(c->b == (unsigned int)jump_pair[0]);
          jump_pair[1] = (int)c->c, got = c->value;
          TAKE(INV_DRIVER_CLEAR_JUMP, (unsigned int)branch_always_crunch);
          NEED(c->b == got && c->c == (unsigned int)always_jump_text_crunch);
          TAKE(INV_DRIVER_EMIT_LABEL, label);
          NEED(c->b == 8);
          RUN(saved_begin(s));
          TAKE(INV_DRIVER_TEST_CONDITION, third);
          NEED(c->b == jump_pointer && c->c == (unsigned int)jump_pair[0] && c->d == (unsigned int)jump_pair[1]);
          second_code = c->value, jump_pair[1] = (int)c->out;
          RUN(saved_end(s));
        }
        else
        {
          if ( (unsigned int)branch_always_crunch == second_code )
          {
            TAKE(INV_DRIVER_JUMP_PAIR_FIRST, jump_pointer);
            NEED(c->c == (unsigned int)jump_pair[1]);
            jump_pair[0] = (int)c->b, got = c->value;
          }
          else
          {
            TAKE(INV_DRIVER_JUMP_PAIR_SECOND, jump_pointer);
            NEED(c->b == (unsigned int)jump_pair[0]);
            jump_pair[1] = (int)c->c, got = c->value;
          }
          TAKE(INV_DRIVER_JUMP_ON_CONDITION, operand);
          NEED(c->b == got && c->c == (unsigned int)selected_jump_text_crunch);
          RUN(saved_begin(s));
          TAKE(INV_DRIVER_TEST_CONDITION, third);
          NEED(c->b == jump_pointer && c->c == (unsigned int)jump_pair[0] && c->d == (unsigned int)jump_pair[1]);
          second_code = c->value, jump_pair[1] = (int)c->out;
          RUN(saved_end(s));
        }
        KNOWN(n, node);
        n->opcode_0a = 5, n->left_1c = second_code;
        RUN(snapped(s, f, node));
      }
    }
    else
    {
      if ( third_code == second_code )
      {
        TAKE(INV_DRIVER_EFFECTS_OF, operand);
        operand = c->value;
        if ( operand )
        {
          KNOWN(n, node);
          n->left_1c = operand;
          RUN(snapped(s, f, node));
          RUN(crunched(s, operand, 0, 0, 0, 0, 4, 0, &ignored));
          RUN(called(s, INV_DRIVER_RELEASE_TREE, operand, 0));
        }
      }
      else
      {
        unsigned int tested = operand;
        if ( (unsigned int)branch_always_crunch != second_code )
        {
          TAKE(INV_DRIVER_NEGATE_IN_PLACE, operand);
          tested = c->value;
        }
        TAKE(INV_DRIVER_TEST_CONDITION, tested);
        NEED(c->b == (jump_pair ? jump_pointer : 0));
        if ( jump_pair )
        {
          NEED(c->c == (unsigned int)jump_pair[0] && c->d == (unsigned int)jump_pair[1]);
          jump_pair[1] = (int)c->out;
        }
        second_code = c->value;
      }
      KNOWN(n, node);
      n->opcode_0a = 5, n->left_1c = second_code;
      RUN(snapped(s, f, node));
    }
  }
  if ( (signed char)f->snap.opcode_0a == opcode )
  {
    unsigned int negated, false_value, join;
    int arm;
    TAKE(INV_DRIVER_NEW_NAME_ID, 0);
    label = c->value;
    TAKE(INV_DRIVER_NEGATE_IN_PLACE, operand);
    negated = c->value;
    TAKE(INV_DRIVER_JUMP_ON_CONDITION, negated);
    NEED(c->b == label && c->c == (unsigned int)inverted_jump_text_2_crunch);
    for ( arm = 0; arm < 2; ++arm )
    {
      unsigned int value = arm == 0 ? second : third;
      if ( arm == 1 )
      {
        TAKE(INV_DRIVER_INT_CONSTANT, 0);
        false_value = c->value;
        KNOWN(n, node);
        n->right_20 = false_value;
        RUN(snapped(s, f, node));
        TAKE(INV_DRIVER_NEW_NAME_ID, 0);
        join = c->value;
        TAKE(INV_DRIVER_CLEAR_JUMP, (unsigned int)branch_always_crunch);
        NEED(c->b == join && c->c == (unsigned int)join_jump_text_crunch);
        TAKE(INV_DRIVER_EMIT_LABEL, label);
        NEED(c->b == 8);
      }
      if ( !value )
        continue;
      RUN(saved_begin(s));
      {
        unsigned int is_void = 1;
        if ( opcode == 96 )
          RUN(called(s, INV_DRIVER_IS_VOID, value, &is_void));
        if ( is_void )
          RUN(crunched(s, value, 0, 0, 0, 0, 0, 0, &ignored));
        else
        {
          unsigned int arm_class, result_rule;
          RUN(called(s, INV_DRIVER_TYPE_CLASS, value, &arm_class));
          TAKE(INV_DRIVER_ARM_RESULT_RULE, arm_class);
          NEED(stack_at(&f->requires_at, c->b));
          result_rule = c->value, f->requires = (int)c->out;
          if ( f->requires )
          {
            RUN(crunched(s, value, 0, 0, 0, 0, 0, 0, &ignored));
            return -1;   /* (store_arm_through_rule: a trap stub) */
          }
          RUN(crunched(s, value, result_rule, 0, 0, 0, 0, 0, &ignored));
          TAKE(INV_DRIVER_LOAD, result_rule);
          NEED(c->b == value && !c->c);
        }
      }
      if ( arm == 0 && third )
        RUN(called(s, INV_DRIVER_RELEASE_TREE, second, 0));
      RUN(saved_end(s));
    }
    if ( opcode == 96 )
    {
      if ( !third )
        third = second;
      RUN(copied48(s, f, node, third));
      RUN(typed(s, node, f->snap_at, (const unsigned int *)&f->snap));
      RUN(snapped(s, f, node));
    }
    else
    {
      if ( third || second )
        RUN(called(s, INV_DRIVER_RELEASE_TREE, third ? third : second, 0));
      KNOWN(n, node);
      n->opcode_0a = 4;
      RUN(snapped(s, f, node));
    }
    TAKE(INV_DRIVER_EMIT_LABEL, join);
    NEED(c->b == 8);
  }
  return 1;
}

/* a call (class 2): its result rule, its operand, inst, the clobbers, the result, the stack pop */
static int call_lowered(CrState *s, CrFrame *f, unsigned int node, int *opcode, int context_opcode, unsigned int *slot)
{
  const InvDriverCall *c;
  const InvNode *v;
  unsigned int got, result_rule = 0, descriptor, third_word, operand;
  int status, ignored, hidden = 0;
  InvNode *n;
  if ( s->last_statement_symbol )
    s->symbol_marked = 1;
  TAKE_ANY(INV_DRIVER_SPILL_ALL);
  if ( *opcode == 48 )
  {
    operand = f->snap.left_1c;
    RUN(crunched(s, operand, 0, 0, 0, 0, 48, 0, &ignored));
    RUN(called(s, INV_DRIVER_RELEASE_TREE, operand, 0));
    KNOWN(n, node);
    *opcode = 31, n->opcode_0a = 31, n->left_1c = n->right_20;
    RUN(snapped(s, f, node));
  }
  TAKE_ANY(INV_DRIVER_COPY8);
  KNOWN(v, f->snap.left_1c);
  NEED(stack_at(&f->source_at, c->a) && c->b == f->snap.left_1c && c->c == ((const unsigned int *)v)[0] && c->d == ((const unsigned int *)v)[1]);
  TAKE(INV_DRIVER_BASE_STEP, f->source_at);
  NEED(stack_at(&f->conversion_at, c->b));
  RUN(called(s, INV_DRIVER_IS_VOID, f->conversion_at, &got));
  if ( !got )
  {
    unsigned int return_class;
    RUN(called(s, INV_DRIVER_TYPE_CLASS, f->conversion_at, &return_class));
    TAKE(INV_DRIVER_SELECT_RESULT, return_class);
    result_rule = c->value, f->requires = (int)c->out;
    if ( f->requires && *opcode != 59 )
    {
      unsigned int second;
      if ( !(context_opcode == 51 && slot) )
        return -1;   /* (bad non-register return: an internal error) */
      KNOWN(v, *slot);
      if ( v->opcode_0a != 19 )
        return -1;
      RUN(saved_begin(s));
      TAKE(INV_DRIVER_CLONE, v->left_1c);
      NEED(!c->b);
      second = c->value;
      RUN(saved_end(s));
      KNOWN(n, node);
      *opcode = 59, n->opcode_0a = 59, hidden = 1, n->right_20 = second;
      RUN(snapped(s, f, node));
    }
  }
  third_word = f->snap.third_24, operand = f->snap.left_1c;
  RUN(saved_begin(s));
  {
    unsigned int operand_slot = operand;
    RUN(crunched(s, operand, 0, 0, 0, 0, hidden ? 59 : 0, hidden ? &operand_slot : 0, &ignored));
  }
  TAKE(INV_DRIVER_INST, (unsigned int)parent_rules_crunch[*opcode]);
  NEED(c->b == node && !c->c && !c->d);
  RUN(saved_end(s));
  RUN(called(s, INV_DRIVER_RELEASE_TREE, operand, 0));
  TAKE_ANY(INV_DRIVER_CALL_CLOBBERS);
  RUN(called(s, INV_DRIVER_INVALIDATE_MEMORY, char_type_class_crunch, 0));
  got = context_opcode == 4;
  if ( !got )
    RUN(called(s, INV_DRIVER_IS_VOID, node, &got));
  KNOWN(n, node);
  if ( got )
    n->opcode_0a = 4;
  else if ( f->requires )
  {
    n->opcode_0a = 19, n->flags_08 = 0;
    if ( !(context_opcode == 51 && slot) )
      return -1;   /* (bad non-register return value) */
    KNOWN(v, *slot);
    if ( v->opcode_0a != 19 )
      return -1;
    TAKE(INV_DRIVER_CLONE, v->left_1c);
    NEED(!c->b);
    operand = c->value;
    KNOWN(n, node);
    n->left_1c = operand;
  }
  else
  {
    if ( !result_rule )
      return -1;
    n->opcode_0a = 10, n->left_1c = ((const CrRule *)result_rule)->aux;
    TAKE(INV_DRIVER_TMPREG, result_rule);
    NEED(!c->b && c->c == ((const CrRule *)result_rule)->node_opcode && c->d == ((const CrRule *)result_rule)->aux);
  }
  TAKE(INV_DRIVER_DESCRIPTOR, f->source_at);
  if ( !(descriptor = c->value) )
    return -1;   /* (crunch - no barg: an internal error) */
  if ( ((const unsigned char *)descriptor)[4] & 2 )
  {
    if ( s->stack_adjustment )
    {
      TAKE_ANY(INV_DRIVER_FORMAT_NUMBER);
      NEED(stack_at(&f->text_at, c->a) && c->b == third_word && !c->c);
    }
  }
  else
    RUN(called(s, INV_DRIVER_STACK_POP, third_word, 0));
  return snapped(s, f, node);
}

static int crunched(CrState *s, unsigned int node, unsigned int rule, unsigned int flags, int *jump_pair, unsigned int jump_pointer, int context_opcode,
                    unsigned int *slot, int *value)
{
  const InvDriverCall *c;
  const InvNode *v;
  CrFrame f;
  unsigned int got, restore = 0;
  int status, track, opcode, ignored;
  InvNode *n;
  memset(&f, 0, sizeof(f));
  *value = 0;
  if ( opt_37_crunch )
    return -1;   /* (the debug dump) */
  if ( opt_78_crunch )
  {
    RUN(called(s, INV_DRIVER_GET_STATE, 0, &got));
    if ( !got )
    {
      RUN(called(s, INV_DRIVER_READS_VOLATILE, node, &got));
      if ( got )
      {
        restore = 1;
        TAKE(INV_DRIVER_SET_RULE_MODE, 1);
      }
    }
  }
  track = context_opcode != 59 || !slot || *slot != node;
  if ( track )
    RUN(find_reused(s, node, flags & 0x10, 0, context_opcode, slot ? *slot == node : 0, 0));
  RUN(snapped(s, &f, node));
  for ( ;; )
  {
    for ( ;; )
    {
      int children = 0, use_rhs = 0;
      unsigned int own, first;
      int register_id;
      if ( ++s->counter >= 0x32 )
      {
        TAKE(INV_DRIVER_FOLD_STEP, 0x48e538);   /* (poll_break) */
      }
      opcode = (signed char)f.snap.opcode_0a;
      if ( (class_flags_crunch[opcode] & 0x10) || opcode == 19 )
        break;
      if ( opcode == 72 )
      {
        const InvNode *l, *r;
        KNOWN(l, f.snap.left_1c);
        KNOWN(r, f.snap.right_20);
        if ( l->opcode_0a == 16 && r->opcode_0a != 16 )
        {
          KNOWN(n, node);
          n->left_1c = f.snap.right_20, n->right_20 = f.snap.left_1c;
          RUN(snapped(s, &f, node));
        }
      }
      if ( (flags & 1) && opcode == 83 )
        RUN(narrowed_and(s, &f, node, &opcode));
      if ( (flags & 1) && (class_flags_crunch[opcode] & 8) )
        RUN(narrowed_comparison(s, &f, node));
      if ( (class_flags_crunch[opcode] & 0x10) || opcode == 19 )
        break;
      if ( (flags & 1) && !(flags & 8) )
      {
        if ( opcode == 83 && parent_rules_66_crunch )
        {
          KNOWN(n, node);
          opcode = 66, n->opcode_0a = 66;
          RUN(snapped(s, &f, node));
        }
        else if ( opcode == 72 )
        {
          unsigned int view = f.snap.right_20;
          KNOWN(v, view);
          if ( v->opcode_0a == 16 )
          {
            RUN(conversion_of(s, &f, view));
            RUN(copied48(s, &f, view, v->left_1c));
            RUN(typed(s, view, f.conversion_at, f.conversion));
            KNOWN(n, node);
            opcode = 87, n->opcode_0a = 87;
            RUN(typed(s, node, (unsigned int)int_type_header_crunch, int_type_header_crunch));
            RUN(snapped(s, &f, node));
          }
        }
      }
      RUN(classes(s, &f, opcode, &own, &first, &register_id));
      if ( normalized_opcodes_crunch[opcode] )
      {
        RUN(conversion_needed(s, &f, opcode, own, first, 0, &got));
        if ( got )
        {
          RUN(called(s, INV_DRIVER_CRUNCH_OPERANDS, node, 0));
          use_rhs = 1, children = 1;
          RUN(register_loaded(s, &f, node, node, 0xffffffffu));
          opcode = 51;
        }
      }
      if ( rule && ((const CrRule *)rule)->node_opcode == 10 )
      {
        RUN(address_register(s, ((const CrRule *)rule)->aux, &got));
        if ( got )
        {
          RUN(called(s, INV_DRIVER_SIMPLE_OPERAND, node, &got));
          if ( got )
          {
            TAKE(INV_DRIVER_TMPREG, rule);
            NEED(!c->b && c->c == ((const CrRule *)rule)->node_opcode && c->d == ((const CrRule *)rule)->aux);
            {
              unsigned int copy, load;
              RUN(copy_made(s, &f, node, &copy));
              TAKE(INV_DRIVER_MAKE_REGISTER_LOAD, copy);
              NEED(c->b == ((const CrRule *)rule)->aux);
              load = c->value;
              RUN(copied48(s, &f, node, load));
            }
            RUN(crunched(s, node, rule, flags, 0, 0, context_opcode, slot, &ignored));
            RUN(snapped(s, &f, node));
            break;
          }
        }
      }
      if ( normalized_opcodes_crunch[opcode] || (opcode == 64 && (f.snap.third_24 & 2)) )
      {
        int stop;
        RUN(normalized(s, &f, node, rule, flags, context_opcode, slot, track, &opcode, &children, &stop));
        if ( stop )
          break;
      }
      if ( split_compound_crunch && opcode != 51 && (class_flags_crunch[opcode] & 4) )
      {
        int other = opcode_of(s, f.snap.right_20);
        if ( other == -1000 )
          return -1;
        if ( (class_flags_crunch[other] & 0x10) && opcode_of(s, f.snap.left_1c) == 19 && track )
        {
          RUN(find_reused(s, f.snap.left_1c, flags & 0x10, 2, (signed char)f.snap.opcode_0a, 1, &got));
          if ( got != 0xffffffffu )
          {
            unsigned int copy;
            const InvNode *m;
            RUN(copy_made(s, &f, f.snap_at, &copy));
            f.snap.right_20 = copy, f.snap.opcode_0a = 51, f.snap.flags_08 = 0;
            TAKE(INV_DRIVER_CLONE, f.snap.left_1c);
            NEED(!c->b);
            f.snap.left_1c = c->value;
            TAKE(INV_DRIVER_COPY48, node);
            NEED(c->b == f.snap_at);
            KNOWN(n, node);
            *n = f.snap;
            opcode = 51;
            if ( track )
            {
              KNOWN(m, copy);
              RUN(find_reused(s, m->left_1c, flags & 0x10, 0, (signed char)m->opcode_0a, 1, 0));
            }
          }
        }
      }
      if ( opcode == 51 && !use_rhs )
      {
        unsigned int view = f.snap.right_20;
        int other = opcode_of(s, view);
        if ( other == -1000 )
          return -1;
        if ( other == 16 || other == 17 )
        {
          int fits = opcode_of(s, f.snap.left_1c) == 10;
          if ( !fits )
          {
            unsigned int view_class;
            RUN(called(s, INV_DRIVER_TYPE_CLASS, view, &view_class));
            TAKE(INV_DRIVER_UNARY_FLOAT, (unsigned int)other);
            NEED(c->b == view_class);
            fits = c->value != 0;
          }
          if ( fits && normalized_opcodes_crunch[other] )
          {
            InvNode *w;
            KNOWN(w, view);
            w->opcode_0a = 51, w->right_20 = w->left_1c;
            RUN(typed(s, view, f.snap_at, (const unsigned int *)&f.snap));
            KNOWN(w, view);
            w->left_1c = f.snap.left_1c;
            KNOWN(n, node);
            n->opcode_0a = (unsigned char)normalized_opcodes_crunch[other], opcode = (signed char)n->opcode_0a, n->left_1c = view;
            RUN(snapped(s, &f, node));
          }
        }
      }
      if ( opcode == 51 && !use_rhs )
      {
        unsigned int second = f.snap.right_20;
        int right_opcode = opcode_of(s, f.snap.right_20);
        if ( right_opcode == -1000 )
          return -1;
        if ( normalized_opcodes_crunch[right_opcode] )
        {
          unsigned int saved_bit_field, conversion;
          RUN(called(s, INV_DRIVER_IS_BIT_FIELD, f.snap_at, &saved_bit_field));
          RUN(snapped(s, &f, second));
          opcode = (signed char)f.snap.opcode_0a;
          RUN(classes(s, &f, opcode, &own, &first, &register_id));
          RUN(conversion_needed(s, &f, opcode, own, first, saved_bit_field != 0, &conversion));
          if ( conversion )
          {
            got = conversion == 1;
            if ( !got )
              RUN(called(s, INV_DRIVER_OPERAND_REUSABLE, node, &got));
            if ( got )
            {
              RUN(called(s, INV_DRIVER_CRUNCH_OPERANDS, second, 0));
              if ( track )
              {
                KNOWN(v, node);
                RUN(find_reused(s, v->left_1c, 1, 0, (signed char)v->opcode_0a, 1, 0));
              }
              use_rhs = 1, children = 1;
            }
          }
          RUN(snapped(s, &f, node));
          opcode = (signed char)f.snap.opcode_0a;
        }
      }
      if ( opcode == 51 && !use_rhs )
      {
        const InvNode *l;
        KNOWN(l, f.snap.left_1c);
        if ( l->opcode_0a == 10 )
        {
          int other = opcode_of(s, f.snap.right_20), replacement;
          unsigned int left_register = l->left_1c;
          if ( other == -1000 )
            return -1;
          if ( left_register != 0xffffffffu && ((class_flags_crunch[other] & 0x40) || other == 25) && (replacement = normalized_opcodes_crunch[other]) )
          {
            if ( left_register >= 24 )
              return -1;
            got = (register_classes_crunch[replacement] & register_type_masks_crunch[left_register]) != 0;
            if ( got )
              RUN(called(s, INV_DRIVER_OPERAND_REUSABLE, node, &got));
            if ( got )
            {
              RUN(address_register(s, (int)left_register, &got));
              if ( got )
              {
                RUN(called(s, INV_DRIVER_SIMPLE_OPERAND, f.snap.right_20, &got));
                got = !got;
              }
              else
                got = 1;
            }
            if ( got )
            {
              const InvNode *w;
              unsigned int second_operand, third_operand = 0, first_class, right_class = 0, own_class, operand_node, fits = 0;
              KNOWN(w, f.snap.right_20);
              second_operand = w->left_1c;
              RUN(called(s, INV_DRIVER_TYPE_CLASS, second_operand, &first_class));
              if ( other != 25 )
              {
                KNOWN(w, f.snap.right_20);
                third_operand = w->right_20;
                RUN(called(s, INV_DRIVER_TYPE_CLASS, third_operand, &right_class));
              }
              operand_node = f.snap.left_1c;
              RUN(conversion_of(s, &f, f.snap.left_1c));
              RUN(called(s, INV_DRIVER_TYPE_CLASS, f.conversion_at, &own_class));
              if ( other == 25 )
              {
                TAKE(INV_DRIVER_REG_CONVERSION, first_class);
                NEED(c->b == own_class);
                if ( !c->value )
                {
                  RUN(called(s, INV_DRIVER_TYPE_CLASS, f.snap_at, &got));
                  if ( got == own_class )
                  {
                    RUN(called(s, INV_DRIVER_TYPE_CLASS, f.snap.right_20, &got));
                    if ( got == own_class )
                    {
                      TAKE(INV_DRIVER_RULE_SUPPORTS, left_register);
                      NEED(c->b == (unsigned int)(int)(signed char)first_class);
                      fits = c->value != 0;
                    }
                  }
                }
              }
              else if ( right_class == first_class )
              {
                int same = own_class == first_class;
                if ( !same )
                {
                  f.conversion[0] ^= 0x20;
                  RUN(called(s, INV_DRIVER_TYPE_CLASS, f.conversion_at, &got));
                  same = got == first_class;
                }
                if ( same )
                {
                  TAKE(INV_DRIVER_BINARY_FLOAT, (unsigned int)other);
                  NEED(c->b == first_class && c->c == right_class);
                  fits = !c->value;
                }
              }
              if ( fits )
              {
                RUN(conversion_of(s, &f, second_operand));
                RUN(typed(s, operand_node, f.conversion_at, f.conversion));
                TAKE(INV_DRIVER_MAKE_NODE, 0x33);
                NEED(c->b == operand_node && c->c == second_operand && c->d == f.conversion_at);
                operand_node = c->value;
                KNOWN(n, node);
                opcode = replacement, n->opcode_0a = (unsigned char)replacement, n->left_1c = operand_node;
                if ( other != 25 )
                  n->right_20 = third_operand;
                RUN(snapped(s, &f, node));
              }
            }
          }
        }
      }
      if ( parent_rules_crunch[opcode] && opcode != 31 && opcode != 59 )
      {
        status = dispatched(s, &f, node, rule, flags, track, &opcode, children, use_rhs);
        if ( status < 0 || status == 0 )
          return status;
        break;
      }
      if ( class_flags_crunch[opcode] & 8 )
      {
        unsigned int view, condition_class, carrier, records;
        int auxiliary;
        KNOWN(n, node);
        n->opcode_0a = 64, n->third_24 = (unsigned int)opcode << 8;
        if ( opcode == 86 || opcode == 87 )
          n->third_24 |= 1;
        view = n->right_20;
        RUN(called(s, INV_DRIVER_TYPE_CLASS, view, &condition_class));
        KNOWN(v, view);
        if ( v->opcode_0a == 8 && !(v->flags_08 & 8) )
          RUN(called(s, INV_DRIVER_IS_INTEGER, view, 0));
        TAKE(INV_DRIVER_LOWER_SELECTOR, (unsigned int)opcode);
        NEED(c->b == (unsigned int)(int)(signed char)condition_class && stack_at(&f.aux_at, c->c));
        carrier = c->value, auxiliary = (int)c->out;
        if ( auxiliary )
        {
          KNOWN(n, node);
          n->third_24 |= 2;
        }
        TAKE_ANY(INV_DRIVER_CONDITION_PREP_RULES);
        if ( (records = c->value) )
        {
          RUN(called(s, INV_DRIVER_ANY_RULE_FREE, records, &got));
          if ( !got )
            return -1;   /* (spill_temporary_register: a trap stub) */
        }
        else
          TAKE_ANY(INV_DRIVER_SPILL_ALL);
        RUN(crunched(s, node, 0, 1, 0, 0, context_opcode, slot, &ignored));
        KNOWN(n, node);
        if ( !n->left_1c )
          n->left_1c = carrier;
        RUN(snapped(s, &f, node));
        continue;
      }
      if ( opcode == 18 )
      {
        int work[2], *work_pointer = 0;
        unsigned int code;
        if ( !(flags & 1) )
        {
          unsigned int records;
          TAKE_ANY(INV_DRIVER_ALTERNATE_RULES);
          if ( (records = c->value) )
          {
            RUN(called(s, INV_DRIVER_ANY_RULE_FREE, records, &got));
            if ( !got )
              return -1;   /* (spill_temporary_register: a trap stub) */
          }
          else
            TAKE_ANY(INV_DRIVER_SPILL_ALL);
        }
        if ( jump_pair )
        {
          if ( f.snap.third_24 & 1 )
            work[0] = jump_pair[1], work[1] = jump_pair[0];
          else
            work[0] = jump_pair[0], work[1] = jump_pair[1];
          work_pointer = work;
        }
        TAKE(INV_DRIVER_TEST_CONDITION, f.snap.left_1c);
        if ( work_pointer )
        {
          NEED(c->b && stack_at(&f.work_at, c->b) && c->c == (unsigned int)work[0] && c->d == (unsigned int)work[1]);
          work[1] = (int)c->out;
        }
        else
          NEED(!c->b);
        code = c->value;
        if ( f.snap.third_24 & 1 )
        {
          if ( code >= 64 )
            return -1;
          code = (unsigned int)condition_code_map_crunch[code];
        }
        if ( work_pointer )
        {
          if ( f.snap.third_24 & 1 )
            jump_pair[1] = work[0], jump_pair[0] = work[1];
          else
            jump_pair[1] = work[1], jump_pair[0] = work[0];
        }
        KNOWN(n, node);
        n->opcode_0a = 5, n->left_1c = code;
        RUN(snapped(s, &f, node));
      }
      else if ( opcode == 20 )
      {
        unsigned int operand = f.snap.left_1c;
        RUN(crunched(s, operand, 0, 16, 0, 0, 20, 0, &ignored));
        KNOWN(v, operand);
        if ( v->opcode_0a != 19 )
        {
          TAKE(INV_DRIVER_MATERIALIZE, operand);
          NEED(!c->b);
        }
        KNOWN(v, operand);
        RUN(copied48(s, &f, node, v->left_1c));
        RUN(typed(s, node, f.snap_at, (const unsigned int *)&f.snap));
        RUN(snapped(s, &f, node));
      }
      else if ( class_flags_crunch[opcode] & 2 )
        RUN(call_lowered(s, &f, node, &opcode, context_opcode, slot));
      else if ( opcode == 49 || opcode == 50 )
      {
        unsigned int operand = f.snap.left_1c, tail;
        RUN(crunched(s, operand, 0, 0, 0, 0, context_opcode, slot, &ignored));
        RUN(called(s, INV_DRIVER_RELEASE_TREE, operand, 0));
        if ( opcode != 50 )
          RUN(conversion_of(s, &f, node));
        KNOWN(v, node);
        tail = v->right_20;
        RUN(copied48(s, &f, node, tail));
        if ( opcode != 50 )
          RUN(typed(s, node, f.conversion_at, f.conversion));
        RUN(snapped(s, &f, node));
      }
      else if ( opcode == 96 || opcode == 97 )
      {
        if ( opt_58_crunch )
        {
          RUN(called(s, INV_DRIVER_IS_INTEGER, node, &got));
          if ( got )
            RUN(called(s, INV_DRIVER_PRAGMA_WARNING, (unsigned int)eqmark_text_crunch, 0));
        }
        goto lower_conditional;
      }
      else
        return -1;   /* (crunch: %d, the table failure) */
    }
    opcode = (signed char)f.snap.opcode_0a;
    if ( (flags & 1) && opcode != 5 )
    {
      if ( f.snap.opcode_0a != 8 || (f.snap.flags_08 & 8) )
      {
        unsigned int copy;
        KNOWN(n, node);
        n->opcode_0a = 34;
        RUN(copy_made(s, &f, f.snap_at, &copy));
        KNOWN(n, node);
        n->left_1c = copy;
        RUN(typed(s, node, (unsigned int)int_type_header_crunch, int_type_header_crunch));
        RUN(crunched(s, node, 0, 1, 0, 0, context_opcode, slot, &ignored));
        RUN(snapped(s, &f, node));
      }
      else
      {
        TAKE(INV_DRIVER_CONSTANT_CONDITION, node);
        KNOWN(n, node);
        n->opcode_0a = 5, n->left_1c = (unsigned char)c->out ? (unsigned int)branch_always_crunch : (unsigned int)condition_never_crunch;
        RUN(typed(s, node, (unsigned int)int_type_header_crunch, int_type_header_crunch));
        RUN(snapped(s, &f, node));
      }
      goto restored;
    }
    if ( (flags & 1) || opcode != 5 )
      break;
    {
      unsigned int rules, operand;
      RUN(called(s, INV_DRIVER_CONDITION_RULES, f.snap.left_1c, &rules));
      RUN(register_loaded(s, &f, node, f.snap_at, 0xffffffffu));
      operand = f.snap.left_1c;
      TAKE(INV_DRIVER_MATCH_RULES, rules);
      NEED(c->b == operand && c->d == 0xffffffffu && !c->e);
      TAKE_ANY(INV_DRIVER_MATCH_PUBLISHED);
      s->pending_node = c->b, s->pending_rule = c->c, s->operand_text = c->e;
      if ( s->pending_node && ((const CrRule *)s->pending_rule)->node_opcode == 10 )
      {
        unsigned int result_rule = s->pending_rule;
        TAKE(INV_DRIVER_LOAD, s->pending_rule);
        NEED(c->b == s->pending_node && c->c == 64);
        TAKE(INV_DRIVER_MATCH_RULES, rules);
        NEED(c->b == operand && !c->c && c->d == 0xffffffffu && !c->e);
        if ( !c->value )
          return -1;   /* (crunch: an internal error) */
        TAKE_ANY(INV_DRIVER_MATCH_PUBLISHED);
        s->operand_text = c->e;
        if ( ((const CrRule *)result_rule)->aux >= 24 )
          return -1;
        RUN(called(s, INV_DRIVER_INVALIDATE_MASK, register_masks_crunch[((const CrRule *)result_rule)->aux], 0));
        TAKE(INV_DRIVER_RPUTS, s->operand_text);
        NEED(c->b == (unsigned int)asm_output_crunch);
        RUN(copied48(s, &f, node, operand));
        RUN(snapped(s, &f, node));
        goto restored;
      }
      {
        unsigned int copy, zero, one, typed_zero, typed_one, ternary;
        RUN(copy_made(s, &f, f.snap.right_20, &copy));
        opcode = 96;
        TAKE(INV_DRIVER_INT_CONSTANT, 0);
        zero = c->value;
        TAKE(INV_DRIVER_CONVERT, zero);
        NEED(c->b == f.snap_at);
        typed_zero = c->value;
        TAKE(INV_DRIVER_INT_CONSTANT, 1);
        one = c->value;
        TAKE(INV_DRIVER_CONVERT, one);
        NEED(c->b == f.snap_at);
        typed_one = c->value;
        TAKE(INV_DRIVER_MAKE_TERNARY, 96);
        NEED(c->b == copy && c->c == typed_one && c->d == typed_zero && c->e == f.snap_at);
        ternary = c->value;
        RUN(copied48(s, &f, node, ternary));
        RUN(snapped(s, &f, node));
      }
    }
lower_conditional:
    RUN(conditional_lowered(s, &f, node, flags, jump_pair, jump_pointer, opcode));
  }
  if ( f.snap.opcode_0a == 8 && !(f.snap.flags_08 & 8) && literal_fold_mode_crunch
       && (literal_fold_mode_crunch == 1 || (context_opcode != 4 && context_opcode != 51)) )
  {
    RUN(called(s, INV_DRIVER_IS_FLOATING, f.snap_at, &got));
    if ( got )
    {
      unsigned int carrier, symbol;
      f.snap.type.kind_qualifiers |= 0x40;
      TAKE(INV_DRIVER_FLOAT_LABEL, f.snap_at);
      NEED(c->b == f.snap_at + 0x1c);
      carrier = c->value, f.snap.left_1c = c->c, f.snap.right_20 = c->out;
      TAKE(INV_DRIVER_SYMBOL_VALUE, carrier);
      NEED(c->b == f.snap_at && !c->c);
      symbol = c->value;
      RUN(copied48(s, &f, node, symbol));
      RUN(snapped(s, &f, node));
    }
  }
restored:
  if ( opt_78_crunch && restore )
  {
    TAKE(INV_DRIVER_SET_RULE_MODE, 0);
    *value = (int)c->value;
  }
  return 1;
}

int inv_crunch_member(const void *node, const void *rule, int flags, const void *jump_pair, const int *jump_before, const int *jump_after, int context_opcode,
                      const int *context_slot, int value, const InvCrunchState *before, const InvCrunchState *after, const InvNodeAt *journal,
                      int journal_count, const InvDriverCall *calls, int count, void *work, unsigned int work_size)
{
  CrState s;
  int status, got = 0, jump[2] = {0, 0};
  unsigned int slot = 0;
  memset(&s, 0, sizeof(s));
  s.journal = journal, s.journal_count = journal_count, s.pool = work, s.pool_max = (int)(work_size / sizeof(CrNode)), s.calls = calls, s.count = count;
  s.taken = before->registers_taken, s.stack_adjustment = before->stack_adjustment, s.last_statement_symbol = before->last_statement_symbol;
  s.counter = 0xffffffffu;
  if ( jump_before )
    jump[0] = jump_before[0], jump[1] = jump_before[1];
  if ( context_slot )
    slot = (unsigned int)*context_slot;
  status = !applied(&s) ? -1 : s.counter == 0xffffffffu ? -1
           : crunched(&s, (unsigned int)node, (unsigned int)rule, (unsigned int)flags, jump_before ? jump : 0, (unsigned int)jump_pair, context_opcode,
                      context_slot ? &slot : 0, &got);
  if ( status == 1 )
  {
    status = s.k == count && got == value && after->registers_taken == before->registers_taken && after->stack_adjustment == before->stack_adjustment
             && memcmp(node, node_of(&s, (unsigned int)node), sizeof(InvNode)) == 0;
    if ( jump_before )
      status = status && jump[0] == jump_after[0] && jump[1] == jump_after[1];
    if ( s.symbol_marked )
      status = status && (((const unsigned int *)s.last_statement_symbol)[2] & 0x10);
  }
  tdestroy(s.root, kept);
  return status;
}

/* ---------------------------------------------------------------------------------------------------------------
   The generating inverse of crunch (phase 12.2 task 7): the lines one crunch call wrote and the node as its caller sees
   it after (a subtree of `after`: the parent inst's operand as printed, or nothing for a statement's root) -> the
   trees before (inv_crunch_generate), the code's main path:
     no lines: the node needed none (a leaf, an operand the parent's rule takes as it is), or find_reused_register
       (00484db6) replaced it by the register holding its value (the reuse list, inv_gen_reuse): that value;
     else the node's last inst call (link 3) printed the last lines, on rules_by_opcode[op] (DAT_004bd260; the ops
       whose templates' last line can be the last line's instruction), its after form (inst's rewrite) the caller's
       view; the lines before it its operands' crunches (crunch's dispatch: the left operand then the right one, an
       assignment's right then its left; inst's normalization, flag 0x100, crunches the operand the same way), each
       with its own after form (the inst tree's operand).
   The emissions' boundaries are not in the lines (rputs writes one call's text after another's, nothing between):
   the inst call's first line and the operands' boundary are each one of the lines, each part checked by its link
   (generating inverses only, no forward run); the parts' results are kept per (lines, after form) (tsearch), so each
   part is generated once: O(lines^2 x ops x rules) per statement, the parts' sets O(lines^2) memory.  Not yet: the
   calls (31, 59: the result rule, the stack pop), conditions (64 through condition_code), conditional values (96,
   97), comma, address-of (20), the normalized conversions' register loads. */
void *tsearch(const void *key, void **root, int (*compare)(const void *, const void *));
void *tfind(const void *key, void *const *root, int (*compare)(const void *, const void *));
void tdestroy(void *root, void (*free_node)(void *));
typedef struct
{
  char (*lines)[INV_LINE];
  int count;
  unsigned int hash;
  int mode, branch;   /* (the rule mode the part starts in; whether it may switch) */
  int destination;    /* (the part an assignment's destination: no reused value, assignment_destination) */
  unsigned int busy;  /* (the busy registers it starts with: the matcher's pending choice reads them) */
  InvGenState state;      /* (its blocked registers, known flag and wanted register: the pending choice reads them,
                             inv_backend_match_operand_rule_list_pending_register; inv_gen_state_order) */
  int n, total;
  char *trees;        /* (inv_gen_pack's: the trees up to their counts) */
  InvGenTree after;   /* (the after subtree alone, compared exactly; last: a memo keeps it up to its count) */
} CrunchMemo;
static void *crunch_memo;
static void *crunch_none;   /* (CrunchNone entries, below: crunch_lines' empty inst triples) */
static int compare_memo(const void *a, const void *b)
{
  const CrunchMemo *x = a, *y = b;
  int order;
  if ( x->lines != y->lines )
    return x->lines < y->lines ? -1 : 1;
  if ( x->count != y->count )
    return x->count < y->count ? -1 : 1;
  if ( x->hash != y->hash )
    return x->hash < y->hash ? -1 : 1;
  if ( x->mode != y->mode || x->branch != y->branch )
    return x->mode != y->mode ? x->mode - y->mode : x->branch - y->branch;
  if ( x->destination != y->destination )
    return x->destination - y->destination;
  if ( x->busy != y->busy )
    return x->busy < y->busy ? -1 : 1;
  if ( (order = inv_gen_state_order(&x->state, &y->state)) )
    return order;
  return inv_gen_order(&x->after, x->after.root, &y->after, y->after.root);   /* (the after subtrees as their texts:
                                                                                  shape, values, classes) */
}
static void free_memo(void *p)
{
  free(((CrunchMemo *)p)->trees), free(p);
}
void inv_crunch_generate_reset(void)
{
  tdestroy(crunch_memo, free_memo), crunch_memo = 0;
  tdestroy(crunch_none, free), crunch_none = 0;
}

/* each opcode's rules' printed ends: the instruction of each template's last line ('$' first: any), ".STK" after $J */
static char op_ends[98][24][12];
static int op_nends[98], op_any_end[98], ends_built, op_end_prefix[98][24], op_empty[98];
/* an instruction's mnemonic: 1 when a directive follows it (a template's mnemonic its directive completes: a prefix) */
static int line_mnemonic(const char *line, char *out)
{
  int n = 0;
  while ( *line == '\t' || *line == ' ' )
    ++line;
  while ( n < 11 && ((*line >= 'A' && *line <= 'Z') || *line == '.' || (*line >= '0' && *line <= '9')) )
    out[n++] = *line++;
  out[n] = 0;
  return *line == '$';
}
static void build_ends(void)
{
  int op, k, e;
  for ( op = 0; op < 98; ++op )
  {
    InvRule **list = (InvRule **)parent_rules_crunch[op];
    for ( k = 0; list && list[k]; ++k )
    {
      const char *t = list[k]->template_10, *last;
      char m[12];
      if ( !t )
        continue;
      op_empty[op] |= !*t;   /* (a rule printing no line) */
      int prefix;
      last = strrchr(t, '\n') ? strrchr(t, '\n') + 1 : t;
      prefix = line_mnemonic(last, m);
      if ( !m[0] )
        op_any_end[op] = 1;
      if ( strstr(t, "$J") && op_nends[op] < 24 )
        strcpy(op_ends[op][op_nends[op]++], ".STK");
      for ( e = 0; e < op_nends[op] && (strcmp(op_ends[op][e], m) || op_end_prefix[op][e] != prefix); ++e )
        ;
      if ( m[0] && e == op_nends[op] && op_nends[op] < 24 )
        op_end_prefix[op][op_nends[op]] = prefix, strcpy(op_ends[op][op_nends[op]++], m);
    }
  }
  ends_built = 1;
}
static int op_can_end(int op, const char *m)
{
  int e;
  if ( op_any_end[op] )
    return 1;
  for ( e = 0; e < op_nends[op]; ++e )
    if ( op_end_prefix[op][e] ? !strncmp(op_ends[op][e], m, strlen(op_ends[op][e])) : !strcmp(op_ends[op][e], m) )
      return 1;
  return 0;
}

static int crunch_part(char (*lines)[INV_LINE], int count, const InvGenTree *after, int at, const InvGenState *state, InvGenSet *out, int depth,
                       int branch);

/* the node of `y` with its operands' before trees (into out): -1 full.  An operand's value is of a class its rule's
   list took in y (a pass-through list's mask: LSR's left an unsigned register, ASR's a signed one, 004a93c8 / 004a93c0),
   its before tree's root narrowed to them where they meet.  O(the operands' nodes) */
static int with_operands(const InvGenTree *y, const InvGenTree *left, const InvGenTree *right, InvGenTree *out)
{
  InvGenNode n = y->node[y->root];
  out->count = 0, out->after = -1;
  if ( left && (n.left = inv_gen_graft(out, left, left->root)) < 0 )
    return -1;
  if ( right && (n.right = inv_gen_graft(out, right, right->root)) < 0 )
    return -1;
  if ( left && y->node[y->root].left >= 0 && (out->node[n.left].classes & y->node[y->node[y->root].left].classes) && !inv_rules_off("crunch_operand_class") )
    out->node[n.left].classes &= y->node[y->node[y->root].left].classes;
  if ( right && y->node[y->root].right >= 0 && (out->node[n.right].classes & y->node[y->node[y->root].right].classes) && !inv_rules_off("crunch_operand_class") )
    out->node[n.right].classes &= y->node[y->node[y->root].right].classes;
  return out->root = inv_gen_add(out, &n);
}

/* the normalized opcodes undone: crunch rewrites a node of opcode o (backend_normalized_opcodes DAT_004bdb10[o] not 0;
   64 with +0x24 bit 1 -> 65) to that opcode with its left operand a register load (ccm_make_register_load 00421496:
   ASSIGN(REG -1, left), crunched to a register) unless the left one is a temporary register already; so a tree of a
   normalized opcode whose left operand is an assignment to a register also comes from each o mapping to it, the
   assignment's value its left operand */
/* a temporary register (ccm_is_temporary_register_node 0042157d: REG -1, or a register outside registers_taken, the
   state's blocked ones): crunch's normalization uses it as it is; another register (a variable's, A7) it loads first */
static int temporary_register(const InvGenNode *n, const InvGenState *state)
{
  return n->opcode == 10 && (n->value == -1 || (n->value >= 0 && n->value < 16 && !(state->blocked & 1u << n->value)));
}
/* an opcode some normalization gives (backend_normalized_opcodes DAT_004bdb10's values, 65 from 64) */
static int normalization_target(int opcode)
{
  static unsigned char target[98], built;
  int o;
  if ( !built )
  {
    for ( o = 0; o < 98; ++o )
      if ( normalized_opcodes_crunch[o] > 0 && normalized_opcodes_crunch[o] < 98 )
        target[(int)normalized_opcodes_crunch[o]] = 1;
    target[65] = 1, built = 1;
  }
  return opcode >= 0 && opcode < 98 && target[opcode];
}
/* the set's trees from `from` on with crunch's normalized opcodes taken back (kept in place; the trees no entry are
   dropped before the ones taken back are added, so a full set keeps room for them).  O(set x nodes) */
static void unnormalized(InvGenSet *set, int from, const InvGenState *state)
{
  int k, o, n = set->count, kept, room = !inv_rules_off("crunch_unnormalized_room");
  char drop[INV_GEN_TREES];
  InvGenSet *sources = malloc(sizeof(InvGenSet));
  if ( !sources )
    return;
  memset(drop, 0, sizeof(drop));
  for ( k = from, kept = from; k < n; ++k )
  {
    const InvGenTree *t = &set->tree[k];
    const InvGenNode *root = &t->node[t->root], *left = root->left >= 0 ? &t->node[root->left] : 0;
    inv_gen_copy(&sources->tree[k - from], t);
    /* the node itself at crunch's entry, an opcode normalizations give: its left operand an lvalue (a read, a register)
       or a register load crunch made (ASSIGN(REG, x)); a value computed elsewhere is no entry node of that opcode */
    if ( left && normalization_target(root->opcode)
         && (left->opcode == 51 || (left->opcode == 10 && temporary_register(left, state))
             || (left->opcode != 19 && left->opcode != 10 && left->opcode != -1) || !(left->classes & root->classes)) )
      drop[k] = 1;   /* (a crunch entry of a normalized opcode: make_assignment 0040f033's x = x op y over an lvalue x of
                        its type; crunch's own normalization (00421eaf at 425, 521) goes on in the same call, its
                        temporary or load left never an entry: unnormalized gives that call's node) */
    else if ( room )
      kept != k ? inv_gen_changed(set, kept), inv_gen_copy(&set->tree[kept], t) : (void)0, ++kept;
  }
  if ( room )
    set->total -= n - kept, set->count = kept;   /* (the trees no entry dropped first: a full set keeps room for the
                                                    taken-back ones, switch crunch_unnormalized_room) */
  for ( k = 0; k < n - from; ++k )
  {
    const InvGenTree *t = &sources->tree[k];
    const InvGenNode *root = &t->node[t->root], *left = root->left >= 0 ? &t->node[root->left] : 0;
    if ( left && left->opcode == 10 && !temporary_register(left, state) )
      continue;   /* (no normalization left a non-temporary register as it is: crunch loaded it, a line more) */
    if ( left && left->opcode != 51 && root->right >= 0 && (t->node[root->right].opcode == 8 || t->node[root->right].opcode == 12) )
    {
      /* a constant or symbol left operand (crunch: its right one crunched first, children_prepared; then that
         temporary the left one, the constant the right: opcodes 72 83 84 85): the original o(constant, value) */
      for ( o = 0; o < 98; ++o )
        if ( normalized_opcodes_crunch[o] == root->opcode && (o == 72 || o == 83 || o == 84 || o == 85) )
        {
          InvGenTree x;
          InvGenNode n2 = *root;
          int l, r;
          x.count = 0, x.after = -1;
          n2.opcode = o;
          if ( (l = inv_gen_graft(&x, t, root->left)) < 0 || (r = inv_gen_graft(&x, t, root->right)) < 0 )
            continue;
          n2.left = r, n2.right = l;
          if ( (x.root = inv_gen_add(&x, &n2)) >= 0 )
            inv_gen_put(set, &x);
        }
    }
    if ( left && left->opcode != 51 && (left->opcode == 8 || left->opcode == 16) && root->right >= 0
         && t->node[root->right].opcode != 8 && t->node[root->right].opcode != 12 && !temporary_register(&t->node[root->right], state)
         && !inv_rules_off("crunch_right_temporary_destination") )
    {
      /* crunch 00421eaf at 509-514: an operation of 72, 83, 84, 85 whose left operand is no temporary register and whose
         right one is (a value no line loaded: find_reused_register's register holding a constant or a negation, as the
         swap test 474-489 saw it, so not swapped there) computes in the right one, its right operand the left one:
         o(x, v) from the node with v (the reused value) left and x right; a bare register there is a value the lines
         computed, no source operand.  `F_IC + 1` after a
         MOVEQ #1,D1 is ADD.L %+4(A7),D1 (the recorded example's ADD.L D7,D1).  Traced: the original compiler trace
         analysis/phase12/traces/reused-right-v1.txt */
      for ( o = 0; o < 98; ++o )
        if ( normalized_opcodes_crunch[o] == root->opcode && (o == 72 || o == 83 || o == 84 || o == 85) )
        {
          InvGenTree x;
          InvGenNode n2 = *root;
          int l, r;
          x.count = 0, x.after = -1;
          n2.opcode = o;
          if ( (l = inv_gen_graft(&x, t, root->left)) < 0 || (r = inv_gen_graft(&x, t, root->right)) < 0 )
            continue;
          n2.left = r, n2.right = l;
          if ( (x.root = inv_gen_add(&x, &n2)) >= 0 )
            inv_gen_put(set, &x);
        }
    }
    if ( !left )
      continue;
    for ( o = 0; o < 98; ++o )
      if ( normalized_opcodes_crunch[o] == root->opcode || (o == 64 && root->opcode == 65) )
      {
        /* (the loaded value: the register load's (an assignment to a register) value, or the left operand itself when
           its load printed nothing: inst replaces ASSIGN(REG -1, REG) by the register, no lines) */
        int loaded = left->opcode == 51 && left->left >= 0 && t->node[left->left].opcode == 10 && left->right >= 0 ? left->right : root->left;
        int swap, value_op = t->node[loaded].opcode, right_op = root->right >= 0 ? t->node[root->right].opcode : -1;
        int commutative = o == 72 || o == 74 || o == 83 || o == 84 || o == 85;
        /* (the destination form, the load into a register no temporary is: crunch's third `opcode == 51` branch at
           635 made o'(ASSIGN(REG r, a), b) of ASSIGN(REG r, o(a, b)), o' a normalized opcode, no entry of the swap test
           at 474-489: the operands in their order, `X * i` into a variable's D6 MOVEQ #0,D6 / MOVE.B X,D6 / MULU.L
           D7,D6, `i * X` MOVE.L D7,D6 first; traced: the original compiler trace
           analysis/phase12/traces/destination-order-v1.txt) */
        int destination = loaded != root->left && left->left >= 0 && !temporary_register(&t->node[left->left], state)
                          && !inv_rules_off("crunch_destination_unswapped");
        /* the loaded value is the original left operand; or, for a commutative opcode, the original right one: crunch
           swaps a left register with a right operand that is no register, negation or constant (the original
           o(register, value): now the value loaded, the register the right) */
        for ( swap = 0; swap < 2; ++swap )
        {
          if ( swap ? !commutative || right_op != 10 || value_op == 10 || value_op == 16 || value_op == 8 || destination
                    : commutative && right_op == 10 && value_op != 10 && value_op != 16 && value_op != 8 && !destination )
            continue;
          InvGenTree x;
          InvGenNode n2 = *root;
          int l, r = -1;
          x.count = 0, x.after = -1;
          n2.opcode = o;
          if ( (l = inv_gen_graft(&x, t, loaded)) < 0 || (root->right >= 0 && (r = inv_gen_graft(&x, t, root->right)) < 0) )
            continue;
          n2.left = swap ? r : l, n2.right = swap ? l : r;
          if ( r >= 0 && (o == 76 || o == 77) )
          {
            /* (MUL_WORDS / MUL_BYTES: the parser's product of half-width operands, ccm1q_construct_74's) */
            unsigned int lc = x.node[l].classes, rc = x.node[r].classes;
            if ( !inv_ccm1q_construct_74_half_operands(o, n2.classes, &lc, &rc) )
              continue;
            x.node[l].classes = lc, x.node[r].classes = rc;
          }
          if ( (x.root = inv_gen_add(&x, &n2)) < 0 )
            continue;
          if ( loaded != root->left && !temporary_register(&t->node[left->left], state) )
          {
            /* (the load into a register no temporary is: crunch's assignment to a register, ASSIGN(REG r, o(a, b)) with r
               not -1, became o'(ASSIGN(REG r, a), b), the operation in place in the destination (00421eaf, the third
               `opcode == 51` branch; traced: analysis/phase12/traces/register-destination-v1.txt): the assignment) */
            InvGenNode d = t->node[left->left], s = *left;
            int dl;
            if ( (dl = inv_gen_add(&x, &d)) < 0 )
              continue;
            s.left = dl, s.right = x.root, s.classes = root->classes;
            if ( (x.root = inv_gen_add(&x, &s)) < 0 )
              continue;
          }
          inv_gen_put(set, &x);
        }
      }
  }
  for ( k = kept = from; !room && k < set->count; ++k )
    if ( k >= n || !drop[k] )
      kept != k ? inv_gen_changed(set, kept), inv_gen_copy(&set->tree[kept], &set->tree[k]) : (void)0, ++kept;
    else
      --set->total;
  if ( !room )
    set->count = kept;
  free(sources);
}

/* an assignment to a temporary register (ccm_make_register_load 00421496's ASSIGN(REG, x): crunch's own load, crunched
   in the call that made it): no operand of an entry node is one */
static int crunch_load_tree(const InvGenTree *t, const InvGenState *state)
{
  const InvGenNode *r = &t->node[t->root];
  return r->opcode == 51 && r->left >= 0 && temporary_register(&t->node[r->left], state);
}
int inv_crunch_generate_is_load(const InvGenTree *t, const InvGenState *state)
{
  return crunch_load_tree(t, state);
}

/* the temporary registers a subtree names (register leaves outside the blocked ones and A7): the registers the operand's
   value occupies after its crunch.  O(nodes) */
static unsigned int temporaries_held(const InvGenTree *t, int i, const InvGenState *state)
{
  const InvGenNode *n;
  if ( i < 0 )
    return 0;
  n = &t->node[i];
  if ( n->opcode == 10 )
    return n->value >= 0 && n->value < 15 && !(state->blocked & 1u << n->value) ? 1u << n->value : 0;
  return temporaries_held(t, n->left, state) | temporaries_held(t, n->right, state);
}

/* a busy temporary spilled across a call: crunch 00421eaf, before a call's code (class flag 2), calls
   ccm_spill_all_temporaries 004211db, which walks the expression's temporary register nodes (ccm_walk_temporary_register_
   nodes 00420edd) with ccm_spill_if_conflicting 004211fb: a node a busy register holds is materialized in a frame slot
   (backend_materialize_expression 0042101d: crunch(ASSIGN(slot, REG r), 0x50) prints the store, the node becomes the
   slot's read); tmpreg 004213f1 the same (ccm_spill_if_conflicting) when the other operand's rule claims the busy
   register.  So in the operation's tree an operand that is a frame slot's read, the operand crunched first, its lines
   ending in that store of a register r before the other operand's lines with the call or a write of r, is the value its
   lines [0, u-1) computed into r: `MOVE.L (A3),D0 / MOVE.L D0,%-_998-4(A7) / CLR.L -(A7) / JSR (A5) / ADDQ.L #4,A7 /
   ADD.L %-_998-4(A7),D0` is `*p + f(0)` (traced: the original compiler trace analysis/phase12/traces/
   call-spill-v1.txt; the recorded example, the recorded example).  O(lines x the operands' trees) */
static void spilled_operands(char (*lines)[INV_LINE], int s, const InvGenTree *y, const InvGenState *state, InvGenSet *out, int depth)
{
  const InvGenNode *root = &y->node[y->root];
  InvGenSet *fs, *ss;
  int q, u, a, b;
  if ( root->left < 0 || root->right < 0 || s < 3 || inv_rules_off("crunch_call_spill")
       || !(root->opcode == OP_ADD_ASSIGN || root->opcode == OP_MUL_ASSIGN || (root->opcode >= OP_AND_ASSIGN && root->opcode <= OP_OR_ASSIGN)) )
    return;   /* (a normalized commutative operation: its left operand's register load (ccm_make_register_load 00421496) the
                 node the spill materializes, inst taking the slot as the other operand of the call's register) */
  fs = malloc(sizeof(InvGenSet)), ss = malloc(sizeof(InvGenSet));
  for ( q = 0; fs && ss && q < 2; ++q )
  {
    int sp = q ? root->right : root->left, other = q ? root->left : root->right;
    if ( !inv_inst_frame_slot(y, sp) )
      continue;
    for ( u = 2; u < s; ++u )
    {
      char kind, size;
      int r, h, call = 0;
      InvGenTree slot, reg;
      InvGenNode leaf;
      if ( sscanf(lines[u - 1], "\tMOVE.%c\t%c%d,", &size, &kind, &r) != 3 || (kind != 'D' && kind != 'A') || r < 0 || r > 7 )
        continue;
      r += kind == 'A' ? 8 : 0;
      for ( h = u; h < s && !call; ++h )
      {
        unsigned int rd, wr, rp, wp;
        int address, called = 0;
        call = !strncmp(lines[h], "\tJSR\t", 5) || !strncmp(lines[h], "\tBSR\t", 5)
               || (inv_split_calls_line_registers(lines[h], &rd, &wr, &rp, &wp, &address, &called) >= 0 && (wr >> r & 1));
      }
      if ( !call || !inv_inst_stored_register(lines + u - 1, 1, r, state, &slot) || !inv_gen_meets(&slot, slot.root, y, sp) )
        continue;
      memset(&leaf, 0, sizeof(leaf));
      leaf.opcode = 10, leaf.value = r, leaf.classes = y->node[sp].classes, leaf.sign = -1, leaf.left = leaf.right = -1;
      reg.count = 0, reg.after = -1, reg.root = inv_gen_add(&reg, &leaf);
      fs->count = fs->total = ss->count = ss->total = 0;
      if ( !crunch_part(lines, u - 1, &reg, reg.root, state, fs, depth + 1, 1)
           || !crunch_part(lines + u, s - u, y, other, state, ss, depth + 1, 1) )
        continue;
      for ( a = 0; a < fs->count; ++a )
        for ( b = 0; b < ss->count; ++b )
        {
          /* (the left operand's load ASSIGN(REG r, value), the spilled node; the call's value the right operand) */
          InvGenTree x, load;
          InvGenNode assign, dest = leaf;
          int dl, vl;
          if ( crunch_load_tree(&fs->tree[a], state) )
          {
            if ( with_operands(y, &fs->tree[a], &ss->tree[b], &x) >= 0 )
              inv_gen_put(out, &x);   /* (the load's own lines: its tree the load already) */
            continue;
          }
          load.count = 0, load.after = -1;
          memset(&assign, 0, sizeof(assign));
          assign.opcode = 51, assign.classes = y->node[sp].classes, assign.sign = -1;
          if ( (dl = inv_gen_add(&load, &dest)) < 0 || (vl = inv_gen_graft(&load, &fs->tree[a], fs->tree[a].root)) < 0 )
            continue;
          assign.left = dl, assign.right = vl;
          if ( (load.root = inv_gen_add(&load, &assign)) >= 0 && with_operands(y, &load, &ss->tree[b], &x) >= 0 )
            inv_gen_put(out, &x);
        }
    }
  }
  free(fs), free(ss);
}
/* the parts of an inst tree's operands: the lines [0, s) the operands' crunches, in crunch's order; the second operand
   crunched with the first one's temporaries busy: load 0044d0f0 claims its register through tmpreg 004213f1
   (ccm_busy_register_mask DAT_004bdc48 |= the register) and the parent's inst releases it (ccm_release_tree_registers
   00420fc8), so the matcher's pending choice (backend_match_operand_rule_list 0045e840: a free register over a busy
   one) in the second operand's loads passes them by.  Traced: the original compiler trace
   analysis/phase12/traces/busy-operands-v1.txt (the second statement: `MOVE.L (A5),A0` leaves rbusy 0x100, then the
   right operand's `MOVE.L (A4),A1` takes A1, rbusy 0x300); and a spilled one's (spilled_operands).  O(two orders x
   operands_before_ordered + spilled_operands) */
static int operand_lines_fit(char (*lines)[INV_LINE], int count, const InvGenTree *y, int i);
static void operands_before_ordered(char (*lines)[INV_LINE], int s, const InvGenTree *y, const InvGenState *state, InvGenSet *out, int depth,
                                    int right_first);
static void operands_before(char (*lines)[INV_LINE], int s, const InvGenTree *y, const InvGenState *state, InvGenSet *out, int depth)
{
  const InvGenNode *root = &y->node[y->root];
  const InvGenNode *a = root->left >= 0 ? &y->node[root->left] : 0, *b = root->right >= 0 ? &y->node[root->right] : 0;
  if ( a && b && a->opcode == 10 && b->opcode == 10 && (a->value >= 0 ? a->value : a->value2) == (b->value >= 0 ? b->value : b->value2)
       && (a->value >= 0 ? a->value : a->value2) >= 0 && temporary_register(a, state) && temporary_register(b, state) && !inv_rules_off("crunch_busy_leaf") )
    return;   /* (both operands in one temporary register (a pending one's: value2, the register load gave it): crunch crunches the second with the first's temporary busy
                 (tmpreg 004213f1's ccm_busy_register_mask), so the second neither loads into it nor keeps a value of
                 its own there; `ADD.L D0,D0` is op 68's "ADD.L $l,$l", the first operand shifted by the unprinted
                 constant 1 (rule 004b1318), not a sum.  Traced: the original compiler trace
                 analysis/phase12/traces/shift-self-v1.txt) */
  operands_before_ordered(lines, s, y, state, out, depth, 0);
  spilled_operands(lines, s, y, state, out, depth);
  /* crunch 00421eaf at 491-506: a binary node's constant or symbol left operand (8, 12) has its right one crunched first
     (children_prepared), then the left one loaded (ccm_make_register_load): a normalized node's left load after the right
     operand's lines.  Traced: the original compiler trace analysis/phase12/traces/constant-first-v1.txt
     (`10000 * (c - 48)`: the operand into D0, then MOVE.L #0x2710,D1 ; MULU.L D0,D1) */
  if ( root->opcode != 51 && root->left >= 0 && root->right >= 0 && (class_flags_crunch[root->opcode] & 0x40) && normalization_target(root->opcode) )
    operands_before_ordered(lines, s, y, state, out, depth, 1);
}
/* (one order of the two operands' crunches over the lines' splits, their trees combined into y's operands).
   O(lines x the first's trees x the second's trees) */
static void operands_before_ordered(char (*lines)[INV_LINE], int s, const InvGenTree *y, const InvGenState *state, InvGenSet *out, int depth,
                                    int right_first)
{
  const InvGenNode *root = &y->node[y->root];
  int first = root->opcode == 51 || right_first ? root->right : root->left, second = root->opcode == 51 || right_first ? root->left : root->right, u, a, b;
  InvGenSet *fs = malloc(sizeof(InvGenSet)), *ss = malloc(sizeof(InvGenSet));
  InvGenState second_state = *state;
  if ( !fs || !ss )
  {
    free(fs), free(ss);
    return;
  }
  second_state.busy |= temporaries_held(y, first, state);
  for ( u = 0; u <= s; ++u )
  {
    if ( (first < 0 && u > 0) || (second < 0 && u < s) || (first >= 0 && !operand_lines_fit(lines, u, y, first))
         || (second >= 0 && !operand_lines_fit(lines + u, s - u, y, second)) )
      continue;
    fs->count = fs->total = ss->count = ss->total = 0;
    /* (an operand reads_volatile 00485fd4 visits from the node is in the node's rule mode: crunch's own test of it fails
       when the node's did; another may switch) */
    if ( first >= 0 && !crunch_part(lines, u, y, first, state, fs, depth + 1, !inv_gen_reads_visible(root->opcode, first == root->right)) )
      continue;
    if ( second >= 0 && !crunch_part(lines + u, s - u, y, second, &second_state, ss, depth + 1, !inv_gen_reads_visible(root->opcode, second == root->right)) )
      continue;
    for ( a = 0; a < (first >= 0 ? fs->count : 1); ++a )
      for ( b = 0; b < (second >= 0 ? ss->count : 1); ++b )
      {
        InvGenTree x;
        const InvGenTree *l = 0, *r = 0;
        /* (an operand is no crunch load, but a normalized node's left one: unnormalized maps that node to its call's own) */
        int load_left = normalization_target(root->opcode);
        if ( (first >= 0 && crunch_load_tree(&fs->tree[a], state) && !(load_left && first == root->left))
             || (second >= 0 && crunch_load_tree(&ss->tree[b], state) && !(load_left && second == root->left)) )
          continue;
        {
          /* (an assignment operator's left operand is crunched by crunch_node_operands 004250d5 with request flag 16,
             under which find_reused_register 00484db6 does not search (skip_search): no register stands for it, and
             crunch never loads a read (19) into a register by itself; so a left register its lines loaded is the
             normalization's load alone (crunch at 425-521, ccm_make_register_load 00421496), the preimage
             ASSIGN(REG, x) unnormalized gives x op y of, and the read x itself is no entry.  Traced:
             analysis/phase12/traces/and-cached-v1.txt, `*p &= c` is AND.L D1,(A1)) */
          int left_lines = root->left == first ? u > 0 : s - u > 0;
          const InvGenTree *lt = root->left == first ? &fs->tree[a] : second >= 0 ? &ss->tree[b] : 0;
          if ( load_left && lt && left_lines && y->node[root->left].opcode == 10 && (class_flags_crunch[root->opcode] & 0x44) == 0x44
               && lt->node[lt->root].opcode == 19 )
            continue;   /* (a memory read loaded: an lvalue the operation never stores to; a constant's load stays) */
        }
        if ( right_first )
        {
          /* (the left one a load of a constant or a symbol, nothing else is crunched after the right one) */
          const InvGenTree *w = &ss->tree[b];
          const InvGenNode *wr = &w->node[w->root];
          if ( !crunch_load_tree(w, state) || wr->right < 0 || (w->node[wr->right].opcode != 8 && w->node[wr->right].opcode != 12) )
            continue;
        }
        if ( first >= 0 )
          *(root->opcode == 51 || right_first ? &r : &l) = &fs->tree[a];
        if ( second >= 0 )
          *(root->opcode == 51 || right_first ? &l : &r) = &ss->tree[b];
        {
          /* (the register destination: crunch at its third `opcode == 51` branch turns ASSIGN(REG r, o(a, b)), r a
             variable's register, into o'(ASSIGN(REG r, a), b) and computes a into r itself (a conversion's rule with $l
             r: `MOVEQ #0,D6 / MOVE.B D5,D6 / DIVS.L #5,D6` for `x = b / 5`); so a normalized node's left operand
             computed into a register no temporary is (not a load, which is that assignment already, nor the register
             itself) is that assignment, and unnormalized gives ASSIGN(REG r, o(a, b)).  Traced:
             the original compiler trace analysis/phase12/traces/zext-dest-v1.txt) */
          static InvGenTree wrapped;
          const InvGenNode *leaf = root->left >= 0 ? &y->node[root->left] : 0;
          if ( l && leaf && leaf->opcode == 10 && leaf->value >= 0 && leaf->value < 15 && !temporary_register(leaf, state)
               && normalization_target(root->opcode) && l->node[l->root].opcode != 10 && l->node[l->root].opcode != 51
               && !inv_rules_off("crunch_destination_value") )
          {
            InvGenNode d = *leaf, assign;
            int dl, vl;
            wrapped.count = 0, wrapped.after = -1;
            if ( (dl = inv_gen_add(&wrapped, &d)) >= 0 && (vl = inv_gen_graft(&wrapped, l, l->root)) >= 0 )
            {
              memset(&assign, 0, sizeof(assign));
              assign.opcode = 51, assign.left = dl, assign.right = vl, assign.classes = leaf->classes, assign.sign = -1;
              if ( (wrapped.root = inv_gen_add(&wrapped, &assign)) >= 0 )
                l = &wrapped;
            }
          }
        }
        if ( with_operands(y, l, r, &x) >= 0 )
          inv_gen_put(out, &x);
      }
  }
  free(fs), free(ss);
}

/* crunch under a condition (request flag 1, 00421eaf at 284-320) narrows an AND with a constant: while the constant fits in
   half the AND's size (no bit of it from 4 x size up) and, in rule mode 1, the other operand is a register or its
   conversion, the AND becomes its half-size integer type (integer_class_of_size, unsigned when the AND is:
   backend_convert_expression_type 00489c3c on its copy); the front end's AND of a char or short is an int's (the usual
   arithmetic conversions).  So an AND of a char or short class tested for a condition comes from the int AND (in its
   place: no front tree has the narrow one): its operand converted (25) to int, the constant the same bits within the
   narrowed size: the half size while the constant has no bit from 4 x size up, so a tested bit from 8 up a short's.
   Traced on known C: `!(*(signed char *) a & 128)` gives BTST #7,(A0), `& -128` an AND.L (the constant does not fit);
   the original compiler trace analysis/phase12/traces/narrow-short-v1.txt: `!(*(short *) a & 0x100)` gives
   MOVE.W (A0),D0 ; BTST #8,D0.  O(set x nodes) */
/* (a set's tree kept at the next kept place: moved down over the dropped ones, not copied onto itself) */
static void kept_tree(InvGenSet *set, int *kept, const InvGenTree *t)
{
  if ( t != &set->tree[*kept] )
    inv_gen_changed(set, *kept), set->tree[*kept] = *t;
  ++*kept;
}
/* the narrowing's read (backend_convert_expression_type 00489c3c at 393-407, from the AND's conversion above: a memory
   read converted to the narrower integer is the read of its low part, the address plus low_part_offset, a sum
   ccm1q_construct_72 makes unfolded): a widened AND's operand read at A + k, k the size difference, is also the
   narrowing of the wider read at A (a short's low byte at +1, an int's low word at +2 and low byte at +3), converted to
   int as the front end's AND reads it (an int's read itself).  Where A is opt_freq's cached constant only this preimage
   has a front tree (the low part's own address a different constant: make_binary_folded folds it at the parse, no
   temporary shared; traced on known C, the original compiler trace analysis/phase12/traces/
   narrow-low-byte-v1.txt: `*(short *) -488 & 192` gives MOVE.L D6,A0 ; AND.B 1(A0),D0, the cast `(signed char)` of
   the read AND.B 0xFFFFFE19,D0 and no temporary; narrow-short-v1.txt: `& 0x40` BTST #6,1(A0)).  The wide tree into *out, 1; 0 the operand is no such read.
   O(nodes) */
static int wide_read_and(const InvGenTree *w, InvGenTree *out)
{
  const InvGenNode *r = &w->node[w->root], *x, *a, *c;
  InvGenNode read, and = *r;
  int q, operand, narrow, wide, base, ri, ci;
  if ( r->opcode != 83 || r->left < 0 || r->right < 0 )
    return 0;
  q = w->node[r->left].opcode == 25 ? 0 : 1;
  operand = q ? r->right : r->left;
  if ( w->node[operand].opcode != 25 || (x = &w->node[w->node[operand].left])->opcode != 19 || x->left < 0
       || (a = &w->node[x->left])->opcode != 72 || a->left < 0 || a->right < 0 )
    return 0;
  c = &w->node[a->right], base = a->left;
  if ( c->opcode != 8 )
    c = &w->node[a->left], base = a->right;
  narrow = (x->classes & 0xc) ? 1 : (x->classes & 0x30) ? 2 : 0;
  if ( c->opcode != 8 || (c->flags & 8) || c->form != '0' || !narrow || c->value < 1 || (wide = narrow + c->value) != 2 && wide != 4 )
    return 0;
  out->count = 0, out->after = -1;
  read = *x, read.classes = wide == 2 ? 0x30u : 0xc0u;
  if ( (read.left = inv_gen_graft(out, w, base)) < 0 || (ri = inv_gen_add(out, &read)) < 0 )
    return 0;
  if ( wide == 2 )
  {
    InvGenNode conv = w->node[operand];
    conv.left = ri;
    if ( (ri = inv_gen_add(out, &conv)) < 0 )
      return 0;
  }
  if ( (ci = inv_gen_graft(out, w, q ? r->left : r->right)) < 0 )
    return 0;
  and.left = q ? ci : ri, and.right = q ? ri : ci;
  if ( (out->root = inv_gen_add(out, &and)) < 0 )
    return 0;
  inv_gen_keep_after(out, w);
  return 1;
}
static void widened_ands(InvGenSet *set, int from)
{
  int k, kept, n0 = set->count, wides[INV_GEN_TREES], nwide = 0;   /* (O(set x nodes)) */
  for ( k = kept = from; k < n0; ++k )
  {
    InvGenTree *t = &set->tree[k];
    InvGenNode *r = &t->node[t->root];
    int c, x, q, byte_class, unsigned_and;
    unsigned int mask, value;
    InvGenTree w;
    InvGenNode conv, constant, and;
    if ( r->opcode != 83 || r->left < 0 || r->right < 0 || r->reads == 2 )
    {
      kept_tree(set, &kept, t);
      continue;
    }
    for ( q = 0; q < 2; ++q )
    {
      c = q ? r->left : r->right, x = q ? r->right : r->left;
      if ( t->node[c].opcode == 8 && !(t->node[c].flags & 8) && t->node[c].form != 'f' && t->node[c].form != 'F' )
        break;
    }
    if ( q == 2 )
    {
      kept_tree(set, &kept, t);
      continue;
    }
    value = t->node[c].form == '%' ? 1u << (t->node[c].value & 31) : t->node[c].form == '~' ? ~(1u << (t->node[c].value & 31)) : (unsigned int)t->node[c].value;
    /* (a tested bit (BTST's form) leaves the class open: the narrowing stops at the size its bit still fits, a bit
       from 8 up a short's, from 16 up no narrowing; the narrowed AND's operand is of its size, the conversion to it,
       backend_convert_expression_type.  A narrow class none of that gives is no AND crunch made: the class dropped, the
       tree with it when it or its operands had no other) */
    byte_class = (r->classes & 0xc) && (t->node[c].form != '%' || !(value & ~0xffu)) && (t->node[x].classes & 0xc);
    if ( !byte_class && (!(r->classes & 0x30) || (t->node[c].form == '%' && (value & ~0xffffu)) || !(t->node[x].classes & 0x30)) )
    {
      r->classes &= ~0x3cu;
      if ( r->classes && (t->node[x].classes & ~0x3cu) && (t->node[c].classes & ~0x3cu) )
        kept_tree(set, &kept, t);
      else
        --set->total;
      continue;
    }
    unsigned_and = (r->classes & (byte_class ? 0x8u : 0x20u)) && !(r->classes & (byte_class ? 0x4u : 0x10u));
    mask = byte_class ? 0xffu : 0xffffu;
    w.count = 0, w.after = -1;
    memset(&conv, 0, sizeof(conv)), constant = t->node[c], and = *r;
    conv.opcode = 25, conv.classes = unsigned_and ? 0x80u : 0x40u, conv.sign = -1, conv.right = -1;
    constant.form = '0', constant.value = (int)(value & mask), constant.classes = conv.classes, constant.sign = -1, constant.left = constant.right = -1;
    and.classes = conv.classes;
    if ( (conv.left = inv_gen_graft(&w, t, x)) >= 0 )
    {
      int ci = inv_gen_add(&w, &constant), xi = inv_gen_add(&w, &conv);
      and.left = q ? ci : xi, and.right = q ? xi : ci;
      if ( ci >= 0 && xi >= 0 && (w.root = inv_gen_add(&w, &and)) >= 0 )
      {
        inv_gen_keep_after(&w, t);
        wides[nwide++] = kept;
        kept_tree(set, &kept, &w);   /* (no front tree has the narrow AND: C's & of a char is an int's) */
        continue;
      }
    }
    kept_tree(set, &kept, t);
  }
  set->count = kept;
  for ( k = 0; k < nwide; ++k )
  {
    static InvGenTree wide;
    if ( !inv_rules_off("crunch_wide_read") && wide_read_and(&set->tree[wides[k]], &wide) )
      inv_gen_put(set, &wide);   /* (after the narrow reads: the wider read where the low part's has no front tree) */
  }
}

/* a narrow read tested (TEST of a memory read at an address plus k): crunch under a condition (request flag 1) narrows
   `x & m` while m fits in half the AND's size (00421eaf at 284-320, backend_convert_expression_type 00489c3c on its
   copy), and make_binary_folded 0040c91a returns the AND's operand when m has every bit of the narrowed size (124-128):
   `x & 0xFF` of a short is the char conversion of its read, its low part at +1 (393-407), TST.B 1(A0).  So such a test
   is also the widened AND of all ones (wide_read_and: the wide read at the address, converted to int), put before the
   tested read: through an opt_freq temporary only it has a front tree (the read's own type tests the whole short, TST.W;
   a cast folds to the low part's own address at the parse, no temporary).  Traced: the original compiler trace
   analysis/phase12/traces/narrow-test-v1.txt.  O(set x nodes) */
static void widened_tests(InvGenSet *set, int from)
{
  int k;
  for ( k = from; k < set->count && set->count < INV_GEN_TREES && !inv_rules_off("crunch_wide_read_test"); ++k )
  {
    static InvGenTree w, wide, x;
    const InvGenTree *t = &set->tree[k];
    const InvGenNode *r = &t->node[t->root], *v;
    InvGenNode conv, constant, and, top;
    int narrow, read, vi, ri, ci, ai, zero;
    /* (the tested read: the root itself, a test's operand (34, 64), or an equality's with 0 (86, 87)) */
    zero = (r->opcode == 86 || r->opcode == 87) && r->right >= 0 && t->node[r->right].opcode == 8 && !t->node[r->right].value
           && !(t->node[r->right].flags & 8);
    read = r->opcode == 19 ? t->root : (r->opcode == OP_TEST || r->opcode == 64 || zero) ? r->left : -1;
    if ( read < 0 || (v = &t->node[read])->opcode != 19 || !(narrow = (v->classes & 0xc) ? 1 : (v->classes & 0x30) ? 2 : 0) )
      continue;
    w.count = 0, w.after = -1;
    memset(&conv, 0, sizeof(conv)), memset(&constant, 0, sizeof(constant));
    conv.opcode = 25, conv.classes = 0x40u, conv.sign = -1, conv.right = -1;   /* (the front end's AND of an int) */
    constant.opcode = 8, constant.form = '0', constant.value = narrow == 1 ? 0xff : 0xffff, constant.classes = 0x40u, constant.sign = -1;
    constant.left = constant.right = -1;
    if ( (vi = inv_gen_graft(&w, t, read)) < 0 )
      continue;
    conv.left = vi, and = conv, and.opcode = 83;
    if ( (ri = inv_gen_add(&w, &conv)) < 0 || (ci = inv_gen_add(&w, &constant)) < 0 )
      continue;
    and.left = ci, and.right = ri;   /* (make_binary_folded's order: a constant of more than one bit first, constant_order_fits) */
    if ( (w.root = inv_gen_add(&w, &and)) < 0 || !wide_read_and(&w, &wide) )
      continue;
    x = wide, ai = wide.root;
    if ( read != t->root )
    {
      int zi = -1;
      top = *r, top.left = ai, top.classes = r->opcode == 86 || r->opcode == 87 ? r->classes : 0x40u;
      if ( zero && (zi = inv_gen_graft(&x, t, r->right)) < 0 )
        continue;
      if ( zero )
        x.node[zi].classes = 0x40u;
      top.right = zero ? zi : -1;
      if ( (x.root = inv_gen_add(&x, &top)) < 0 )
        continue;
    }
    inv_gen_keep_after(&x, t);
    inv_gen_changed(set, k), memmove(&set->tree[k + 1], &set->tree[k], sizeof(InvGenTree) * (unsigned int)(set->count - k));
    inv_gen_copy(&set->tree[k], &x);
    ++set->count, ++set->total, ++k;   /* (the widened AND first, the tested read after it) */
  }
}

/* crunch's helper path (00421eaf at 412-430 and 600-630): a node of a normalized opcode whose operation needs a conversion
   helper (register_class_conversion, binary_float_conversion, unary_conversion_none) has its operands crunched
   (crunch_node_operands 004250d5: the right one first when binary, then the left one), and inst runs the operation's
   rules on ASSIGN(L, operation) under the auxiliary flag (2): L the statement's own destination, not crunched (600-630:
   the node an assignment of the operation), or a temporary register (412-430: ccm_make_register_load 00421496 of the
   node's copy, REG -1; the node then its view after: the register a pending register rule gave it, or the frame slot
   inst's last gasp put it in).  So an inst tree ASSIGN(L, OP(a, b)) of OP's rules under that flag, meeting the view after:
   the lines before it are b's and a's crunches, b's first (the second one with the first one's temporaries busy, as in
   operands_before); the preimage OP(a', b') when L is a temporary register, else ASSIGN(L, OP(a', b')).  Traced:
   the original compiler trace analysis/phase12/traces/float-helpers-v1.txt (`crunch( ... pop=0x19 )` of the
   conversion's operand, then `inst( aplist=<25's rules>, flags=0x12 )` on ASSIGN(REG -1, 25(x))).  O(lines x the
   operands' sets) */
extern int parent_rules_for_opcode_73_crunch __asm__("DAT_004bd384");
extern char frame_pointer_mode_crunch __asm__("DAT_004bd6a1");
/* a frame slot's offset in a view (19 of frame_off 00455426's address: A7 plus a flag-8 constant in modes 1 and 2, A6 plus a
   constant in mode 3): 1 and *offset, else 0 */
static int slot_offset(const InvGenTree *t, int i, int *offset)
{
  const InvGenNode *n = &t->node[i], *a;
  int q;
  if ( n->opcode != 19 || n->left < 0 || (a = &t->node[n->left])->opcode != 72 || a->left < 0 || a->right < 0 )
    return 0;
  for ( q = 0; q < 2; ++q )
  {
    const InvGenNode *base = &t->node[q ? a->right : a->left], *c = &t->node[q ? a->left : a->right];
    if ( base->opcode == 10 && c->opcode == 8
         && ((frame_pointer_mode_crunch >= 1 && frame_pointer_mode_crunch <= 2 && base->value == 15 && (c->flags & 8))
             || (frame_pointer_mode_crunch == 3 && base->value == 14)) )
      return *offset = c->value, 1;
  }
  return 0;
}
/* the lines an operand's crunch may print, by its view after: an operand is no assignment (remove_sides 00457e30 splits
   them off an action's tree) and crunch moves no operand to memory but a helper's result (inst's last gasp,
   backend_materialize_expression 0042101d: a frame slot); so a view that is a constant, a symbol or a read of memory other
   than a frame slot printed nothing, and a frame slot's lines (when any) end with the call of the helper whose destination
   it is (its last argument pushed: "PEA %-_998-M(A7)" or a frame link's "PEA -M(A6)", inv_inst_helper's result in memory),
   then any in-place negation of it (slot_negation).  1 when [0, count) may be the operand's lines (below) */
/* (a view of constants, symbols and reads through their sums alone: no register, no pushed or open node) */
static int plain_memory(const InvGenTree *y, int i)
{
  const InvGenNode *n;
  if ( i < 0 )
    return 1;
  n = &y->node[i];
  return (n->opcode == 8 || n->opcode == 12 || n->opcode == 13 || n->opcode == 19 || n->opcode == 72) && plain_memory(y, n->left)
         && plain_memory(y, n->right);
}
/* a frame slot's text, "%-_998-M(..)" or a frame link's "-M(A6)": 1 and *m (M), else 0.  O(the text) */
static int slot_text(const char *t, long *m)
{
  if ( !strncmp(t, "%-_998-", 7) )
    return *m = strtol(t + 7, 0, 0), 1;
  if ( t[0] == '-' && strstr(t, "(A6)") )
    return *m = strtol(t + 1, 0, 0), 1;
  return 0;
}
/* a negation in place of the slot at `offset`: an expansion of one of the in-place negation's (28) rules whose operand $l
   is the slot (crunch normalizes a floating 16(x) to 28, inst 0044db64 runs after crunching x, a helper's result in its
   slot: the rules `EORI.W #0x8000,$l` print on the memory itself, the node's view after its operand's, the slot; traced:
   the original compiler trace analysis/phase12/traces/float-negate-v1.txt, `s = -(a * 0.5) + 0.25`: __muld
   into the slot, EORI.W #0x8000 on it, __addd of it).  O(the rules x the template parses) */
static int slot_negation(const char *line, int offset)
{
  InvRule **list = (InvRule **)parent_rules_crunch[28];
  InvExpandPreimage *parses;
  int r, n, q, j, total, saved = inv_sds_replace_rputs, found = 0;
  if ( !list || inv_rules_off("crunch_slot_negation") || !(parses = malloc(sizeof(InvExpandPreimage) * INV_EXPAND_PARSES)) )
    return 0;
  inv_sds_replace_rputs = 1;
  for ( r = 0; list[r] && !found; ++r )
  {
    if ( !list[r]->template_10 || list[r]->node_opcode_05 != 28 )
      continue;
    n = inv_backend_expand_rule_template_generate(list[r], line, (int)strlen(line), 0, 0, parses, INV_EXPAND_PARSES, &total);
    for ( q = 0; q < n && !found; ++q )
      for ( j = 0; j < parses[q].parse.count && !found; ++j )
      {
        const InvTemplatePart *part = &parses[q].parse.part[j];
        long m;
        char text[INV_LINE];
        if ( part->directive != 'l' || part->length <= 0 || part->length >= INV_LINE )
          continue;
        memcpy(text, line + part->at, (unsigned int)part->length), text[part->length] = 0;
        found = slot_text(text, &m) && -m == offset;
      }
  }
  inv_sds_replace_rputs = saved;
  free(parses);
  return found;
}
/* (the operand's lines' check described above.  O(count) plus a negation's template parses) */
static int operand_lines_fit(char (*lines)[INV_LINE], int count, const InvGenTree *y, int i)
{
  int offset, k, bytes, result;
  char name[INV_LINE];
  if ( !count )
    return 1;
  if ( !slot_offset(y, i, &offset) )
    return !plain_memory(y, i);
  while ( count > 1 && slot_negation(lines[count - 1], offset) )
    --count;   /* (a negation in place of the helper's result: its operand's lines before it) */
  if ( count > 1 && !strncmp(lines[count - 1], "\t.STK", 5) )
    --count;   /* (the template's "$J" note, when the internal stack adjustment prints it) */
  if ( sscanf(lines[count - 1], "\t%*[BJ]SR\t%255s", name) != 1 || !inv_inst_helper(name, &bytes, &result) || result != -1 )
    return 0;
  for ( k = count - 2; k >= 0; --k )
  {
    const char *t = lines[k];
    long m;
    if ( strncmp(t, "\tPEA\t", 5) && !strstr(t, ",-(A7)") )
      continue;
    if ( !strncmp(t, "\tPEA\t%-_998-", 12) )
      m = strtol(t + 12, 0, 0);
    else if ( !strncmp(t, "\tPEA\t-", 6) && strstr(t, "(A6)") )
      m = strtol(t + 6, 0, 0);
    else
      return 0;
    return -m == offset;
  }
  return 0;
}
/* the helper path's preimage: the operation x itself (L a temporary register), else ASSIGN(L, x) with y's L  O(nodes) */
static void helper_put(InvGenSet *out, const InvGenTree *x, const InvGenTree *y, int left, int temporary)
{
  InvGenTree w;
  InvGenNode assign = y->node[y->root];
  inv_gen_copy(&w, x);
  if ( temporary )
  {
    inv_gen_put(out, x);
    return;
  }
  if ( (assign.left = inv_gen_graft(&w, y, left)) < 0 )
    return;
  assign.right = x->root;
  if ( (w.root = inv_gen_add(&w, &assign)) >= 0 )
    inv_gen_put(out, &w);
}
/* (the helper path's parts: the operation's operands crunched over each split of the lines, the operation of the
   helper rule's class.  O(lines x the operands' sets)) */
static void helper_parts(char (*lines)[INV_LINE], int s, const InvGenTree *y0, const InvGenState *state, InvGenSet *out, int depth,
                         int operand)
{
  InvGenTree *narrowed = 0;   /* (the operation's classes narrowed: y0's copy, on the heap: the parts recurse) */
  const InvGenTree *y = y0;
  const InvGenNode *root = &y->node[y->root], *o;
  InvGenSet *fs, *ss;
  InvGenState second_state = *state;
  int binary, first, second, u, a, b, temporary;
  if ( root->opcode != 51 || root->left < 0 || root->right < 0 )
    return;
  ++inv_gen_calls[5];
  o = &y->node[root->right];
  if ( o->opcode < 0 || o->opcode >= 98 || o->left < 0 )
    return;
  binary = (class_flags_crunch[o->opcode] & 0x40) != 0;
  if ( binary && o->right < 0 )
    return;
  first = binary ? o->right : o->left, second = binary ? o->left : -1;
  if ( root->rule && (o->classes & (0x300u & ~((const InvRule *)root->rule)->type_class_mask_00))
       && (o->classes & ((const InvRule *)root->rule)->type_class_mask_00) && !inv_rules_off("crunch_helper_class") )
  {
    /* (the helper's rule is its operation's class's: inst 0044db64 takes the rule of the node's type class, the
       floating helpers one per class (rules_by_opcode: `__muls` float 0x100, `__muld` double 0x200); the operation and
       its floating operands (the usual arithmetic conversions: both of its type) that class alone, so a literal operand
       (floating_literals) is the class's literal, not the other's too.  the recorded example's `DCENT * 69.0180399 + 5.8538 -
       DCENT2 * 1.81e-4 - ...`: four double literals, each also tried as a float, filled the 64 preimages with none of
       kinds.  Traced: the original compiler trace analysis/phase12/traces/helper-class-v1.txt) */
    unsigned int mask = ((const InvRule *)root->rule)->type_class_mask_00;
    int k;
    if ( !(narrowed = malloc(sizeof(InvGenTree))) )
      return;
    inv_gen_copy(narrowed, y0), y = narrowed;
    narrowed->node[root->right].classes &= mask | ~0x300u;
    for ( k = 0; k < 2; ++k )
    {
      int i = k ? second : first;
      if ( i >= 0 && (narrowed->node[i].classes & 0x300u) && (narrowed->node[i].classes & mask) )
        narrowed->node[i].classes &= mask | ~0x300u;
    }
    root = &y->node[y->root], o = &y->node[root->right];
  }
  /* (L crunch's temporary: 600-630 runs on the node crunch is called on when it is an assignment, the statement's root
     (remove_sides 00457e30 leaves no assignment below it; crunch's own loads come with use_rhs_rule_list set); an
     operand's helper path is 412-430, L the REG -1 of ccm_make_register_load 00421496 of the node's copy: the register
     operand rule's pending choice takes it with no text (an open left here), or inst's last gasp materializes it in a
     frame slot (backend_materialize_expression 0042101d, inst 0044db64 at 599-627) the helper's result address names.
     Traced: analysis/phase12/traces/helper-store-v1.txt, `crunch( ... pop=0x19 )` then `inst( aplist=<25's rules>,
     flags=0x2 )` on ASSIGN(REG, 25(x)) for an argument) */
  temporary = temporary_register(&y->node[root->left], state) || operand;
  fs = malloc(sizeof(InvGenSet)), ss = malloc(sizeof(InvGenSet));
  if ( !fs || !ss )
  {
    free(fs), free(ss), free(narrowed);
    return;
  }
  second_state.busy |= temporaries_held(y, first, state);
  for ( u = 0; u <= s; ++u )
  {
    if ( (second < 0 && u < s) || !operand_lines_fit(lines, u, y, first) || (second >= 0 && !operand_lines_fit(lines + u, s - u, y, second)) )
      continue;
    fs->count = fs->total = ss->count = ss->total = 0;
    if ( !crunch_part(lines, u, y, first, state, fs, depth + 1, !inv_gen_reads_visible(o->opcode, binary)) )
      continue;
    if ( second >= 0 && !crunch_part(lines + u, s - u, y, second, &second_state, ss, depth + 1, !inv_gen_reads_visible(o->opcode, 0)) )
      continue;
    for ( a = 0; a < fs->count; ++a )
      for ( b = 0; b < (second >= 0 ? ss->count : 1); ++b )
      {
        InvGenTree x;
        InvGenNode n = *o;
        if ( crunch_load_tree(&fs->tree[a], state) || (second >= 0 && crunch_load_tree(&ss->tree[b], state)) )
          continue;
        x.count = 0, x.after = -1;
        if ( binary )
        {
          if ( (n.right = inv_gen_graft(&x, &fs->tree[a], fs->tree[a].root)) < 0 || (n.left = inv_gen_graft(&x, &ss->tree[b], ss->tree[b].root)) < 0 )
            continue;
        }
        else if ( (n.left = inv_gen_graft(&x, &fs->tree[a], fs->tree[a].root)) < 0 )
          continue;
        if ( !binary && n.left >= 0 && (x.node[n.left].classes & y->node[o->left].classes) && !inv_rules_off("crunch_helper_operand_class") )
          x.node[n.left].classes &= y->node[o->left].classes;   /* (a conversion helper's operand of the classes its rule's
                    operand list took in y, as with_operands narrows a direct node's: __sltod without EXTB.L takes a long,
                    its conversion's operand no char; the recorded example's `(long) (...)`.  The floating operations' operands
                    are their pushed addresses' values: crunch_helper_class) */
        if ( (x.root = inv_gen_add(&x, &n)) < 0 )
          continue;
        helper_put(out, &x, y, root->left, temporary);
        if ( n.opcode == 73 && parent_rules_for_opcode_73_crunch )
        {
          /* crunch_node_operands made a sum of a negation 72(a, 16(b)) the difference 73(a, b) (its rules there: the
             negation's node took its operand's place, its own type kept) */
          InvGenNode negation;
          memset(&negation, 0, sizeof(negation));
          negation.opcode = 16, negation.classes = x.node[n.right].classes, negation.sign = -1, negation.left = n.right, negation.right = -1;
          n.opcode = 72;
          if ( (n.right = inv_gen_add(&x, &negation)) >= 0 && (x.root = inv_gen_add(&x, &n)) >= 0 )
            helper_put(out, &x, y, root->left, temporary);
        }
      }
  }
  free(fs), free(ss), free(narrowed);
}

/* an unsplit call (48, ARGUMENT_SEQUENCE(the arguments, the callee)): find_argument_sequence 0045a44b stops at a binary
   operation of floating classes (float_classes_allowed), so a call under one keeps its arguments in the tree; crunch
   00421eaf (998-1022) crunches the argument list (ccm_normalize_and_lower_node in context 48: the pushes), releases its
   registers and makes the node the call 31 of the callee, which the call branch prints.  So lines whose first s print
   one argument's push and whose rest the call (`MOVE.L _I,-(A7) / BSR _abs` inside `abs(I) + J / 60.0`, a double's
   halves through the stack's copy before `BSR _cos` of `y = cos(x * c)`) are 48(PUSH(x), f): the call's tree y (its
   callee a node of no lines), the argument the preimages of the first s lines whose root is a push (33).  A hidden
   result's call (59) the assignment of its destination as the call branch makes it.  the recorded example,
   the recorded example, the recorded example, the recorded example.  Traced:
   the original compiler trace analysis/phase12/traces/nested-float-call-v1.txt (switch
   crunch_inline_call).  O(the argument's preimages x the callee's) */
static void operands_before(char (*lines)[INV_LINE], int s, const InvGenTree *y, const InvGenState *state, InvGenSet *out, int depth);
/* (an unsplit call's argument list of several pushes: ccm_normalize_and_lower_node in context 48 pushes the list's
   arguments in its order, each its own lines ending in its push (a double's two halves both push lines:
   inv_split_calls_push_halves, the emissions' rule), as split_calls' PUSH actions would be; the list is the
   right-nested (50 p1 (50 p2 ... pk)) in the lines' order, each 50 node typed like its left child (inv_split_calls'
   merge).  the recorded example's `MOVE.L A7,A0 / MOVE.L %+0xC(A0),-(A7) / MOVE.L A7,A0 / MOVE.L
   %+8(A0),-(A7)` before the float call, modf's `MOVE.L A4,-(A7) / MOVE.L A7,A0 / MOVE.L %+4+4(A0),-(A7) / MOVE.L
   %-4+4(A0),-(A7)`.  Traced: the original compiler trace  The lists into out.  O(the groups' preimages'
   product, cut at INV_GEN_TREES)) */
static void argument_lists(char (*lines)[INV_LINE], int s, const InvGenState *state, InvGenSet *out, int depth)
{
  InvGenSet *one, *before;
  InvGenTree open;
  InvGenNode n;
  int first = s - 1, a, b, at;
  if ( s <= 1 || inv_rules_off("crunch_inline_call_list") )
    return;
  if ( first > 0 && inv_split_calls_line_push(lines[first - 1]) > 0 && inv_split_calls_push_halves(lines, first - 1) )
    --first;   /* (the last argument a double's two halves) */
  while ( first > 0 && inv_split_calls_line_push(lines[first - 1]) <= 0 )
    --first;   /* (the last argument: its lines after the previous push) */
  if ( first <= 0 )
    return;
  one = malloc(sizeof(InvGenSet)), before = malloc(sizeof(InvGenSet));
  if ( !one || !before )
  {
    free(one), free(before);
    return;
  }
  memset(&n, 0, sizeof(n));
  n.opcode = -1, n.classes = 0xffffffffu, n.sign = -1, n.left = n.right = -1;
  open.count = 0, open.after = -1, open.root = inv_gen_add(&open, &n);
  one->count = one->total = before->count = before->total = 0;
  crunch_part(lines + first, s - first, &open, open.root, state, one, depth + 1, 0);   /* (the last push) */
  argument_lists(lines, first, state, before, depth);   /* (the pushes before: a list) */
  if ( !before->count )
    crunch_part(lines, first, &open, open.root, state, before, depth + 1, 0);   /* (or one push) */
  for ( a = 0; a < before->count; ++a )
    for ( b = 0; b < one->count; ++b )
    {
      /* (the earlier pushes' list's last tail gets the next 50 node: (50 p1 ... (50 pk-1 pk)) built right-nested) */
      const InvGenTree *x = &before->tree[a], *y = &one->tree[b];
      InvGenTree t;
      InvGenNode list;
      if ( x->root < 0 || y->root < 0 || y->node[y->root].opcode != 33 || (x->node[x->root].opcode != 33 && x->node[x->root].opcode != 50) )
        continue;
      t.count = 0, t.after = -1;
      memset(&list, 0, sizeof(list));
      list.opcode = 50, list.sign = -1;
      if ( (t.root = inv_gen_graft(&t, x, x->root)) < 0 )
        continue;
      if ( t.node[t.root].opcode == 33 )
      {
        list.classes = t.node[t.root].classes, list.left = t.root;
        if ( (list.right = inv_gen_graft(&t, y, y->root)) < 0 || (t.root = inv_gen_add(&t, &list)) < 0 )
          continue;
      }
      else
      {
        /* (x = (50 p1 (... (50 pj-1 pj)))): its innermost right pj replaced by (50 pj pk) */
        for ( at = t.root; t.node[at].opcode == 50 && t.node[t.node[at].right].opcode == 50; at = t.node[at].right )
          ;
        list.classes = t.node[t.node[at].right].classes, list.left = t.node[at].right;
        if ( (list.right = inv_gen_graft(&t, y, y->root)) < 0 || (t.node[at].right = inv_gen_add(&t, &list)) < 0 )
          continue;
      }
      inv_gen_put(out, &t);
    }
  free(one), free(before);
}
/* (the call above: its argument one push's preimages or a list's, argument_lists.  O(the arguments' preimages x the
   callee's)) */
static void inline_call(char (*lines)[INV_LINE], int s, const InvGenTree *y, int opcode, const InvGenState *state, InvGenSet *out, int depth)
{
  InvGenSet *args, *callees;
  InvGenTree open;
  InvGenNode n;
  int a, b;
  if ( inv_rules_off("crunch_inline_call") || inv_split_calls_line_push(lines[s - 1]) <= 0 )
    return;
  args = malloc(sizeof(InvGenSet)), callees = malloc(sizeof(InvGenSet));
  if ( !args || !callees )
  {
    free(args), free(callees);
    return;
  }
  memset(&n, 0, sizeof(n));
  n.opcode = -1, n.classes = 0xffffffffu, n.sign = -1, n.left = n.right = -1;
  open.count = 0, open.after = -1, open.root = inv_gen_add(&open, &n);
  args->count = args->total = callees->count = callees->total = 0;
  crunch_part(lines, s, &open, open.root, state, args, depth + 1, 0);
  argument_lists(lines, s, state, args, depth);   /* (several pushes: their list) */
  operands_before(lines + s, 0, y, state, callees, depth);
  for ( a = 0; a < args->count; ++a )
  {
    const InvGenTree *x = &args->tree[a];
    if ( x->root < 0 || (x->node[x->root].opcode != 33 && x->node[x->root].opcode != 50) )
      continue;
    for ( b = 0; b < callees->count; ++b )
    {
      const InvGenTree *w = &callees->tree[b];
      const InvGenNode *call = &w->node[w->root];
      InvGenTree t;
      InvGenNode seq = *call;
      if ( call->left < 0 || (opcode == 59 && call->right < 0) )
        continue;
      t.count = 0, t.after = -1;
      seq.opcode = 48;
      if ( (seq.left = inv_gen_graft(&t, x, x->root)) < 0 || (seq.right = inv_gen_graft(&t, w, call->left)) < 0
           || (t.root = inv_gen_add(&t, &seq)) < 0 )
        continue;
      if ( opcode == 59 )
      {
        /* (the hidden result's destination: ASSIGN(INDIRECT(address), the call), as call_parts' 59) */
        InvGenNode ind, as;
        int address;
        memset(&ind, 0, sizeof(ind)), memset(&as, 0, sizeof(as));
        ind.opcode = 19, ind.classes = seq.classes, ind.sign = as.sign = -1, ind.right = as.right = -1;
        as.opcode = 51, as.classes = seq.classes, as.right = t.root;
        if ( (address = inv_gen_graft(&t, w, call->right)) < 0 || (ind.left = address, as.left = inv_gen_add(&t, &ind)) < 0
             || (t.root = inv_gen_add(&t, &as)) < 0 )
          continue;
      }
      inv_gen_put(out, &t);
    }
  }
  free(args), free(callees);
}
/* a call (class 2 opcodes 31, 59): crunch's call branch: the function operand crunched, inst of the call's rules
   printed the call, then the arguments' stack pop (emit_stack_pop 00474913: sp += bytes through inst of
   rules_by_opcode[52], one line; or the ".STK" note of an internal function; or none, the pop pending); the node after:
   the result's register (backend_select_result_rule 0047054a for the result's class: its aux), 4 for a void result
   (or a statement's call), 19 a result in memory.  The call's value its argument bytes (the pop's constant).
   O(2 pops x 2 opcodes x the lines x inst_generate's cost) time, O(INV_GEN_TREES trees) memory */
extern void *__cdecl select_result_rule_generate(int type_class, int *requires_nonregister_path) __asm__("FUN_0047054a");
extern int branch_always_code_generate __asm__("DAT_004bc814");
extern int condition_code_map_generate[] __asm__("DAT_004bd460");
extern int condition_never_code_generate __asm__("DAT_004bc790");
static void call_parts(char (*lines)[INV_LINE], int count, const InvGenTree *after, int at, const InvGenState *state, InvGenSet *out, int depth)
{
  const InvGenNode *a = &after->node[at];
  InvGenTree *ys = malloc(sizeof(InvGenTree) * INV_GEN_TREES), *pops = malloc(sizeof(InvGenTree) * 8);
  unsigned int result_classes = 0, memory_classes = 0;
  int c, pop, opcodes[2] = {31, 59}, o, s, total;
  if ( !ys || !pops )
  {
    free(ys), free(pops);
    return;
  }
  if ( a->opcode == 10 )
    for ( c = 0; c < 32; ++c )
    {
      int nonregister = 0;
      const unsigned char *rule = select_result_rule_generate(c, &nonregister);
      if ( rule && !nonregister && rule[6] == a->value )
        result_classes |= 1u << c;
    }
  else if ( a->opcode == 4 || a->opcode == 19 || a->opcode == -1 )
    result_classes = 0xffffffffu;   /* (void or a statement's call, a result in memory; an open view: any) */
  for ( c = 0; c < 32; ++c )
  {
    /* (59, a hidden result's call: crunch (00421eaf_crunch.c 1023-1050) makes it only for a result not void whose class
       needs backend_select_result_rule's non-register path; the void class (1) and the register ones never) */
    int nonregister = 0;
    if ( c != 1 && select_result_rule_generate(c, &nonregister) && nonregister )
      memory_classes |= 1u << c;
  }
  if ( inv_rules_off("call_hidden_result_classes") )
    memory_classes = 0xffffffffu;
  for ( pop = 0; pop < 2 && result_classes; ++pop )
  {
    int bytes = 0, end = count - pop;
    char name[INV_LINE];
    if ( end < 1 )
      continue;
    if ( sscanf(lines[end - 1], "\t%*[BJ]SR\t%255s", name) == 1 && inv_inst_helper(name, 0, 0) )
      continue;   /* (an internal function inst's template calls (inv_inst_helper): no call node's) */
    if ( pop )
    {
      /* the pop: sp += bytes (ASSIGN-add of REG A7 and a constant) */
      int np = inv_inst_generate(parent_rules_crunch[52], lines + end, 1, state, pops, 8, &total), k;
      for ( k = 0, bytes = -1; k < np; ++k )
      {
        const InvGenNode *r = &pops[k].node[pops[k].root];
        if ( r->left >= 0 && r->right >= 0 && pops[k].node[r->left].opcode == 10 && pops[k].node[r->left].value == 15 && pops[k].node[r->right].opcode == 8 )
          bytes = pops[k].node[r->right].value;
      }
      /* (emit_stack_pop 00474913 adds the call's bytes to the pending ones and pops them all: its own the rest) */
      if ( bytes < 0 || (bytes -= state->pending_pop) < 0 )
        continue;
    }
    for ( o = 0; o < 2; ++o )
      for ( s = 0; s < end; ++s )
      {
        int ny = parent_rules_crunch[opcodes[o]] ? inv_inst_generate(parent_rules_crunch[opcodes[o]], lines + s, end - s, state, ys, INV_GEN_TREES, &total) : 0, y;
        for ( y = 0; y < ny; ++y )
        {
          InvGenSet *with = malloc(sizeof(InvGenSet));
          int k;
          if ( !with )
            continue;
          ys[y].node[ys[y].root].value = bytes;
          ys[y].node[ys[y].root].classes &= result_classes & (opcodes[o] == 59 ? memory_classes : 0xffffffffu);
          if ( ys[y].node[ys[y].root].classes && s > 0 )
            inline_call(lines, s, &ys[y], opcodes[o], state, out, depth);
          if ( ys[y].node[ys[y].root].classes )
          {
            with->count = with->total = 0;
            operands_before(lines, s, &ys[y], state, with, depth);
            for ( k = 0; k < with->count; ++k )
            {
              const InvGenTree *w = &with->tree[k];
              const InvGenNode *call = &w->node[w->root];
              if ( opcodes[o] != 59 )
              {
                inv_gen_put(out, w);
                continue;
              }
              /* a result in memory (59: the hidden result's address its right operand, an assignment's destination
                 cloned, loaded by inst's pending register rule): the call before is 31 of the function, and the
                 assignment whose destination it is prints nothing more (crunch: the same expression, the node its
                 left copy): ASSIGN(INDIRECT(address), call).  The bare call is no preimage of its own: crunch
                 (00421eaf_crunch.c 1030-1050) takes a 31 call whose result class needs the non-register path only
                 as the right of ASSIGN to an INDIRECT (else ccm_template_error "bad non-register return"), and
                 remove_sides (00457e30_remove_sides.c 553-571) has made any other such call that assignment, to
                 make_temporary's anonymous temporary (traced: the original compiler trace
                 analysis/phase12/traces/hidden-result-v1.txt: `modf(x, deg);` LEA of the frame temporary into A1) */
              if ( call->left >= 0 && call->right >= 0 )
              {
                InvGenTree x, a;
                InvGenNode c = *call, ind, as;
                x.count = 0, x.after = -1;
                c.opcode = 31, c.right = -1;
                if ( (c.left = inv_gen_graft(&x, w, call->left)) < 0 || (x.root = inv_gen_add(&x, &c)) < 0 )
                  continue;
                if ( inv_rules_off("call_hidden_result_assigned") )
                  inv_gen_put(out, &x);
                memset(&ind, 0, sizeof(ind)), memset(&as, 0, sizeof(as));
                a.count = 0, a.after = -1;
                ind.opcode = 19, ind.classes = c.classes, ind.sign = as.sign = -1, ind.right = as.right = -1;
                as.opcode = 51, as.classes = c.classes;
                if ( (ind.left = inv_gen_graft(&a, w, call->right)) < 0 || (as.left = inv_gen_add(&a, &ind)) < 0 || (as.right = inv_gen_graft(&a, &x, x.root)) < 0
                     || (a.root = inv_gen_add(&a, &as)) < 0 )
                  continue;
                inv_gen_put(out, &a);
              }
            }
          }
          free(with);
        }
      }
  }
  free(ys), free(pops);
}

/* (diagnostics, INV_GEN_BRANCH=1: the preimages each branch of crunch_lines adds, with the lines and the view after) */
char *getenv(const char *name);
int write(int fd, const void *buffer, unsigned int size);
static void branch_note(const char *branch, char (*lines)[INV_LINE], int count, const InvGenTree *after, int at, const InvGenSet *set, int from)
{
  static int on = -1;
  char text[1400], tree[500];
  int k, m;
  if ( on < 0 )
    on = getenv("INV_GEN_BRANCH") != 0;
  if ( !on )
    return;
  for ( k = from; k < set->count; ++k )
  {
    m = snprintf(text, sizeof(text), "BRANCH %s (%d lines", branch, count);
    if ( count )
      m += snprintf(text + m, sizeof(text) - (unsigned int)m, " [%.40s]..[%.40s]", lines[0], lines[count - 1]);
    inv_gen_tree_text(after, at, tree, sizeof(tree)), m += snprintf(text + m, sizeof(text) - (unsigned int)m, ") after %.200s", tree);
    inv_gen_tree_text(&set->tree[k], set->tree[k].root, tree, sizeof(tree)), snprintf(text + m, sizeof(text) - (unsigned int)m, " -> %.400s\n", tree);
    write(2, text, (unsigned int)strlen(text));
  }
}
/* An inst call that printed no line: a unary node (class flag 0x20) of a rule with an empty template (rputs 0046f698
   prints nothing): crunch's in-place register conversion, 25 normalized to 30 (00421eaf: register_class_conversion of two
   classes, the operand loaded by ccm_make_register_load, the node left in that register).  Traced:
   the original compiler trace analysis/phase12/traces/narrowing-register-v1.txt (`DIVS.L #9,D0` then inst of
   30 with rule 0x4B1C50, "rputs: " empty, `MOVE.B D0,_Note_index`).  The node in the after view's register r: the first
   rule of the opcode's list with an empty template, no temporaries, the node's class and a left list taking REG r for a
   class other than the node's (a conversion changes the class); an earlier rule taking it so first (inst's first fit);
   every line the operand's (operands_before), then unnormalized.  O(opcodes x rules x lines) */
static void empty_conversions(char (*lines)[INV_LINE], int count, const InvGenTree *after, int at, const InvGenState *state, InvGenSet *set, int depth)
{
  int op, p, e;
  if ( !ends_built )
    build_ends();
  for ( op = 0; op < 98; ++op )
  {
    InvRule **list = (InvRule **)parent_rules_crunch[op];
    if ( !op_empty[op] || !list || !(class_flags_crunch[op] & 0x20) )
      continue;
    for ( p = 0; list[p]; ++p )
    {
      const InvRule *rule = list[p];
      InvGenTree y;
      InvGenNode n, operand;
      int l, from;
      if ( !rule->template_10 || *rule->template_10 || rule->temporary_selector_07 || !(rule->type_class_mask_00 & after->node[at].classes) )
        continue;
      memset(&operand, 0, sizeof(operand)), memset(&n, 0, sizeof(n));
      operand.opcode = 10, operand.value = after->node[at].value, operand.classes = 0xffffffffu, operand.sign = -1, operand.left = operand.right = -1;
      n.opcode = op, n.classes = rule->type_class_mask_00 & after->node[at].classes & ~(1u << 19), n.sign = -1, n.right = -1, n.rule = rule;
      y.count = 0, y.after = -1;
      if ( (l = inv_gen_add(&y, &operand)) < 0 )
        continue;
      y.node[l].classes = inv_backend_match_operand_rule_list_accepts(rule->left_rules_08, &y, l) & ~n.classes;
      y.node[l].list = rule->left_rules_08;
      for ( e = 0; e < p && n.classes; ++e )
        if ( !list[e]->temporary_selector_07
             && !(y.node[l].classes & ~inv_backend_match_operand_rule_list_accepts(list[e]->left_rules_08, &y, l)) )
          n.classes &= ~list[e]->type_class_mask_00;   /* (inst's first fit) */
      if ( !y.node[l].classes || !n.classes )
        continue;
      n.left = l;
      if ( (y.root = inv_gen_add(&y, &n)) < 0 )
        continue;
      operand.classes = n.classes;   /* (the view after: the operand's register in the node's type) */
      y.after = inv_gen_add(&y, &operand);
      if ( y.after < 0 || !inv_gen_meets(&y, y.after, after, at) )
        continue;
      from = set->count;
      operands_before(lines, count, &y, state, set, depth);
      unnormalized(set, from, state);
      branch_note("empty", lines, count, after, at, set, from);
    }
  }
}

/* inst 0044db64 under the caller's request flag 1 (a condition: crunch's flag 1 passed on) leaves a node whose rule has a
   condition code (aux, opcode_dependent_aux) as that code (5, its aux) instead of its left operand: the instruction's
   own flags are the test, no TST.  So under a condition the tree inst made of an operation's rules (not a push, a
   comparison or a test, after_form's own) meets the code its rule gives too.  An AND tested crunch made 66 (BTST's rules)
   falls back to it when no BTST rule fits (inst at 575: the node 83 again, crunched with flags 1 | 8, so no 66 again).
   Traced: the original compiler trace analysis/phase12/traces/and-cached-v1.txt (`MOVE.L (A1),D0 ; AND.L D1,D0 ;
   BNE`: inst of 66 with no fit, crunch of 83 with flags 9, inst of 69 with flags 1).  The view's index in y, or -1.  O(1) */
static int request_value_after(InvGenTree *y)
{
  const InvGenNode *root = &y->node[y->root];
  const InvRule *rule = (const InvRule *)root->rule;
  InvGenNode n;
  if ( !rule || !rule->opcode_aux_06 || root->opcode == 33 || root->opcode == 34 || root->opcode == 64 || root->opcode == 65
       || root->opcode == 66 )
    return -1;
  /* (an assignment operator's destination its rule takes only loaded, a pending load: inst 0044db64 at 647-654 then
     sets replace_assignment_with_register and the node becomes a store of that register (790), no condition code;
     `*p &= y` tested is AND.L D1,(A1), traced) */
  if ( (class_flags_crunch[root->opcode] & 0x44) == 0x44 && root->left >= 0
       && !(y->node[root->left].classes & inv_backend_match_operand_rule_list_accepts(rule->left_rules_08, y, root->left)) )
    return -1;
  memset(&n, 0, sizeof(n));
  n.opcode = 5, n.value = rule->opcode_aux_06, n.classes = root->classes, n.sign = -1, n.left = n.right = -1;
  return inv_gen_add(y, &n);
}

/* crunch's floating literal (00421eaf at the end, 1432-1446): a floating constant node not a frame offset, under
   literal_fold_mode (DAT_004ae81c: 1 every context, 2 none of a statement's (4) or an assignment's (51); this target's
   no-FPU tables set 2), becomes the read of its float_constant_label 0044146f (a label in the const section holding its
   words, make_symbol_value).  So a read of a constant address the image holds words at (the label has no symbol there:
   the core's DATA rows), of a float or double class, in a parent's context, is that literal too: a CONST of form 'L', a
   float's bits or a double's high and low words.  Traced: the original compiler trace
   analysis/phase12/traces/float-literal-v1.txt (`crunch node 8 context 74` writes `DC.L 0x404E0000,0`, then `PEA _10`).
   O(the after tree's nodes) */
static int parent_of(const InvGenTree *t, int i, int at)
{
  int p;
  if ( i < 0 )
    return -1;
  if ( t->node[i].left == at || t->node[i].right == at )
    return i;
  if ( (p = parent_of(t, t->node[i].left, at)) >= 0 )
    return p;
  return parent_of(t, t->node[i].right, at);
}
/* (node at the destination of an assignment (51) of t: crunch_node_operands 004250d5 crunches an assignment's left
   with request flag 16, under which find_reused_register 00484db6 does not search (skip_search), so no reused value
   stands there: `MOVE.L (A4),D0` with D0 holding Int[4] is no store to Int[4] (the recorded example's `(temp - Int[3] -
   Int[4]) * 3600.0`; the recorded example).  Traced: the original compiler trace
   analysis/phase12/traces/destination-unreused-v1.txt (switch crunch_destination_unreused).  O(nodes)) */
static int assignment_destination(const InvGenTree *t, int at)
{
  int p = parent_of(t, t->root, at);
  return p >= 0 && t->node[p].opcode == 51 && t->node[p].left == at && !inv_rules_off("crunch_destination_unreused");
}
static void floating_literals(const InvGenTree *after, int at, InvGenSet *set)
{
  const InvGenNode *a = &after->node[at], *c;
  unsigned int words[2];
  int p, k;
  if ( a->opcode != 19 || a->left < 0 || !(a->classes & 0x300u) || !literal_fold_mode_crunch )
    return;
  c = &after->node[a->left];
  if ( c->opcode != 8 || c->form != '0' || (c->flags & 8) || !inv_gen_literal_words((unsigned int)c->value, words) )
    return;
  p = parent_of(after, after->root, at);
  if ( literal_fold_mode_crunch != 1 && (p < 0 || after->node[p].opcode == 4 || after->node[p].opcode == 51) )
    return;
  for ( k = 8; k <= 9; ++k )
    if ( a->classes & 1u << k )
    {
      InvGenTree x;
      InvGenNode n;
      memset(&n, 0, sizeof(n));
      n.opcode = 8, n.form = 'L', n.classes = 1u << k, n.sign = -1, n.left = n.right = -1;
      n.value = (int)words[0], n.value2 = k == 9 ? (int)words[1] : 0;
      x.count = 0, x.after = -1, x.root = inv_gen_add(&x, &n);
      if ( x.root >= 0 )
        inv_gen_put(set, &x);
    }
}

/* the (start, opcode, auxiliary flag) triples whose inst preimages are none, per (lines, count, busy registers, rule
   mode) while one outermost generation runs: a crunch part asks every triple of its lines again for each after
   subtree, inst's memo answering an empty one alike (inv_inst_generate_flags keys the same), so a triple found empty
   is not asked again.  The bits (start x 98 + opcode) x 2 + flag.  O(log keys) the lookup, O(1) a triple */
typedef struct
{
  char (*lines)[INV_LINE];
  int count, mode;
  unsigned int busy;
  InvGenState state;   /* (its blocked registers, known flag and wanted register: inv_gen_state_order) */
  unsigned char none[];
} CrunchNone;
static int compare_none(const void *a, const void *b)
{
  const CrunchNone *x = a, *y = b;
  int order;
  if ( x->lines != y->lines || x->count != y->count )
    return x->lines != y->lines ? (x->lines < y->lines ? -1 : 1) : x->count - y->count;
  if ( x->busy != y->busy )
    return x->busy < y->busy ? -1 : 1;
  if ( (order = inv_gen_state_order(&x->state, &y->state)) )
    return order;
  return x->mode - y->mode;
}
/* the empty triples' bits of these lines (a new entry all clear), 0 none to be had.  O(log keys) */
static unsigned char *none_bits(char (*lines)[INV_LINE], int count, const InvGenState *state)
{
  CrunchNone key, *entry, **slot;
  key.lines = lines, key.count = count, key.busy = state->busy, key.mode = rule_mode_crunch;
  key.state = *state;
  if ( (slot = tfind(&key, &crunch_none, compare_none)) )
    return (*slot)->none;
  if ( !(entry = calloc(1, (unsigned int)sizeof(CrunchNone) + ((unsigned int)count * 98u * 2u + 7u) / 8u)) )
    return 0;
  *entry = key;
  if ( !(slot = tsearch(entry, &crunch_none, compare_none)) || *slot != entry )
    return free(entry), slot ? (*slot)->none : 0;
  return entry->none;
}
/* inst's preimages of op's rules on lines + s, an empty triple not asked again (none_bits; the rule mode the bits'
   own).  O(1) a known empty one, else inv_inst_generate_flags' cost */
static int inst_unless_none(unsigned char *none, int mode, int op, unsigned int flags, char (*lines)[INV_LINE], int s, int count,
                            const InvGenState *state, InvGenTree *out, int *total)
{
  unsigned int bit = ((unsigned int)s * 98u + (unsigned int)op) * 2u + (flags ? 1u : 0u);
  int n;
  if ( none && mode == rule_mode_crunch && (none[bit >> 3] & 1u << (bit & 7)) )
    return *total = 0, 0;
  n = inv_inst_generate_flags(parent_rules_crunch[op], flags, lines + s, count - s, state, out, INV_GEN_TREES, total);
  if ( none && mode == rule_mode_crunch && !n && !*total )
    none[bit >> 3] |= (unsigned char)(1u << (bit & 7));
  return n;
}

/* crunch's register contents inside one expression (switch crunch_tracked_in_expression): inst's load of a register
   (link 4, load 0044d0f0) has track_register_expression 00484304 note the loaded node, and a later operand of the same
   crunch equal to it is that register, find_reused_register 00484db6, no line (the recorded example's `NC[2] & NC[1]`:
   MOVE.L (A4),A0 / MOVE.B 2(A0),D0 / AND.B 1(A0),D0; the recorded example's `line_ascii[k]` and `line_ascii[k + 1]`
   through one zero extension of k in D1; traced: the original compiler trace
   analysis/phase12/traces/tracked-in-expression-v1.txt).  The outermost generation's lines: each run of lines writing
   one register alone, read by load's inverse as that register's load, the register and the line after the run; an
   operand with no lines at a line past a run of its register (no other write between) reads that load's value. */
#define CRUNCH_TRACKED 16
static char (*tracked_base)[INV_LINE];
static int tracked_count, ntracked;
static struct { int reg, end; InvGenTree value; } tracked[CRUNCH_TRACKED];
/* (the runs and their loads' first preimage.  O(lines + the runs' load generations)) */
static void tracked_loads(char (*lines)[INV_LINE], int count, const InvGenState *state)
{
  static InvGenTree xs[4];
  unsigned int rd, wr, rp, wp;
  int k, a, load, call, total;
  tracked_base = lines, tracked_count = count, ntracked = 0;
  if ( inv_rules_off("crunch_tracked_in_expression") )
    return;
  for ( k = 0; k < count && ntracked < CRUNCH_TRACKED; k = a )
  {
    int r = -1, n;
    for ( a = k; a < count && inv_split_calls_line_registers(lines[a], &rd, &wr, &rp, &wp, &load, &call) >= 0 && !call
                 && wr && !(wr & (wr - 1)) && (r < 0 || wr == 1u << r) && !strchr(lines[a], '-') && !(strstr(lines[a], ",(") || strstr(lines[a], ",%"));
          ++a )
      r = __builtin_ctz(wr);
    if ( a == k )
    {
      ++a;
      continue;
    }
    if ( r >= 0 && r < 16 && (n = inv_load_generate(r, lines + k, a - k, state, xs, 4, &total)) > 0 && xs[0].root >= 0
         && xs[0].node[xs[0].root].opcode != 10 )
      tracked[ntracked].reg = r, tracked[ntracked].end = a, inv_gen_copy(&tracked[ntracked++].value, &xs[0]);
    if ( getenv("INV_TRACKED_DEBUG") )
    {
      /* (diagnostics: each run and whether its load was taken) */
      char text[INV_LINE + 80];
      extern int write(int fd, const void *buffer, unsigned int size);
      snprintf(text, sizeof(text), "TRACKED run [%d, %d) r %d tracked %d: %s", k, a, r, ntracked, lines[k]);
      if ( !strchr(text, '\n') )
        strcat(text, "\n");
      write(2, text, (unsigned int)strlen(text));
    }

  }
}
/* (the tracked value of register r at an operand whose lines would start at `lines`: the last run of r ending at or
   before it with no write of r after; -1 none.  O(tracked + lines)) */
static int tracked_value(char (*lines)[INV_LINE], int r)
{
  unsigned int rd, wr, rp, wp;
  int k, best = -1, at, g, load, call;
  if ( !tracked_base || lines < tracked_base || lines > tracked_base + tracked_count )
    return -1;
  at = (int)(lines - tracked_base);

  for ( k = 0; k < ntracked; ++k )
    if ( tracked[k].reg == r && tracked[k].end <= at && (best < 0 || tracked[k].end > tracked[best].end) )
      best = k;
  for ( g = best >= 0 ? tracked[best].end : at; best >= 0 && g < at; ++g )
    if ( inv_split_calls_line_registers(tracked_base[g], &rd, &wr, &rp, &wp, &load, &call) < 0 || (wr >> r & 1) || call )
      return -1;
  return best;
}

/* (t's subtree i into out, each register leaf a tracked load's value at `lines` (tracked_value) replaced by it; *changed
   counts them; -1 full.  O(nodes)) */
static int with_tracked(InvGenTree *out, const InvGenTree *t, int i, char (*lines)[INV_LINE], int *changed)
{
  const InvGenNode *n = &t->node[i];
  InvGenNode c;
  int k;
  if ( n->opcode == 10 && n->value >= 0 && n->value < 16 && (k = tracked_value(lines, n->value)) >= 0
       && (tracked[k].value.node[tracked[k].value.root].classes & n->classes) )
  {
    int x = inv_gen_graft(out, &tracked[k].value, tracked[k].value.root);
    if ( x >= 0 )
      out->node[x].classes &= n->classes, ++*changed;
    return x;
  }
  c = *n;
  if ( n->left >= 0 && (c.left = with_tracked(out, t, n->left, lines, changed)) < 0 )
    return -1;
  if ( n->right >= 0 && (c.right = with_tracked(out, t, n->right, lines, changed)) < 0 )
    return -1;
  return inv_gen_add(out, &c);
}

/* the tracked values for another link's operand printing the lines at `lines` (inst's pushed operand of a helper's
   $x, load_slot): t with each register leaf an earlier run of the expression's own loads left replaced (with_tracked)
   into x; 1 when one was (switch crunch_tracked_in_lines).  O(nodes) */
int inv_crunch_tracked_variant(const InvGenTree *t, char (*lines)[INV_LINE], InvGenTree *x)
{
  int changed = 0;
  if ( !tracked_base || !ntracked || t->root < 0 || inv_rules_off("crunch_tracked_in_lines") )
    return 0;
  x->count = 0, x->after = -1;
  if ( (x->root = with_tracked(x, t, t->root, lines, &changed)) < 0 || !changed )
    return 0;
  inv_gen_keep_after(x, t);
  return 1;
}

/* one crunch call's lines in the rule mode it runs in (the node's preimages into set; self: the after subtree alone).
   O(starts x opcodes) inst lookups the first time per lines (none_bits after), plus the preimages' cost */
static void crunch_lines(char (*lines)[INV_LINE], int count, const InvGenTree *after, int at, const InvGenState *state, const InvGenTree *self,
                         InvGenSet *set, int depth)
{
  if ( !count )
  {
    /* no lines: the node as it is, or the value the register it is in holds (find_reused_register) */
    const InvGenNode *a = &after->node[at];
    floating_literals(after, at, set);   /* (first: the label's words a literal, before the read of its address) */
    inv_gen_put(set, self);
    if ( a->opcode == 5 && (a->value == branch_always_code_generate || a->value == condition_never_code_generate) )
    {
      /* a constant under a condition (flag 1): constant_condition (00421e60) made it the code always (nonzero) or
         never (0), no lines */
      InvGenTree x;
      InvGenNode c;
      memset(&c, 0, sizeof(c));
      c.opcode = 8, c.classes = 0xffffffffu, c.sign = -1, c.left = c.right = -1;
      c.form = a->value == branch_always_code_generate ? 'n' : '0', c.value = 0;
      x.count = 0, x.after = -1, x.root = inv_gen_add(&x, &c);
      inv_gen_put(set, &x);
    }
    if ( a->opcode == 10 && a->value >= 0 && a->value < 24 && inv_gen_reuse && inv_codexp_cached_set[a->value] && !assignment_destination(after, at) )
    {
      InvGenTree x;
      if ( inv_gen_reused_value(a->value, a->classes, &x) >= 0 )
        inv_gen_put(set, &x);
    }
    if ( tracked_base && ntracked && !assignment_destination(after, at) )
    {
      /* (the values the expression's own earlier loads left in its registers, the operand itself or one inside it, an
         address's index: crunch_tracked_in_expression) */
      InvGenTree x;
      int changed = 0;
      x.count = 0, x.after = -1;
      if ( (x.root = with_tracked(&x, self, self->root, lines, &changed)) >= 0 && changed )
        inv_gen_put(set, &x);
    }
  }
  else
  {
    InvGenTree *ys = malloc(sizeof(InvGenTree) * INV_GEN_TREES);
    char m[12];
    int s, op, total, mode = rule_mode_crunch;
    unsigned char *none = none_bits(lines, count, state);
    if ( !ends_built )
      build_ends();
    line_mnemonic(lines[count - 1], m);
    for ( s = 0; ys && s < count; ++s )
      for ( op = 0; op < 98; ++op )
      {
        int ny, y;
        if ( !parent_rules_crunch[op] || op == 31 || op == 59 || !op_can_end(op, m) )
          continue;
        ny = inst_unless_none(none, mode, op, 0, lines, s, count, state, ys, &total);
        for ( y = 0; y < ny; ++y )
        {
          const InvGenNode *r = &ys[y].node[ys[y].root];
          /* (an assignment under another opcode's rules is crunch's helper path alone, under the auxiliary flag: below) */
          if ( r->opcode == 51 && op != 51 )
            continue;
          /* (an assignment's view after: its destination, or the value it stored when inst replaced the node by it:
             node_replaced, its flags' conditions the caller's) */
          /* (inst's view after, after_form: an assignment of a register or constant to memory node_replaced's value; its
             other view by the caller's flags, request_value 1 / assignment_return 0x10 (inst 0044db64): the destination) */
          int replaceable = r->opcode == 51 && r->left >= 0 && r->right >= 0 && (ys[y].node[r->right].opcode == 10 || ys[y].node[r->right].opcode == 8)
                            && ys[y].node[r->left].opcode != 10 && !(ys[y].node[r->left].opcode == 19 && (ys[y].node[r->left].flags & 1));
          int coded = -1;
          if ( (ys[y].after >= 0 && inv_gen_meets(&ys[y], ys[y].after, after, at))
               || (replaceable && inv_gen_meets(&ys[y], r->left, after, at))
               || (after->node[at].opcode == 5 && (coded = request_value_after(&ys[y])) >= 0 && inv_gen_meets(&ys[y], coded, after, at)) )
          {
            if ( coded >= 0 )
              ys[y].after = coded;
            int from = set->count, k;
            operands_before(lines, s, &ys[y], state, set, depth);
            unnormalized(set, from, state);
            /* (an AND tested for a condition: crunch 00421eaf under request flag 1 without 8 makes 83 the condition
               opcode 66 when it has parent rules, before inst: so a 66 node is that AND; no front tree has 66) */
            for ( k = from, inv_gen_changed(set, from); k < set->count; ++k )
              if ( set->tree[k].node[set->tree[k].root].opcode == 66 )
                set->tree[k].node[set->tree[k].root].opcode = 83;
            if ( after->node[at].opcode == 5 )
              widened_ands(set, from), widened_tests(set, from);
            branch_note("direct", lines, count, after, at, set, from);
          }
          if ( (r->opcode == 64 || r->opcode == 65) && after->node[at].opcode == 5 )
          {
            /* a comparison (class flag 8): crunch made it 64 (+0x24 its opcode << 8), the condition its opcode
               ('V'..'[' = 86..91); after inst its code the selector's result (backend_lower_condition_selector
               00470323, of the right operand's class): the comparison and the right operand's classes back */
            int cc = 0, from = set->count, k;
            unsigned int classes = 0;
            if ( inv_backend_lower_condition_selector(after->node[at].value, &cc, &classes) && cc >= 86 && cc <= 91 && r->right >= 0
                 && (ys[y].node[r->right].classes & classes) )
            {
              unsigned int common;
              ys[y].node[r->right].classes &= classes;
              /* (both operands of one type: the usual arithmetic conversions, then crunch's narrowed_comparison converts
                 both to one integer class; so the left operand's classes are the right one's too, e.g. a constant
                 printed signed, CMP.B #-1, compares a signed char) */
              if ( r->left >= 0 && (common = ys[y].node[r->left].classes & ys[y].node[r->right].classes) )
                ys[y].node[r->left].classes = ys[y].node[r->right].classes = common;
              /* (and one signedness: a constant's printed sign, sds_replace 0046e0ad's format_number, is the compared
                 type's, so the other operand's too: its `sign` for the kinds) */
              if ( r->left >= 0 && ys[y].node[r->right].opcode == 8 && ys[y].node[r->right].sign >= 0 && ys[y].node[r->left].opcode != 8 )
                ys[y].node[r->left].sign = ys[y].node[r->right].sign;
              operands_before(lines, s, &ys[y], state, set, depth);
              for ( k = from, inv_gen_changed(set, from); k < set->count; ++k )
                set->tree[k].node[set->tree[k].root].opcode = cc;
              widened_tests(set, from);   /* (a narrow read compared with 0: its widened AND first) */
              branch_note("compare", lines, count, after, at, set, from);
            }
          }
          /* (the loads crunch makes itself, ccm_make_register_load 00421496: a node of a normalized opcode (its
             conversions, 00421eaf at 412-425), a node under an address register rule wanted (435), a condition value
             (5, 1184); another register's value is no crunch load) */
          int loaded_op = r->opcode == 51 && r->right >= 0 ? ys[y].node[r->right].opcode : -1;
          int crunch_load = loaded_op >= 0
                            && ((loaded_op < 98 && normalized_opcodes_crunch[loaded_op]) || loaded_op == 5
                                || (state->wanted >= 8 && state->wanted < 15 && r->left >= 0 && ys[y].node[r->left].value == state->wanted));
          if ( (r->opcode == 51 && r->left >= 0 && ys[y].node[r->left].opcode == 10 && r->right >= 0 && crunch_load
                && inv_gen_meets(&ys[y], r->left, after, at))
               || (r->opcode == 34 && ys[y].after >= 0 && inv_gen_meets(&ys[y], ys[y].after, after, at)) )
          {
            /* a node crunch loaded into a register (an address register rule on a simple address, a normalized
               conversion: ccm_make_register_load's ASSIGN(REG, node) crunched again): the node is the value */
            InvGenSet *loaded = malloc(sizeof(InvGenSet));
            int k, from = set->count;
            if ( loaded )
            {
              loaded->count = loaded->total = 0;
              operands_before(lines, s, &ys[y], state, loaded, depth);
              for ( k = 0; k < loaded->count; ++k )
              {
                InvGenTree x;
                x.count = 0, x.after = -1;
                const InvGenNode *w = &loaded->tree[k].node[loaded->tree[k].root];
                /* (34: a value under a condition tested, crunch's node 34 of its copy crunched again: the value) */
                if ( (x.root = inv_gen_graft(&x, &loaded->tree[k], w->opcode == 34 ? w->left : w->right)) >= 0 )
                  inv_gen_put(set, &x);
              }
              free(loaded);
              branch_note("loaded", lines, count, after, at, set, from);
            }
          }
        }
        if ( normalized_opcodes_crunch[op] )
        {
          /* the helper path: inst of op's rules on ASSIGN(L, op(...)) under the auxiliary flag (helper_parts) */
          ny = inst_unless_none(none, mode, op, 2, lines, s, count, state, ys, &total);
          for ( y = 0; y < ny; ++y )
          {
            const InvGenNode *r = &ys[y].node[ys[y].root];
            if ( r->opcode == 51 && r->right >= 0 && ys[y].node[r->right].opcode == op && ys[y].after >= 0
                 && inv_gen_meets(&ys[y], ys[y].after, after, at) )
            {
              int from = set->count;
              helper_parts(lines, s, &ys[y], state, set, depth, parent_of(after, after->root, at) >= 0
                                                                 || (temporary_register(&after->node[at], state)
                                                                     && !inv_rules_off("crunch_helper_register_view")));
              /* (a view a temporary register alone, its caller's operand read there: 412-430's helper path, the node
                 crunch's register load, its value the operation; the statement root's 600-630 leave the destination,
                 a variable's register or memory.  `D6 = (unsigned char) (... / ...)`: __dtoul, MOVE.B D0,D6, the
                 assignment's right operand crunched to D0; traced: the original compiler trace
                 analysis/phase12/traces/helper-register-view-v1.txt; the recorded example 30.0, 37.0; `(unsigned char) cnt`
                 as an unprototyped argument, __stoul then the outer conversion's own helper path, traced:
                 the original compiler trace analysis/phase12/traces/byte-cast-arg-v1.txt, the recorded example) */
              branch_note("helper", lines, count, after, at, set, from);
            }
          }
        }
      }
    free(ys);
    {
      int from = set->count;
      call_parts(lines, count, after, at, state, set, depth);
      branch_note("call", lines, count, after, at, set, from);
    }
  }
  if ( count && after->node[at].opcode == 10 && after->node[at].value >= 0 )
    empty_conversions(lines, count, after, at, state, set, depth);
  {
    /* an address-of (20): crunch crunches its operand (flag 16, context 20) and the node becomes the operand's address
       (the read's left: 19 not materialized), keeping its own type: so an address from a frame or a symbol is also
       20(INDIRECT(address)) (one level; the read's classes open) */
    int k, n0 = set->count;
    for ( k = 0; k < n0; ++k )
    {
      const InvGenTree *x = &set->tree[k];
      const InvGenNode *r = &x->node[x->root];
      if ( r->opcode == 12 || r->opcode == 13 || (r->opcode == 72 && r->left >= 0 && r->right >= 0
                                                    && (x->node[r->left].opcode == 10 || x->node[r->right].opcode == 10)) )
      {
        InvGenTree y;
        InvGenNode ind, adr;
        memset(&ind, 0, sizeof(ind)), memset(&adr, 0, sizeof(adr));
        y.count = 0, y.after = -1;
        /* (take_address 0048ae77 returns a read's address itself; make_address_node 0048ae42 builds 20 over a structure
           (base code 10, class 19): a structure temporary's address) */
        ind.opcode = 19, ind.classes = 1u << 19, ind.sign = adr.sign = -1, ind.right = adr.right = -1;
        adr.opcode = 20, adr.classes = r->classes;
        if ( (ind.left = inv_gen_graft(&y, x, x->root)) >= 0 && (adr.left = inv_gen_add(&y, &ind)) >= 0 && (y.root = inv_gen_add(&y, &adr)) >= 0 )
          inv_gen_put(set, &y);
      }
    }
  }
  if ( after->node[at].opcode == 5 && depth < 12 )
  {
    /* a test (18) of a condition: crunch's test_condition (00421e02) crunches its operand under flag 1 and takes the
       condition code it leaves, through condition_code_map (DAT_004bd... the negation, +0x24 bit 0) when negated: so
       18(X) for each X whose code after is the same (value 0 of the test) or one the map gives this code (value 1) */
    InvGenSet *inner = malloc(sizeof(InvGenSet));
    int negated, k, w;
    for ( negated = 0; inner && negated < 2; ++negated )
      for ( w = 0; w < 32; ++w )
      {
        InvGenTree cc;
        InvGenNode c = after->node[at];
        if ( negated ? condition_code_map_generate[w] != after->node[at].value || w == after->node[at].value : w != 0 )
          continue;
        inner->count = inner->total = 0;
        if ( !negated )
        {
          /* (the same code: the preimages of this very part found so far) */
          for ( k = 0; k < set->count; ++k )
            inv_gen_put(inner, &set->tree[k]);
        }
        else
        {
          c.value = w, c.left = c.right = -1;
          cc.count = 0, cc.after = -1, cc.root = inv_gen_add(&cc, &c);
          crunch_part(lines, count, &cc, cc.root, state, inner, depth + 1, 0);
        }
        for ( k = 0; k < inner->count; ++k )
        {
          InvGenTree x;
          InvGenNode t;
          if ( inner->tree[k].node[inner->tree[k].root].opcode == 18 )
            continue;   /* (no test of a test) */
          memset(&t, 0, sizeof(t));
          t.opcode = 18, t.classes = after->node[at].classes, t.sign = -1, t.value = negated, t.right = -1;
          x.count = 0, x.after = -1;
          if ( (t.left = inv_gen_graft(&x, &inner->tree[k], inner->tree[k].root)) >= 0 && (x.root = inv_gen_add(&x, &t)) >= 0 )
            inv_gen_put(set, &x);
        }
      }
    free(inner);
  }
}

/* two preimages the same (inv_gen_put's test) */
static int same_preimage(const InvGenTree *u, const InvGenTree *t)
{
  return inv_gen_same(u, u->root, t, t->root, 1) && (u->after < 0) == (t->after < 0) && (u->after < 0 || inv_gen_same(u, u->after, t, t->after, 0));
}

/* a crunch call's part: crunch 00421eaf under opt_78 runs a call whose node reads a volatile object (reads_volatile
   00485fd4), the rule mode 0 before (get_state 00439914), in rule mode 1 (set_rule_mode 004398e0 around it: the rule
   tables select_rule_mode_tables 0046770c switches, e.g. no CLR for a volatile store); so, in code order, the lines in
   the mode before (the node reads no volatile object: reads 1) and, when the call may switch (`branch`: no caller's
   test covers the node, inv_gen_reads_visible), in mode 1 (reads 2); a tree both modes give is either (reads 0).
   Memoized per (lines, after, mode, branch, busy registers).  O(2 crunch_lines + |A| |B| tree size) per part */
/* The parser's operand order of a commutative node with a constant (make_binary_folded 0040c91a, every binary node the
   front end builds): a constant first operand swapped second, then the constant order: a product's constant first; a
   sum's first when its magnitude passes add_constant_first_threshold (DAT_004ae820); &, ^, | first unless
   keep_single_bit_constant_second (DAT_004ae82c) keeps a single-bit constant (or its complement) second; a frame
   offset (flag 8) stays second.  A preimage node in the other order is no tree the front end gives crunch.  O(nodes) */
extern int add_constant_first_threshold_crunch __asm__("DAT_004ae820");
extern char keep_single_bit_constant_second_crunch __asm__("DAT_004ae82c");
static int single_bit(unsigned int x)
{
  return x && !(x & (x - 1));
}
static int constant_order_fits(InvGenTree *t)
{
  int k;
  for ( k = 0; k < t->count; ++k )
  {
    InvGenNode *n = &t->node[k];
    const InvGenNode *l, *r, *c;
    int op = n->opcode, first;
    if ( op == 51 && n->left >= 0 && n->right >= 0 && (t->node[n->right].opcode == 83 || t->node[n->right].opcode == 84 || t->node[n->right].opcode == 85) )
    {
      /* (an assignment's value is of its type: make_assignment 0040f033 converts it (convert_for_assignment to the
         left operand's type), and backend_convert_expression_type 00489c3c at 374-389 narrows a binary value by
         rebuilding it in the destination's type: the integer classes the order left the operation (its operands after
         it in the tree) are the assignment's and its destination's.  Traced: the original compiler trace
         analysis/phase12/traces/and-order-v1.txt: `-2 & m` stored to a short is BCLR #0 (the constant -2 second), to an
         unsigned short MOVE.W #0xFFFE,D0 ; AND.W D1,D0) */
      unsigned int common = n->classes & t->node[n->right].classes & t->node[n->left].classes & 0xfcu;
      if ( common )
        n->classes = (n->classes & ~0xfcu) | common, t->node[n->left].classes = (t->node[n->left].classes & ~0xfcu) | common;
      continue;
    }
    if ( (op != 72 && op != 74 && op != 83 && op != 84 && op != 85) || n->left < 0 || n->right < 0 )
      continue;
    l = &t->node[n->left], r = &t->node[n->right];
    if ( (l->opcode == 8) == (r->opcode == 8) )
      continue;   /* (no constant, or two) */
    c = l->opcode == 8 ? l : r;
    if ( c->flags & 8 )
    {
      /* a frame offset stays second (frame_off 00455426 builds A7 + offset) */
      if ( l == c )
        return 0;
      continue;
    }
    if ( c->form != '0' )
      continue;   /* (a bit form: not the plain constant the order is about) */
    if ( op == 74 )
      first = 1;
    else if ( op == 72 )
      first = (c->value < 0 ? -(unsigned int)c->value : (unsigned int)c->value) > (unsigned int)add_constant_first_threshold_crunch;
    else
    {
      /* (the constant's value in the node's type: a conversion folded it there, e.g. an assignment's to an unsigned
         short makes -2 0xFFFE, whose complement is no single bit; the node's integer classes the order fits, the others
         dropped: the front end's constant is that class's value: backend_convert_expression_type 00489c3c at 374-389
         narrows a binary node by converting its operands and rebuilding it with make_binary_folded, whose constant
         order then takes the converted constant; traced: analysis/phase12/traces/and-order-v1.txt) */
      int cls;
      unsigned int fitting = 0;
      for ( cls = 2; cls <= 7; ++cls )
      {
        unsigned int v = (unsigned int)c->value, bits = cls < 4 ? 8u : cls < 6 ? 16u : 32u;
        int f;
        if ( !(n->classes & 1u << cls) )
          continue;
        if ( bits < 32 )
          v = (cls & 1) ? v & ((1u << bits) - 1) : (unsigned int)((int)(v << (32 - bits)) >> (32 - bits));
        f = !keep_single_bit_constant_second_crunch || (!single_bit(v) && !single_bit(~v));
        if ( f == (l->opcode == 8) )
          fitting |= 1u << cls;
      }
      if ( !(n->classes & 0xfcu) )
      {
        if ( (!keep_single_bit_constant_second_crunch || (!single_bit((unsigned int)c->value) && !single_bit(~(unsigned int)c->value))) != (l->opcode == 8) )
          return 0;
        continue;
      }
      if ( !fitting )
        return 0;
      n->classes = (n->classes & ~0xfcu) | fitting;
      if ( t->node[l->opcode == 8 ? n->left : n->right].classes & fitting )
        t->node[l->opcode == 8 ? n->left : n->right].classes &= fitting | ~0xfcu;   /* (the constant of the node's class) */
      continue;
    }
    if ( first != (l->opcode == 8) )
      return 0;
  }
  return 1;
}
/* one crunch part's preimages into out, memoized per (lines, count, the after subtree, the rule mode, the busy
   registers) while one outermost generation runs (the memo packed: inv_gen_pack, its after up to its count).
   O(log memo x the after's nodes) a hit, else crunch_lines' cost */
static int crunch_part(char (*lines)[INV_LINE], int count, const InvGenTree *after, int at, const InvGenState *state, InvGenSet *out, int depth,
                       int branch)
{
  CrunchMemo key, *memo, **slot;
  InvGenSet *set;
  int k;
  int saved_opcode = inv_gen_part_parent_opcode, parent;
  unsigned int saved_classes = inv_gen_part_parent_classes;
  if ( depth > 12 || at < 0 )
    return 0;
  parent = parent_of(after, after->root, at);
  if ( parent >= 0 && after->node[parent].opcode == 51 && after->node[parent].right == at && after->node[parent].left >= 0
       && temporary_register(&after->node[after->node[parent].left], state) )
    parent = parent_of(after, after->root, parent);   /* (crunch's register load of the operand: its operation's place) */
  if ( parent >= 0 )
    inv_gen_part_parent_opcode = after->node[parent].opcode, inv_gen_part_parent_classes = after->node[parent].classes;   /* (the
                    part's place: inverse_gen's narrowing_read_conversion; none known, the caller's: load_slot's) */
  key.destination = assignment_destination(after, at);
  key.lines = lines, key.count = count, key.hash = inv_gen_hash(after, at);
  key.after.count = 0, key.after.after = -1, key.after.root = inv_gen_graft(&key.after, after, at);
  key.mode = rule_mode_crunch, key.branch = branch = branch && opt_78_crunch && !rule_mode_crunch, key.busy = state->busy;
  key.state = *state;
  if ( (slot = tfind(&key, &crunch_memo, compare_memo)) )
  {
    const char *packed = (*slot)->trees;
    ++inv_gen_calls[1];
    for ( k = 0; packed && k < (*slot)->n; ++k, packed += inv_gen_size((const InvGenTree *)packed) )
      inv_gen_put(out, (const InvGenTree *)packed);
    inv_gen_part_parent_opcode = saved_opcode, inv_gen_part_parent_classes = saved_classes;
    return (*slot)->n;
  }
  if ( !(set = malloc(sizeof(InvGenSet))) )
  {
    inv_gen_part_parent_opcode = saved_opcode, inv_gen_part_parent_classes = saved_classes;
    return 0;
  }
  ++inv_gen_calls[0];
  set->count = set->total = 0;
  crunch_lines(lines, count, after, at, state, &key.after, set, depth);
  if ( count && tracked_base && ntracked && !assignment_destination(after, at) && !inv_rules_off("crunch_tracked_in_lines") )
  {
    /* (an operand printing lines whose register leaf, read and not written by them, a run of the expression's own
       earlier load left: find_reused_register 00484db6 gave the operand's index that register, `H_ZoneB[comp] *
       H_ZoneB[comp]` pushes 0(A2,D0.L*8) twice after one MOVE.L (A5),D0 (the recorded example 8, 19, 30); traced:
       the original compiler trace analysis/phase12/traces/tracked-index-v1.txt; crunch_tracked_in_expression's
       for an operand with no lines) */
    int n0 = set->count;
    for ( k = 0; k < n0; ++k )
    {
      InvGenTree x;
      if ( inv_crunch_tracked_variant(&set->tree[k], lines, &x) )
        inv_gen_put(set, &x);
    }
  }
  if ( branch )
  {
    InvGenSet *in_mode_1 = malloc(sizeof(InvGenSet));
    char both[INV_GEN_TREES];
    int n0 = set->count, j;
    if ( in_mode_1 )
    {
      in_mode_1->count = in_mode_1->total = 0;
      set_rule_mode_crunch(1);
      crunch_lines(lines, count, after, at, state, &key.after, in_mode_1, depth);
      set_rule_mode_crunch(0);
      memset(both, 0, sizeof(both));
      for ( k = 0; k < in_mode_1->count; ++k )
      {
        InvGenTree *v = &in_mode_1->tree[k];
        for ( j = 0; j < n0 && !same_preimage(&set->tree[j], v); ++j )
          ;
        if ( j < n0 )
          both[j] = 1;
        else
          v->node[v->root].reads = 2, inv_gen_put(set, v);
      }
      for ( j = 0; j < n0; ++j )
        set->tree[j].node[set->tree[j].root].reads = both[j] ? 0 : 1;
      free(in_mode_1);
    }
  }
  {
    int kept = 0;
    inv_gen_changed(set, 0);   /* (constant_order_fits narrows the trees' classes in place) */
    for ( k = 0; k < set->count; ++k )
      if ( constant_order_fits(&set->tree[k]) )
        kept != k ? inv_gen_copy(&set->tree[kept], &set->tree[k]) : (void)0, ++kept;
      else
        --set->total;
    set->count = kept;
  }
  memo = malloc((unsigned int)((const char *)&key.after - (const char *)&key) + inv_gen_size(&key.after));
  if ( memo )
  {
    memcpy(memo, &key, (unsigned int)((const char *)&key.after - (const char *)&key)), inv_gen_copy(&memo->after, &key.after);
    memo->n = set->count, memo->total = set->total;
    memo->trees = malloc(inv_gen_pack(set->tree, set->count, 0) + 1);
    if ( memo->trees )
      inv_gen_pack(set->tree, set->count, memo->trees);
    slot = tsearch(memo, &crunch_memo, compare_memo);
    if ( !slot || *slot != memo )
      free(memo->trees), free(memo);
  }
  for ( k = 0; k < set->count; ++k )
    inv_gen_put(out, &set->tree[k]);   /* (in the part's place: its root's conversion judged there) */
  inv_gen_part_parent_opcode = saved_opcode, inv_gen_part_parent_classes = saved_classes;
  k = set->count;
  free(set);
  return k;
}

/* crunch's preimages of the lines (the parts memoized while this outermost generation runs).  O(the parts' cost) */
int inv_crunch_generate(char (*lines)[INV_LINE], int count, const InvGenTree *after, int at, const InvGenState *state, InvGenTree *out, int max,
                        int *total)
{
  InvGenSet *set = malloc(sizeof(InvGenSet));
  int k, n = 0;
  *total = 0;
  if ( !set )
    return 0;
  inv_gen_enter();   /* (the parts' memo per outermost generation: a new lines buffer then) */
  if ( inv_gen_depth == 1 )
    tracked_base = 0, tracked_loads(lines, count, state);   /* (the expression's own loads, crunch_tracked_in_expression) */
  set->count = set->total = 0;
  crunch_part(lines, count, after, at, state, set, 0, 1);
  if ( inv_gen_depth == 1 )
    tracked_base = 0, ntracked = 0;
  inv_gen_leave();
  for ( k = 0; k < set->count && n < max; ++k )
    inv_gen_copy(&out[n++], &set->tree[k]);
  *total = set->total;
  free(set);
  return n;
}

/* The generating direction (the decompiler, Phase 12 task 12): crunch's conditional expression among a call's
   arguments taken back.  crunch 00421eaf (lines 1143-1430, opcode 96) prints `c ? a : b` inside one action: the test's
   branch to the else arm, the then value (pushed: an argument) and a BRA to the join, the else value at the branch's
   target, the join label; around it backend_begin/end_saved_codegen_context and pending_stack_pop_bytes put back, so
   the pending pops go on through the arms (traced: the original compiler trace analysis/phase12/traces/
   cond-pop-v1.txt: one LEA 0x48 over five calls).  The same lines are opt_tail's merged tail of an if / else whose
   arms called (0047d3a0_opt_tail.inv.c), where genblk's block labels start the count again (emit_stack_pop 00474913's
   inverse): the two readings part at the first release after the join when pops were pending at the branch.  A
   statement b ending in a conditional branch to e, falling into t; t pushing (no call but an internal function's, a
   helper computing the value) and ending in a BRA to j; e = t + 1 pushing likewise and falling into j: role 4 b, 1 t, 2 e, 3 j and test[] = b, where that release's amount is the
   pending count with no restart at t, e, j and not the count restarting there; else 0 (lossy_rules.md: both readings
   compile alike then).  The count of expressions found.  O(expressions x lines) */
/* an arm whose lines are one argument's value: split_calls' emissions of them (inv_split_calls_emissions) but its
   branch, one argument (the
   merge, inv_crunch_conditional_merge, takes one push per arm; an arm pushing several arguments is an if / else's,
   opt_tail's tail the call only).  O(lines) */
static int one_value_arm(const InvOwnerInput *in, int s)
{
  int ends[64], roles[64], n = in->first[s + 1] - in->first[s], cc;
  char label[64];
  if ( n > 0 && inv_lines_branch(in->line[in->first[s] + n - 1], &cc, label) )
    --n;   /* (the then arm's BRA to the join: no emission of the value's) */
  return n > 0 && n <= 64 && inv_split_calls_emissions(in->line + in->first[s], n, 0, 0, ends, roles, 64) == 1
         && roles[0] == INV_EMISSION_ARGUMENT;
}
static int arm_value_pushes(const InvOwnerInput *in, int s, int *ends_bra)
{
  int q, pushed = 0, cc, bytes;
  char label[64], op[16], name[INV_LINE];
  *ends_bra = 0;
  for ( q = in->first[s]; q < in->first[s + 1]; ++q )
  {
    const char *line = in->line[q];
    if ( line[0] != '\t' )
      continue;
    if ( sscanf(line, "\t%15s %255s", op, name) == 2 && (!strcmp(op, "BSR") || !strcmp(op, "JSR")) )
    {
      if ( !inv_inst_helper(name, &bytes, 0) )
        return -1;   /* (a call: an arm of no value) */
      pushed -= bytes;   /* (an internal function computing the value: its arguments its own) */
      continue;
    }
    pushed += inv_split_calls_line_push(line);
    if ( inv_lines_branch(line, &cc, label) )
      *ends_bra = cc == 11 && q == in->first[s + 1] - 1;
  }
  return pushed;
}
/* the pending pops a walk from the function's start predicts at the first release after statement j (its amount into
   *amount): the count restarting at a block's label and after a branch, but not at a marked expression's arms and join
   (mark[s]: its test's index, -1 none) other than `restart`'s (an if / else read there: the count restarts); the
   pushes go on through every candidate's arms and join (arms[s], either reading: opt_tail's merged call takes them), an
   else arm's from its test's.  A call inside another's
   arguments releases its own bytes (emit_stack_pop 00474913's inverse).  -1 no release before the walk's end.
   O(lines) */
static int predicted_release(const InvOwnerInput *in, const char (*labels)[64], const int *targeted, const int *mark, const int *arms,
                             const int *else_of, int j, int restart, int *pushed_at, int *amount)
{
  int s, q, pending = 0, pushed = 0, cc, size, own = 0;
  char label[64], op[16], name[INV_LINE];
  for ( s = 0; s < in->statements; ++s )
  {
    int last = in->first[s] - 1, branch, kept = mark[s] >= 0 && mark[s] != restart;
    while ( s > 0 && last >= in->first[s - 1] && in->line[last][0] != '\t' )
      --last;
    branch = s > 0 && last >= in->first[s - 1] && inv_lines_branch(in->line[last], &cc, label);
    if ( ((labels[s][0] && targeted[s]) || branch) && !kept )
      pending = 0, pushed = arms[s] >= 0 ? pushed : 0;   /* (an arm's or a join's pushes go on either way: the path's) */
    if ( else_of[s] >= 0 )
      pushed = pushed_at[else_of[s]];   /* (the else arm's path: the pushes at its test's branch) */
    for ( q = in->first[s]; q < in->first[s + 1]; ++q )
    {
      const char *line = in->line[q];
      int release = inv_emit_stack_pop_release(line);
      if ( line[0] != '\t' )
        continue;
      if ( release >= 0 )
      {
        if ( own > 0 && release <= own && release < pending )
        {
          pending -= release, own = 0;   /* (a call inside another's arguments: its own bytes released, the pending kept) */
          continue;
        }
        if ( s >= j )
          return *amount = release, pending;
        pending = 0, own = 0;
        continue;
      }
      own = 0;
      if ( (size = inv_split_calls_line_push(line)) )
      {
        pushed += size;
        continue;
      }
      if ( sscanf(line, "\t%15s %255s", op, name) == 2 && (!strcmp(op, "BSR") || !strcmp(op, "JSR")) )
      {
        int bytes = 0;
        if ( inv_inst_helper(name, &bytes, 0) )
          pushed = pushed > bytes ? pushed - bytes : 0;   /* (an internal function takes its own) */
        else
          pending += pushed, own = pushed, pushed = 0;
      }
    }
    pushed_at[s] = pushed;
  }
  return -1;
}
/* whether statement s reads a register its own lines did not write first, other than a variable's (in->registers),
   the stack's and frame's (A6, A7) and one whose last write before s is an immediate's or an address constant's load
   (opt_freq's frequent value, alloc_expression 00403754: an allocation across labels, not a reused register): a value carried from before its
   label.  genblk's block label forgets the reused registers (emit_label_symbol 00450253: reuse_entries_clear),
   crunch's inside one action does not, so such a read in an else arm or a join proves the expression.  O(lines) */
static int carried_register(const InvOwnerInput *in, int s)
{
  unsigned int written = 0, read, wrote, parts, written_parts, carried;
  int q, k, r, load, call;
  for ( q = in->first[s]; q < in->first[s + 1]; ++q )
  {
    if ( in->line[q][0] != '\t' || inv_split_calls_line_registers(in->line[q], &read, &wrote, &parts, &written_parts, &load, &call) < 0 )
      continue;
    carried = call ? 0 : read & ~written & ~in->registers & ~0xc000u & 0xffffu;   /* (a call's convention registers aside) */
    for ( r = 0; r < 16 && carried; ++r )
    {
      unsigned int read2, wrote2;
      if ( !(carried & 1u << r) )
        continue;
      for ( k = in->first[s] - 1; k >= 0; --k )
        if ( in->line[k][0] == '\t' && inv_split_calls_line_registers(in->line[k], &read2, &wrote2, &parts, &written_parts, &load, &call) >= 0
             && (wrote2 & 1u << r) )
          break;
      if ( k < 0 || !(!strncmp(in->line[k], "\tMOVE.L\t#", 9) || !strncmp(in->line[k], "\tMOVEQ.L\t#", 10)
                       || (!strncmp(in->line[k], "\tLEA\t", 5) && (in->line[k][5] == '_' || in->line[k][5] == '%'))) )
        return 1;   /* (its value computed before the label; an address constant, a global's or a frame object's, is
                       opt_freq's) */
    }
    written |= wrote;
  }
  return 0;
}
/* whether the join j's first call taking an argument pushed before j (its release right after it exceeds the pushes j
   made before it) is a nested call (j calls again after it): the arms' push is then an argument of a call inside
   another's arguments, which split_calls keeps in the action pushing its value, so opt_tail 0047d3a0, merging whole
   last actions, leaves that call in each arm of an if / else (traced: the original compiler trace
   analysis/phase12/traces/nested-conditional-argument-v1.txt: the if / else's arms end with the nested call's value
   pushed; the recorded example, the recorded example).  O(lines) */
static int nested_arm_call(const InvOwnerInput *in, int j)
{
  int q, pushed = 0, size, release, bytes;
  char op[16], name[INV_LINE];
  for ( q = in->first[j]; q < in->first[j + 1]; ++q )
  {
    const char *line = in->line[q];
    if ( line[0] != '\t' )
      continue;
    if ( (size = inv_split_calls_line_push(line)) )
    {
      pushed += size;
      continue;
    }
    if ( sscanf(line, "\t%15s %255s", op, name) != 2 || (strcmp(op, "BSR") && strcmp(op, "JSR")) )
      continue;
    if ( inv_inst_helper(name, &bytes, 0) )
    {
      pushed = pushed > bytes ? pushed - bytes : 0;   /* (an internal function takes its own) */
      continue;
    }
    for ( ++q; q < in->first[j + 1] && in->line[q][0] != '\t'; ++q )
      ;
    if ( q >= in->first[j + 1] || (release = inv_emit_stack_pop_release(in->line[q])) < 0 )
      return 0;   /* (no release after it: the statement's own call, its pops pending) */
    if ( release > pushed )
    {
      for ( ++q; q < in->first[j + 1]; ++q )
        if ( in->line[q][0] == '\t' && sscanf(in->line[q], "\t%15s %255s", op, name) == 2 && (!strcmp(op, "BSR") || !strcmp(op, "JSR"))
             && !inv_inst_helper(name, &bytes, 0) )
          return 1;
      return 0;
    }
    pushed -= release;
  }
  return 0;
}
/* The pairs no release tells apart (lossy_rules.md, opt_tail 0047d3a0): the if / else of the calls opt_tail merges and
   the conditional argument give one code, but the merge (fold_branches 00441788: tail_changed, fold_mode 1) makes
   opt_fold 00441ae0 fold again calling find_block_objects 0046339c on the blocks it merges, so the definitions there
   are numbered (definition_index 004497c1) before find_obj_an 004633fd's entry action sets DAT_004bd658, and
   statement_owner_masks 00457000 kills a variable only at a definition numbered at or above it: a definition in the
   join's block does not end the variable's life (trace unmerged-tail-v1.txt).  Only the allocation shows the reading:
   inv_crunch_unmerged_tails counts the pairs read as if / else for want of a release (the core's UNMERGED_TAIL row),
   inv_crunch_unmerged_tail_reading (the core's, P12_UNMERGED_TAIL: the final check's second compile) reads them as
   expressions. */
int inv_crunch_unmerged_tail_reading, inv_crunch_unmerged_tails;
/* (the expressions, above: role and test per statement).  The structural candidates first, all taken as expressions;
   then each one kept only where its release is the marked walk's count and not the walk restarting at it, where
   arguments are pushed at its test's branch (a C statement leaves none: no if / else), or where its else arm or join
   reads a register carried over its label (carried_register), the others dropped, again until nothing changes (a function's expressions carry one another's counts).  O(candidates^2 x
   lines) time, O(statements) memory */
int inv_crunch_conditional_arms(const InvOwnerInput *in, const char (*labels)[64], int *role, int *test)
{
  int s, count = 0, changed = 1, rounds = 0, *targeted = calloc((unsigned int)in->statements + 1, sizeof(int)),
      *mark = calloc((unsigned int)in->statements + 1, sizeof(int)), *else_of = calloc((unsigned int)in->statements + 1, sizeof(int)),
      *pushed_at = calloc((unsigned int)in->statements + 1, sizeof(int)), *join = calloc((unsigned int)in->statements + 1, sizeof(int)),
      *arms = calloc((unsigned int)in->statements + 1, sizeof(int));
  if ( !targeted || !mark || !else_of || !pushed_at || !join || !arms )
    return free(targeted), free(mark), free(else_of), free(pushed_at), free(join), free(arms), 0;
  for ( s = 0; s < in->statements; ++s )
  {
    role[s] = 0, test[s] = -1, mark[s] = -1, else_of[s] = -1, join[s] = -1, arms[s] = -1;
    if ( in->successors[2 * s + 1] >= 0 )
      targeted[in->successors[2 * s + 1]] = 1;
  }
  for ( s = 1; s + 2 < in->statements; ++s )
  {
    int b = s - 1, t = s, e = s + 1, j, cc = 12, q, bra, falls;
    char label[64];
    for ( q = in->first[t] - 1; q >= in->first[b] && in->line[q][0] != '\t'; --q )
      ;
    if ( !(q >= in->first[b] && inv_lines_branch(in->line[q], &cc, label) && cc <= 10) || in->successors[2 * b] != t
         || in->successors[2 * b + 1] != e || mark[b] >= 0 || mark[t] >= 0 )
      continue;
    if ( arm_value_pushes(in, t, &bra) <= 0 || !bra || (j = in->successors[2 * t + 1]) <= e || mark[j] >= 0 )
      continue;
    if ( arm_value_pushes(in, e, &falls) <= 0 || falls || in->successors[2 * e] != j )
      continue;
    mark[t] = mark[e] = mark[j] = arms[t] = arms[e] = arms[j] = b, else_of[e] = b, join[b] = j;
  }
  while ( changed && rounds++ < in->statements )
  {
    changed = 0;
    for ( s = 0; s < in->statements; ++s )
    {
      int with, without, amount = -1, amount2 = -1, k, alike;
      if ( join[s] < 0 )
        continue;
      with = predicted_release(in, labels, targeted, mark, arms, else_of, join[s], -2, pushed_at, &amount);
      without = predicted_release(in, labels, targeted, mark, arms, else_of, join[s], s, pushed_at, &amount2);
      alike = with >= 0 && with == amount && with == without && one_value_arm(in, s + 1) && one_value_arm(in, s + 2)
              && !inv_rules_off("crunch_conditional_unmerged_tail");
      if ( (with >= 0 && with == amount && with != without) || pushed_at[s] > 0 || carried_register(in, s + 2)
           || carried_register(in, join[s]) || (nested_arm_call(in, join[s]) && !inv_rules_off("crunch_conditional_nested_argument"))
           || (alike && inv_crunch_unmerged_tail_reading) )
        continue;   /* (the count going on through its arms, or arguments pushed before its test: an expression; a C
                       statement leaves no argument pushed, opt_tail's inverse.  The count alike both ways and the
                       lossy reading asked: the expression, see inv_crunch_unmerged_tails) */
      for ( k = 0; k < in->statements; ++k )
        if ( mark[k] == s )
          mark[k] = -1;   /* (no release telling the readings apart, or the if / else's count: its pushes' path stays) */
      join[s] = -1, changed = 1, inv_crunch_unmerged_tails += alike;
    }
  }
  for ( s = 0; s < in->statements; ++s )
    if ( join[s] >= 0 )
    {
      int k;
      role[s] = 4, test[s] = s, ++count;
      for ( k = 0; k < in->statements; ++k )
        if ( mark[k] == s )
          role[k] = k == join[s] ? 3 : else_of[k] == s ? 2 : 1, test[k] = s;
    }
  free(targeted), free(mark), free(else_of), free(pushed_at), free(join), free(arms);
  return count;
}

/* The merge of such an expression's pieces (inv_crunch_conditional_arms): the test statement's condition C (the core
   prints `if (C) goto e`: C true takes the else arm), the then arm's push PUSH(a), the else arm's PUSH(b) give the
   push PUSH(!C ? a : b): crunch tests the condition and branches to the else arm when it fails, so the source's test is
   the branch's negation (make_logical_not's LNOT, 1: `!(x == 0)` compiles as x != 0's branch), the arms in their order;
   OP_CONDITIONAL(!C, COMMA(a, b)) (inv_inst_tree_build: its operands at +0x1c, +0x20, +0x24), typed as the pushed
   value; a C that is itself a negation, `!(F & 1)` the branch of a bit's test, gives its operand, `(F & 1) ? a : b`
   and `!!(F & 1) ? a : b` one code (traced: the original compiler trace analysis/phase12/traces/not-not-v1.txt:
   BTST #0,1(A0) / BEQ each; the recorded example's flags' "YES" : " NO"; switch crunch_conditional_not_not).  1 when made.
   O(the trees' nodes) */
int inv_crunch_conditional_merge(const InvTree *test, const InvTree *then_push, const InvTree *else_push, InvTree *out)
{
  const InvTreeNode *p = then_push->root >= 0 ? &then_push->node[then_push->root] : 0, *q = else_push->root >= 0 ? &else_push->node[else_push->root] : 0;
  int c, a, b, pair, cond, negated;
  if ( !p || !q || p->opcode != OP_PUSH || q->opcode != OP_PUSH || p->left < 0 || q->left < 0 || test->root < 0 )
    return 0;
  out->count = 0;
  negated = test->node[test->root].opcode == OP_LNOT && test->node[test->root].left >= 0 && !inv_rules_off("crunch_conditional_not_not");
  if ( (c = inv_inst_tree_graft(out, test, negated ? test->node[test->root].left : test->root)) < 0 || (b = inv_inst_tree_graft(out, else_push, q->left)) < 0
       || (a = inv_inst_tree_graft(out, then_push, p->left)) < 0 )
    return 0;
  if ( (!negated && (c = inv_inst_tree_add(out, OP_LNOT, 4, 1, c, -1)) < 0) || (pair = inv_inst_tree_add(out, OP_COMMA, out->node[a].kind, 0, a, b)) < 0
       || (cond = inv_inst_tree_add(out, OP_CONDITIONAL, out->node[a].kind, 0, c, pair)) < 0 )
    return 0;
  return (out->root = inv_inst_tree_add_like(out, p, cond, -1)) >= 0;
}

/* crunch 00421eaf at 551-572 (split_constant_compound_assignments, DAT_004ac118): an assignment operator (class flags 4,
   not 51) of a leaf right operand (class flags 0x10: a register, a constant) whose left read find_reused_register 00484db6
   finds in a register (mode 2) becomes ASSIGN(clone of the left, OP=(the left, R)), the inner left then that register
   (claimed): `t->tot -= 86400000` with t->tot's value in D0 is SUB.L D7,D0 / MOVE.L D0,(A1), D7 opt_freq's temporary of
   the constant.  The generation reads those lines as ASSIGN(L, OP(L', R)), L' the reused register's value (the reuse list,
   inv_gen_reuse); the tree is the operator's own, OP=(L, R) (backend_normalized_opcodes, DAT_004bdb10: the plain
   operation's assignment operator, as split_compound_assignment 0044f8ea reads it).  `L = L - c` is no preimage of it:
   make_binary_folded 0040c91a folds the constant's subtraction to ADD(L, -c), opt_freq's cache another constant
   (the recorded example).  The tree changed in place: 1, else 0.  Traced: the original compiler trace
   analysis/phase12/traces/compound-split-v1.txt. */
/* (two subtrees naming one place, their classes aside: the reused value's read and the destination.  O(nodes)) */
static int same_place(const InvGenTree *t, int a, int b)
{
  const InvGenNode *x, *y;
  if ( a < 0 || b < 0 )
    return a < 0 && b < 0;
  x = &t->node[a], y = &t->node[b];
  return x->opcode == y->opcode && x->value == y->value && x->value2 == y->value2 && !strcmp(x->symbol, y->symbol)
         && same_place(t, x->left, y->left) && same_place(t, x->right, y->right);
}
/* (the fold itself.  O(nodes)) */
int inv_crunch_split_compound_fold(InvGenTree *t)
{
  const InvGenNode *r, *v;
  InvGenTree u;
  InvGenNode n;
  int op, compound, l, x;
  if ( t->root < 0 || inv_rules_off("crunch_split_compound") )
    return 0;
  r = &t->node[t->root];
  if ( r->opcode != 51 || r->left < 0 || r->right < 0 || t->node[r->left].opcode != 19 )
    return 0;
  v = &t->node[r->right];
  if ( (op = v->opcode) < 0 || op >= 98 || op == 76 || op == 77 || v->left < 0 || v->right < 0 || (compound = normalized_opcodes_crunch[op]) <= 0
       || compound >= 98 || compound == 51 || !(class_flags_crunch[compound] & 4) || t->node[v->right].opcode < 0 || t->node[v->right].opcode >= 98
       || !(class_flags_crunch[t->node[v->right].opcode] & 0x10) || !same_place(t, v->left, r->left) )
    return 0;
  u.count = 0, u.after = -1;
  memset(&n, 0, sizeof(n));
  n.opcode = compound, n.classes = v->classes & (r->classes ? r->classes : v->classes), n.sign = v->sign, n.left = n.right = -1;
  if ( (l = inv_gen_graft(&u, t, r->left)) < 0 || (x = inv_gen_graft(&u, t, v->right)) < 0 )
    return 0;
  n.left = l, n.right = x;
  if ( (u.root = inv_gen_add(&u, &n)) < 0 )
    return 0;
  if ( t->after >= 0 )
    u.after = inv_gen_graft(&u, t, t->after);
  inv_gen_copy(t, &u);
  return 1;
}
