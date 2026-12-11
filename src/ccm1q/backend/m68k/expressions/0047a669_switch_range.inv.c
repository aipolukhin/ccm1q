/* Inverse of switch_range (0047a669), from its code: the selector (an enumeration converted
   in place to its integer kind: enum_kind_code, copy_expression_tree,
   backend_convert_expression_type, copy_words48; the unsigned flag set) typed on the stack
   (copy_words8); a range's stride rotates the selector (t_gror: its record);
   a range's high bound compared (make_node 0x5b of the selector's copy and a typed constant,
   int type) and branched on to the default label (emit_conditional_branch), the selector
   converted to an unsigned integer of the range's size (integer_class_of_size) and coded into
   the switch rules' register (backend_type_class, switch_rules, codexp), the registers taken
   moved from its old register to its new one (invalidate_dependency_mask of the dropped
   bits); the value the low bound.  So the node journal, the registers taken and the trace
   give the value and the registers after (inv_switch_range_member: 1, 0, or -1 for the trap
   stub and a node the journal does not give). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern int poll_break_counter_sw __asm__("DAT_004bedc0");
extern unsigned int register_masks_sw[24] __asm__("DAT_004bc490");
extern unsigned int int_type_header_sw[2] __asm__("DAT_004b4b68");
extern char default_text_sw[] __asm__("s_;_default_004ae2d8");
extern char opt_27_sw __asm__("DAT_004be667");
extern int branch_always_sw __asm__("DAT_004bc814");
typedef struct { unsigned int pointer; InvNode node; } SwNode;
typedef struct
{
  const InvNodeAt *journal;
  int journal_count, applied;
  void *root;
  SwNode *pool;
  int pool_count, pool_max;
  const InvDriverCall *calls;
  int count, k;
  unsigned int type_at, counter;
} SwState;

static int compare_pointer(const void *a, const void *b)
{
  unsigned int x = ((const SwNode *)a)->pointer, y = ((const SwNode *)b)->pointer;
  return (x > y) - (x < y);
}

static void kept(void *node)
{
  (void)node;
}

static int node_set(SwState *s, unsigned int pointer, const InvNode *node)
{
  SwNode **found;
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

static InvNode *node_of(SwState *s, unsigned int pointer)
{
  SwNode key, **found;
  key.pointer = pointer;
  return (found = tfind(&key, &s->root, compare_pointer)) ? &(*found)->node : 0;
}

/* the journal's words up to the trace position (the poll counter its pseudo-object) */
static int applied(SwState *s)
{
  for ( ; s->applied < s->journal_count && s->journal[s->applied].record <= s->k; ++s->applied )
    if ( s->journal[s->applied].pointer == (unsigned int)&poll_break_counter_sw )
      s->counter = s->journal[s->applied].node.left_1c;
    else if ( !node_set(s, s->journal[s->applied].pointer, &s->journal[s->applied].node) )
      return 0;
  return 1;
}

static const InvDriverCall *take(SwState *s, int kind, unsigned int a, int any, int *status)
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

/* the selector's type (an enumeration converted to its integer kind in place, the unsigned
   flag set) copied onto the stack (copy_words8): its words */
static int selector_typed(SwState *s, unsigned int node, unsigned int *words)
{
  const InvDriverCall *c;
  InvNode *n;
  int status;
  KNOWN(n, node);
  if ( (n->type.kind_qualifiers & 0xf) == 9 )
  {
    unsigned int kind, copy, converted;
    TAKE(INV_DRIVER_ENUM_KIND, node);
    kind = c->value & 0xff;
    TAKE(INV_DRIVER_COPY_TREE, node);
    copy = c->value;
    TAKE(INV_DRIVER_CONVERT, copy);
    NEED((c->d & 0xffff) == kind);
    s->type_at = c->b, converted = c->value;
    TAKE(INV_DRIVER_COPY48, node);
    NEED(c->b == converted);
    KNOWN(n, converted);
    {
      InvNode m = *n;
      KNOWN(n, node);
      *n = m;
    }
  }
  KNOWN(n, node);
  n->type.kind_qualifiers |= 0x20;
  TAKE_ANY(INV_DRIVER_COPY8);
  NEED((!s->type_at || c->a == s->type_at) && c->b == node && c->c == ((const unsigned int *)n)[0] && c->d == ((const unsigned int *)n)[1]);
  s->type_at = c->a, words[0] = c->c, words[1] = c->d;
  return 1;
}

/* a copy of the selector compared (make_node) with a typed constant, branched on */
static int compared(SwState *s, unsigned int node, unsigned int opcode, unsigned int constant, unsigned int constant_type, unsigned int node_type,
                    unsigned int *made)
{
  const InvDriverCall *c;
  const InvNode *n, *m;
  unsigned int copy, value;
  int status;
  TAKE(INV_DRIVER_COPY_NODE, node);
  copy = c->value;
  KNOWN(n, node);
  KNOWN(m, copy);
  NEED(!memcmp(n, m, 0x18) && !memcmp((const char *)n + 0x1c, (const char *)m + 0x1c, sizeof(*n) - 0x1c));
  TAKE(INV_DRIVER_TYPED_CONSTANT, constant);
  NEED(c->b == constant_type);
  value = c->value;
  TAKE(INV_DRIVER_MAKE_NODE, opcode);
  NEED(c->b == copy && c->c == value && c->d == node_type);
  *made = c->value;
  return 1;
}
static int ranged(SwState *s, const unsigned int *action, const unsigned int *range, unsigned int *taken)
{
  const InvDriverCall *c;
  const InvNode *n;
  unsigned int node = action[12], words[2];
  int status;
  RUN(selector_typed(s, node, words));
  if ( range[0] )   /* (t_gror of the selector by the stride) */
  {
    TAKE(INV_DRIVER_T_GROR, node);
    NEED(c->b == range[0]);
  }
  if ( range[1] )
  {
    unsigned int kind, made, before_mask, after_mask, converted, rules;
    TAKE(INV_DRIVER_INTEGER_CLASS, range[2]);
    kind = (c->value | 0x20) & 0xff;
    RUN(compared(s, node, 0x5b, range[1], s->type_at, (unsigned int)int_type_header_sw, &made));
    TAKE(INV_DRIVER_EMIT_COND_BRANCH, made);
    NEED(c->b == ((const unsigned int *)action[10])[3] && c->c == (unsigned int)default_text_sw);
    KNOWN(n, node);
    if ( n->left_1c >= 24 )
      return -1;
    before_mask = register_masks_sw[n->left_1c];
    TAKE(INV_DRIVER_COPY8, s->type_at);
    NEED((c->c & 0xffff) == kind);
    TAKE(INV_DRIVER_CONVERT, node);
    NEED(c->b == s->type_at && (c->d & 0xffff) == kind);
    converted = c->value;
    TAKE(INV_DRIVER_TYPE_CLASS, s->type_at);
    TAKE(INV_DRIVER_SWITCH_RULES, 0);
    rules = c->value;
    TAKE(INV_DRIVER_CODEXP, rules);
    NEED(c->b == converted);
    *taken &= ~before_mask;
    KNOWN(n, node);
    if ( n->left_1c >= 24 )
      return -1;
    after_mask = register_masks_sw[n->left_1c];
    *taken |= after_mask;
    if ( (before_mask ^ after_mask) & before_mask )
      TAKE(INV_DRIVER_INVALIDATE_DEPENDENCY, before_mask & (before_mask ^ after_mask));
  }
  return 1;
}

int inv_switch_range_member(const void *action, const void *range, int value, const InvSwitchState *before, const InvSwitchState *after, const InvNodeAt *journal,
                            int journal_count, const InvDriverCall *calls, int count, void *work, unsigned int work_size)
{
  SwState s;
  int status;
  unsigned int taken = before->registers_taken;
  memset(&s, 0, sizeof(s));
  s.journal = journal, s.journal_count = journal_count, s.pool = work, s.pool_max = (int)(work_size / sizeof(SwNode)), s.calls = calls, s.count = count;
  status = !applied(&s) ? -1 : ranged(&s, action, range, &taken);
  if ( status == 1 )
    status = s.k == count && value == (int)((const unsigned int *)range)[0] && taken == after->registers_taken;
  tdestroy(s.root, kept);
  return status;
}

/* The generating direction (the decompiler, Phase 12 task 12): switch_range inverted at the code.  With a high bound
   (range[1]) its compare comes first: the selector against the bound (make_node 0x5b, 91: BHS) to the default label
   (*(switch_action[40] + 12)), then the selector narrowed to the range's size and coded again (codexp of switch_rules:
   no line when it is already so), then the strategy's compares.  1 when compares[0] is it (the default's label set in
   out), else 0.  O(1) */
int inv_switch_range_generate(const InvSwitchCompare *c, int n, InvSwitchGen *out)
{
  if ( n < 1 || c[0].opcode != 91 )
    return 0;
  snprintf(out->default_label, sizeof(out->default_label), "%s", c[0].label);
  return 1;
}
