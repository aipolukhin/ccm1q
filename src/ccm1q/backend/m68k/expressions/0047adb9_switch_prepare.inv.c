/* Inverse of switch_prepare (0047adb9), from its code: the selector typed (as in
   switch_range); the first output the range's base, the second its sign (-1 a negative
   bias, 1 a positive one, 0 none); a bias rotates the selector (t_gror: its record);
   a base subtracted from the selector (its copy, a typed constant negated: make_negate,
   make_assignment 52, codexp); the selector compared (make_node 0x59 with the range's limit)
   and branched on to the default label (emit_conditional_branch); the value the bias.  So
   the node journal and the trace give the value and the outputs
   (inv_switch_prepare_member: 1, 0, or -1 for the trap stub and a node the journal does not
   give). */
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
static int prepared(SwState *s, const unsigned int *action, const unsigned int *range, unsigned int *first, unsigned int *second)
{
  const InvDriverCall *c;
  unsigned int node = action[12], words[2], made, chosen = range[1];
  int status;
  RUN(selector_typed(s, node, words));
  *first = range[2];
  *second = chosen && *first ? (range[0] ? 0xffffffffu : 1) : 0;
  if ( chosen && !range[0] )   /* (t_gror of the selector by the stride, before the base) */
  {
    TAKE(INV_DRIVER_T_GROR, node);
    NEED(c->b == chosen);
  }
  if ( *first )
  {
    const InvNode *n, *m;
    unsigned int copy, constant, negated, assignment;
    TAKE(INV_DRIVER_COPY_NODE, node);
    copy = c->value;
    KNOWN(n, node);
    KNOWN(m, copy);
    NEED(!memcmp(n, m, 0x18) && !memcmp((const char *)n + 0x1c, (const char *)m + 0x1c, sizeof(*n) - 0x1c));
    TAKE(INV_DRIVER_TYPED_CONSTANT, *first);
    NEED(c->b == s->type_at);
    constant = c->value;
    TAKE(INV_DRIVER_MAKE_NEGATE, constant);
    negated = c->value;
    TAKE(INV_DRIVER_MAKE_ASSIGNMENT, 52);
    NEED(c->b == copy && c->c == negated);
    assignment = c->value;
    TAKE(INV_DRIVER_CODEXP, 0);
    NEED(c->b == assignment);
  }
  if ( chosen && range[0] )   /* (t_gror of the selector by the stride, after the base) */
  {
    TAKE(INV_DRIVER_T_GROR, node);
    NEED(c->b == chosen);
  }
  RUN(compared(s, node, 0x59, range[3], s->type_at, s->type_at, &made));
  TAKE(INV_DRIVER_EMIT_COND_BRANCH, made);
  NEED(c->b == ((const unsigned int *)action[10])[3] && c->c == (unsigned int)default_text_sw);
  return 1;
}

int inv_switch_prepare_member(const void *action, const void *first_out, const void *second_out, const void *range, int value, const InvSwitchState *after,
                              const InvNodeAt *journal, int journal_count, const InvDriverCall *calls, int count, void *work, unsigned int work_size)
{
  SwState s;
  int status;
  unsigned int first = 0, second = 0;
  (void)first_out, (void)second_out;
  memset(&s, 0, sizeof(s));
  s.journal = journal, s.journal_count = journal_count, s.pool = work, s.pool_max = (int)(work_size / sizeof(SwNode)), s.calls = calls, s.count = count;
  status = !applied(&s) ? -1 : prepared(&s, action, range, &first, &second);
  if ( status == 1 )
    status = s.k == count && value == (int)((const unsigned int *)range)[1] && first == after->out_first && second == after->out_second;
  tdestroy(s.root, kept);
  return status;
}

/* The generating direction (the decompiler, Phase 12 task 12): switch_prepare's base subtracted as the code has it,
   codexp of make_assignment(52, the selector, make_negate(base)): inst's ADDQ / SUBQ / ADD / SUB on the switch register
   ("SUBQ.B #-0xFFFFFFFF,D0" for a base of 1, "ADDQ.B #3,D0" for -3, "SUB.W #0x64,D0" for 100).  Its trees by
   inv_codexp_generate: an addition (72) of a constant and the register gives the base as the constant negated, a
   subtraction (73) of a constant from the register the constant.  1 with the base, 0 for another line.
   O(inv_codexp_generate of the line) time, O(1) memory */
int inv_switch_prepare_generate(const char *line, int reg, int *base)
{
  static char lines[1][INV_LINE];
  static InvGenTree trees[8];
  InvGenState state;
  int n, k, total;
  snprintf(lines[0], INV_LINE, "%.*s", (int)strcspn(line, "\n"), line);
  inv_lines_register_placeholders(lines[0]);
  memset(&state, 0, sizeof(state)), state.wanted = -1;
  n = inv_codexp_generate(lines, 1, -1, &state, trees, 8, &total);
  for ( k = 0; k < n; ++k )
  {
    const InvGenNode *root = trees[k].root >= 0 ? &trees[k].node[trees[k].root] : 0, *l, *r;
    if ( !root || (root->opcode != 72 && root->opcode != 73) || root->left < 0 || root->right < 0 )
      continue;
    l = &trees[k].node[root->left], r = &trees[k].node[root->right];
    if ( root->opcode == 72 && l->opcode == 8 && r->opcode == 10 && r->value == reg )
      return *base = -l->value, 1;
    if ( root->opcode == 72 && r->opcode == 8 && l->opcode == 10 && l->value == reg )
      return *base = -r->value, 1;
    if ( root->opcode == 73 && l->opcode == 10 && l->value == reg && r->opcode == 8 )
      return *base = r->value, 1;
  }
  return 0;
}
