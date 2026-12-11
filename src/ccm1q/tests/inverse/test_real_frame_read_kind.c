/* inv_gen_to_tree's kind of a read of a frame variable (the generating direction, Phase 12 task 12).

   The truth: repl_auto 00404ec3 itself.  The wrapper reads its address node before the real call (VAR v, the variable's
   entry) and after it (the frame address ADD(REG, CONST o), the constant a frame offset, flag 8) and the load parent
   (INDIRECT of that address, the declaration's type: make_indirection 0048b806 of make_variable_node's address).  The
   pair is a frame home (inv_repl_auto_homes_note class 3: v at +o), as the core's HOME rows give it.  The read as the
   generation has it (inv_gen_from_tree) with every class of its size open (a push's or a copy's rule takes any of them:
   an int's and a pointer's for 4 bytes), read back as a tree of kinds with that home (inv_gen_to_tree) must have the
   truth's type (a pointer the same pointee, a scalar the same class and size: the registry's spellings of one type
   alike); else wrong.  The input's `@expect frame_reads_wrong <n>` is the most wrong ones and
   `@expect frame_reads_checked <n>` the least checked (exit 1 otherwise).  An address pushed as an argument (the load
   parent a push, 33) likewise: the push generated with its size's classes open, back as kinds with that home, must have
   the truth's type (the argument's: an array's name its element's pointer, `&x` x's; `@expect frame_addresses_wrong <n>`,
   `@expect frame_addresses_checked <n>`).
   Usage: test_real_frame_read_kind OPTIONS INPUT (synthetic-frame-reads.i) */
#include "ccm1q_raw.h"
#include "inverse.h"
#include "tree_probe.h"
extern void __cdecl repl_auto_real(unsigned int event_index, void *load_parent, void *address_node, int allow_direct) __asm__("FUN_00404ec3_real");
extern int named_sds_main(int argc, const char **argv, const char **envp) __asm__("named_sds_main");
extern int __cdecl class_size_bytes_fr(unsigned int type_class) __asm__("FUN_004863f0");
int write(int fd, const void *buffer, unsigned int size);
int on_exit(void (*function)(int, void *), void *argument);
void _exit(int code);
FILE *fopen(const char *path, const char *mode);
int fclose(FILE *stream);
char *fgets(char *buffer, int size, FILE *stream);

static int checked, wrong, wanted_wrong = -1, wanted_checked = -1;
static int addresses_checked, addresses_wrong, wanted_addresses_wrong = -1, wanted_addresses_checked = -1;

static void say(const char *s)
{
  write(2, s, strlen(s));
}

/* (an argument's frame address: the home, the push with its size's classes open, back as kinds, its type against the
   truth's.  O(nodes)) */
static void address_check(const InvTree *before, const InvTree *after, const InvTree *parent)
{
  static InvGenTree g;
  static InvTree back;
  static InvHomes homes;
  static char want[96], got[96];
  const InvTreeNode *v = &before->node[before->root], *a = &after->node[after->root], *p = &parent->node[parent->root];
  int size, c;
  unsigned int open = 0;
  if ( v->opcode != OP_VARIABLE || a->opcode != OP_ADD || a->left < 0 || a->right < 0 || after->node[a->left].opcode != OP_REG
       || after->node[a->right].opcode != OP_CONST || !(after->node[a->right].flags & 8) || p->left < 0
       || parent->node[p->left].opcode != OP_ADD || !inv_inst_kind_type(p->kind) || (c = inv_inst_kind_class(p->kind)) < 0 || c >= 32 )
    return;
  size = class_size_bytes_fr((unsigned int)c);
  for ( c = 0; c < 32; ++c )
    if ( c != 19 && class_size_bytes_fr((unsigned int)c) == size )
      open |= 1u << c;   /* (every scalar class of the push's size: an int's and a pointer's for 4 bytes) */
  inv_repl_auto_homes_clear(&homes);
  inv_repl_auto_homes_note(&homes, 3, after->node[a->right].value, v->value);
  g.count = 0, g.after = -1, back.count = 0;
  if ( (g.root = inv_gen_from_tree(parent, parent->root, &g)) < 0 || g.node[g.root].left < 0 )
    return;
  g.node[g.root].classes = open, g.node[g.node[g.root].left].classes = open;
  inv_parse_operator_c_type(inv_inst_kind_type(p->kind), "", want, sizeof(want));
  got[0] = 0;
  inv_gen_homes = &homes;
  back.root = inv_gen_to_tree(&g, g.root, &back);
  inv_gen_homes = 0;
  if ( back.root >= 0 && inv_inst_kind_type(back.node[back.root].kind) )
    inv_parse_operator_c_type(inv_inst_kind_type(back.node[back.root].kind), "", got, sizeof(got));
  ++addresses_checked;
  if ( back.root < 0 || strcmp(want, got) )
  {
    char k[96];
    snprintf(k, sizeof(k), " (%s at %d)", inv_ccm_symbol_text_name(v->value), after->node[a->right].value);
    ++addresses_wrong, say("WRONG FRAME ADDRESS: want "), say(want), say(" got "), say(got[0] ? got : "none"), say(k), say("\n");
  }
}

/* (the frame read's check: the home, the read with its size's classes open, back as kinds.  O(nodes)) */
static void check(const InvTree *before, const InvTree *after, const InvTree *parent)
{
  static InvGenTree g;
  static InvTree back;
  static InvHomes homes;
  static char want[96], got[96];
  const InvTreeNode *v, *a, *p;
  int size, c;
  unsigned int open = 0;
  if ( before->root < 0 || after->root < 0 || parent->root < 0 )
    return;
  v = &before->node[before->root], a = &after->node[after->root], p = &parent->node[parent->root];
  if ( p->opcode == OP_PUSH )
  {
    address_check(before, after, parent);
    return;
  }
  if ( v->opcode != OP_VARIABLE || a->opcode != OP_ADD || a->left < 0 || a->right < 0 || after->node[a->left].opcode != OP_REG
       || after->node[a->right].opcode != OP_CONST || !(after->node[a->right].flags & 8) || p->opcode != OP_INDIRECT
       || !inv_inst_kind_type(p->kind) || (c = inv_inst_kind_class(p->kind)) < 0 || c >= 32 )
    return;
  size = class_size_bytes_fr((unsigned int)c);
  for ( c = 0; c < 32; ++c )
    if ( c != 19 && class_size_bytes_fr((unsigned int)c) == size )
      open |= 1u << c;   /* (every scalar class of the read's size) */
  inv_repl_auto_homes_clear(&homes);
  inv_repl_auto_homes_note(&homes, 3, after->node[a->right].value, v->value);
  g.count = 0, g.after = -1, back.count = 0;
  if ( (g.root = inv_gen_from_tree(parent, parent->root, &g)) < 0 )
    return;
  g.node[g.root].classes = open;
  inv_parse_operator_c_type(inv_inst_kind_type(p->kind), "", want, sizeof(want));
  got[0] = 0;
  inv_gen_homes = &homes;
  back.root = inv_gen_to_tree(&g, g.root, &back);
  inv_gen_homes = 0;
  if ( back.root >= 0 && inv_inst_kind_type(back.node[back.root].kind) )
    inv_parse_operator_c_type(inv_inst_kind_type(back.node[back.root].kind), "", got, sizeof(got));
  ++checked;
  if ( back.root < 0 || (inv_inst_kind_type(p->kind)->derivation_count ? strcmp(want, got) != 0
                                                                     : inv_inst_kind_signature(p->kind) != inv_inst_kind_signature(back.node[back.root].kind)) )
  {
    char k[96];
    snprintf(k, sizeof(k), " (kinds %x %x, %s at %d)", (unsigned int)p->kind, back.root >= 0 ? (unsigned int)back.node[back.root].kind : 0u, inv_ccm_symbol_text_name(v->value), after->node[a->right].value);
    ++wrong, say("WRONG FRAME READ: want "), say(want), say(" got "), say(got[0] ? got : "none"), say(k), say("\n");
  }
}

/* repl_auto: the address before and after, the load parent after, then the check; a push's operand with the push.
   O(the trees' nodes) */
static void *last_push;
void __cdecl repl_auto_wrapper(unsigned int event_index, void *load_parent, void *address_node, int allow_direct) __asm__("FUN_00404ec3");
void __cdecl repl_auto_wrapper(unsigned int event_index, void *load_parent, void *address_node, int allow_direct)
{
  static InvTree before, after, parent;
  tree_probe_read(address_node, &before);
  repl_auto_real(event_index, load_parent, address_node, allow_direct);
  tree_probe_read(address_node, &after);
  tree_probe_read(load_parent, &parent);
  check(&before, &after, &parent);
  if ( last_push && (unsigned int)address_node == ((InvNode *)last_push)->left_1c )
  {
    /* (the push's operand, the address repl_auto replaced in place: the push read again as the address's parent) */
    tree_probe_read(last_push, &parent);
    if ( parent.root >= 0 && parent.node[parent.root].opcode == OP_PUSH )
      check(&before, &after, &parent);
  }
  last_push = before.root >= 0 && before.node[before.root].opcode == OP_PUSH ? address_node : 0;   /* (repl_auto walks a
                                                                      tree's nodes in order: a push, then its operand) */
}

/* (the input's `@expect frame_reads_wrong <n>` and `@expect frame_reads_checked <n>`.  O(the input)) */
static void read_expectations(const char *path)
{
  static char line[512];
  FILE *f = fopen(path, "r");
  const char *at;
  while ( f && fgets(line, sizeof(line), f) )
    if ( (at = strstr(line, "@expect frame_reads_wrong ")) )
      wanted_wrong = (int)strtol(at + 26, 0, 10);
    else if ( (at = strstr(line, "@expect frame_reads_checked ")) )
      wanted_checked = (int)strtol(at + 28, 0, 10);
    else if ( (at = strstr(line, "@expect frame_addresses_wrong ")) )
      wanted_addresses_wrong = (int)strtol(at + 30, 0, 10);
    else if ( (at = strstr(line, "@expect frame_addresses_checked ")) )
      wanted_addresses_checked = (int)strtol(at + 32, 0, 10);
  if ( f )
    fclose(f);
}

/* the counts at the compiler's exit.  O(1) */
static void report(int status, void *argument)
{
  char row[160];
  (void)status, (void)argument;
  snprintf(row, sizeof(row), "frame reads: %d checked, %d wrong\n", checked, wrong);
  say(row);
  snprintf(row, sizeof(row), "frame addresses pushed: %d checked, %d wrong\n", addresses_checked, addresses_wrong);
  say(row);
  if ( (wanted_wrong >= 0 && wrong > wanted_wrong) || (wanted_checked >= 0 && checked < wanted_checked)
       || (wanted_addresses_wrong >= 0 && addresses_wrong > wanted_addresses_wrong)
       || (wanted_addresses_checked >= 0 && addresses_checked < wanted_addresses_checked) )
    _exit(1);
}

/* the compiler on OPTIONS INPUT with the wrapper in place.  O(the compilation) */
int test_main(int argc, const char **argv, const char **envp) __asm__("FUN_00418282");
int test_main(int argc, const char **argv, const char **envp)
{
  const char *compile[3];
  (void)argc;
  on_exit(report, 0);
  read_expectations(argv[2]);
  compile[0] = "cc68000", compile[1] = argv[1], compile[2] = argv[2];
  return named_sds_main(3, compile, envp);
}
