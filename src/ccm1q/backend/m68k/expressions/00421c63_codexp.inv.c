/* Inverse of the code generation of one expression statement: codexp (00421c63) ->
   crunch (00421eaf, lowers the children first) -> inst per node (0044db64), values of
   inner nodes in registers.  See inverse.h.

   Forward example (D2/D3 not allocated): x = D2 + D3 * 5  ->
       MULU.L #5,D3 / ADD.L D3,D2 / MOVE.L D2,x
   Inverse: the lines are split into one-node emissions (inv_inst), executed
   symbolically on register values (an emission into a register makes that register's
   value the emission's node over the values of its operands), and the statements this
   composes are checked by running codexp in a child process. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern int __cdecl codexp(void *rule, InvNode *node) __asm__("FUN_00421c63");
extern FILE *asm_output __asm__("DAT_004a26c0");
extern int registers_taken __asm__("DAT_004bdc24");
extern int busy_registers __asm__("DAT_004bdc48");
extern int scratch_registers_used __asm__("DAT_004bdca4");
extern int frame_size __asm__("DAT_004bdc20");
extern char frame_pointer_mode __asm__("DAT_004bd6a1");
int inv_context_set, inv_context_taken, inv_context_frame_size, inv_context_frame_mode;
int inv_codexp_probes;   /* the statement checks (codexp in a child) among inv_probes */
/* the scratch registers shift_register (00447709) gave allocated variables: it moves a variable's saved register
   to scratch_substitute's (0046800a) free scratch register, adds that one to scratch_registers_used (DAT_004bdca4)
   and takes the saved one off registers_taken; the caller sets the mask from the debug homes (a variable homed in
   D0/D1/A0/A1) */
unsigned int inv_context_shifted;
InvTree inv_codexp_cached[24];
int inv_codexp_cached_set[24];
/* the forward function the checks run (a test that wraps codexp points it at the
   original) */
int (__cdecl *inv_codexp_function)(void *rule, InvNode *node) = codexp;
extern FILE *__cdecl lib_fopen(const char *name, const char *mode) __asm__("FUN_00497720");
extern int __cdecl lib_fclose(FILE *stream) __asm__("FUN_00498b60");
extern char *__cdecl lib_fgets(char *buffer, int size, FILE *stream) __asm__("_fgets");
int fork(void);
int waitpid(int pid, int *status, int options);
void _exit(int code);
int open(const char *path, int flags, ...);
int dup2(int from, int to);
int setitimer(int which, const void *value, void *old);

static void copy_line(char *to, const char *from)
{
  int i = 0;
  while ( from[i] && i < INV_LINE - 1 )
  {
    to[i] = from[i];
    ++i;
  }
  to[i] = 0;
  inv_lines_register_names(to);   /* (the placeholders peep substitutes: their names) */
}

/* registers that count as allocated variables when they are leaves: D2-D7, A2-A6, and the scratch registers
   shift_register gave variables (inv_context_shifted) */
static int variable_register(int r)
{
  return (r >= 2 && r <= 7) || (r >= 10 && r <= 14) || (r >= 0 && r < 16 && (inv_context_shifted >> r & 1));
}

/* a leaf's allocated saved registers (registers_taken); the shifted ones are in scratch_registers_used instead */
static unsigned int saved_variables(const InvTree *t, int i);

static unsigned int leaf_variables(const InvTree *t, int i)
{
  const InvTreeNode *n;
  if ( i < 0 )
    return 0;
  n = &t->node[i];
  if ( n->opcode == OP_REG )
    return variable_register(n->value) ? 1u << n->value : 0;
  return leaf_variables(t, n->left) | leaf_variables(t, n->right);
}

extern int inv_probes;
int inv_last_status;

/* the work of a codexp check in its child process: the statement into `path` */
void inv_codexp_child(const InvTree *tree, const char *path)
{
  extern int inv_context_set;
  InvNode *node = inv_inst_tree_build(tree, tree->root);
  if ( !inv_context_set )
  {
    registers_taken = (int)saved_variables(tree, tree->root);
    busy_registers = 0;
    scratch_registers_used = (int)inv_context_shifted;
  }
  asm_output = lib_fopen(path, "w");
  inv_codexp_function(0, node);
  lib_fclose(asm_output);
}

static unsigned int saved_variables(const InvTree *t, int i)
{
  return leaf_variables(t, i) & ~inv_context_shifted;
}

/* the tree printed by codexp in a child (a loop ended by the child's CPU timer): its lines into out, their count, -1 a
   failure.  O(the forward run + its lines) */
int inv_codexp_emit(const InvTree *tree, char (*out)[INV_LINE], int max)
{
  FILE *in;
  int n = 0, pid, status = -1;
  char line[INV_LINE + 8];
  const char *path = inv_inst_scratch_path("codexp.s");
  ++inv_probes, ++inv_codexp_probes, ++inv_inst_fork_counts[INV_FORK_CODEXP_EMIT];
  pid = fork();
  if ( pid == 0 )
  {
    InvNode *node;
    inv_inst_child_begin();
    {
      /* a tree the compiler loops on ends here: SIGVTALRM after 5 ms of the child's CPU time (a normal check
         takes under 1 ms; ITIMER_VIRTUAL, not the wall clock a loaded machine stretches) */
      extern int inv_context_set;
      int timer[4] = {0, 0, 0, 5000};
      if ( inv_context_set )
        timer[3] = 5000;    /* the same in a child of a whole compilation */
      setitimer(1, timer, 0);
    }
    node = inv_inst_tree_build(tree, tree->root);
    if ( !inv_context_set )
    {
      /* no recorded context: the leaf registers are the allocated variables (the shifted ones used scratch
         registers) */
      registers_taken = (int)saved_variables(tree, tree->root);
      busy_registers = 0;
      scratch_registers_used = (int)inv_context_shifted;
    }
    /* with a context (inverting inside a real compilation) the child keeps the state
       of the compiler right before the statement */
    asm_output = lib_fopen(path, "w");
    inv_codexp_function(0, node);
    lib_fclose(asm_output);
    _exit(0);
  }
  if ( pid < 0 || waitpid(pid, &status, 0) != pid || status != 0 )
  {
    extern int inv_probe_timeouts;
    inv_last_status = status;
    inv_probe_timeouts += (status & 0x7f) == 26;
    return -1;
  }
  in = lib_fopen(path, "r");
  if ( !in )
    return -1;
  while ( lib_fgets(line, sizeof(line), in) )
  {
    if ( line[0] == '\n' )
      continue;
    if ( n < max )
      copy_line(out[n], line);
    ++n;
  }
  lib_fclose(in);
  return n;
}

/* --- conditions ----------------------------------------------------------------------
   A branch's condition code (00421dc1 -> 00421e02: crunch in condition mode, request
   flags 1) prints the condition's code and returns the condition code the branch takes
   (emit_conditional_branch, the folded exit 004500de).  In condition mode the final
   states give condition candidates (condition_candidates), each checked by the real
   condition code generation in a child: the same lines and the same condition code. */
extern int __cdecl condition_code_default(InvNode *node, int *labels) __asm__("FUN_00421dc1");
extern int lib_sprintf(char *buffer, const char *format, ...) __asm__("_sprintf");
extern int __cdecl lib_fputs(const char *text, FILE *stream) __asm__("_fputs");
int (__cdecl *inv_condition_function)(InvNode *node, int *labels) = condition_code_default;
int inv_condition_mode, inv_condition_debug;
static int condition_cc, condition_labels[2];

/* the condition's code printed in a child (the same CPU timer) and its condition code: the lines into out, their count,
   -1 a failure.  O(the forward run + its lines) */
int inv_codexp_condition_emit(const InvTree *tree, char (*out)[INV_LINE], int max, int *cc)
{
  FILE *in;
  int n = 0, pid, status = -1;
  char line[INV_LINE + 8];
  const char *path = inv_inst_scratch_path("condition.s"), *cc_path = inv_inst_scratch_path("condition.cc");
  ++inv_probes, ++inv_inst_fork_counts[INV_FORK_CONDITION_EMIT];
  pid = fork();
  if ( pid == 0 )
  {
    InvNode *node;
    int labels[2], r;
    FILE *f;
    inv_inst_child_begin();
    {
      int timer[4] = {0, 0, 0, 5000};
      setitimer(1, timer, 0);
    }
    node = inv_inst_tree_build(tree, tree->root);
    asm_output = lib_fopen(path, "w");
    labels[0] = condition_labels[0];
    labels[1] = condition_labels[1];
    r = inv_condition_function(node, labels);
    lib_fclose(asm_output);
    f = lib_fopen(cc_path, "w");
    if ( f )
    {
      char b[32];
      lib_sprintf(b, "%d\n", r);
      lib_fputs(b, f);
      lib_fclose(f);
    }
    _exit(0);
  }
  if ( pid < 0 || waitpid(pid, &status, 0) != pid || status != 0 )
    return -1;
  in = lib_fopen(path, "r");
  if ( !in )
    return -1;
  while ( lib_fgets(line, sizeof(line), in) )
  {
    if ( line[0] == '\n' )
      continue;
    if ( n < max )
      copy_line(out[n], line);
    ++n;
  }
  lib_fclose(in);
  *cc = -1;
  in = lib_fopen(cc_path, "r");
  if ( in && lib_fgets(line, sizeof(line), in) )
  {
    int k, v = 0, negative = line[0] == '-';
    for ( k = negative; line[k] >= '0' && line[k] <= '9'; ++k )
      v = v * 10 + line[k] - '0';
    *cc = negative ? -v : v;
  }
  if ( in )
    lib_fclose(in);
  return n;
}

/* --- symbolic execution ------------------------------------------------------------- */

/* expression opcode of an in-place operator (op=, in-place unary) */
static int expression_opcode(int op)
{
  switch ( op )
  {
    case OP_ADD_ASSIGN: return OP_ADD;
    case OP_SUB_ASSIGN: return OP_SUB;
    case OP_MUL_ASSIGN: return OP_MUL;
    case OP_DIV_ASSIGN: return OP_DIV;
    case OP_MOD_ASSIGN: return OP_MOD;
    case OP_RSHIFT_ASSIGN: return OP_RSHIFT;
    case OP_LSHIFT_ASSIGN: return OP_LSHIFT;
    case OP_AND_ASSIGN: return OP_AND;
    case OP_XOR_ASSIGN: return OP_XOR;
    case OP_OR_ASSIGN: return OP_OR;
    case OP_EXTEND_IN_PLACE: return OP_CONVERT;        /* extension in place (EXT.L, AND.L #0xffff): a conversion */
    case OP_NEG_IN_PLACE: return OP_NEG;
    case OP_COMPL_IN_PLACE: return OP_COMPL;
    default: return (op >= OP_ADD && op <= OP_GE) || op == OP_NEG || op == OP_COMPL ? op : -1;
  }
}

#define STATE_TEMPS 4
typedef struct
{
  InvTree value[24];       /* value of each register (a REG leaf until written) */
  int written[24];
  InvTree statement;       /* the last statement into memory, if any */
  int has_statement, last_register;
  int pop;                 /* the stack pop printed after a call (.++ ADDQ.L #T,A7 .+-), or -1 */
  unsigned int value_hash[24], statement_hash;   /* inv_inst_tree_hash of the written values */
  /* frame temporaries written in this statement (a helper's result stored for the
     next helper or push): address and value */
  InvTree temp_address[STATE_TEMPS], temp_value[STATE_TEMPS];
  int temps;
  InvTree pushed;          /* the last push replaced by a later statement (an argument) */
  int has_pushed;
} State;

/* what one emission does to a state: a register's new value, or the statement */
typedef struct
{
  int register_written;    /* -1: the statement */
  InvTree tree;
  int call;                /* the statement is a call: its result in D0 too */
} Change;

static int copy_subtree(InvTree *out, const InvTree *t, int i);
extern int inv_inst_kind_signature(int kind);

/* t's subtree i copied into out, register leaves replaced by their values in s (a
   value is in terms of the registers before the statement: copied as it is; read
   again through s it would expand without end for "A0 = A0 + 4") */
/* the same address: opcodes, values and flags (the kinds of address forms vary) */
static int same_address(const InvTree *a, int i, const InvTree *b, int j)
{
  const InvTreeNode *x, *y;
  if ( i < 0 || j < 0 )
    return i < 0 && j < 0;
  x = &a->node[i];
  y = &b->node[j];
  if ( x->opcode != y->opcode || x->value != y->value || x->value2 != y->value2 || x->flags != y->flags )
    return 0;
  return same_address(a, x->left, b, y->left) && same_address(a, x->right, b, y->right);
}

/* a frame address: ADD(A7, frame offset) */
static int frame_address(const InvTree *t, int i)
{
  const InvTreeNode *n = &t->node[i];
  return n->opcode == OP_ADD && n->left >= 0 && n->right >= 0 && t->node[n->left].opcode == OP_REG && t->node[n->left].value == 15
         && t->node[n->right].opcode == OP_CONST && (t->node[n->right].flags & 8);
}

static int substitute(InvTree *out, const InvTree *t, int i, const State *s, int keep_root_register)
{
  const InvTreeNode *n = &t->node[i];
  if ( n->opcode == OP_REG && !keep_root_register && n->value >= 0 && n->value < 24
       && (s->written[n->value] || inv_codexp_cached_set[n->value]) )
  {
    /* (a register the reuse list says holds a value: that value) */
    const InvTree *v = &s->value[n->value];
    return copy_subtree(out, v, v->root);
  }
  if ( n->opcode == OP_INDIRECT && n->left >= 0 && s->temps && frame_address(t, n->left) )
  {
    /* a frame temporary written earlier in the statement: its value */
    int k;
    for ( k = s->temps - 1; k >= 0; --k )
      if ( same_address(&s->temp_address[k], s->temp_address[k].root, t, n->left) )
        return copy_subtree(out, &s->temp_value[k], s->temp_value[k].root);
  }
  {
    int l = n->left >= 0 ? substitute(out, t, n->left, s, 0) : -1;
    int r = n->right >= 0 ? substitute(out, t, n->right, s, 0) : -1;
    return inv_inst_tree_add_like(out, n, l, r);
  }
}

/* one emission's tree applied to a state; returns 0 if it does not apply */
static int execute_change(const State *s, const InvTree *e, Change *c)
{
  const InvTreeNode *root = &e->node[e->root];
  const InvTreeNode *left = root->left >= 0 ? &e->node[root->left] : 0;
  int op = root->opcode, x;
  InvTree *v = &c->tree;
  v->count = 0;
  c->call = 0;
  if ( op == OP_ASSIGN && left && left->opcode == OP_REG )
  {
    /* register = value */
    v->root = substitute(v, e, root->right, s, 0);
    c->register_written = left->value;
    return v->root >= 0;
  }
  if ( left && left->opcode == OP_REG && (x = expression_opcode(op)) >= 0 )
  {
    /* register op= value, or the in-place node of an expression into its left register */
    int l = substitute(v, e, root->left, s, 0), r = root->right >= 0 ? substitute(v, e, root->right, s, 0) : -1;
    if ( l < 0 )
      return 0;
    if ( op == OP_EXTEND_IN_PLACE && inv_inst_kind_signature(v->node[l].kind) != inv_inst_kind_signature(left->kind) )
    {
      /* an extension of a narrower register: the value was converted to it first (a
         truncation prints no code: EXT.L of a short register after a long result) */
      l = inv_inst_tree_add(v, OP_CONVERT, left->kind, 0, l, -1);
      if ( l < 0 )
        return 0;
    }
    v->root = inv_inst_tree_add(v, x, root->kind, 0, l, r);
    c->register_written = left->value;
    return v->root >= 0;
  }
  /* a statement: an assignment or in-place operator into memory, a push, a test, a
     call (its result is in D0 afterwards) */
  v->root = substitute(v, e, e->root, s, 0);
  c->register_written = -1;
  c->call = op == OP_CALL;
  return v->root >= 0;
}

static void apply_change(State *s, const Change *c)
{
  unsigned int h = inv_inst_tree_hash(&c->tree, c->tree.root);
  if ( c->register_written >= 0 )
  {
    s->value[c->register_written] = c->tree;
    s->written[c->register_written] = 1;
    s->value_hash[c->register_written] = h;
    s->last_register = c->register_written;
    return;
  }
  if ( s->has_statement && s->statement.node[s->statement.root].opcode == OP_PUSH )
  {
    s->pushed = s->statement;  /* an argument pushed before the next statement (a call) */
    s->has_pushed = 1;
  }
  s->statement = c->tree;
  s->has_statement = 1;
  s->statement_hash = h;
  {
    /* a store into a frame slot: a temporary the rest of the statement may read */
    const InvTree *t = &c->tree;
    const InvTreeNode *root = &t->node[t->root];
    if ( root->opcode == OP_ASSIGN && root->left >= 0 && t->node[root->left].opcode == OP_INDIRECT && t->node[root->left].left >= 0
         && frame_address(t, t->node[root->left].left) && s->temps < STATE_TEMPS )
    {
      int k = s->temps++;
      s->temp_address[k].count = 0;
      s->temp_address[k].root = copy_subtree(&s->temp_address[k], t, t->node[root->left].left);
      s->temp_value[k].count = 0;
      s->temp_value[k].root = copy_subtree(&s->temp_value[k], t, root->right);
    }
  }
  if ( c->call )
  {
    s->value[0] = c->tree;
    s->written[0] = 1;
    s->value_hash[0] = h;
  }
}

/* the hash of a state (after a change, if any): the written values, the statement, the
   last register, the pop */
static unsigned int state_hash(const State *s, const Change *c)
{
  unsigned int h = 2166136261u, v;
  int r, last = s->last_register, has = s->has_statement;
  unsigned int statement = s->statement_hash, change = c ? inv_inst_tree_hash(&c->tree, c->tree.root) : 0;
  if ( c && c->register_written < 0 )
    statement = change, has = 1;
  if ( c && c->register_written >= 0 )
    last = c->register_written;
  for ( r = 0; r < 24; ++r )
  {
    if ( c && (r == c->register_written || (c->call && r == 0)) )
      v = change;
    else
      v = s->written[r] ? s->value_hash[r] : 0;
    h = (h ^ (v + (unsigned int)r * 0x9e3779b9u)) * 16777619u;
  }
  h = (h ^ (has ? statement : 0)) * 16777619u;
  h = (h ^ (unsigned int)(last + 1)) * 16777619u;
  h = (h ^ (unsigned int)(s->pop + 1)) * 16777619u;
  return h;
}

/* plain copy of a subtree (values are substituted when they are written) */
static int copy_subtree(InvTree *out, const InvTree *t, int i)
{
  const InvTreeNode *n = &t->node[i];
  int l = n->left >= 0 ? copy_subtree(out, t, n->left) : -1;
  int r = n->right >= 0 ? copy_subtree(out, t, n->right) : -1;
  return inv_inst_tree_add_like(out, n, l, r);
}

/* --- candidates ----------------------------------------------------------------------- */

#define TRIED 2048
static InvTree *tried;     /* TRIED trees, on the heap (allocate_codexp_tables) */
static int tried_count;

static int over_budget(void);
char *getenv(const char *name);
int write(int fd, const void *buffer, unsigned int size);
static int strlen_local(const char *t)
{
  int n = 0;
  while ( t[n] )
    ++n;
  return n;
}

static int add_candidate(InvTree *trees, int found, int max, const InvTree *t, char (*lines)[INV_LINE], int count)
{
  static char check[32][INV_LINE];
  int j, n, i, k, same;
  if ( over_budget() )
    return found;
  {
    extern int inv_statement_checks;
    ++inv_statement_checks;
  }
  for ( j = 0; j < tried_count; ++j )
    if ( inv_inst_tree_equal(&tried[j], tried[j].root, t, t->root) )
      return found;            /* checked already */
  if ( tried_count < TRIED )
    tried[tried_count++] = *t;
  if ( inv_inst_table_mode() && !inv_condition_mode )
  {
    /* the table: the statement the emissions compose, no codexp run (the declared types choose among the kinds) */
    if ( found < max )
      trees[found++] = *t;
    return found;
  }
  if ( inv_inst_table_mode() )
  {
    /* (an interim step: the condition's code checked on the sets' first members) */
    static InvTree first;
    first = *t;
    inv_inst_table_representatives(&first);
    t = &first;
  }
  if ( inv_condition_mode )
  {
    int cc;
    static int shown;
    extern int inv_condition_debug;
    n = inv_codexp_condition_emit(t, check, 32, &cc);
    if ( inv_condition_debug && shown < 60 )
    {
      char text[1200];
      int q;
      ++shown;
      inv_inst_tree_text(t, t->root, text, 1000);
      write(2, "  try ", 6);
      write(2, text, strlen_local(text));
      lib_sprintf(text, " -> cc %d, %d lines:", cc, n);
      write(2, text, strlen_local(text));
      for ( q = 0; q < n && q < 32; ++q )
      {
        write(2, " | ", 3);
        write(2, check[q], strlen_local(check[q]) - (check[q][0] && check[q][strlen_local(check[q]) - 1] == '\n'));
      }
      write(2, "\n", 1);
    }
    if ( cc != condition_cc )
      return found;
  }
  else
    n = inv_codexp_emit(t, check, 32);
  if ( n != count )
    return found;
  for ( i = 0, same = 1; same && i < count; ++i )
    for ( k = 0; check[i][k] || lines[i][k]; ++k )
      if ( check[i][k] != lines[i][k] )
      {
        same = 0;
        break;
      }
  if ( same && found < max )
    trees[found++] = *t;
  return found;
}

/* t with the children of the commutative nodes selected by `mask` swapped */
static int frame_address(const InvTree *t, int i);

static int commuted(InvTree *out, const InvTree *t, int i, unsigned int *bit, unsigned int mask)
{
  const InvTreeNode *n = &t->node[i];
  int l = n->left >= 0 ? commuted(out, t, n->left, bit, mask) : -1;
  int r = n->right >= 0 ? commuted(out, t, n->right, bit, mask) : -1;
  if ( (n->opcode == OP_ADD || n->opcode == OP_MUL || n->opcode == OP_AND || n->opcode == OP_XOR || n->opcode == OP_OR) && l >= 0 && r >= 0
       && !frame_address(t, i) )   /* a frame address is always ADD(A7, offset) */
  {
    if ( mask & *bit )
    {
      int swap = l;
      l = r;
      r = swap;
    }
    *bit <<= 1;
  }
  return inv_inst_tree_add_like(out, n, l, r);
}

static int commutative_count(const InvTree *t, int i)
{
  const InvTreeNode *n;
  if ( i < 0 )
    return 0;
  n = &t->node[i];
  return ((n->opcode == OP_ADD || n->opcode == OP_MUL || n->opcode == OP_AND || n->opcode == OP_XOR || n->opcode == OP_OR)
          && n->left >= 0 && n->right >= 0 && !frame_address(t, i))
         + commutative_count(t, n->left) + commutative_count(t, n->right);
}

/* t with its subtractions written as additions of the negation (the front end's form of
   a - b: crunch prints SUB for ADD(a, NEG b)) */
static int as_negated_sum(InvTree *out, const InvTree *t, int i)
{
  const InvTreeNode *n = &t->node[i];
  int l = n->left >= 0 ? as_negated_sum(out, t, n->left) : -1;
  int r = n->right >= 0 ? as_negated_sum(out, t, n->right) : -1;
  if ( n->opcode == OP_SUB && l >= 0 && r >= 0 )
  {
    int negated = inv_inst_tree_add(out, OP_NEG, out->node[r].kind, 0, r, -1);
    return negated < 0 ? -1 : inv_inst_tree_add(out, OP_ADD, n->kind, 0, l, negated);
  }
  return inv_inst_tree_add_like(out, n, l, r);
}

static int frame_address(const InvTree *t, int i);

/* t with its frame addresses plus a constant written as field accesses: ADD(c,
   ADDRESS(INDIRECT(structure, frame))) (the front end's s.f) */
static int as_field_access(InvTree *out, const InvTree *t, int i, int structure, int *changed)
{
  const InvTreeNode *n = &t->node[i];
  if ( n->opcode == OP_ADD && n->left >= 0 && n->right >= 0 )
  {
    int f = frame_address(t, n->left) ? n->left : frame_address(t, n->right) ? n->right : -1;
    int c = f == n->left ? n->right : n->left;
    if ( f >= 0 && t->node[c].opcode == OP_CONST && !t->node[c].flags )
    {
      int frame = copy_subtree(out, t, f), constant = copy_subtree(out, t, c), object, address;
      out->node[frame].kind = INV_POINTER | 4;   /* the structure's address: a pointer */
      object = inv_inst_tree_add(out, OP_INDIRECT, structure, 0, frame, -1);
      address = inv_inst_tree_add(out, OP_ADDRESS, 4, 0, object, -1);
      *changed = 1;
      return inv_inst_tree_add(out, OP_ADD, n->kind, 0, constant, address);
    }
  }
  {
    int l = n->left >= 0 ? as_field_access(out, t, n->left, structure, changed) : -1;
    int r = n->right >= 0 ? as_field_access(out, t, n->right, structure, changed) : -1;
    return inv_inst_tree_add_like(out, n, l, r);
  }
}

static int try_variants_plain(InvTree *trees, int found, int max, const InvTree *t, char (*lines)[INV_LINE], int count);

static int try_variants(InvTree *trees, int found, int max, const InvTree *t, char (*lines)[INV_LINE], int count)
{
  int k;
  found = try_variants_plain(trees, found, max, t, lines, count);
  {
    extern int inv_inst_scope_structures(int *out, int max);
    int structures[8], ns = inv_inst_scope_structures(structures, 8), q;
    for ( q = 0; q < ns; ++q )
    {
      InvTree field;
      int changed = 0;
      field.count = 0;
      field.root = as_field_access(&field, t, t->root, structures[q], &changed);
      if ( changed && field.root >= 0 )
        found = try_variants_plain(trees, found, max, &field, lines, count);
    }
  }
  for ( k = 0; k < t->count && t->node[k].opcode != OP_SUB; ++k )
    ;
  if ( k < t->count )
  {
    InvTree sum;
    sum.count = 0;
    sum.root = as_negated_sum(&sum, t, t->root);
    if ( sum.root >= 0 )
      found = try_variants_plain(trees, found, max, &sum, lines, count);
  }
  return found;
}

static int try_variants_plain(InvTree *trees, int found, int max, const InvTree *t, char (*lines)[INV_LINE], int count)
{
  int k = commutative_count(t, t->root);
  unsigned int mask;
  if ( k > 4 )
    k = 4;
  if ( inv_inst_table_mode() && !inv_condition_mode )
    k = 0;   /* (the table: the operands in the order the emissions give them, no swapped variants checked) */
  for ( mask = 0; mask < (1u << k); ++mask )
  {
    InvTree c;
    unsigned int bit = 1;
    c.count = 0;
    c.root = commuted(&c, t, t->root, &bit, mask);
    if ( c.root >= 0 )
      found = add_candidate(trees, found, max, &c, lines, count);
  }
  return found;
}

/* the statements a final state stands for */
/* the argument bytes of the calls in a candidate: the pop printed after the call
   (pop_arguments 00474913 prints the pending total, DAT_004bcce0, plus this call's) */
extern unsigned int pending_pop __asm__("DAT_004bcce0");
static void set_call_pops(InvTree *t, int pop)
{
  int k;
  for ( k = 0; k < t->count; ++k )
    if ( t->node[k].opcode == OP_CALL )
      t->node[k].value = pop >= 0 ? pop - (int)pending_pop : 0;
}

static int condition_candidates(const State *s, InvTree *trees, int found, int max, char (*lines)[INV_LINE], int count);

/* whether t assigns a register no allocation gives a variable: opt_freq's statements assign registers allocfreq
   allocated (D2-D7, A2-A6) or shift_register moved to a scratch one (variable_register); a free scratch register
   (D0/D1/A0/A1) is only codexp's own intermediate, never a statement's target */
static int assigns_free_register(const InvTree *t)
{
  const InvTreeNode *n = &t->node[t->root];
  int op = n->opcode;
  return ((op >= OP_ASSIGN && op <= OP_MOD_ASSIGN) || (op >= OP_RSHIFT_ASSIGN && op <= OP_OR_ASSIGN)) && n->left >= 0
         && t->node[n->left].opcode == OP_REG && !variable_register(t->node[n->left].value);
}

static int statements(const State *s0, InvTree *trees, int found, int max, char (*lines)[INV_LINE], int count)
{
  static State patched;
  const State *s = &patched;
  InvTree t;
  int r;
  patched = *s0;
  set_call_pops(&patched.statement, s0->pop);
  for ( r = 0; r < 24; ++r )
    if ( patched.written[r] )
      set_call_pops(&patched.value[r], s0->pop);
  if ( inv_condition_mode )
    return condition_candidates(s, trees, found, max, lines, count);
  if ( s->has_statement && !assigns_free_register(&s->statement) )
    found = try_variants(trees, found, max, &s->statement, lines, count);
  if ( s->has_statement && s->statement.node[s->statement.root].opcode == OP_CALL && s->has_pushed )
  {
    /* an argument push, then the call: one sequence node (+0x24: the pushed bytes), as
       the statement or as a structure result through A1 */
    extern int inv_inst_kind_signature(int kind);
    const InvTree *pu = &s->pushed;
    int sig = inv_inst_kind_signature(pu->node[pu->root].kind), bytes = sig >= 0 ? (sig >> 8) & 0xffff : 0, a, b2, seq;
    int kind = s->statement.node[s->statement.root].kind;
    t.count = 0;
    a = copy_subtree(&t, pu, pu->root);
    b2 = copy_subtree(&t, &s->statement, s->statement.root);
    seq = inv_inst_tree_add(&t, OP_ARGUMENT_SEQUENCE, kind, bytes, a, b2);
    t.root = seq;
    if ( seq >= 0 )
      found = try_variants(trees, found, max, &t, lines, count);
    if ( seq >= 0 && s->written[9] )
    {
      const InvTree *where = &s->value[9];
      int dst = copy_subtree(&t, where, where->root);
      dst = inv_inst_tree_add(&t, OP_INDIRECT, kind, 0, dst, -1);
      t.root = inv_inst_tree_add(&t, OP_ASSIGN, kind, 0, dst, seq);
      if ( t.root >= 0 )
        found = try_variants(trees, found, max, &t, lines, count);
    }
    {
      /* bcall's unsplit call: the sequence is the call itself, ARGUMENT_SEQUENCE(the
         arguments, the callee), +0x24 the bytes it pops (the call's pop, or the pushed
         bytes); as the statement and as a structure result through A1 */
      const InvTreeNode *call = &s->statement.node[s->statement.root];
      int pops[2], v;
      pops[0] = call->value, pops[1] = bytes;
      for ( v = 0; v < 2 && call->left >= 0; ++v )
      {
        int callee;
        if ( v && pops[1] == pops[0] )
          break;
        t.count = 0;
        a = copy_subtree(&t, pu, pu->root);
        callee = copy_subtree(&t, &s->statement, call->left);
        seq = inv_inst_tree_add(&t, OP_ARGUMENT_SEQUENCE, kind, pops[v], a, callee);
        t.root = seq;
        if ( seq >= 0 )
          found = try_variants(trees, found, max, &t, lines, count);
        if ( seq >= 0 && s->written[9] )
        {
          const InvTree *where = &s->value[9];
          int dst = copy_subtree(&t, where, where->root);
          dst = inv_inst_tree_add(&t, OP_INDIRECT, kind, 0, dst, -1);
          t.root = inv_inst_tree_add(&t, OP_ASSIGN, kind, 0, dst, seq);
          if ( t.root >= 0 )
            found = try_variants(trees, found, max, &t, lines, count);
        }
      }
    }
  }
  if ( s->has_statement && s->statement.node[s->statement.root].opcode == OP_CALL && s->written[9] )
  {
    /* a structure result: the call writes it where A1 points (LEA dest,A1 / BSR) */
    const InvTree *where = &s->value[9];
    int dst, call, kind = s->statement.node[s->statement.root].kind;
    t.count = 0;
    dst = copy_subtree(&t, where, where->root);
    dst = inv_inst_tree_add(&t, OP_INDIRECT, kind, 0, dst, -1);
    call = copy_subtree(&t, &s->statement, s->statement.root);
    t.root = inv_inst_tree_add(&t, OP_ASSIGN, kind, 0, dst, call);
    if ( t.root >= 0 )
      found = try_variants(trees, found, max, &t, lines, count);
  }
  if ( s->last_register >= 0 )
  {
    /* register = value */
    const InvTree *v = &s->value[s->last_register];
    int dst, val, kind = v->node[v->root].kind;
    t.count = 0;
    dst = inv_inst_tree_add(&t, OP_REG, kind, s->last_register, -1, -1);
    val = copy_subtree(&t, v, v->root);
    t.root = inv_inst_tree_add(&t, OP_ASSIGN, kind, 0, dst, val);
    if ( t.root >= 0 )
      found = try_variants(trees, found, max, &t, lines, count);
    /* register op= value, when the value is that register's old value op something */
    {
      const InvTreeNode *n = &v->node[v->root];
      static const int ops[][2] = {{OP_ADD, OP_ADD_ASSIGN}, {OP_SUB, OP_SUB_ASSIGN}, {OP_MUL, OP_MUL_ASSIGN},
                                   {OP_DIV, OP_DIV_ASSIGN}, {OP_MOD, OP_MOD_ASSIGN}, {OP_RSHIFT, OP_RSHIFT_ASSIGN},
                                   {OP_LSHIFT, OP_LSHIFT_ASSIGN}, {OP_AND, OP_AND_ASSIGN}, {OP_XOR, OP_XOR_ASSIGN},
                                   {OP_OR, OP_OR_ASSIGN}};
      int k;
      for ( k = 0; k < 10; ++k )
        if ( n->opcode == ops[k][0] && n->left >= 0 && v->node[n->left].opcode == OP_REG
             && v->node[n->left].value == s->last_register && n->right >= 0 )
        {
          t.count = 0;
          dst = inv_inst_tree_add(&t, OP_REG, v->node[n->left].kind, s->last_register, -1, -1);
          val = copy_subtree(&t, v, n->right);
          t.root = inv_inst_tree_add(&t, ops[k][1], n->kind, 0, dst, val);
          if ( t.root >= 0 )
            found = try_variants(trees, found, max, &t, lines, count);
        }
    }
  }
  return found;
}

#define BEAM 128
#define EMISSIONS 48   /* candidate trees kept per emission */
static int same_state(const State *a, const State *b)
{
  int r;
  if ( a->has_statement != b->has_statement || a->last_register != b->last_register || a->pop != b->pop
       || a->temps != b->temps || a->has_pushed != b->has_pushed
       || (a->has_pushed && !inv_inst_tree_equal(&a->pushed, a->pushed.root, &b->pushed, b->pushed.root)) )
    return 0;
  for ( r = 0; r < a->temps; ++r )
    if ( !inv_inst_tree_equal(&a->temp_value[r], a->temp_value[r].root, &b->temp_value[r], b->temp_value[r].root)
         || !inv_inst_tree_equal(&a->temp_address[r], a->temp_address[r].root, &b->temp_address[r], b->temp_address[r].root) )
      return 0;
  if ( a->has_statement && !inv_inst_tree_equal(&a->statement, a->statement.root, &b->statement, b->statement.root) )
    return 0;
  for ( r = 0; r < 24; ++r )
    if ( a->written[r] != b->written[r]
         || (a->written[r] && !inv_inst_tree_equal(&a->value[r], a->value[r].root, &b->value[r], b->value[r].root)) )
      return 0;
  return 1;
}

/* the lines of a runtime helper call starting at p: its argument pushes and loads, the
   "\tBSR\t__name" and "\t.STK\t-N" lines (and a TST of the result); 0 if none */
static int helper_length(char (*lines)[INV_LINE], int p, int count)
{
  int k;
  for ( k = p; k < count && k < p + 8; ++k )
  {
    const char *l = lines[k];
    if ( l[0] == '\t' && l[1] == 'B' && l[2] == 'S' && l[3] == 'R' && l[4] == '\t' && l[5] == '_' && l[6] == '_' )
    {
      int end = k + 1;
      const char *n;
      if ( end >= count )
        return 0;
      n = lines[end];
      if ( !(n[0] == '\t' && n[1] == '.' && n[2] == 'S' && n[3] == 'T' && n[4] == 'K') )
        return 0;
      ++end;
      if ( end < count && lines[end][0] == '\t' && lines[end][1] == 'T' && lines[end][2] == 'S' && lines[end][3] == 'T'
           && lines[end][6] == '\t' && lines[end][7] == 'D' && lines[end][8] == '0' )
        ++end;
      return end - p;
    }
    if ( l[0] == '.' || (l[0] == '\t' && (l[1] == 'B' || l[1] == 'J')) )
      return 0;
  }
  return 0;
}

/* ".++" / "\tADDQ.L\t#T,A7" or "\tLEA\tT(A7),A7" / ".+-": T, else -1 */
/* the pop instruction "\tADDQ.L\t#T,A7" / "\tADD.L\t#T,A7" / "\tLEA\tT(A7),A7": T, else -1 */
static int pop_line(const char *l)
{
  int k, v, n;
  char digits[32];
  if ( l[0] == '\t' && l[1] == 'A' && l[2] == 'D' && l[3] == 'D' )
  {
    for ( k = 0; l[k] && l[k] != '#'; ++k )
      ;
    if ( !l[k] )
      return -1;
    for ( ++k, n = 0; l[k] && l[k] != ',' && n < 31; ++k )
      digits[n++] = l[k];
    if ( l[k] != ',' || l[k + 1] != 'A' || l[k + 2] != '7' )
      return -1;
  }
  else if ( l[0] == '\t' && l[1] == 'L' && l[2] == 'E' && l[3] == 'A' && l[4] == '\t' )
  {
    for ( k = 5, n = 0; l[k] && l[k] != '(' && n < 31; ++k )
      digits[n++] = l[k];
    if ( l[k] != '(' || l[k + 1] != 'A' || l[k + 2] != '7' || l[k + 3] != ')' || l[k + 5] != 'A' || l[k + 6] != '7' )
      return -1;
  }
  else
    return -1;
  digits[n] = 0;
  if ( inv_format_number(digits, &v) != n )
    return -1;
  return v;
}

/* the arguments' pop after a call (pop_arguments 00474913): in a region of its own,
   ".++" or ".-+" .. ".+-" or ".--" (dropped by peep when a later pop takes it over), or
   the bare instruction; T and the lines taken, else -1 */
static int pop_region(char (*lines)[INV_LINE], int available, int *taken)
{
  if ( available >= 3 && lines[0][0] == '.' && (lines[0][1] == '+' || lines[0][1] == '-') && lines[0][2] == '+'
       && lines[2][0] == '.' && (lines[2][1] == '+' || lines[2][1] == '-') && lines[2][2] == '-' )
  {
    *taken = 3;
    return pop_line(lines[1]);
  }
  *taken = 1;
  return available >= 1 ? pop_line(lines[0]) : -1;
}

/* forward checks one statement may use (a statement outside the model would otherwise
   try every split over the whole grammar) */
#define STATEMENT_BUDGET 6000
static int statement_start, statement_exhausted;
int inv_statements_over_budget;
int inv_statement_checks;   /* candidates of whole statements tried (diagnostics) */
static int over_budget(void)
{
  extern int inv_probes;
  if ( !statement_exhausted && inv_probes - statement_start > STATEMENT_BUDGET )
  {
    statement_exhausted = 1;
    ++inv_statements_over_budget;
  }
  return statement_exhausted;
}

/* states by position in the lines, modulo RING, with a hash
   set of each position's states */
#define RING 10            /* positions kept: an emission has up to 9 lines (a helper call) */
static State (*beam)[BEAM];   /* RING rows, on the heap */
void *calloc(unsigned int count, unsigned int size);
__attribute__((constructor)) static void allocate_codexp_tables(void)
{
  tried = calloc(TRIED, sizeof(*tried));
  beam = calloc(RING, sizeof(*beam));
}
static int beam_size[RING];
#define BEAM_SLOTS 512
static unsigned int beam_slot_hash[RING][BEAM_SLOTS], beam_slot_stamp[RING][BEAM_SLOTS], beam_stamp[RING];
static int beam_slot_state[RING][BEAM_SLOTS];

static void beam_clear(int b)
{
  ++beam_stamp[b];
}

static void beam_insert(int b, unsigned int h, int state)
{
  int k;
  for ( k = (int)(h % BEAM_SLOTS); beam_slot_stamp[b][k] == beam_stamp[b]; k = (k + 1) % BEAM_SLOTS )
    ;
  beam_slot_stamp[b][k] = beam_stamp[b];
  beam_slot_hash[b][k] = h;
  beam_slot_state[b][k] = state;
}

/* is the state `s` after `c` among position b's states (same hash, then the same) */
static int beam_seen(int b, unsigned int h, const State *s, const Change *c)
{
  static State candidate;
  int k, built = 0;
  for ( k = (int)(h % BEAM_SLOTS); beam_slot_stamp[b][k] == beam_stamp[b]; k = (k + 1) % BEAM_SLOTS )
    if ( beam_slot_hash[b][k] == h )
    {
      if ( !built )
      {
        candidate = *s;
        apply_change(&candidate, c);
        built = 1;
      }
      if ( same_state(&beam[b][beam_slot_state[b][k]], &candidate) )
        return 1;
    }
  return 0;
}

/* The statement's lines split into emissions, states carried along by symbolic
   execution.  Shortest emissions first (`every` 0): at each position only the
   shortest emission inv_inst accepts.  Every split (`every` 1): all lengths 1-4 at
   each position, for an operand load that also reads as an assignment of its own
   ("MOVE.L A7,A0" before pushes through A0). */
static int split(char (*lines)[INV_LINE], int count, InvTree *trees, int max, int every)
{
  static InvTree emission[EMISSIONS];
  int p, k, found = 0, r;
  for ( k = 0; k < RING; ++k )
    beam_size[k] = 0, beam_clear(k);
  for ( r = 0; r < 24; ++r )
  {
    if ( inv_codexp_cached_set[r] && inv_codexp_cached[r].root >= 0 )
      beam[0][0].value[r] = inv_codexp_cached[r];   /* the reuse list's value: not written here */
    else
    {
      beam[0][0].value[r].count = 0;
      beam[0][0].value[r].root = inv_inst_tree_add(&beam[0][0].value[r], OP_REG, 4, r, -1, -1);
    }
    beam[0][0].written[r] = 0;
  }
  beam[0][0].has_statement = 0;
  beam[0][0].last_register = -1;
  beam[0][0].pop = -1;
  for ( r = 0; r < 24; ++r )
    beam[0][0].value_hash[r] = 0;
  beam[0][0].statement_hash = 0;
  beam[0][0].temps = 0;
  beam[0][0].has_pushed = 0;
  beam_size[0] = 1;
  beam_insert(0, state_hash(&beam[0][0], 0), 0);
  for ( p = 0; p < count; ++p )
  {
    int n, from = p % RING, pop, taken;
    if ( !beam_size[from] )
      continue;
    if ( over_budget() )
      return 0;
    if ( pop_region(lines + p, count - p, &taken) < 0 && lines[p][0] == '.' && (lines[p][1] == '+' || lines[p][1] == '-')
         && (lines[p][2] == '+' || lines[p][2] == '-') )
    {
      /* a region marker around other code (a store the peepholer may drop): no code */
      int to = (p + 1) % RING;
      for ( k = 0; k < beam_size[from] && beam_size[to] < BEAM; ++k )
      {
        beam[to][beam_size[to]] = beam[from][k];
        beam_insert(to, state_hash(&beam[to][beam_size[to]], 0), beam_size[to]);
        ++beam_size[to];
      }
      beam_size[from] = 0;
      beam_clear(from);
      continue;
    }
    if ( (pop = pop_region(lines + p, count - p, &taken)) >= 0 )
    {
      /* the arguments' pop after a call */
      int to = (p + taken) % RING;
      for ( k = 0; k < beam_size[from] && beam_size[to] < BEAM; ++k )
      {
        beam[to][beam_size[to]] = beam[from][k];
        beam[to][beam_size[to]].pop = pop;
        beam_insert(to, state_hash(&beam[to][beam_size[to]], 0), beam_size[to]);
        ++beam_size[to];
      }
      beam_size[from] = 0;
      beam_clear(from);
      continue;
    }
    /* the lengths tried here: a runtime helper call first (its argument pushes up to the
       .STK line are one emission; each push alone would read as a push statement), then
       1-4 lines */
    int lengths[12], length_count = 0, li, helper = helper_length(lines, p, count), templated[8], tn, q;
    extern int inv_inst_template_lengths(const char *line, int *lengths, int max);
    if ( helper > 1 && helper <= 9 )
      lengths[length_count++] = helper;
    /* then the lengths of the templates this line begins (the rule table inverted: a
       zero extension's MOVEQ.L #0,Dn begins a two-line template), longest first */
    tn = inv_inst_template_lengths(lines[p], templated, 8);
    for ( q = 0; q < tn; ++q )
      if ( templated[q] != helper && templated[q] <= 4 && p + templated[q] <= count )
        lengths[length_count++] = templated[q];
    for ( n = 1; n <= 4 && p + n <= count; ++n )
    {
      for ( q = 0; q < length_count && lengths[q] != n; ++q )
        ;
      if ( q == length_count )
        lengths[length_count++] = n;
    }
    for ( li = 0; li < length_count; ++li )
    {
      int m, e, to;
      n = lengths[li];
      m = inv_inst(lines + p, n, emission, EMISSIONS);
      to = (p + n) % RING;
      if ( m <= 0 )
        continue;
      for ( k = 0; k < beam_size[from]; ++k )
        for ( e = 0; e < m && beam_size[to] < BEAM; ++e )
        {
          /* the change first; a state is copied only when it is new (equal ones come
             from equal semantics): a hash set per position */
          static Change change;
          unsigned int h;
          if ( !execute_change(&beam[from][k], &emission[e], &change) )
            continue;
          h = state_hash(&beam[from][k], &change);
          if ( beam_seen(to, h, &beam[from][k], &change) )
            continue;
          beam[to][beam_size[to]] = beam[from][k];
          apply_change(&beam[to][beam_size[to]], &change);
          beam_insert(to, h, beam_size[to]++);
        }
      if ( !every )
        break;
    }
    beam_size[from] = 0;
    beam_clear(from);
  }
  for ( k = 0; k < beam_size[count % RING]; ++k )
    found = statements(&beam[count % RING][k], trees, found, max, lines, count);
  return found;
}

static int codexp_pass(char (*lines)[INV_LINE], int count, InvTree *trees, int max);

static const char *register_text(int r)
{
  static const char *names[16] = {"D0", "D1", "D2", "D3", "D4", "D5", "D6", "D7", "A0", "A1", "A2", "A3", "A4", "A5", "A6", "A7"};
  return r >= 0 && r < 16 ? names[r] : "";
}
static int mentions(char (*lines)[INV_LINE], int count, const char *name)
{
  int k, c;
  for ( k = 0; k < count; ++k )
    for ( c = 0; lines[k][c]; ++c )
      if ( lines[k][c] == name[0] && lines[k][c + 1] == name[1] && !(lines[k][c + 2] >= '0' && lines[k][c + 2] <= '9') )
        return 1;
  return 0;
}

/* the reuse list now (crunch's register contents cache, DAT_004bb8a8; track_register_expression 00484304 adds,
   find_reused_register 00484db6 searches): each entry's register (+8) and expression (+12) as the value
   inv_codexp reads that register as (inv_codexp_cached, inv_inst_tree_of_node).  A register's first entry in the list
   (codexp_reuse_first_entry): trkreg 004845e0 pushes each entry at the head (reuse_list_push), and load 0044d0f0's
   reuse_register_matches 00485536 compares a register node with the wanted register's first entry only (the recorded example's
   `MOVE.L A5,D1` tracks D1 as A5's constant, then as the register read itself: the next statement's `(long) source`
   reads D1).  Traced: the original compiler trace analysis/phase12/traces/reuse-first-entry-v1.txt.
   O(entries x the entry's nodes) */
void inv_codexp_read_reuse_list(void)
{
  extern char *reuse_list __asm__("DAT_004bb8a8");
  char *e;
  int r, first = !inv_rules_off("codexp_reuse_first_entry");
  for ( r = 0; r < 24; ++r )
    inv_codexp_cached_set[r] = 0;
  for ( e = reuse_list; e; e = *(char **)e )
  {
    int reg = *(short *)(e + 8), why = 0, root = -1;
    InvNode *x = *(InvNode **)(e + 12);
    if ( reg < 0 || reg >= 24 || !x || (first && inv_codexp_cached_set[reg]) )
      continue;
    inv_codexp_cached[reg].count = 0;
    if ( inv_inst_tree_of_node(x, &inv_codexp_cached[reg], &root, &why) )
      inv_codexp_cached[reg].root = root, inv_codexp_cached_set[reg] = 1;
  }
}

/* a register the reuse list says holds a value reads as itself or as that value: the
   statement read both ways (without the list first; with it when nothing came, or when
   the code names a listed register), the candidates of both */
int inv_codexp(char (*lines)[INV_LINE], int count, InvTree *trees, int max)
{
  int saved[24], r, found, any = 0, named = 0;
  for ( r = 0; r < 24; ++r )
  {
    saved[r] = inv_codexp_cached_set[r], inv_codexp_cached_set[r] = 0;
    any |= saved[r];
    named |= saved[r] && mentions(lines, count, register_text(r));
  }
  found = codexp_pass(lines, count, trees, max);
  if ( any && (!found || named) && found < max )
  {
    static InvTree more[64];
    int m, k, q;
    for ( r = 0; r < 24; ++r )
      inv_codexp_cached_set[r] = saved[r];
    m = codexp_pass(lines, count, more, max - found < 64 ? max - found : 64);
    for ( k = 0; k < m && found < max; ++k )
    {
      for ( q = 0; q < found && !inv_inst_tree_equal(&trees[q], trees[q].root, &more[k], more[k].root); ++q )
        ;
      if ( q == found )
        trees[found++] = more[k];
    }
  }
  for ( r = 0; r < 24; ++r )
    inv_codexp_cached_set[r] = saved[r];
  return found;
}

static int codexp_pass(char (*lines)[INV_LINE], int count, InvTree *trees, int max)
{
  int found;
  extern int inv_probes, inv_scope_generation;
  int k;
  ++inv_scope_generation;    /* the identifier table may have changed since the last statement */
  statement_start = inv_probes;
  statement_exhausted = 0;
  tried_count = 0;
  found = split(lines, count, trees, max, 0);
  if ( !found )
    found = split(lines, count, trees, max, 1);
  if ( !found )
  {
    /* the dictionary's shapes came from other contexts: the whole grammar */
    extern int inv_whole_search;
    int whole = inv_whole_search;
    inv_whole_search = 1;
    tried_count = 0;
    found = split(lines, count, trees, max, 0);
    if ( !found )
      found = split(lines, count, trees, max, 1);
    inv_whole_search = whole;
  }
  return found;
}

/* the conditions a final state stands for, from crunch's condition mode (00421eaf with
   request flags 1): a comparison prints its compare (TEST_VALUE 64 of its operands; TEST
   34 of the operand compared with 0), any other scalar is tested (TEST 34, or the flags
   of the operator or register assignment that computed it: the condition the assignment
   itself), and LNOT inverts the condition code: each candidate and its LNOT */
static int condition_candidate(InvTree *trees, int found, int max, const InvTree *b, char (*lines)[INV_LINE], int count)
{
  int value;
  found = try_variants_plain(trees, found, max, b, lines, count);   /* (the commutative nodes' operand orders) */
  for ( value = 0; value <= 1; ++value )
  {
    /* make_logical_not's node, type int: +0x24 1 for !x (the condition inverted), 0 for
       !!x (a second ! flipped it back: the condition itself) */
    InvTree t;
    int l;
    t.count = 0;
    l = copy_subtree(&t, b, b->root);
    t.root = l >= 0 ? inv_inst_tree_add(&t, OP_LNOT, 4, value, l, -1) : -1;
    if ( t.root >= 0 )
      found = try_variants_plain(trees, found, max, &t, lines, count);
  }
  return found;
}

/* crunch's condition mode narrows an AND with a constant that fits half the width (the
   loop at its opcode 83: backend_convert_expression_type to the half-width kind): the
   AND's sources twice as wide (inv_backend_convert_expression_type_any's narrowing inverse), each a candidate */
static int widened_masks(InvTree *trees, int found, int max, const InvTree *v, char (*lines)[INV_LINE], int count)
{
  static InvTree sources[64], expanded[64];
  extern short ccm_type_widths[] __asm__("DAT_004bdb80");
  int kinds[] = {3, 0x23, 4, 0x24, 5, 0x25}, k, m, i, e, ne;
  const InvTreeNode *n = &v->node[v->root];
  int width = ccm_type_widths[inv_inst_kind_type(n->kind)->kind_qualifiers & 0xf];
  if ( n->opcode != OP_AND )
    return found;
  m = inv_backend_convert_expression_type_any(v, v->root, n->kind, sources, 64);
  for ( i = 0; i < m; ++i )
  {
    ne = inv_inst_tree_expand(&sources[i], expanded, 64);
    for ( e = 0; e < ne; ++e )
    {
      int sk = expanded[e].node[expanded[e].root].kind;
      for ( k = 0; k < 6 && kinds[k] != sk; ++k )
        ;
      if ( k < 6 && ccm_type_widths[sk & 0xf] == 2 * width && expanded[e].node[expanded[e].root].opcode == OP_AND )
        found = condition_candidate(trees, found, max, &expanded[e], lines, count);
    }
  }
  return found;
}

static int comparisons(InvTree *trees, int found, int max, const InvTree *a, int ai, const InvTree *b, int bi, char (*lines)[INV_LINE], int count)
{
  int op, kinds[2], nk = 1, k;
  kinds[0] = 4;              /* construct_86_91's make_node(op, a, b, int) */
  if ( a->node[ai].kind != 4 )
    kinds[nk++] = a->node[ai].kind;   /* emit_switch's comparisons of the switch value: its type */
  for ( k = 0; k < nk; ++k )
    for ( op = OP_EQ; op <= OP_GE; ++op )
    {
      InvTree t;
      int l, r;
      t.count = 0;
      l = copy_subtree(&t, a, ai);
      r = copy_subtree(&t, b, bi);
      t.root = l >= 0 && r >= 0 ? inv_inst_tree_add(&t, op, kinds[k], 0, l, r) : -1;
      if ( t.root >= 0 )
        found = condition_candidate(trees, found, max, &t, lines, count);
    }
  return found;
}

static int condition_candidates(const State *s, InvTree *trees, int found, int max, char (*lines)[INV_LINE], int count)
{
  InvTree zero, t;
  if ( s->has_statement )
  {
    const InvTree *st = &s->statement;
    const InvTreeNode *n = &st->node[st->root];
    if ( n->opcode == OP_TEST && n->left >= 0 )
    {
      InvTree x;
      inv_make_binary_folded_subtree(st, n->left, &x);
      found = condition_candidate(trees, found, max, &x, lines, count);   /* the value tested */
      zero.count = 0;
      zero.root = inv_inst_tree_add(&zero, OP_CONST, x.node[x.root].kind, 0, -1, -1);
      found = comparisons(trees, found, max, &x, x.root, &zero, zero.root, lines, count);
      found = comparisons(trees, found, max, &zero, zero.root, &x, x.root, lines, count);
    }
    if ( n->opcode == OP_TEST_VALUE && n->left >= 0 && n->right >= 0 )
    {
      found = comparisons(trees, found, max, st, n->left, st, n->right, lines, count);
      found = comparisons(trees, found, max, st, n->right, st, n->left, lines, count);
    }
  }
  if ( s->last_register >= 0 )
  {
    /* the flags of the value's own computation: the value, or the register assignment */
    const InvTree *v = &s->value[s->last_register];
    int dst, val, kind = v->node[v->root].kind;
    found = condition_candidate(trees, found, max, v, lines, count);
    found = widened_masks(trees, found, max, v, lines, count);
    zero.count = 0;
    zero.root = inv_inst_tree_add(&zero, OP_CONST, kind, 0, -1, -1);
    found = comparisons(trees, found, max, v, v->root, &zero, zero.root, lines, count);
    t.count = 0;
    dst = inv_inst_tree_add(&t, OP_REG, kind, s->last_register, -1, -1);
    val = copy_subtree(&t, v, v->root);
    t.root = dst >= 0 && val >= 0 ? inv_inst_tree_add(&t, OP_ASSIGN, kind, 0, dst, val) : -1;
    if ( t.root >= 0 )
      found = condition_candidate(trees, found, max, &t, lines, count);
  }
  return found;
}

/* the conditions whose condition code (00421dc1, with the branch's labels) prints these
   lines and returns cc */
int inv_codexp_condition(char (*lines)[INV_LINE], int count, int cc, const int *labels, InvTree *trees, int max)
{
  int found;
  extern int inv_scope_generation;
  ++inv_scope_generation;
  statement_start = inv_probes;
  statement_exhausted = 0;
  tried_count = 0;
  inv_condition_mode = 1;
  condition_cc = cc;
  condition_labels[0] = labels ? labels[0] : 0;
  condition_labels[1] = labels ? labels[1] : 0;
  found = split(lines, count, trees, max, 0);
  if ( !found )
  {
    tried_count = 0;
    found = split(lines, count, trees, max, 1);
  }
  inv_condition_mode = 0;
  return found;
}

/* Trace inverse of codexp (00421c63), from its code and its own recursion (a direct call: its
   records inline), parsed once in the code's order over the nodes' words (a journal: the tree
   before, the constructors' results as made, crunch's trees after): under opt_1c only the
   busy registers cleared; else the expression the code root, with a wanted rule crunched by
   it (crunch) and loaded (load); a memory reference (19) by its result rule (backend_type_class,
   backend_select_result_rule): one needing a non-register path stored into a frame temporary
   of its type (copy_words8, allocate_frame_slot, frame_off, make_indirection, make_node 51)
   whose assignment is coded again, else its condition code (condition_code); another crunched
   for its effects (context 4); then the code root's registers released
   (ccm_release_tree_registers) and no register left busy (else the codexp error).  So the
   journal and the trace give the code root after (inv_codexp_member: 1, 0, or -1 for the
   codexp error and a node the journal does not give). */
extern char opt_1c_cx __asm__("DAT_004be65c");

typedef struct { unsigned int pointer; InvNode node; } CxNode;
typedef struct
{
  const InvNodeAt *journal;
  int journal_count, applied;
  void *root;
  CxNode *pool;
  int pool_count, pool_max;
  const InvDriverCall *calls;
  int count, k;
  unsigned int code_root, type_at;
} CxState;

static int cx_compare(const void *a, const void *b)
{
  unsigned int x = ((const CxNode *)a)->pointer, y = ((const CxNode *)b)->pointer;
  return (x > y) - (x < y);
}

static void cx_kept(void *node)
{
  (void)node;
}

static int cx_set(CxState *s, unsigned int pointer, const InvNode *node)
{
  CxNode **found;
  if ( s->pool_count >= s->pool_max )
    return 0;
  s->pool[s->pool_count].pointer = pointer;
  if ( !(found = tsearch(&s->pool[s->pool_count], &s->root, cx_compare)) )
    return 0;
  if ( *found == &s->pool[s->pool_count] )
    ++s->pool_count;
  (*found)->node = *node;
  return 1;
}

static InvNode *cx_node(CxState *s, unsigned int pointer)
{
  CxNode key, **found;
  key.pointer = pointer;
  return (found = tfind(&key, &s->root, cx_compare)) ? &(*found)->node : 0;
}

static int cx_applied(CxState *s)
{
  for ( ; s->applied < s->journal_count && s->journal[s->applied].record <= s->k; ++s->applied )
    if ( !cx_set(s, s->journal[s->applied].pointer, &s->journal[s->applied].node) )
      return 0;
  return 1;
}

static const InvDriverCall *cx_take(CxState *s, int kind, unsigned int a, int any, int *status)
{
  const InvDriverCall *c;
  if ( s->k >= s->count || s->calls[s->k].kind != kind || (!any && s->calls[s->k].a != a) )
    return *status = 0, (const InvDriverCall *)0;
  c = &s->calls[s->k++];
  if ( !cx_applied(s) )
    return *status = -1, (const InvDriverCall *)0;
  return c;
}

#define CX_TAKE(kind, a) do { if ( !(c = cx_take(s, (kind), (unsigned int)(a), 0, &status)) ) return status; } while ( 0 )
#define CX_TAKE_ANY(kind) do { if ( !(c = cx_take(s, (kind), 0, 1, &status)) ) return status; } while ( 0 )
#define CX_NEED(x) do { if ( !(x) ) return 0; } while ( 0 )

/* the node crunched (no jump pair, no slot): its words at entry, its tree after */
static int cx_crunched(CxState *s, unsigned int node, unsigned int rule, unsigned int context)
{
  const InvDriverCall *c;
  const InvNode *n;
  int status;
  if ( !(n = cx_node(s, node)) )
    return -1;
  {
    unsigned int opcode = (unsigned int)(int)(signed char)n->opcode_0a, left = n->left_1c, right = n->right_20;
    CX_TAKE(INV_DRIVER_CRUNCH, node);
    CX_NEED(c->b == rule && !c->c && !c->d && c->e == context && !c->out);
    CX_TAKE(INV_DRIVER_CRUNCH_STATE, opcode);
    CX_NEED(c->b == left && c->c == right && !c->out && !c->value);
  }
  return 1;
}

static int cx_codexp(CxState *s, unsigned int rule, unsigned int tree)
{
  const InvDriverCall *c;
  const InvNode *n;
  int status;
  if ( opt_1c_cx )
    return 1;   /* (the busy registers cleared) */
  s->code_root = tree;
  if ( rule )
  {
    if ( (status = cx_crunched(s, tree, rule, 0)) != 1 )
      return status;
    CX_TAKE(INV_DRIVER_LOAD, rule);
    CX_NEED(c->b == tree && !c->c);
  }
  else
  {
    if ( !(n = cx_node(s, tree)) )
      return -1;
    if ( n->opcode_0a == 19 )
    {
      unsigned int type_class;
      CX_TAKE(INV_DRIVER_TYPE_CLASS, tree);
      type_class = c->value;
      CX_TAKE(INV_DRIVER_SELECT_RESULT, type_class);
      if ( c->out )
      {
        unsigned int type, offset, address, object, store;
        CX_TAKE_ANY(INV_DRIVER_COPY8);
        if ( !(n = cx_node(s, tree)) )
          return -1;
        CX_NEED(c->b == tree && c->c == ((const unsigned int *)n)[0] && c->d == ((const unsigned int *)n)[1]);
        type = c->a;
        CX_TAKE(INV_DRIVER_FRAME_SLOT, type);
        CX_NEED(!c->b);
        offset = c->value;
        CX_TAKE(INV_DRIVER_FRAME_OFF, offset);
        CX_NEED(c->b == type);
        address = c->value;
        CX_TAKE(INV_DRIVER_MAKE_INDIRECTION, address);
        object = c->value;
        CX_TAKE(INV_DRIVER_MAKE_NODE, 0x33);
        CX_NEED(c->b == object && c->c == tree && c->d == type);
        store = c->value;
        if ( (status = cx_codexp(s, 0, store)) != 1 )
          return status;
      }
      else
      {
        CX_TAKE(INV_DRIVER_CONDITION_CODE, tree);
        CX_NEED(!c->b);
      }
    }
    else if ( (status = cx_crunched(s, tree, 0, 4)) != 1 )
      return status;
  }
  CX_TAKE(INV_DRIVER_RELEASE_TREE, s->code_root);
  return 1;
}

int inv_codexp_member(const void *rule, const void *tree, unsigned int root_after, unsigned int busy_after, const InvNodeAt *journal, int journal_count,
                      const InvDriverCall *calls, int count, void *work, unsigned int work_size)
{
  CxState s;
  int status;
  memset(&s, 0, sizeof(s));
  s.journal = journal, s.journal_count = journal_count, s.pool = work, s.pool_max = (int)(work_size / sizeof(CxNode)), s.calls = calls, s.count = count;
  s.code_root = root_after;
  if ( busy_after && !opt_1c_cx )
    return -1;   /* (the codexp error: a register still busy) */
  status = !cx_applied(&s) ? -1 : cx_codexp(&s, (unsigned int)rule, (unsigned int)tree);
  if ( status == 1 )
    status = s.k == count && s.code_root == root_after && (!opt_1c_cx || !busy_after);
  tdestroy(s.root, cx_kept);
  return status;
}

/* ---------------------------------------------------------------------------------------------------------------
   The generating inverse of codexp (phase 12.2 task 7): the lines of one expression action -> the statement trees
   (inv_codexp_generate), codexp 00421c63's branches: without a wanted rule a statement's root crunched in the
   statement context (crunch 00421eaf, context 4: its value dropped, so its view after is open: link 6 with an open
   node); with a wanted rule (a value into a register: genblk 004479d4's return block with return_rule) crunch(tree,
   rule) and then load(rule, tree) (0044d0f0: its own crunch of the crunched node prints nothing, then inst of
   ASSIGN(REG, node) unless the node is in the register): link 4 with the rule's register (inv_load_generate: the
   crunch's lines and the load's at each boundary; traced: analysis/phase12/traces/return-value-v1.txt); a class-19
   root (a structure) through backend_select_result_rule's frame temporary or condition_code (not yet).  O(link 6),
   O(link 4) with a wanted rule. */
int inv_codexp_generate(char (*lines)[INV_LINE], int count, int wanted_register, const InvGenState *state, InvGenTree *out, int max, int *total)
{
  InvGenTree after;
  InvGenNode n;
  if ( wanted_register >= 0 )
    return inv_load_generate(wanted_register, lines, count, state, out, max, total);
  memset(&n, 0, sizeof(n));
  n.left = n.right = -1, n.sign = -1;
  n.opcode = -1, n.classes = 0xffffffffu;
  after.count = 0, after.after = -1, after.root = inv_gen_add(&after, &n);
  {
    int m = inv_crunch_generate(lines, count, &after, after.root, state, out, max, total), k;
    for ( k = 0; k < m; ++k )
      inv_inst_register_store_fold(&out[k]), inv_crunch_split_compound_fold(&out[k]);   /* (inst's register store of an assignment
                                                   operator's left; crunch's split of a compound one whose left is reused) */
    return m;
  }
}

/* The condition an if's source names for its branch (statement 00411a57's 'I': bb_ebcc of make_logical_not(c); codexp's
   condition mode inverts the condition code for an LNOT, condition_candidate above): from the branch's tree x the c
   whose make_logical_not codexp prints with x's branch.  A comparison x: the relation inverted (its condition code's
   inverse, EQ / NE, LT / GE, GT / LE: codexp(LNOT(c)) is the compare with the inverse of c's code, x's); an LNOT x
   (+0x24 1): its operand (make_logical_not's new node undone); else LNOT(x), make_logical_not's own node (its +0x24
   flipped: !!x, x's code).  Measured (the original compiler trace `if (a != 3)`, `if (!(a == 3))` and the goto
   form compile alike.  1 with *c.  O(the tree) */
int inv_codexp_condition_negation(const InvTree *x, InvTree *c)
{
  static const int inverted[] = {OP_NE, OP_EQ, OP_GE, OP_LE, OP_GT, OP_LT};   /* (EQ NE LT GT LE GE, 86 .. 91) */
  const InvTreeNode *r = &x->node[x->root];
  int l;
  if ( x->root < 0 )
    return 0;
  if ( !inv_rules_off("codexp_condition_negation") && r->opcode >= OP_EQ && r->opcode <= OP_GE )
  {
    *c = *x;
    c->node[c->root].opcode = inverted[r->opcode - OP_EQ];
    return 1;
  }
  if ( !inv_rules_off("codexp_condition_negation") && r->opcode == OP_LNOT && r->value == 1 && r->left >= 0 )
  {
    inv_make_binary_folded_subtree(x, r->left, c);
    return c->root >= 0;
  }
  c->count = 0;
  l = inv_make_binary_folded_tree_copy_into(c, x, x->root);
  c->root = l >= 0 ? inv_inst_tree_add(c, OP_LNOT, 4, 1, l, -1) : -1;
  return c->root >= 0;
}
