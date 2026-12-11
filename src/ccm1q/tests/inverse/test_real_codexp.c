/* inv_codexp on the real statements of a compilation.

   The compiler is linked with codexp wrapped (its definition renamed
   FUN_00421c63_real).  Each call prints as usual; the wrapper takes the lines it
   printed, gives them to inv_codexp (with the statement's real allocation context)
   and checks that the statement's own tree is among the results.  Statements with
   nodes the inverse does not model yet are counted by reason.  Usage:
   test_real_codexp OPTIONS INPUT  (prints the counts when the compiler exits). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern int __cdecl codexp_real(void *rule, InvNode *node) __asm__("FUN_00421c63_real");
extern int named_sds_main(int argc, const char **argv, const char **envp) __asm__("named_sds_main");
extern FILE *asm_output __asm__("DAT_004a26c0");
extern int registers_taken __asm__("DAT_004bdc24");
extern int frame_size __asm__("DAT_004bdc20");
extern char frame_pointer_mode __asm__("DAT_004bd6a1");
extern FILE *__cdecl lib_fopen(const char *name, const char *mode) __asm__("FUN_00497720");
extern int __cdecl lib_fclose(FILE *stream) __asm__("FUN_00498b60");
extern char *__cdecl lib_fgets(char *buffer, int size, FILE *stream) __asm__("_fgets");
extern int __cdecl lib_fputs(const char *text, FILE *stream) __asm__("_fputs");
extern int lib_sprintf(char *buffer, const char *format, ...) __asm__("_sprintf");
int write(int fd, const void *buffer, unsigned int size);
int fork(void);
int waitpid(int pid, int *status, int options);
void _exit(int code);
int on_exit(void (*function)(int, void *), void *argument);
char *getenv(const char *name);
int atoi(const char *text);
int clock_gettime(int clock, void *spec);

static int model_mismatch;
/* the converter (0044db64_inst.inv.c, inv_inst_tree_of_node) and its switches */
#define keep_flag4 inv_inst_tree_of_node_keep_flag4
#define exact_types inv_inst_tree_of_node_exact_types
#define convert_virtual inv_inst_tree_of_node_virtual
#define represented inv_inst_tree_of_node_represented
#define derived_class inv_inst_tree_of_node_derived_class
#define convert inv_inst_tree_of_node
static const char *phase = "compiler";
static int negate_calls, negate_modelled, negate_recovered, negate_printed;   /* make_negate round trip */
static int add_calls, add_pointer, add_folded, add_modelled, add_recovered, add_printed;   /* construct_72 */
static int construct_calls[128];   /* node_construct calls by operator */
static const char *unary_names[] = {"make_address_of", "make_address_of_function", "make_unary_plus", "make_complement", "make_increment (prefix)"};
static int unary_calls[5], unary_folded[5], unary_modelled[5], unary_recovered[5], unary_printed;
static int increment_postfix_calls;
#define PASSES 14
static const char *pass_names[PASSES] = {"tail recursion 004415c0", "branch folding 00441788", "split_calls 00459663",
                                         "finding objects 004635f9", "lifetimes 004502b0", "lifetimes 00449a51",
                                         "0046157c", "scrubbing 00468dff", "scrubbing 004431d0", "scrubbing 004614d0",
                                         "opt_freq 00401cb0", "postflag_collapse 00469bed",
                                         "deadcode_removal 00433cb0", "fold_expressions 004431f6"};
static int pass_calls[PASSES], pass_changed[PASSES], pass_printed[PASSES];
static int split_checks, split_recovered, split_printed, split_ids_right, split_ids_mutation;
static int dead_calls, dead_removed, dead_replaced, dead_flags_cleared;
static int fold_counts[6];
static int fold_parse_calls, fold_parse_read, fold_parse_exact, fold_parse_exact_expressions, fold_parse_valid, fold_parse_printed, fold_parse_done;
static int fold_c_calls, fold_c_printed;
static int scrub_calls, scrub_changed, scrub_recovered, scrub_printed;
static int late_calls, late_changed, late_recovered;
static int fold_model_calls, fold_model_equal, fold_model_printed, fold_model_negations, fold_model_rules[32];
static int stmt_functions, stmt_unread, stmt_differ, stmt_recovered, stmt_printed;
static int opt_fold_calls, opt_fold_removed, opt_fold_retargeted, opt_fold_flipped, opt_fold_exit_changes[8][8], opt_fold_masks[64], opt_fold_mask_changed[64], opt_fold_nmasks;
static unsigned int opt_fold_mask_value[64];
static int repl_trees, repl_recovered, repl_ambiguous, repl_unnamed, repl_count_differs, repl_parameter_loads;
static int chain_step_calls[8], chain_step_same[8];   /* the chain round trips (INV_CHAIN_STEPS) */
static const char *chain_step_names[8];
static int chain_functions, chain_undone, chain_trees, chain_trees_undone, chain_c_functions, chain_c_printed;   /* the chain (INV_CHAIN) */
static int back_count, back_capture;   /* the back chain (INV_BACK) */
static int fold_blocks, fold_unfolded, fold_recovered, fold_same, fold_other;   /* fold_exp, fold_last, fold_intermediate, fold_complex (constant), fold_complex (definition), 004436fc */

static int cse_passes, cse_blocks, cse_changed_blocks, cse_recovered, cse_missed, cse_printed, cse_temporaries;   /* local subexpressions */
static int condition_calls, condition_modelled, condition_lines_total, condition_shapes_printed;   /* 00421dc1 */
static int condition_exact, condition_equivalent, condition_missed, condition_printed, condition_other_kinds;
static int call_calls, call_modelled, call_recovered, call_arguments, call_arguments_recovered, call_printed, call_cast_arguments, call_with_casts;   /* bcall */
/* the operand pairs of a front-end round trip (one wrapper uses them at a time: after
   its real call returns) */
#define FRONT_PAIRS 16384
static InvTree *front_firsts, *front_seconds;   /* on the heap */
void *calloc(unsigned int count, unsigned int size);
__attribute__((constructor)) static void allocate_front_pairs(void)
{
  front_firsts = calloc(FRONT_PAIRS, sizeof(InvTree));
  front_seconds = calloc(FRONT_PAIRS, sizeof(InvTree));
}
static int compare_results[8][4], compare_modelled, compare_recovered, compare_printed;
static int comma_calls[2], comma_dropped[2], comma_modelled[2], comma_recovered[2], comma_printed;   /* construct_49_50 */
static int operator_calls[128], operator_other[128], operator_modelled[128], operator_recovered[128], operator_printed;   /* / % << >> & ^ | */   /* construct_86_91: [result kind][operand pointers]: CONST, the operator node, LNOT, COMMA, other */
static int assignment_calls[128], indirection_calls, address_of_calls;
static int indirection_modelled, indirection_recovered, indirection_printed;   /* make_indirection */
static int not_calls, not_folded, not_modelled, not_recovered, not_printed;   /* make_logical_not */
static int assign_results[128], assign_modelled, assign_recovered, assign_printed, assign_cast;   /* make_assignment (=) */
static int opassign_calls, opassign_dropped, opassign_modelled, opassign_recovered, opassign_printed;   /* += -= */
static int sub_calls, sub_difference, sub_folded, sub_modelled, sub_recovered, sub_printed;   /* construct_73 */
static int statement_cost, cost_recovered, cost_missing, cost_max_recovered;   /* where a fault in the test process happened */
void (*signal(int number, void (*handler)(int)))(int);
extern int __cdecl backend_type_class(InvType *type) __asm__("FUN_00486135");
static int statements, recovered, equivalent, missing, scope[128], printed, dumped, skip_inverse, skip_capture, limit,
  dump_reason, reason_dumped;
static double inverse_time;

static double now(void)
{
  int t[2];
  clock_gettime(1, t);
  return t[0] + t[1] * 1e-9;
}

static void say(const char *text)
{
  int n = 0;
  while ( text[n] )
    ++n;
  write(2, text, n);
}

static void fault(int number)
{
  char text[128];
  lib_sprintf(text, "FAULT %d in %s, statement %d\n", number, phase, statements);
  say(text);
  _exit(3);
}

int unlink(const char *path);

static void report(int status, void *argument)
{
  static char text[16384];
  int k, n;
  unlink(inv_inst_scratch_path("inst.s"));
  unlink(inv_inst_scratch_path("codexp.s"));
  unlink(inv_inst_scratch_path("capture.s"));
  for ( k = 0; k < INV_PARALLEL; ++k )
  {
    char name[16];
    lib_sprintf(name, "check%d.s", k);
    unlink(inv_inst_scratch_path(name));
  }
  extern int inv_probes, inv_probe_timeouts, inv_budget_exhausted;
  n = lib_sprintf(text, "real codexp statements: %d checked, %d recovered exactly, %d up to type class, %d not recovered, %.1f s in inv_codexp (%d checks, %d timeouts, %d emissions over budget); %d whose modelled tree prints other lines; out of scope:",
                  statements, recovered, equivalent, missing, inverse_time, inv_probes, inv_probe_timeouts, inv_budget_exhausted, model_mismatch);
  for ( k = 0; k < 128; ++k )
    if ( scope[k] )
      n += lib_sprintf(text + n, " %d:%d", k, scope[k]);
  {
    extern int inv_shape_hits, inv_shape_misses, inv_statements_over_budget, inv_statement_checks;
    n += lib_sprintf(text + n, "\n  shape dictionary: %d emissions found within known shapes, %d not; %d statements over the check budget",
                     inv_shape_hits, inv_shape_misses, inv_statements_over_budget);
    n += lib_sprintf(text + n, "\n  checks: %d for recovered statements (at most %d for one), %d for the others; %d whole-statement candidates",
                     cost_recovered, cost_max_recovered, cost_missing, inv_statement_checks);
  }
  if ( add_calls )
    n += lib_sprintf(text + n, "\n  construct_72 round trip: %d calls (%d with a pointer), %d folded, %d inverted: %d operand pairs recovered",
                     add_calls, add_pointer, add_folded, add_modelled, add_recovered);
  {
    int any = 0;
    for ( k = 0; k < 128; ++k )
      if ( construct_calls[k] )
        n += lib_sprintf(text + n, "%s %d:%d", any++ ? "," : "\n  node_construct calls by operator:", k, construct_calls[k]);
    for ( k = any = 0; k < 128; ++k )
      if ( assignment_calls[k] )
        n += lib_sprintf(text + n, "%s %d:%d", any++ ? "," : "\n  make_assignment calls by operator:", k, assignment_calls[k]);
    n += lib_sprintf(text + n, "\n  make_indirection calls: %d, make_address_of calls: %d", indirection_calls, address_of_calls);
    if ( indirection_modelled )
      n += lib_sprintf(text + n, "\n  make_indirection round trip: %d calls, %d in the model, %d operands recovered", indirection_calls,
                       indirection_modelled, indirection_recovered);
  }
  {
    static const char *names[] = {"CONST", "operator", "LNOT", "COMMA", "other"};
    int c, q;
    for ( c = 0; c < 5; ++c )
      for ( q = 0; q < 4; ++q )
        if ( compare_results[c][q] )
          n += lib_sprintf(text + n, "\n  construct_86_91 results %s, operands %s: %d", names[c],
                           q == 0 ? "arithmetic" : q == 1 ? "pointer first" : q == 2 ? "pointer second" : "both pointers / not modelled", compare_results[c][q]);
  }
  if ( assign_modelled )
  {
    int any = 0;
    n += lib_sprintf(text + n, "\n  make_assignment (=) round trip: %d make_node results, %d operand pairs recovered, %d right sides of a cast's pointer type (lost); results by opcode:",
                     assign_modelled, assign_recovered, assign_cast);
    for ( k = 0; k < 128; ++k )
      if ( assign_results[k] )
        n += lib_sprintf(text + n, "%s %d:%d", any++ ? "," : "", k, assign_results[k]);
  }
  if ( opassign_calls )
    n += lib_sprintf(text + n, "\n  make_assignment (+= -=) round trip: %d calls, %d giving the left side (op= 0), %d inverted: %d operand pairs recovered",
                     opassign_calls, opassign_dropped, opassign_modelled, opassign_recovered);
  for ( k = 0; k < 5; ++k )
    if ( unary_calls[k] )
      n += lib_sprintf(text + n, "\n  %s round trip: %d calls, %d folded, %d inverted: %d operands recovered", unary_names[k],
                       unary_calls[k], unary_folded[k], unary_modelled[k], unary_recovered[k]);
  for ( k = 0; k < PASSES; ++k )
    if ( pass_calls[k] )
      n += lib_sprintf(text + n, "\n  pass %s: %d calls, %d changed the trees", pass_names[k], pass_calls[k], pass_changed[k]);
  if ( fold_counts[0] + fold_counts[1] + fold_counts[2] + fold_counts[3] + fold_counts[4] + fold_counts[5] )
    n += lib_sprintf(text + n, "\n  folds: fold_exp %d, fold_last %d, fold_intermediate %d, fold_complex constant %d, fold_complex definition %d, folding constants 004436fc %d",
                     fold_counts[0], fold_counts[1], fold_counts[2], fold_counts[3], fold_counts[4], fold_counts[5]);
  if ( late_calls )
    n += lib_sprintf(text + n, "\n  late fold round trip: %d fold_branches(1, x) calls, %d changed the flow, %d the same as the flow before once both given back", late_calls, late_changed, late_recovered);
  for ( k = 0; k < 8; ++k )
    if ( chain_step_calls[k] )
      n += lib_sprintf(text + n, "\n  chain step %s: %d calls, %d given back exactly", chain_step_names[k], chain_step_calls[k], chain_step_same[k]);
  if ( chain_functions )
    n += lib_sprintf(text + n, "\n  chain (opt_freq's output back to the first fold's): %d functions, %d given back exactly; opt_freq's trees %d, %d undone; C text: %d functions, %d printed",
                     chain_functions, chain_undone, chain_trees, chain_trees_undone, chain_c_functions, chain_c_printed);
  if ( scrub_calls )
    n += lib_sprintf(text + n, "\n  scrub round trip: %d calls, %d changed the tree count, %d given back exactly", scrub_calls, scrub_changed, scrub_recovered);
  if ( fold_c_calls )
    n += lib_sprintf(text + n, "\n  C text: %d functions, %d printed", fold_c_calls, fold_c_printed);
  if ( fold_parse_calls )
    n += lib_sprintf(text + n, "\n  fold inverse: %d folded flows, %d read into statements, %d valid (their blocks fold to the flow), %d the front end's exactly, %d but for equal expressions' nodes",
                     fold_parse_calls, fold_parse_read, fold_parse_valid, fold_parse_exact, fold_parse_exact_expressions);
  if ( fold_model_calls )
  {
    int q;
    n += lib_sprintf(text + n, "\n  fold model: %d fold_branches calls, %d equal to the real (%d negations matched); rules:", fold_model_calls, fold_model_equal, fold_model_negations);
    for ( q = 0; q < 32; ++q )
      if ( fold_model_rules[q] )
        n += lib_sprintf(text + n, " %d:%d", q, fold_model_rules[q]);
  }
  if ( stmt_functions )
    n += lib_sprintf(text + n, "\n  statement round trip: %d functions, %d recovered, %d not read, %d whose model differs",
                     stmt_functions, stmt_recovered, stmt_unread, stmt_differ);
  if ( opt_fold_calls )
  {
    int a, b2;
    n += lib_sprintf(text + n, "\n  opt_fold: %d calls, %d blocks removed, %d jumps retargeted, %d conditions flipped; exits changed:",
                     opt_fold_calls, opt_fold_removed, opt_fold_retargeted, opt_fold_flipped);
    for ( a = 0; a < 8; ++a )
      for ( b2 = 0; b2 < 8; ++b2 )
        if ( opt_fold_exit_changes[a][b2] )
          n += lib_sprintf(text + n, " %d->%d x%d", a, b2, opt_fold_exit_changes[a][b2]);
    n += lib_sprintf(text + n, "; masks:");
    for ( a = 0; a < opt_fold_nmasks; ++a )
      n += lib_sprintf(text + n, " %x %d/%d", opt_fold_mask_value[a], opt_fold_mask_changed[a], opt_fold_masks[a]);
  }
  if ( repl_trees )
    n += lib_sprintf(text + n, "\n  repl_auto round trip: %d trees after opt_freq, %d recovered (%d parameter loads dropped); home notes naming %d entries, %d no entry; %d functions whose tree count differs",
                     repl_trees, repl_recovered, repl_parameter_loads, repl_ambiguous, repl_unnamed, repl_count_differs);
  if ( fold_blocks )
    n += lib_sprintf(text + n, "\n  fold_complex round trip: %d blocks, %d folded into their exit, %d recovered; %d unchanged, %d changed otherwise",
                     fold_blocks, fold_unfolded, fold_recovered, fold_same, fold_other);
  if ( dead_calls )
    n += lib_sprintf(text + n, "\n  deadcode_removal: %d calls, %d actions removed (kind 29), %d replaced by their effects, %d variables' flags 0x20002 cleared",
                     dead_calls, dead_removed, dead_replaced, dead_flags_cleared);
  if ( split_checks )
    n += lib_sprintf(text + n, "\n  split_calls round trip: %d functions, %d recovered; statement numbers moved with the trees right in %d (unmoved: %d)",
                     split_checks, split_recovered, split_ids_right, split_ids_mutation);
  if ( cse_passes )
    n += lib_sprintf(text + n, "\n  local subexpressions round trip: %d passes, %d temporaries, %d blocks, %d changed, %d recovered, %d not",
                     cse_passes, cse_temporaries, cse_blocks, cse_changed_blocks, cse_recovered, cse_missed);
  if ( condition_calls )
    n += lib_sprintf(text + n, "\n  conditions: %d calls, %d in the model, %d lines; %d recovered exactly, %d up to type class, %d found with other kinds only, %d not found",
                     condition_calls, condition_modelled, condition_lines_total, condition_exact, condition_equivalent, condition_other_kinds, condition_missed);
  if ( call_calls )
    n += lib_sprintf(text + n, "\n  bcall round trip: %d calls, %d in the model, %d recovered (callee and every argument), %d up to cast-typed arguments; %d arguments, %d recovered, %d of a cast's pointer type (lost)",
                     call_calls, call_modelled, call_recovered, call_with_casts, call_arguments, call_arguments_recovered, call_cast_arguments);
  if ( increment_postfix_calls )
    n += lib_sprintf(text + n, "\n  make_increment (postfix): %d calls (the pending list: not inverted)", increment_postfix_calls);
  if ( not_calls )
    n += lib_sprintf(text + n, "\n  make_logical_not round trip: %d calls, %d folded constants, %d inverted: %d operands recovered",
                     not_calls, not_folded, not_modelled, not_recovered);
  for ( k = 0; k < 128; ++k )
    if ( operator_calls[k] )
      n += lib_sprintf(text + n, "\n  operator %d round trip: %d calls, %d other results (folded, reduced), %d inverted: %d operand pairs recovered",
                       k, operator_calls[k], operator_other[k], operator_modelled[k], operator_recovered[k]);
  for ( k = 0; k < 2; ++k )
    if ( comma_calls[k] )
      n += lib_sprintf(text + n, "\n  construct_49_50 (%d) round trip: %d calls, %d without a left side (dropped), %d inverted: %d operand pairs recovered",
                       49 + k, comma_calls[k], comma_dropped[k], comma_modelled[k], comma_recovered[k]);
  if ( compare_modelled )
    n += lib_sprintf(text + n, "\n  construct_86_91 round trip: %d operator or LNOT results of arithmetic operands, %d operand pairs recovered",
                     compare_modelled, compare_recovered);
  if ( sub_calls )
    n += lib_sprintf(text + n, "\n  construct_73 round trip: %d calls (%d pointer differences, not inverted yet), %d folded, %d inverted: %d operand pairs recovered",
                     sub_calls, sub_difference, sub_folded, sub_modelled, sub_recovered);
  if ( negate_calls )
    n += lib_sprintf(text + n, "\n  make_negate round trip: %d calls, %d in the model, %d operands recovered", negate_calls,
                     negate_modelled, negate_recovered);
  n += lib_sprintf(text + n, "\n  derived types given a pointer representative: %d nodes; without one, by type class:", represented);
  for ( k = 0; k < 32; ++k )
    if ( derived_class[k] )
      n += lib_sprintf(text + n, " %d:%d", k, derived_class[k]);
  lib_sprintf(text + n, "\n  (out of scope: node opcode; 118 return value, 120 other derived type (array, function, pointer to pointer), 121 virtual register, 122 frame-offset constant)\n");
  say(text);
}

/* compiler node -> tree description; 0 with a reason if a node is outside the model */
static int front_tracing = -1;   /* INV_FRONT_TRACE: the front end's constructors */
static void dump_variable(InvNode *n);
static int exact_tree(InvNode *n, InvTree *t);

/* node fields, indented by depth (children of the operators convert() follows) */
static void dump_node(InvNode *n, int depth)
{
  char text[256];
  int op = (signed char)n->opcode_0a;
  lib_sprintf(text, "%*sop %d type %x %x\n", depth * 2, "", op, ((unsigned int *)&n->type)[0], ((unsigned int *)&n->type)[1]);
  say(text);
  lib_sprintf(text, "%*sop %d kind %x deriv %d/%d flags %x 0b %x 0c %x 10 %x 14 %x 18 %x 1c %x 20 %x 24 %x\n", depth * 2, "",
              op, n->type.kind_qualifiers, n->type.derivation_count, n->type.derivation_index, n->flags_08, n->unknown_0b,
              n->unknown_0c, n->unknown_10, n->unknown_14, n->unknown_18, n->left_1c, n->right_20, n->third_24);
  say(text);
  if ( op == OP_SYMBOL && n->left_1c > 0x10000 )
  {
    /* the symbol entry's words (where its declared type is) */
    unsigned int *e = (unsigned int *)n->left_1c;
    int k;
    lib_sprintf(text, "%*sentry:", depth * 2 + 2, "");
    say(text);
    for ( k = 0; k < 12; ++k )
    {
      lib_sprintf(text, " %x", e[k]);
      say(text);
    }
    lib_sprintf(text, " | node type %x %x\n", ((unsigned int *)&n->type)[0], ((unsigned int *)&n->type)[1]);
    say(text);
  }
  if ( depth > 6 || op == OP_CONST || op == OP_REG || op == OP_SYMBOL )
    return;
  if ( n->left_1c > 0x10000 )
    dump_node((InvNode *)n->left_1c, depth + 1);
  if ( n->right_20 > 0x10000 && (op != OP_CALL || n->right_20 != n->left_1c) )
    dump_node((InvNode *)n->right_20, depth + 1);
}

/* --- trace of the real compiler (diagnostics, INV_TRACE_INST): each inst call of a
   statement with its node tree, the rules whose templates it expanded and its text --- */
typedef struct
{
  InvTree tree;
  int converted, depth, rules;
  const void *rule[8];
  char lines[8][INV_LINE];
  int line_count;
} TraceEntry;
static TraceEntry trace[48];
static int trace_count, tracing, trace_depth, trace_current = -1;
extern int __cdecl inst_real(void *records, InvNode *node, void *wanted, unsigned int flags) __asm__("FUN_0044db64_real");
int __cdecl inst_wrapper(void *records, InvNode *node, void *wanted, unsigned int flags) __asm__("FUN_0044db64");
int __cdecl inst_wrapper(void *records, InvNode *node, void *wanted, unsigned int flags)
{
  int result, outer = trace_current, k;
  if ( !tracing || trace_count >= 48 )
    return inst_real(records, node, wanted, flags);
  {
    TraceEntry *e = &trace[trace_count];
    int reason = 0, root = -1, pid, status;
    const char *path = inv_inst_scratch_path("trace.s");
    e->tree.count = 0;
    convert_virtual = 1;
    e->converted = convert(node, &e->tree, &root, &reason);
    convert_virtual = 0;
    e->tree.root = root;
    e->depth = trace_depth;
    e->rules = 0;
    e->line_count = 0;
    pid = fork();
    if ( pid == 0 )
    {
      inv_inst_child_begin();
      tracing = 0;
      asm_output = lib_fopen(path, "w");
      inst_real(records, node, wanted, flags);
      lib_fclose(asm_output);
      _exit(0);
    }
    waitpid(pid, &status, 0);
    if ( status == 0 )
    {
      FILE *in = lib_fopen(path, "r");
      char line[INV_LINE + 8];
      while ( in && lib_fgets(line, sizeof(line), in) )
        if ( line[0] != '\n' && e->line_count < 8 )
        {
          for ( k = 0; line[k] && k < INV_LINE - 1; ++k )
            e->lines[e->line_count][k] = line[k];
          e->lines[e->line_count++][k] = 0;
        }
      if ( in )
        lib_fclose(in);
    }
    trace_current = trace_count++;
  }
  ++trace_depth;
  result = inst_real(records, node, wanted, flags);
  --trace_depth;
  trace_current = outer;
  return result;
}

extern unsigned int __cdecl expand_real(void *record, InvNode *node, unsigned int excluded, char *left, char *right) __asm__("FUN_0046ddc0_real");
unsigned int __cdecl expand_wrapper(void *record, InvNode *node, unsigned int excluded, char *left, char *right) __asm__("FUN_0046ddc0");
unsigned int __cdecl expand_wrapper(void *record, InvNode *node, unsigned int excluded, char *left, char *right)
{
  if ( tracing && trace_current >= 0 && trace[trace_current].rules < 8 )
    trace[trace_current].rule[trace[trace_current].rules++] = record;
  return expand_real(record, node, excluded, left, right);
}

static void trace_report(void)
{
  char text[2048];
  int k, j;
  for ( k = 0; k < trace_count; ++k )
  {
    TraceEntry *e = &trace[k];
    if ( e->converted )
      inv_inst_tree_text(&e->tree, e->tree.root, text, sizeof(text));
    else
      lib_sprintf(text, "(not modelled)");
    lib_sprintf(text + 1500, "  %*sinst %s; rules", e->depth * 2, "", text);
    say(text + 1500);
    for ( j = 0; j < e->rules; ++j )
    {
      const unsigned char *r = (const unsigned char *)e->rule[j];
      const char *tpl = *(const char **)(r + 16);
      char t2[160];
      int q;
      for ( q = 0; tpl && tpl[q] && q < 120; ++q )
        t2[q] = tpl[q] == '\n' ? '|' : tpl[q] == '\t' ? ' ' : tpl[q];
      t2[q] = 0;
      lib_sprintf(text, " %p op %d [%s]", e->rule[j], r[5], t2);
      say(text);
    }
    say("\n");
    for ( j = 0; j < e->line_count; ++j )
      say("  "), lib_sprintf(text, "%*s  > ", e->depth * 2, ""), say(text), say(e->lines[j]);
  }
}

/* --- trace of the front end's tree constructors (INV_FRONT_TRACE): the C operator,
   the operand trees, the tree built --- */
static int dumped_variables;
static void dump_variable(InvNode *n)
{
  /* the first variable nodes' words (where the entry is) */
  char text[400];
  unsigned int *w = (unsigned int *)n;
  int k, len;
  if ( dumped_variables++ >= 4 )
    return;
  len = lib_sprintf(text, "VARIABLE NODE:");
  for ( k = 0; k < 12; ++k )
    len += lib_sprintf(text + len, " %x", w[k]);
  if ( n->left_1c > 0x10000 )
    len += lib_sprintf(text + len, " | left entry text %s", inv_ccm_symbol_text_name((int)n->left_1c));
  lib_sprintf(text + len, "\n");
  say(text);
}
static void front_log(const char *what, int op, InvNode *a, InvNode *b, InvNode *result)
{
  static InvTree t;
  char text[3000], part[1000];
  int root, reason, n;
  if ( front_tracing < 0 )
    front_tracing = getenv("INV_FRONT_TRACE") != 0;
  if ( !front_tracing )
    return;
  n = lib_sprintf(text, "FRONT %s %d:", what, op);
  {
    InvNode *nodes[3];
    int k;
    nodes[0] = a, nodes[1] = b, nodes[2] = result;
    for ( k = 0; k < 3; ++k )
    {
      if ( !nodes[k] )
        continue;
      t.count = 0;
      reason = 0;
      root = -1;
      exact_types = 1;
      convert_virtual = 1;
      if ( convert(nodes[k], &t, &root, &reason) )
      {
        t.root = root;
        inv_inst_tree_text(&t, t.root, part, sizeof(part));
      }
      else
        lib_sprintf(part, "(reason %d)", reason);
      exact_types = 0;
      convert_virtual = 0;
      n += lib_sprintf(text + n, " %s%s", k == 2 ? "=> " : "", part);
    }
  }
  lib_sprintf(text + n, "\n");
  say(text);
}

extern InvNode *__cdecl node_construct_real(int op, InvNode *a, InvNode *b) __asm__("FUN_0040e67a_real");

static int has_constant_child(const InvTree *t)
{
  const InvTreeNode *n = &t->node[t->root];
  return n->opcode == OP_ADD && (t->node[n->left].opcode == OP_CONST || t->node[n->right].opcode == OP_CONST);
}

static void say_miss(const char *what, const InvTree *a, const char *op, const InvTree *b, const InvTree *out, int m)
{
  char text[1100];
  say(what);
  inv_inst_tree_text(a, a->root, text, 1000);
  say(text);
  say(op);
  inv_inst_tree_text(b, b->root, text, 1000);
  say(text);
  say(" => ");
  inv_inst_tree_text(out, out->root, text, 1000);
  say(text);
  lib_sprintf(text, " (%d pairs)\n", m);
  say(text);
  if ( getenv("INV_KINDS") )
  {
    /* the types of the registry kinds involved */
    const InvTree *ts[3];
    int q, z;
    ts[0] = a, ts[1] = b, ts[2] = out;
    for ( q = 0; q < 3; ++q )
      for ( z = 0; z < ts[q]->count; ++z )
        if ( ts[q]->node[z].kind & INV_TYPE )
        {
          const InvType *ty = inv_inst_kind_type(ts[q]->node[z].kind);
          lib_sprintf(text, "   %c kind %x: byte %x count %d index %d table %p\n", "ab="[q], ts[q]->node[z].kind, ty->kind_qualifiers,
                      ty->derivation_count, ty->derivation_index, ty->derivation_table);
          say(text);
        }
  }
}

/* the round trip of -: the result into inv_ccm1q_construct_73, the real operands among the
   pairs found */
/* The round trips of the binary builders, on every call (the parser's through
   node_construct and the builders' own): the result into the inverse, the real operands
   among the pairs found (operands first: the call retypes them in place; the trees on
   the stack: the calls nest). */
static int pair_found(const InvTree *firsts, const InvTree *seconds, int m, const InvTree *a, const InvTree *b)
{
  int k;
  for ( k = 0; k < m && !(inv_inst_tree_matches(&firsts[k], firsts[k].root, a, a->root)
                          && inv_inst_tree_matches(&seconds[k], seconds[k].root, b, b->root)); ++k )
    ;
  return k < m;
}

extern InvNode *__cdecl construct_73_real(InvNode *a, InvNode *b) __asm__("FUN_0040ed6a_real");
InvNode *__cdecl construct_73_wrapper(InvNode *a, InvNode *b) __asm__("FUN_0040ed6a");
InvNode *__cdecl construct_73_wrapper(InvNode *a, InvNode *b)
{
  InvTree in_a, in_b, out;
  int ma, mb, m;
  InvNode *r;
  if ( !getenv("INV_FRONT_CHECK") )
    return construct_73_real(a, b);
  ma = exact_tree(a, &in_a);
  mb = exact_tree(b, &in_b);
  r = construct_73_real(a, b);
  ++sub_calls;
  if ( !ma || !mb || !exact_tree(r, &out) )
    return r;
  if ( out.node[out.root].opcode == OP_CONST )
  {
    ++sub_folded;          /* two constants folded (an offsetof difference too) */
    return r;
  }
  if ( inv_inst_kind_type(in_a.node[in_a.root].kind)->derivation_count && inv_inst_kind_type(in_b.node[in_b.root].kind)->derivation_count )
  {
    ++sub_difference;      /* construct_75 of the difference: not inverted yet */
    return r;
  }
  if ( out.node[out.root].opcode != OP_ADD || (in_b.node[in_b.root].opcode == OP_CONST && has_constant_child(&in_a)) )
  {
    ++sub_folded;          /* folded by 0040c91a (constants, x - 0, (x + c1) - c2): the operands are gone */
    return r;
  }
  ++sub_modelled;
  m = inv_ccm1q_construct_73(&out, front_firsts, front_seconds, FRONT_PAIRS);
  if ( pair_found(front_firsts, front_seconds, m, &in_a, &in_b) )
    ++sub_recovered;
  else if ( sub_printed++ < 12 )
    say_miss("SUB NOT RECOVERED ", &in_a, " - ", &in_b, &out, m);
  return r;
}

/* * / % << >> & ^ |: the result an operator node (or for *, anything but a constant) */
static InvNode *operator_check(int op, const InvTree *in_a, int ma, const InvTree *in_b, int mb, InvNode *r, int exact)
{
  InvTree out;
  int m;
  ++operator_calls[op];
  if ( !ma || !mb || !exact_tree(r, &out) )
    return r;
  if ( op == OP_MUL ? out.node[out.root].opcode == OP_CONST : out.node[out.root].opcode != op )
  {
    ++operator_other[op];   /* folded, or reduced (a shift, a mask, a comma) */
    return r;
  }
  ++operator_modelled[op];
  m = op == OP_MUL ? inv_ccm1q_construct_74(&out, front_firsts, front_seconds, FRONT_PAIRS)
      : op == OP_DIV ? inv_ccm1q_construct_75(&out, exact, front_firsts, front_seconds, FRONT_PAIRS)
      : op == OP_MOD ? inv_ccm1q_construct_80(&out, front_firsts, front_seconds, FRONT_PAIRS)
      : op == OP_RSHIFT || op == OP_LSHIFT ? inv_ccm1q_construct_81_82(op, &out, front_firsts, front_seconds, FRONT_PAIRS)
      : inv_ccm1q_construct_83_85(op, &out, front_firsts, front_seconds, FRONT_PAIRS);
  if ( pair_found(front_firsts, front_seconds, m, in_a, in_b) )
    ++operator_recovered[op];
  else if ( operator_printed++ < 12 )
    say_miss("OPERATOR NOT RECOVERED ", in_a, " op ", in_b, &out, m);
  return r;
}

extern InvNode *__cdecl construct_74_real(InvNode *a, InvNode *b) __asm__("FUN_0040d7ed_real");
InvNode *__cdecl construct_74_wrapper(InvNode *a, InvNode *b) __asm__("FUN_0040d7ed");
InvNode *__cdecl construct_74_wrapper(InvNode *a, InvNode *b)
{
  InvTree in_a, in_b;
  int ma, mb;
  if ( !getenv("INV_FRONT_CHECK") )
    return construct_74_real(a, b);
  ma = exact_tree(a, &in_a);
  mb = exact_tree(b, &in_b);
  return operator_check(OP_MUL, &in_a, ma, &in_b, mb, construct_74_real(a, b), 0);
}
extern InvNode *__cdecl construct_75_real(InvNode *a, InvNode *b, int exact) __asm__("FUN_0040e7e7_real");
InvNode *__cdecl construct_75_wrapper(InvNode *a, InvNode *b, int exact) __asm__("FUN_0040e7e7");
InvNode *__cdecl construct_75_wrapper(InvNode *a, InvNode *b, int exact)
{
  InvTree in_a, in_b;
  int ma, mb;
  if ( !getenv("INV_FRONT_CHECK") )
    return construct_75_real(a, b, exact);
  ma = exact_tree(a, &in_a);
  mb = exact_tree(b, &in_b);
  return operator_check(OP_DIV, &in_a, ma, &in_b, mb, construct_75_real(a, b, exact), exact);
}
extern InvNode *__cdecl construct_80_real(InvNode *a, InvNode *b) __asm__("FUN_0040eafb_real");
InvNode *__cdecl construct_80_wrapper(InvNode *a, InvNode *b) __asm__("FUN_0040eafb");
InvNode *__cdecl construct_80_wrapper(InvNode *a, InvNode *b)
{
  InvTree in_a, in_b;
  int ma, mb;
  if ( !getenv("INV_FRONT_CHECK") )
    return construct_80_real(a, b);
  ma = exact_tree(a, &in_a);
  mb = exact_tree(b, &in_b);
  return operator_check(OP_MOD, &in_a, ma, &in_b, mb, construct_80_real(a, b), 0);
}
extern InvNode *__cdecl construct_81_82_real(int op, InvNode *a, InvNode *b) __asm__("FUN_0040d1b4_real");
InvNode *__cdecl construct_81_82_wrapper(int op, InvNode *a, InvNode *b) __asm__("FUN_0040d1b4");
InvNode *__cdecl construct_81_82_wrapper(int op, InvNode *a, InvNode *b)
{
  InvTree in_a, in_b;
  int ma, mb;
  if ( !getenv("INV_FRONT_CHECK") )
    return construct_81_82_real(op, a, b);
  ma = exact_tree(a, &in_a);
  mb = exact_tree(b, &in_b);
  return operator_check(op, &in_a, ma, &in_b, mb, construct_81_82_real(op, a, b), 0);
}
extern InvNode *__cdecl construct_83_85_real(int op, InvNode *a, InvNode *b) __asm__("FUN_0040d0f4_real");
InvNode *__cdecl construct_83_85_wrapper(int op, InvNode *a, InvNode *b) __asm__("FUN_0040d0f4");
InvNode *__cdecl construct_83_85_wrapper(int op, InvNode *a, InvNode *b)
{
  InvTree in_a, in_b;
  int ma, mb;
  if ( !getenv("INV_FRONT_CHECK") )
    return construct_83_85_real(op, a, b);
  ma = exact_tree(a, &in_a);
  mb = exact_tree(b, &in_b);
  return operator_check(op, &in_a, ma, &in_b, mb, construct_83_85_real(op, a, b), 0);
}

/* the commas */
extern InvNode *__cdecl construct_49_50_real(int op, InvNode *a, InvNode *b) __asm__("FUN_0040d010_real");
InvNode *__cdecl construct_49_50_wrapper(int op, InvNode *a, InvNode *b) __asm__("FUN_0040d010");
InvNode *__cdecl construct_49_50_wrapper(int op, InvNode *a, InvNode *b)
{
  InvTree in_a, in_b, out;
  int ma, mb, m, w = op - 49;
  InvNode *r;
  if ( !getenv("INV_FRONT_CHECK") || (op != 49 && op != 50) )
    return construct_49_50_real(op, a, b);
  ma = exact_tree(a, &in_a);
  mb = exact_tree(b, &in_b);
  r = construct_49_50_real(op, a, b);
  ++comma_calls[w];
  if ( !ma || !mb || !exact_tree(r, &out) )
    return r;
  if ( out.node[out.root].opcode != op )
  {
    ++comma_dropped[w];  /* a left side without effects: the right side alone */
    return r;
  }
  ++comma_modelled[w];
  m = inv_ccm1q_construct_49_50(op, &out, front_firsts, front_seconds, FRONT_PAIRS);
  if ( pair_found(front_firsts, front_seconds, m, &in_a, &in_b) )
    ++comma_recovered[w];
  else if ( comma_printed++ < 12 )
    say_miss("COMMA NOT RECOVERED ", &in_a, " , ", &in_b, &out, m);
  return r;
}

/* the comparisons */
extern InvNode *__cdecl construct_86_91_real(int op, InvNode *a, InvNode *b) __asm__("FUN_0040dc5e_real");
InvNode *__cdecl construct_86_91_wrapper(int op, InvNode *a, InvNode *b) __asm__("FUN_0040dc5e");
InvNode *__cdecl construct_86_91_wrapper(int op, InvNode *a, InvNode *b)
{
  InvTree in_a, in_b, out;
  int ma, mb, c, pointers, m;
  InvNode *r;
  if ( !getenv("INV_FRONT_CHECK") )
    return construct_86_91_real(op, a, b);
  ma = exact_tree(a, &in_a);
  mb = exact_tree(b, &in_b);
  r = construct_86_91_real(op, a, b);
  if ( ma && mb )
    pointers = !!inv_inst_kind_type(in_a.node[in_a.root].kind)->derivation_count + 2 * !!inv_inst_kind_type(in_b.node[in_b.root].kind)->derivation_count;
  else
    pointers = 3;
  c = r->opcode_0a == OP_CONST ? 0 : r->opcode_0a == op ? 1 : r->opcode_0a == OP_LNOT ? 2 : r->opcode_0a == 49 ? 3 : 4;
  ++compare_results[c][pointers];
  if ( (c != 1 && c != 2) || pointers )
    return r;
  ++compare_modelled;
  if ( !exact_tree(r, &out) )
    return r;
  m = inv_ccm1q_construct_86_91(op, &out, front_firsts, front_seconds, FRONT_PAIRS);
  if ( pair_found(front_firsts, front_seconds, m, &in_a, &in_b) )
    ++compare_recovered;
  else if ( compare_printed++ < 12 )
    say_miss("COMPARE NOT RECOVERED ", &in_a, " ? ", &in_b, &out, m);
  return r;
}

InvNode *__cdecl node_construct_wrapper(int op, InvNode *a, InvNode *b) __asm__("FUN_0040e67a");
InvNode *__cdecl node_construct_wrapper(int op, InvNode *a, InvNode *b)
{
  InvNode *r;
  if ( op >= 0 && op < 128 )
    ++construct_calls[op];
  r = node_construct_real(op, a, b);
  front_log("binary", op, a, b, r);
  return r;
}

/* the round trip of + on every construct_72 call (the parser's and the builders' own:
   member access, subscripts, chains, the pointer branch's inner sum): the result into
   inv_ccm1q_construct_72, the real operands among the pairs found (operands first: the call
   retypes them in place; the trees on the stack: the calls nest) */
extern InvNode *__cdecl construct_72_real(InvNode *a, InvNode *b) __asm__("FUN_0040d422_real");
InvNode *__cdecl construct_72_wrapper(InvNode *a, InvNode *b) __asm__("FUN_0040d422");
InvNode *__cdecl construct_72_wrapper(InvNode *a, InvNode *b)
{
  InvTree in_a, in_b, out;
  InvTree *firsts = front_firsts, *seconds = front_seconds;
  int ma, mb, k, m;
  InvNode *r;
  if ( !getenv("INV_FRONT_CHECK") )
    return construct_72_real(a, b);
  ma = exact_tree(a, &in_a);
  mb = exact_tree(b, &in_b);
  r = construct_72_real(a, b);
  ++add_calls;
  if ( !ma || !mb || !exact_tree(r, &out) )
    return r;
  if ( inv_inst_kind_type(in_a.node[in_a.root].kind)->derivation_count || inv_inst_kind_type(in_b.node[in_b.root].kind)->derivation_count )
    ++add_pointer;         /* the pointer branch (counted among the inverted too) */
  if ( out.node[out.root].opcode == OP_CONST || ((out.node[out.root].opcode == OP_SYMBOL || out.node[out.root].opcode == OP_SYMBOL_PCREL)
                                                 && (in_a.node[in_a.root].opcode == OP_CONST || in_b.node[in_b.root].opcode == OP_CONST))
       || (in_b.node[in_b.root].opcode == OP_CONST && in_a.node[in_a.root].opcode == OP_ADD
           && (in_a.node[in_a.node[in_a.root].left].opcode == OP_CONST || in_a.node[in_a.node[in_a.root].right].opcode == OP_CONST))
       || (in_a.node[in_a.root].opcode == OP_CONST && in_b.node[in_b.root].opcode == OP_ADD
           && (in_b.node[in_b.node[in_b.root].left].opcode == OP_CONST || in_b.node[in_b.node[in_b.root].right].opcode == OP_CONST)) )
  {
    ++add_folded;          /* folded by 0040c91a (constants, a symbol's offset, (x + c1) + c2): the operands are gone */
    return r;
  }
  ++add_modelled;
  m = inv_ccm1q_construct_72(&out, firsts, seconds, FRONT_PAIRS);
  for ( k = 0; k < m && !(inv_inst_tree_matches(&firsts[k], firsts[k].root, &in_a, in_a.root)
                          && inv_inst_tree_matches(&seconds[k], seconds[k].root, &in_b, in_b.root)); ++k )
    ;
  if ( k < m )
    ++add_recovered;
  else if ( add_printed++ < 12 )
    say_miss("ADD NOT RECOVERED ", &in_a, " + ", &in_b, &out, m);
  return r;
}
/* a tree of a pointer kind no builder gives its root: a cast's type */
static int cast_typed(const InvTree *t)
{
  int natural[8], n = inv_make_variable_node_natural_kinds(t, t->root, natural, 8), q;
  for ( q = 0; q < n && natural[q] != t->node[t->root].kind; ++q )
    ;
  return inv_inst_kind_type(t->node[t->root].kind)->derivation_count && q == n;
}

/* the arguments of the parser's list (COMMA_VALUE 50 nodes, left-nested) in source order */
static int list_leaves(const InvTree *t, int i, int *out, int n, int max)
{
  const InvTreeNode *x = &t->node[i];
  if ( x->opcode == 50 && x->left >= 0 && x->right >= 0 )
  {
    n = list_leaves(t, x->left, out, n, max);
    return list_leaves(t, x->right, out, n, max);
  }
  if ( n < max )
    out[n++] = i;
  return n;
}

/* the round trip of a call: the result into inv_bcall, the real callee and each real
   argument among its position's candidates */
extern InvNode *__cdecl bcall_real(InvNode *arguments, InvNode *callee) __asm__("FUN_0040ff38_real");
InvNode *__cdecl bcall_wrapper(InvNode *arguments, InvNode *callee) __asm__("FUN_0040ff38");
InvNode *__cdecl bcall_wrapper(InvNode *arguments, InvNode *callee)
{
  static InvTree in_args, in_callee, out, found_callee;
  static InvCallArguments found;
  int ma, mc, leaves[INV_CALL_ARGUMENTS], nl = 0, k, j, all = 1;
  InvNode *r;
  if ( !getenv("INV_FRONT_CHECK") )
    return bcall_real(arguments, callee);
  ma = !arguments || exact_tree(arguments, &in_args);
  mc = exact_tree(callee, &in_callee);
  if ( arguments && ma )
    nl = list_leaves(&in_args, in_args.root, leaves, 0, INV_CALL_ARGUMENTS);
  r = bcall_real(arguments, callee);
  ++call_calls;
  if ( !ma || !mc || !exact_tree(r, &out) )
    return r;
  ++call_modelled;
  if ( !inv_bcall(&out, &found_callee, &found) || !inv_inst_tree_matches(&found_callee, found_callee.root, &in_callee, in_callee.root)
       || found.count != nl )
    all = 0;
  for ( k = 0; all && k < nl; ++k )
  {
    InvTree arg;
    inv_make_binary_folded_subtree(&in_args, leaves[k], &arg);
    ++call_arguments;
    for ( j = 0; j < found.candidates[k] && !inv_inst_tree_matches(&found.argument[k][j], found.argument[k][j].root, &arg, arg.root); ++j )
      ;
    if ( j < found.candidates[k] )
      ++call_arguments_recovered;
    else if ( cast_typed(&arg) )
    {
      ++call_cast_arguments;   /* a cast's pointer type: its header is dropped */
      if ( all == 1 )
        all = 2;
    }
    else
    {
      all = 0;
      if ( call_printed++ < 12 )
      {
        char text[1100];
        lib_sprintf(text, "CALL ARGUMENT %d NOT RECOVERED ", k);
        say(text);
        inv_inst_tree_text(&arg, arg.root, text, 1000);
        say(text);
        lib_sprintf(text, " (%d candidates)\n", found.candidates[k]);
        say(text);
      }
    }
  }
  if ( all == 1 )
    ++call_recovered;
  else if ( all == 2 )
    ++call_with_casts;
  else if ( call_printed++ < 12 )
    say_miss("CALL NOT RECOVERED ", nl ? &in_args : &in_callee, " / ", &in_callee, &out, found.count);
  return r;
}

extern InvNode *__cdecl make_assignment_real(int op, InvNode *a, InvNode *b) __asm__("FUN_0040f033_real");

/* the round trip of += and -= */
static InvNode *op_assignment_check(int op, const InvTree *in_a, const InvTree *in_b, const InvTree *out, InvNode *r)
{
  InvTree *lefts = front_firsts, *rights = front_seconds;
  int k, m;
  ++opassign_calls;
  if ( out->node[out->root].opcode != op )
  {
    ++opassign_dropped;    /* l op= 0: l itself */
    return r;
  }
  ++opassign_modelled;
  m = inv_make_assignment(op, out, lefts, rights, FRONT_PAIRS);
  for ( k = 0; k < m && !(inv_inst_tree_matches(&lefts[k], lefts[k].root, in_a, in_a->root)
                          && inv_inst_tree_matches(&rights[k], rights[k].root, in_b, in_b->root)); ++k )
    ;
  if ( k < m )
    ++opassign_recovered;
  else if ( opassign_printed++ < 12 )
    say_miss("OP-ASSIGN NOT RECOVERED ", in_a, op == 52 ? " += " : " -= ", in_b, out, m);
  return r;
}
InvNode *__cdecl make_assignment_wrapper(int op, InvNode *a, InvNode *b) __asm__("FUN_0040f033");
InvNode *__cdecl make_assignment_wrapper(int op, InvNode *a, InvNode *b)
{
  static InvTree in_a, in_b, out;
  InvTree *lefts = front_firsts, *rights = front_seconds;
  int ma = 0, mb = 0, k, m;
  InvNode *r;
  if ( getenv("INV_FRONT_CHECK") && (op == OP_ASSIGN || op == 52 || op == 53) )
  {
    ma = exact_tree(a, &in_a);
    mb = exact_tree(b, &in_b);
  }
  r = make_assignment_real(op, a, b);
  if ( op >= 0 && op < 128 )
    ++assignment_calls[op];
  front_log("assign", op, a, b, r);
  if ( !ma || !mb || !exact_tree(r, &out) )
    return r;
  /* the round trip of =: the result into inv_make_assignment, the real operands among
     the pairs found */
  if ( op != OP_ASSIGN )
    return op_assignment_check(op, &in_a, &in_b, &out, r);
  ++assign_results[r->opcode_0a & 127];
  if ( r->opcode_0a != OP_ASSIGN )
    return r;
  ++assign_modelled;
  m = inv_make_assignment(op, &out, lefts, rights, 16384);
  for ( k = 0; k < m && !(inv_inst_tree_matches(&lefts[k], lefts[k].root, &in_a, in_a.root)
                          && inv_inst_tree_matches(&rights[k], rights[k].root, &in_b, in_b.root)); ++k )
    ;
  if ( k < m )
    ++assign_recovered;
  else
  {
    /* a right side of a pointer kind no builder gives its node: a cast's type (its
       header is the cast's own, which the conversion to the left's kind drops) */
    int natural[8], nn = inv_make_variable_node_natural_kinds(&in_b, in_b.root, natural, 8), q;
    for ( q = 0; q < nn && natural[q] != in_b.node[in_b.root].kind; ++q )
      ;
    if ( inv_inst_kind_type(in_b.node[in_b.root].kind)->derivation_count && q == nn && in_b.node[in_b.root].kind != out.node[out.node[out.root].right].kind )
      ++assign_cast;
    else if ( assign_printed++ < 16 )
    {
      say_miss("ASSIGN NOT RECOVERED ", &in_a, " = ", &in_b, &out, m);
      if ( getenv("INV_DUMP") )
      {
        char text[1100];
        int q;
        for ( q = 0; q < m && q < 400; ++q )
          if ( lefts[q].node[lefts[q].root].opcode == in_a.node[in_a.root].opcode && rights[q].node[rights[q].root].opcode == in_b.node[in_b.root].opcode )
          {
            inv_inst_tree_text(&rights[q], rights[q].root, text, 1000);
            say("   candidate ");
            say(text);
            say("\n");
          }
      }
    }
  }
  return r;
}
extern InvNode *__cdecl make_negate_real(InvNode *a) __asm__("FUN_0048b28d_real");
InvNode *__cdecl make_negate_wrapper(InvNode *a) __asm__("FUN_0048b28d");
/* a node as a tree with the compiler's own types (0 if outside the model) */
static int exact_tree(InvNode *n, InvTree *t)
{
  int root = -1, reason = 0, ok;
  t->count = 0;
  exact_types = 1;
  keep_flag4 = 1;
  ok = convert(n, t, &root, &reason);
  keep_flag4 = 0;
  exact_types = 0;
  t->root = root;
  return ok;
}

InvNode *__cdecl make_negate_wrapper(InvNode *a)
{
  static InvTree in, out, found[64];
  int modelled, k, m;
  InvNode *r;
  if ( !getenv("INV_FRONT_CHECK") )
  {
    r = make_negate_real(a);
    front_log("negate", 0, a, 0, r);
    return r;
  }
  /* the round trip on the real call: its result into inv_make_negate, the real operand
     among the operands found (the operand first: the call retypes it in place) */
  modelled = exact_tree(a, &in);
  r = make_negate_real(a);
  ++negate_calls;
  if ( !modelled || !exact_tree(r, &out) )
    return r;
  ++negate_modelled;
  m = inv_make_negate(&out, found, 64);
  for ( k = 0; k < m && !inv_inst_tree_equal(&found[k], found[k].root, &in, in.root); ++k )
    ;
  if ( k < m )
    ++negate_recovered;
  else if ( negate_printed++ < 12 )
  {
    char text[2100];
    inv_inst_tree_text(&in, in.root, text, 1000);
    say("NEGATE NOT RECOVERED operand ");
    say(text);
    inv_inst_tree_text(&out, out.root, text, 1000);
    say(" result ");
    say(text);
    lib_sprintf(text, " (%d operands found)\n", m);
    say(text);
  }
  return r;
}
extern InvNode *__cdecl make_logical_not_real(InvNode *a) __asm__("FUN_0048b62d_real");
InvNode *__cdecl make_logical_not_wrapper(InvNode *a) __asm__("FUN_0048b62d");
InvNode *__cdecl make_logical_not_wrapper(InvNode *a)
{
  static InvTree in, out, found[64];
  int modelled, k, m;
  InvNode *r;
  if ( !getenv("INV_FRONT_CHECK") )
    return make_logical_not_real(a);
  /* the round trip: the result into inv_make_logical_not, the real operand among the
     operands found (the operand first: the call changes it in place) */
  modelled = exact_tree(a, &in);
  r = make_logical_not_real(a);
  ++not_calls;
  if ( !modelled || !exact_tree(r, &out) )
    return r;
  if ( out.node[out.root].opcode == OP_CONST )
  {
    ++not_folded;          /* a constant: every nonzero value gives 0 */
    return r;
  }
  ++not_modelled;
  m = inv_make_logical_not(&out, found, 64);
  for ( k = 0; k < m && !inv_inst_tree_equal(&found[k], found[k].root, &in, in.root); ++k )
    ;
  if ( k < m )
    ++not_recovered;
  else if ( not_printed++ < 12 )
  {
    char text[2100];
    inv_inst_tree_text(&in, in.root, text, 1000);
    say("LOGICAL NOT NOT RECOVERED operand ");
    say(text);
    inv_inst_tree_text(&out, out.root, text, 1000);
    say(" result ");
    say(text);
    lib_sprintf(text, " (%d operands found)\n", m);
    say(text);
  }
  return r;
}
extern InvNode *__cdecl make_indirection_real(InvNode *a) __asm__("FUN_0048b806_real");
InvNode *__cdecl make_indirection_wrapper(InvNode *a) __asm__("FUN_0048b806");
InvNode *__cdecl make_indirection_wrapper(InvNode *a)
{
  static InvTree in, out, found[64];
  int modelled, k, m;
  InvNode *r;
  if ( !getenv("INV_FRONT_CHECK") )
  {
    r = make_indirection_real(a);
    ++indirection_calls;
    front_log("indirection", 0, a, 0, r);
    return r;
  }
  /* the round trip: the result into inv_make_indirection, the real operand among the
     operands found (the operand first: decay_operand retypes it in place) */
  modelled = exact_tree(a, &in);
  r = make_indirection_real(a);
  ++indirection_calls;
  if ( !modelled || !exact_tree(r, &out) )
    return r;
  ++indirection_modelled;
  m = inv_make_indirection(&out, found, 64);
  for ( k = 0; k < m && !inv_inst_tree_equal(&found[k], found[k].root, &in, in.root); ++k )
    ;
  if ( k < m )
    ++indirection_recovered;
  else if ( indirection_printed++ < 12 )
  {
    char text[2100];
    inv_inst_tree_text(&in, in.root, text, 1000);
    say("INDIRECTION NOT RECOVERED operand ");
    say(text);
    inv_inst_tree_text(&out, out.root, text, 1000);
    say(" result ");
    say(text);
    lib_sprintf(text, " (%d operands found)\n", m);
    say(text);
  }
  return r;
}
extern InvNode *__cdecl make_address_of_real(InvNode *a) __asm__("FUN_0048b16c_real");
/* the round trip of a unary builder: its result into the inverse, the real operand
   among the operands found (the operand first: the call may retype it in place) */
static InvNode *unary_check(int which, InvNode *(*real)(InvNode *), int (*inverse)(const InvTree *, InvTree *, int), InvNode *a)
{
  static InvTree in, out;
  InvTree *found = front_firsts;
  int modelled, k, m;
  InvNode *r;
  if ( !getenv("INV_FRONT_CHECK") )
    return real(a);
  modelled = exact_tree(a, &in);
  r = real(a);
  ++unary_calls[which];
  if ( !modelled || !exact_tree(r, &out) )
    return r;
  if ( out.node[out.root].opcode == OP_CONST && which != 1 && which != 3 )
  {
    ++unary_folded[which];
    return r;
  }
  ++unary_modelled[which];
  m = inverse(&out, found, FRONT_PAIRS);
  for ( k = 0; k < m && !inv_inst_tree_matches(&found[k], found[k].root, &in, in.root); ++k )
    ;
  if ( k < m )
    ++unary_recovered[which];
  else if ( unary_printed++ < 12 )
  {
    char text[2100];
    lib_sprintf(text, "%s NOT RECOVERED operand ", unary_names[which]);
    say(text);
    inv_inst_tree_text(&in, in.root, text, 1000);
    say(text);
    inv_inst_tree_text(&out, out.root, text, 1000);
    say(" result ");
    say(text);
    lib_sprintf(text, " (%d operands found)\n", m);
    say(text);
  }
  return r;
}

InvNode *__cdecl make_address_of_wrapper(InvNode *a) __asm__("FUN_0048b16c");
InvNode *__cdecl make_address_of_wrapper(InvNode *a)
{
  ++address_of_calls;
  return unary_check(0, make_address_of_real, inv_make_address_of, a);
}
extern InvNode *__cdecl make_address_of_function_real(InvNode *a) __asm__("FUN_0048b150_real");
InvNode *__cdecl make_address_of_function_wrapper(InvNode *a) __asm__("FUN_0048b150");
InvNode *__cdecl make_address_of_function_wrapper(InvNode *a)
{
  return unary_check(1, make_address_of_function_real, inv_make_address_of_function, a);
}
extern InvNode *__cdecl make_unary_plus_real(InvNode *a) __asm__("FUN_0048b39e_real");
InvNode *__cdecl make_unary_plus_wrapper(InvNode *a) __asm__("FUN_0048b39e");
InvNode *__cdecl make_unary_plus_wrapper(InvNode *a)
{
  return unary_check(2, make_unary_plus_real, inv_make_unary_plus, a);
}
extern InvNode *__cdecl make_complement_real(InvNode *a) __asm__("FUN_0048b447_real");
InvNode *__cdecl make_complement_wrapper(InvNode *a) __asm__("FUN_0048b447");
InvNode *__cdecl make_complement_wrapper(InvNode *a)
{
  return unary_check(3, make_complement_real, inv_make_complement, a);
}
static int increment_up;
static int inv_increment(const InvTree *t, InvTree *out, int max)
{
  return inv_make_increment(t, increment_up, out, max);
}
extern InvNode *__cdecl make_increment_real(InvNode *a, int up, int postfix) __asm__("FUN_0048b8e7_real");
static InvNode *increment_postfix_unused(InvNode *a)
{
  return a;
}
static int increment_pending_up, increment_pending_postfix;
static InvNode *increment_call(InvNode *a)
{
  return make_increment_real(a, increment_pending_up, increment_pending_postfix);
}
InvNode *__cdecl make_increment_wrapper(InvNode *a, int up, int postfix) __asm__("FUN_0048b8e7");
InvNode *__cdecl make_increment_wrapper(InvNode *a, int up, int postfix)
{
  (void)increment_postfix_unused;
  if ( postfix )
  {
    ++increment_postfix_calls;   /* the += goes on the pending list: not inverted */
    return make_increment_real(a, up, postfix);
  }
  increment_up = up;
  increment_pending_up = up;
  increment_pending_postfix = postfix;
  return unary_check(4, increment_call, inv_increment, a);
}

/* the condition code of a branch (emit_conditional_branch, the folded exit 004500de):
   its lines captured in a child with the condition code returned, the tree converted
   (INV_COND_CHECK; INV_COND_SHAPES prints them) */
extern int __cdecl condition_code_real(InvNode *node, int *labels) __asm__("FUN_00421dc1_real");
int __cdecl condition_code_wrapper(InvNode *node, int *labels) __asm__("FUN_00421dc1");
int __cdecl condition_code_wrapper(InvNode *node, int *labels)
{
  static char lines[64][INV_LINE], line[INV_LINE + 8];
  InvTree t;
  int root = -1, reason = 0, ok, n = 0, k, cc = -1, pid, status = -1;
  const char *path;
  if ( !getenv("INV_COND_CHECK") )
    return condition_code_real(node, labels);
  t.count = 0;
  exact_types = 1;
  ok = convert(node, &t, &root, &reason);
  exact_types = 0;
  t.root = root;
  path = inv_inst_scratch_path("condition.s");
  pid = fork();
  if ( pid == 0 )
  {
    int r;
    FILE *f;
    inv_inst_child_begin();
    asm_output = lib_fopen(path, "w");
    r = condition_code_real(node, labels);
    lib_fclose(asm_output);
    f = lib_fopen(inv_inst_scratch_path("condition.cc"), "w");
    if ( f )
    {
      char b[32];
      lib_sprintf(b, "%d\n", r);
      lib_fputs(b, f);
      lib_fclose(f);
    }
    _exit(0);
  }
  waitpid(pid, &status, 0);
  {
    FILE *in = lib_fopen(path, "r");
    while ( in && n < 64 && lib_fgets(line, sizeof(line), in) )
    {
      if ( line[0] == '\n' )
        continue;          /* (codexp's capture's form: the lines with their newline, no empty ones) */
      for ( k = 0; line[k] && k < INV_LINE - 1; ++k )
        lines[n][k] = line[k];
      lines[n][k] = 0;
      ++n;
    }
    if ( in )
      lib_fclose(in);
    in = lib_fopen(inv_inst_scratch_path("condition.cc"), "r");
    if ( in && lib_fgets(line, sizeof(line), in) )
    {
      cc = 0;
      for ( k = 0; line[k] >= '0' && line[k] <= '9'; ++k )
        cc = cc * 10 + line[k] - '0';
    }
    if ( in )
      lib_fclose(in);
  }
  ++condition_calls;
  condition_lines_total += n;
  if ( ok )
    ++condition_modelled;
  if ( getenv("INV_COND_SHAPES") && condition_shapes_printed++ < 40 )
  {
    char text[2200];
    if ( ok )
      inv_inst_tree_text(&t, t.root, text, 1000);
    else
      lib_sprintf(text, "(reason %d)", reason);
    say("CONDITION ");
    say(text);
    lib_sprintf(text, " cc %d, %d lines:", cc, n);
    say(text);
    for ( k = 0; k < n; ++k )
    {
      int e;
      say(" | ");
      for ( e = 0; lines[k][e] && lines[k][e] != '\n'; ++e )
        ;
      write(2, lines[k], e);
    }
    say("\n");
    if ( getenv("INV_COND_INST") && n )
    {
      /* inv_inst on the last emission (its line and the empty line after it) */
      static InvTree emitted[16];
      int last = n - 1, m, q;
      {
        extern int inv_context_set, inv_context_taken, inv_context_frame_size, inv_context_frame_mode;
        inv_context_set = 1;
        inv_context_taken = registers_taken;
        inv_context_frame_size = frame_size;
        inv_context_frame_mode = frame_pointer_mode;
        m = inv_inst(lines + last, n - last, emitted, 16);
        inv_context_set = 0;
      }
      for ( q = 0; q < m && q < 6; ++q )
      {
        inv_inst_tree_text(&emitted[q], emitted[q].root, text, 1000);
        say("   inst: ");
        say(text);
        say("\n");
      }
      if ( !m )
        say("   inst: none\n");
    }
  }
  if ( ok && n && !getenv("INV_COND_SHAPES") )
  {
    /* the round trip: the lines and the condition code into inv_codexp_condition, the real
       condition among the trees found (exactly, or up to type class) */
    InvTree *found = front_firsts;
    extern int inv_context_set, inv_context_taken, inv_context_frame_size, inv_context_frame_mode;
    int m, q;
    inv_context_set = 1;
    inv_context_taken = registers_taken;
    inv_context_frame_size = frame_size;
    inv_context_frame_mode = frame_pointer_mode;
    inv_condition_function = condition_code_real;
    {
      extern int inv_condition_debug;
      int z, y;
      inv_condition_debug = 0;
      if ( getenv("INV_COND_DEBUG") )
        for ( z = 0; z < n; ++z )
          for ( y = 0; lines[z][y]; ++y )
            if ( lines[z][y] == 'M' && lines[z][y + 1] == 'U' && lines[z][y + 2] == 'L' && lines[z][y + 3] == 'U' )
              inv_condition_debug = 1;
    }
    m = inv_codexp_condition(lines, n, cc, labels, found, 1024);
    {
      extern int inv_condition_debug;
      inv_condition_debug = 0;
    }
    inv_context_set = 0;
    for ( q = 0; q < m && !inv_inst_tree_equal(&found[q], found[q].root, &t, t.root); ++q )
      ;
    if ( q < m )
      ++condition_exact;
    else
    {
      for ( q = 0; q < m && !inv_inst_tree_equivalent(&found[q], found[q].root, &t, t.root); ++q )
        ;
      if ( q < m )
        ++condition_equivalent;
      else if ( m )
        ++condition_other_kinds;   /* found trees print the same code: the real one's kinds are not among them */
      else
      {
        ++condition_missed;
        if ( getenv("INV_COND_LINES") )
        {
          /* inv_inst on each line alone (which emission the beam cannot read) */
          static InvTree emitted[64];
          char text[1200];
          inv_context_set = 1;
          for ( q = 0; q < n; ++q )
          {
            int mm = inv_inst(lines + q, 1, emitted, 64), e;
            for ( e = 0; lines[q][e] && lines[q][e] != '\n'; ++e )
              ;
            lib_sprintf(text, "   line %d: %d trees", q, mm);
            say(text);
            if ( mm )
            {
              int z;
              for ( z = 0; z < mm && z < (getenv("INV_COND_LINES_ALL") ? 64 : 1); ++z )
              {
                inv_inst_tree_text(&emitted[z], emitted[z].root, text, 1000);
                say(z ? "\n      " : " e.g. ");
                say(text);
              }
            }
            say(" | ");
            write(2, lines[q], e);
            say("\n");
          }
          inv_context_set = 0;
        }
        if ( condition_printed++ < 16 )
        {
          char text[2200];
          inv_inst_tree_text(&t, t.root, text, 1000);
          say("CONDITION NOT RECOVERED ");
          say(text);
          lib_sprintf(text, " cc %d (%d found):", cc, m);
          say(text);
          for ( q = 0; q < n; ++q )
          {
            int e;
            say(" | ");
            for ( e = 0; lines[q][e] && lines[q][e] != '\n'; ++e )
              ;
            write(2, lines[q], e);
          }
          say("\n");
          if ( getenv("INV_COND_FOUND") )
            for ( q = 0; q < m && q < 8; ++q )
            {
              inv_inst_tree_text(&found[q], found[q].root, text, 1000);
              say("   found ");
              say(text);
              say("\n");
            }
        }
      }
    }
  }
  return condition_code_real(node, labels);
}

/* The round trip of the local subexpressions pass (00475cc0, opt_72): each block's
   expression trees (actions of kinds 1-3) before and after it; inv_replace_common_subexpression_trees
   on the trees after it, with the temporaries the pass created (numbered past the
   counter DAT_004a7b7c's value before it), must give the trees before it
   (INV_CSE_CHECK). */
extern int __cdecl local_subexpressions_real(void *first_block) __asm__("FUN_00475cc0_real");
extern int temporary_counter __asm__("DAT_004a7b7c");
static int cse_counter_before;
static int fresh_cse_temporary(int entry)
{
  const char *name = (const char *)(entry + 48);
  int k, v = 0;
  if ( !entry || name[0] != '_' || name[1] != 't' || name[2] != '_' )
    return 0;
  for ( k = 3; name[k] >= '0' && name[k] <= '9'; ++k )
    v = v * 10 + name[k] - '0';
  return v > cse_counter_before;
}
#define CSE_TREES 512
static int block_trees(void *block, InvTree *trees, int max)
{
  int n = 0;
  char *a;
  for ( a = *(char **)((char *)block + 0x10); a && n < max; a = *(char **)a )
  {
    int kind = (unsigned char)a[0x15];
    InvNode *node = *(InvNode **)(a + 0x18);
    if ( kind < 1 || kind > 3 || !node )
      continue;
    if ( !exact_tree(node, &trees[n]) )
      return -1;
    ++n;
  }
  return n;
}
int __cdecl local_subexpressions_wrapper(void *first_block) __asm__("FUN_00475cc0");
/* (the pass's blocks before and after, the trees inverse on each.  O(blocks x trees^2 x nodes)) */
int __cdecl local_subexpressions_wrapper(void *first_block)
{
  static InvTree after[CSE_TREES];
  static int counts[1024], starts[1024];
  InvTree *all = front_seconds;    /* the blocks' trees before the pass, one after another */
  char *block;
  int nb = 0, r, k, used = 0;
  if ( !getenv("INV_CSE_CHECK") )
    return local_subexpressions_real(first_block);
  ++cse_passes;
  cse_counter_before = temporary_counter;
  for ( block = first_block; block && nb < 1024; block = *(char **)block, ++nb )
  {
    starts[nb] = used;
    counts[nb] = block_trees(block, all + used, FRONT_PAIRS - used < CSE_TREES ? FRONT_PAIRS - used : CSE_TREES);
    if ( counts[nb] > 0 )
      used += counts[nb];
  }
  r = local_subexpressions_real(first_block);
  cse_temporaries += temporary_counter - cse_counter_before;
  for ( block = first_block, k = 0; block && k < nb; block = *(char **)block, ++k )
  {
    int n = block_trees(block, after, CSE_TREES), m, q, same;
    if ( counts[k] < 0 || n < 0 )
      continue;
    ++cse_blocks;
    if ( n == counts[k] )
    {
      for ( q = 0; q < n && inv_inst_tree_equal(&after[q], after[q].root, &all[starts[k] + q], all[starts[k] + q].root); ++q )
        ;
      if ( q == n )
        continue;        /* unchanged */
    }
    ++cse_changed_blocks;
    m = inv_replace_common_subexpression_trees(after, 0, n, fresh_cse_temporary);
    same = m == counts[k];
    for ( q = 0; same && q < m; ++q )
      same = inv_inst_tree_equal(&after[q], after[q].root, &all[starts[k] + q], all[starts[k] + q].root);
    if ( same )
      ++cse_recovered;
    else
    {
      ++cse_missed;
      if ( cse_printed++ < 6 )
      {
        char text[2200];
        lib_sprintf(text, "CSE NOT RECOVERED: block %d, %d trees before, %d after the inverse\n", k, counts[k], m);
        say(text);
        for ( q = 0; q < counts[k] || q < m; ++q )
        {
          if ( q < counts[k] )
          {
            inv_inst_tree_text(&all[starts[k] + q], all[starts[k] + q].root, text, 1000);
            say("   before ");
            say(text);
            say("\n");
          }
          if ( q < m )
          {
            inv_inst_tree_text(&after[q], after[q].root, text, 1000);
            say("   undone ");
            say(text);
            say("\n");
          }
        }
      }
    }
  }
  return r;
}

/* Which middle passes change the blocks' expression trees (INV_PASS_DIFF): each pass
   driver wrapped, all blocks' trees (actions of kinds 1-3, the exit tree at +0x30)
   before and after it compared; the first change of each pass printed. */
static int snapshot_all(void *first_block, InvTree *out, int max, int *sizes)
{
  char *block, *a;
  int n = 0, b = 0;
  for ( block = first_block; block && b < 1024; block = *(char **)block, ++b )
  {
    int start = n;
    for ( a = *(char **)(block + 0x10); a && n < max; a = *(char **)a )
    {
      int kind = (unsigned char)a[0x15];
      InvNode *node = *(InvNode **)(a + 0x18);
      if ( kind < 1 || kind > 3 || !node )
        continue;
      if ( !exact_tree(node, &out[n]) )
        out[n].count = 0, out[n].root = -1;
      ++n;
    }
    {
      unsigned char exit_kind = (unsigned char)block[0x24];
      InvNode *e = *(InvNode **)(block + 0x30);
      if ( n < max && exit_kind >= 3 && exit_kind <= 5 && e )
      {
        if ( !exact_tree(e, &out[n]) )
          out[n].count = 0, out[n].root = -1;
        ++n;
      }
    }
    sizes[b] = n - start;
  }
  return n;
}
/* each tree's action as snapshot_all walks them (an exit: its block): the truth of which statement a tree is */
static int snapshot_actions(void *first_block, void **out, int max)
{
  char *block, *a;
  int n = 0, b = 0;
  for ( block = first_block; block && b < 1024; block = *(char **)block, ++b )
  {
    for ( a = *(char **)(block + 0x10); a && n < max; a = *(char **)a )
    {
      int kind = (unsigned char)a[0x15];
      if ( kind < 1 || kind > 3 || !*(InvNode **)(a + 0x18) )
        continue;
      out[n++] = a;
    }
    if ( n < max && (unsigned char)block[0x24] >= 3 && (unsigned char)block[0x24] <= 5 && *(InvNode **)(block + 0x30) )
      out[n++] = block;
  }
  return n;
}
static void pass_check(int which, InvTree *before, int nb, InvTree *after, int na)
{
  int k, same = nb == na;
  for ( k = 0; same && k < na; ++k )
    same = (before[k].root < 0 && after[k].root < 0)
           || (before[k].root >= 0 && after[k].root >= 0 && inv_inst_tree_equal(&before[k], before[k].root, &after[k], after[k].root));
  ++pass_calls[which];
  if ( same )
    return;
  ++pass_changed[which];
  if ( pass_printed[which]++ < 2 )
  {
    char text[2200];
    lib_sprintf(text, "PASS %s changed: %d trees before, %d after\n", pass_names[which], nb, na);
    say(text);
    if ( getenv("INV_PASS_ALL") )
    {
      /* every tree before and after (aligned by position) */
      for ( k = 0; k < nb || k < na; ++k )
      {
        char t2[1100];
        if ( k < nb && before[k].root >= 0 )
          inv_inst_tree_text(&before[k], before[k].root, text, 1000);
        else
          lib_sprintf(text, k < nb ? "(outside)" : "-");
        if ( k < na && after[k].root >= 0 )
          inv_inst_tree_text(&after[k], after[k].root, t2, 1000);
        else
          lib_sprintf(t2, k < na ? "(outside)" : "-");
        say("   ");
        say(text);
        say("  =>  ");
        say(t2);
        say("\n");
      }
    }
    for ( k = 0; k < nb && k < na; ++k )
      if ( !(before[k].root >= 0 && after[k].root >= 0 && inv_inst_tree_equal(&before[k], before[k].root, &after[k], after[k].root)) )
      {
        if ( before[k].root >= 0 )
          inv_inst_tree_text(&before[k], before[k].root, text, 1000);
        else
          lib_sprintf(text, "(outside the model)");
        say("   before ");
        say(text);
        if ( after[k].root >= 0 )
          inv_inst_tree_text(&after[k], after[k].root, text, 1000);
        else
          lib_sprintf(text, "(outside the model)");
        say("\n   after  ");
        say(text);
        say("\n");
        break;
      }
  }
}
static int pass_sizes[1024];
/* the front end's blocks as an InvFlow (00411a57_statement.inv.c's form) */
static InvFlow flow_real, flow_model, flow_front;
static InvStmts flow_stmts;
static void flow_extract(void *first_block, InvFlow *f)
{
  char *block, *a, *blocks[INV_FLOW_BLOCKS];
  int nb = 0, b, k;
  f->nblocks = f->nitems = f->ncases = 0;
  for ( block = first_block; block && nb < INV_FLOW_BLOCKS; block = *(char **)block )
    blocks[nb++] = block;
  for ( b = 0; b < nb; ++b )
  {
    InvFlowBlock *fb = &f->block[f->nblocks++];
    char *target = *(char **)(blocks[b] + 0x28);
    unsigned char exit = (unsigned char)blocks[b][0x24];
    fb->exit = exit;
    fb->target = -1;
    for ( k = 0; k < nb; ++k )
      if ( blocks[k] == target )
        fb->target = k;
    fb->tree = exit >= 3 && exit <= 7 && exit != 6 ? *(int *)(blocks[b] + 0x30) : 0;
    fb->jump_label = *(int **)(blocks[b] + 0x2c) ? (*(int **)(blocks[b] + 0x2c))[1] : 0;
    fb->block_flags = *(int *)(blocks[b] + 4), fb->preds = *(int *)(blocks[b] + 8), fb->jump_labels = 0;
    fb->tree_negated = 0;
    fb->tree_lnot = fb->tree && ((InvNode *)fb->tree)->opcode_0a == 18 ? (int)((InvNode *)fb->tree)->third_24 : -1;
    if ( exit == 2 || exit == 7 )
    {
      int *j;
      for ( j = *(int **)(blocks[b] + 0x2c); j && fb->jump_labels < INV_JUMP_LABELS; j = (int *)j[0] )
        fb->jump_label_list[fb->jump_labels++] = j[1];
    }
    fb->case_first = f->ncases, fb->cases = 0, fb->flags = 0;
    if ( exit == 5 && *(char **)(blocks[b] + 0x34) )
    {
      int *m, q;
      for ( m = *(int **)(*(char **)(blocks[b] + 0x34) + 4); m; m = (int *)*m )
        for ( q = 0; q < m[1] && f->ncases < INV_FLOW_CASES; ++q )
        {
          int t = -1;
          for ( k = 0; k < nb; ++k )
            if ( blocks[k] == (char *)m[2 * q + 3] )
              t = k;
          f->case_value[f->ncases] = m[2 * q + 2], f->case_block[f->ncases] = t, ++f->ncases, ++fb->cases;
        }
    }
    for ( a = *(char **)(blocks[b] + 0x10); a && f->nitems < INV_FLOW_ITEMS; a = *(char **)a )
    {
      int kind = (unsigned char)a[0x15];
      InvFlowItem *it = &f->item[f->nitems];
      it->block = b;
      if ( kind == 23 )
        continue;
      it->line = 0;
      if ( kind == 5 )
      {
        char *label = *(char **)(a + 0x18);
        it->kind = INV_IT_LABEL, it->value = label ? (unsigned char)label[20] : 0, it->ident = (int)label;
        it->line = label ? *(unsigned short *)(label + 18) : 0;
      }
      else if ( kind == 1 )
        it->kind = INV_IT_EXPR, it->value = 1, it->ident = *(int *)(a + 0x18), it->line = *(int *)(a + 0x2c);
      else
        it->kind = INV_IT_ACTION, it->value = kind, it->ident = kind == 18 || kind == 19 || kind == 4 ? *(int *)(a + 0x18) : 0;   /* a declaration's symbol, an asm's text pieces */
      if ( kind == 4 )
        it->line = *(int *)(a + 0x2c);
      ++f->nitems;
    }
  }
}
/* the chain (inverse.h) of the blocks: flow_extract's structure with every action (kind
   23 left out), the trees of the expression actions, loads and exits (3-5, 7) in the
   pool (-2 outside the model), the notes' class, value and name, the statement index
   repl_actions has at each action, the lines of kinds 1, 4, 20 and 29, and +0x18 of a
   nop (a variant's declaration keeps its entry there) */
static int chain_tree(InvChain *c, InvNode *n)
{
  static InvTree t;
  if ( !n )
    return -1;
  if ( !exact_tree(n, &t) )
    return -2;
  return inv_chain_add(c, &t);
}
static void chain_extract(void *first_block, InvChain *c)
{
  InvFlow *f = &c->flow;
  char *block, *a;
  int b = 0, k = 0, statement = 0;
  flow_extract(first_block, f);
  if ( !c->tree )
    c->tree = (InvTree *)calloc(INV_CHAIN_TREES, sizeof(InvTree)), c->capacity = INV_CHAIN_TREES;
  c->ntrees = 0;
  for ( block = first_block; block && b < f->nblocks; block = *(char **)block, ++b )
  {
    InvFlowBlock *fb = &f->block[b];
    unsigned char exit = (unsigned char)block[0x24];
    fb->exit_tree = (exit >= 3 && exit <= 5) || exit == 7 ? chain_tree(c, *(InvNode **)(block + 0x30)) : -1;
    for ( a = *(char **)(block + 0x10); a && k < f->nitems; a = *(char **)a )
    {
      int kind = (unsigned char)a[0x15];
      InvFlowItem *x;
      if ( kind == 23 )
        continue;
      x = &f->item[k++];
      if ( (kind == 1 || kind == 4 || kind == 0x17 || kind == 0x1c || kind == 0x1d || kind == 0x1e) && *(char **)(a + 0x0c) )
        statement = *(int *)(*(char **)(a + 0x0c) + 24);
      x->statement = statement, x->alternatives = 1;
      x->tree = kind == 1 || kind == 2 || kind == 3 ? chain_tree(c, *(InvNode **)(a + 0x18)) : -1;
      x->note_class = x->note_value = 0;
      if ( kind == 10 )
        x->ident = *(int *)(a + 0x20), x->note_class = (unsigned char)a[0x18], x->note_value = *(int *)(a + 0x1c);
      else if ( kind == 20 )
        x->ident = *(int *)(a + 0x18);
      if ( kind == 1 || kind == 4 || kind == 20 || kind == 29 )
        x->line = *(int *)(a + 0x2c);
    }
  }
}
static int repl_equal(const InvTree *a, int i, const InvTree *b, int j);
static int repl_maps;
static int chain_tree_equal(const InvChain *a, int i, const InvChain *b, int j)
{
  if ( i < 0 || j < 0 )
    return i == -1 && j == -1;   /* (a tree outside the model, -2, is never the same) */
  return repl_equal(&a->tree[i], a->tree[i].root, &b->tree[j], b->tree[j].root);
}
/* the chain b against the truth a: blocks, exits, targets, cases, exit trees, every
   action's kind and identity, the trees; the first difference in why */
static int chain_compare(const InvChain *a, const InvChain *b, char *why, int size)
{
  const InvFlow *f = &a->flow, *g = &b->flow;
  int k, q;
  repl_maps = 0;
  if ( f->nblocks != g->nblocks )
    return lib_sprintf(why, "%d blocks, %d undone", f->nblocks, g->nblocks), 0;
  for ( k = 0; k < f->nblocks; ++k )
  {
    const InvFlowBlock *x = &f->block[k], *y = &g->block[k];
    if ( x->exit != y->exit || x->target != y->target || x->cases != y->cases )
      return lib_sprintf(why, "B%d: exit %d ->B%d (%d cases), undone exit %d ->B%d (%d cases)", k, x->exit, x->target, x->cases, y->exit,
                         y->target, y->cases), 0;
    for ( q = 0; q < x->cases; ++q )
      if ( f->case_value[x->case_first + q] != g->case_value[y->case_first + q] || f->case_block[x->case_first + q] != g->case_block[y->case_first + q] )
        return lib_sprintf(why, "B%d: case %d differs", k, q), 0;
    if ( !chain_tree_equal(a, x->exit_tree, b, y->exit_tree) )
    {
      char t1[1000], t2[1000];
      if ( x->exit_tree >= 0 )
        inv_inst_tree_text(&a->tree[x->exit_tree], a->tree[x->exit_tree].root, t1, 1000);
      else
        lib_sprintf(t1, "(%d)", x->exit_tree);
      if ( y->exit_tree >= 0 )
        inv_inst_tree_text(&b->tree[y->exit_tree], b->tree[y->exit_tree].root, t2, 1000);
      else
        lib_sprintf(t2, "(%d)", y->exit_tree);
      lib_sprintf(why, "B%d exit %d tree: %.500s, undone %.500s", k, x->exit, t1, t2);
      return 0;
    }
  }
  if ( f->nitems != g->nitems )
  {
    for ( k = 0; k < f->nitems && k < g->nitems && f->item[k].block == g->item[k].block && f->item[k].kind == g->item[k].kind
                 && f->item[k].value == g->item[k].value; ++k )
      ;
    return lib_sprintf(why, "%d actions, %d undone; the first difference at %d (B%d): kind %d value %d, undone B%d kind %d value %d", f->nitems,
                       g->nitems, k, k < f->nitems ? f->item[k].block : -1, k < f->nitems ? f->item[k].kind : -1, k < f->nitems ? f->item[k].value : -1,
                       k < g->nitems ? g->item[k].block : -1, k < g->nitems ? g->item[k].kind : -1, k < g->nitems ? g->item[k].value : -1), 0;
  }
  for ( k = 0; k < f->nitems; ++k )
  {
    const InvFlowItem *x = &f->item[k], *y = &g->item[k];
    if ( x->block != y->block || x->kind != y->kind || x->value != y->value )
      return lib_sprintf(why, "action %d: B%d kind %d value %d, undone B%d kind %d value %d", k, x->block, x->kind, x->value, y->block, y->kind,
                         y->value), 0;
    if ( (x->kind == INV_IT_LABEL || (x->kind == INV_IT_ACTION && (x->value == 18 || x->value == 19))) && x->ident != y->ident )
      return lib_sprintf(why, "action %d (B%d kind %d value %d): ident %x, undone %x", k, x->block, x->kind, x->value, x->ident, y->ident), 0;
    if ( x->kind == INV_IT_EXPR && !chain_tree_equal(a, x->tree, b, y->tree) )
    {
      char t1[1000], t2[1000];
      if ( x->tree >= 0 )
        inv_inst_tree_text(&a->tree[x->tree], a->tree[x->tree].root, t1, 1000);
      else
        lib_sprintf(t1, "(%d)", x->tree);
      if ( y->tree >= 0 )
        inv_inst_tree_text(&b->tree[y->tree], b->tree[y->tree].root, t2, 1000);
      else
        lib_sprintf(t2, "(%d)", y->tree);
      lib_sprintf(why, "action %d (B%d) tree: %.500s, undone %.500s", k, x->block, t1, t2);
      return 0;
    }
  }
  return 1;
}
/* the chain round trips (INV_CHAIN_STEPS): per pass, its inverse on the chain after it
   against the chain before it */
#define CHAIN_STEPS 8
static const char *chain_step_names[CHAIN_STEPS] = {"opt_freq", "analyze_flow", "second fold_branches", "split_calls"};
static int chain_step_printed[CHAIN_STEPS];
static InvChain chain_before, chain_after, chain_truth;
static int chain_folds;   /* the function's fold_branches(0, 1) calls so far */
static void chain_step(int which)
{
  static char why[1200];
  ++chain_step_calls[which];
  if ( chain_compare(&chain_before, &chain_after, why, sizeof(why)) )
    ++chain_step_same[which];
  else if ( chain_step_printed[which]++ < 4 )
  {
    extern int current_function_symbol_chain __asm__("DAT_004bd6a8");
    char head[200];
    lib_sprintf(head, "CHAIN STEP %s NOT UNDONE (%s): ", chain_step_names[which], (const char *)(current_function_symbol_chain + 48));
    say(head);
    say(why);
    say("\n");
  }
}
/* the chain's open choices (INV_CHAIN_CHOICES): each node whose kind is a set or a
   family or whose flags are partly unknown, with its parent, against the truth's node
   (a diagnostic: how the choice rules must go) */
static void choice_text(int kind, char *out)
{
  const InvType *t = kind >= 0 && !(kind & (INV_KIND_SET | INV_KIND_RETYPED)) ? inv_inst_kind_type(kind) : 0;
  if ( t )
    lib_sprintf(out, "%x{%x %d %d %p}", kind, t->kind_qualifiers, t->derivation_count, t->derivation_index, (void *)t->derivation_table);
  else
    lib_sprintf(out, "%x", kind);
}
static void chain_choices_walk(const InvTree *a, int i, const InvTree *b, int j, int parent)
{
  const InvTreeNode *x, *y;
  if ( i < 0 || j < 0 )
    return;
  x = &a->node[i], y = &b->node[j];
  if ( y->kind < 0 || (y->kind & (INV_KIND_SET | INV_KIND_RETYPED)) || (y->flags & (INV_FLAG_CAST_UNKNOWN | INV_FLAG_ADDRESS_UNKNOWN)) )
  {
    char text[1200], tk[100], pk[100];
    int n = 0, q;
    choice_text(x->kind, tk);
    choice_text(parent >= 0 ? b->node[parent].kind : -1, pk);
    n = lib_sprintf(text, "CHOICE op %d under op %d (parent kind %s): truth kind %s flags %x; undone kind %x flags %x value %x", y->opcode,
                    parent >= 0 ? b->node[parent].opcode : -1, pk, tk, x->flags, y->kind, y->flags, y->value);
    if ( getenv("INV_CHAIN_CHOICES")[0] == '2' )
    {
      char t1[600];
      inv_inst_tree_text(a, a->root, t1, 600);
      n += lib_sprintf(text + n, " IN %s", t1);
    }
    if ( y->kind >= 0 && (y->kind & INV_KIND_SET) )
    {
      const int *members;
      int m = inv_inst_kind_set_members(y->kind, &members);
      for ( q = 0; q < m && n < 1000; ++q )
      {
        choice_text(members[q], tk);
        n += lib_sprintf(text + n, " [%d %s%s]", q, tk, inv_inst_kind_in(members[q], x->kind) ? " =truth" : "");
      }
    }
    lib_sprintf(text + n, "\n");
    say(text);
  }
  chain_choices_walk(a, x->left, b, y->left, j);
  chain_choices_walk(a, x->right, b, y->right, j);
}
static void chain_choices(const InvChain *a, const InvChain *b)
{
  int k;
  if ( a->flow.nitems != b->flow.nitems || a->flow.nblocks != b->flow.nblocks )
    return;
  for ( k = 0; k < a->flow.nitems; ++k )
    if ( a->flow.item[k].kind == INV_IT_EXPR && a->flow.item[k].tree >= 0 && b->flow.item[k].tree >= 0 )
      chain_choices_walk(&a->tree[a->flow.item[k].tree], a->tree[a->flow.item[k].tree].root, &b->tree[b->flow.item[k].tree],
                         b->tree[b->flow.item[k].tree].root, -1);
  for ( k = 0; k < a->flow.nblocks; ++k )
    if ( a->flow.block[k].exit_tree >= 0 && b->flow.block[k].exit_tree >= 0 )
      chain_choices_walk(&a->tree[a->flow.block[k].exit_tree], a->tree[a->flow.block[k].exit_tree].root, &b->tree[b->flow.block[k].exit_tree],
                         b->tree[b->flow.block[k].exit_tree].root, -1);
}
/* the chain (INV_CHAIN): opt_freq's output through every inverse back to the first
   fold's output (the truth, taken then); with INV_CHAIN_C_OUT the result read into
   statements and printed as C ("@@ name" blocks, as INV_C_OUT) */
static int strlen_local(const char *t)
{
  int n = 0;
  while ( t[n] )
    ++n;
  return n;
}
static InvStmts chain_stmts;
static void chain_finish(void);
static void chain_run(void *first_block)
{
  chain_extract(first_block, &chain_after);
  chain_finish();
}
/* the chain in chain_after through every inverse, against the truth; C out */
static void chain_finish(void)
{
  static char why[1200], text[262144];
  extern int current_function_symbol_run __asm__("DAT_004bd6a8");
  int trees, undone, root;
  ++chain_functions;
  inv_opt_freq(&chain_after, &trees, &undone);
  chain_trees += trees, chain_trees_undone += undone;
  inv_rebuild_items(&chain_after.flow);
  inv_scrub_expressions_chain(&chain_after);
  inv_fold_complex_chain(&chain_after);
  inv_fold_branches_late_split(&chain_after.flow);
  inv_fold_expressions_entry_conditions_chain(&chain_after);
  inv_split_calls_chain(&chain_after);
  if ( chain_compare(&chain_truth, &chain_after, why, sizeof(why)) )
    ++chain_undone;
  else
  {
    char head[200];
    lib_sprintf(head, "CHAIN NOT UNDONE (%s): ", (const char *)(current_function_symbol_run + 48));
    say(head);
    say(why);
    say("\n");
  }
  if ( getenv("INV_CHAIN_CHOICES") )
    chain_choices(&chain_truth, &chain_after);
  if ( getenv("INV_CHAIN_C_OUT") )
  {
    extern int open(const char *path, int flags, ...);
    extern int close(int fd);
    extern int inv_chain_debug;
    int missing = (inv_chain_debug = getenv("INV_CHAIN_DEBUG") != 0, inv_chain_nodes(&chain_after)), ok = 0, fd, hn, tn = 0;
    char head[400];
    ++chain_c_functions;
    text[0] = 0;
    if ( getenv("INV_CHAIN_DEBUG") )
    {
      /* the anonymous temporaries left (no entry: the printer cannot name them) */
      int t, q, temporaries = 0;
      char line[200];
      for ( t = 0; t < chain_after.ntrees; ++t )
        for ( q = 0; q < chain_after.tree[t].count; ++q )
          temporaries += chain_after.tree[t].node[q].opcode == OP_VARIABLE && (chain_after.tree[t].node[q].value & 0xff000000) == INV_TEMPORARY;
      lib_sprintf(line, "chain C: %d anonymous temporaries' reads\n", temporaries);
      say(line);
    }
    if ( getenv("INV_CHAIN_TREES") )
    {
      /* the chosen trees (kind/flags, a converted class as ~c), against the truth's */
      int k, q;
      for ( k = 0; k < chain_after.flow.nitems; ++k )
        if ( chain_after.flow.item[k].kind == INV_IT_EXPR && chain_after.flow.item[k].tree >= 0 )
        {
          char line[1400];
          const InvTree *t = &chain_after.tree[chain_after.flow.item[k].tree];
          int n = lib_sprintf(line, "CTREE %d: ", k);
          inv_inst_tree_text(t, t->root, line + n, 1000);
          n += lib_sprintf(line + n + strlen_local(line + n), "") + strlen_local(line + n);
          for ( q = 0; q < t->count && n < 1300; ++q )
            if ( t->node[q].converted || t->node[q].flags )
              n += lib_sprintf(line + n, " [%d ~%x f%x]", q, t->node[q].converted, t->node[q].flags);
          if ( k < chain_truth.flow.nitems && chain_truth.flow.item[k].tree >= 0 )
          {
            const InvTree *u = &chain_truth.tree[chain_truth.flow.item[k].tree];
            n += lib_sprintf(line + n, "\n TRUTH %d: ", k);
            inv_inst_tree_text(u, u->root, line + n, 1000);
            n += strlen_local(line + n);
            for ( q = 0; q < u->count && n < 1300; ++q )
              if ( u->node[q].converted || u->node[q].flags )
                n += lib_sprintf(line + n, " [%d ~%x f%x]", q, u->node[q].converted, u->node[q].flags);
          }
          lib_sprintf(line + n, "\n");
          say(line);
        }
      for ( k = 0; k < chain_after.flow.nblocks; ++k )
        if ( chain_after.flow.block[k].exit_tree >= 0 && k < chain_truth.flow.nblocks && chain_truth.flow.block[k].exit_tree >= 0 )
        {
          char line[1400];
          const InvTree *t = &chain_after.tree[chain_after.flow.block[k].exit_tree], *u = &chain_truth.tree[chain_truth.flow.block[k].exit_tree];
          int n = lib_sprintf(line, "CEXIT B%d: ", k);
          inv_inst_tree_text(t, t->root, line + n, 1000);
          n += strlen_local(line + n);
          for ( q = 0; q < t->count && n < 1300; ++q )
            if ( t->node[q].converted || t->node[q].flags )
              n += lib_sprintf(line + n, " [%d ~%x f%x]", q, t->node[q].converted, t->node[q].flags);
          n += lib_sprintf(line + n, "\n TRUTH B%d: ", k);
          inv_inst_tree_text(u, u->root, line + n, 1000);
          n += strlen_local(line + n);
          for ( q = 0; q < u->count && n < 1300; ++q )
            if ( u->node[q].converted || u->node[q].flags )
              n += lib_sprintf(line + n, " [%d ~%x f%x]", q, u->node[q].converted, u->node[q].flags);
          lib_sprintf(line + n, "\n");
          say(line);
        }
    }
    root = inv_statement_list_folded(&chain_after.flow, &chain_stmts, why, sizeof(why));
    if ( getenv("INV_CHAIN_DEBUG") )
      say("chain C: statements read\n");
    if ( root >= 0 )
      ok = inv_parse_operator_c_function(&chain_stmts, root, inv_statement_list_folded_flow(), 0, text, sizeof(text));
    if ( ok )
      ++chain_c_printed;
    hn = lib_sprintf(head, "@@ %s%s", (const char *)(current_function_symbol_run + 48), ok ? "\n" : " (not printed: ");
    if ( !ok )
      hn += lib_sprintf(head + hn, "%d trees without nodes; %.200s)\n", missing, root < 0 ? why : "the printer");
    if ( (fd = open(getenv("INV_CHAIN_C_OUT"), 01 | 0100 | 02000, 0644)) >= 0 )
    {
      while ( text[tn] )
        ++tn;
      write(fd, head, hn);
      write(fd, text, tn);
      close(fd);
    }
    if ( getenv("INV_CHAIN_DEBUG") )
    {
      char t[600];
      lib_sprintf(t, "chain C: fd %d, root %d, ok %d, missing %d, head %d bytes: %s", fd, root, ok, missing, hn, head);
      say(t);
    }
  }
}
/* the flow compactly (INV_FLOW_DUMP): one line per block */
static void flow_print(const char *title, const InvFlow *f)
{
  char text[4096];
  int b, i = 0, n;
  say(title);
  for ( b = 0; b < f->nblocks; ++b )
  {
    const InvFlowBlock *fb = &f->block[b];
    n = lib_sprintf(text, "  B%d:", b);
    for ( ; i < f->nitems && f->item[i].block == b && n < 3900; ++i )
    {
      const InvFlowItem *it = &f->item[i];
      n += it->kind == INV_IT_LABEL ? (getenv("INV_FLOW_IDS") ? lib_sprintf(text + n, " L%d.%x", it->value, (it->ident >> 3) & 0xfff) : lib_sprintf(text + n, " L%d", it->value))
           : it->kind == INV_IT_EXPR ? lib_sprintf(text + n, " e") : lib_sprintf(text + n, " a%d", it->value);
    }
    n += lib_sprintf(text + n, " | exit %d", fb->exit);
    if ( fb->target >= 0 )
      n += lib_sprintf(text + n, " ->B%d", fb->target);
    if ( fb->tree )
      n += lib_sprintf(text + n, " t");
    if ( fb->jump_label )
      n += getenv("INV_FLOW_IDS") ? lib_sprintf(text + n, " jl.%x", (fb->jump_label >> 3) & 0xfff) : lib_sprintf(text + n, " jl");
    if ( fb->tree && getenv("INV_FLOW_IDS") )
      n += lib_sprintf(text + n, " lnot %d", fb->tree_lnot);
    if ( fb->cases )
      n += lib_sprintf(text + n, " cases %d", fb->cases);
    lib_sprintf(text + n, "\n");
    say(text);
  }
}
/* the flow before each middle pass (INV_CHAIN_FLOWS): the structure the passes change */
static void chain_flow_print(int which, void *first_block)
{
  static InvFlow f;
  extern int current_function_symbol_flows __asm__("DAT_004bd6a8");
  char title[200];
  if ( !getenv("INV_CHAIN_FLOWS") )
    return;
  flow_extract(first_block, &f);
  lib_sprintf(title, "CHAIN %s before %s\n", (const char *)(current_function_symbol_flows + 48), pass_names[which]);
  flow_print(title, &f);
}
/* the blocks with their indexes, exits, targets, predecessor counts, flags and actions
   (INV_CFG_DUMP): labels as L<payload>, trees as their text */
static void dump_cfg(const char *title, void *first_block)
{
  char *block, *a, *blocks[1024];
  int nb = 0, b, k;
  static InvTree t;
  static char text[1200];
  say(title);
  for ( block = first_block; block && nb < 1024; block = *(char **)block )
    blocks[nb++] = block;
  for ( b = 0; b < nb; ++b )
  {
    char *target = *(char **)(blocks[b] + 0x28);
    int ti = -1;
    for ( k = 0; k < nb; ++k )
      if ( blocks[k] == target )
        ti = k;
    lib_sprintf(text, "  B%d exit %d target B%d preds %d flags %x\n", b, (unsigned char)blocks[b][0x24], ti, *(int *)(blocks[b] + 8), *(int *)(blocks[b] + 4));
    say(text);
    for ( a = *(char **)(blocks[b] + 0x10); a; a = *(char **)a )
    {
      int kind = (unsigned char)a[0x15];
      InvNode *tree = *(InvNode **)(a + 0x18);
      if ( kind == 5 )
      {
        char *label = *(char **)(a + 0x18);
        lib_sprintf(text, "    label %p class %d\n", label, label ? (unsigned char)label[20] : -1);
        say(text);
      }
      else if ( kind >= 1 && kind <= 3 && tree && exact_tree(tree, &t) )
      {
        say("    ");
        inv_inst_tree_text(&t, t.root, text, 1000);
        say(text);
        say("\n");
      }
      else
      {
        lib_sprintf(text, "    action %d\n", kind);
        say(text);
      }
    }
    if ( (unsigned char)blocks[b][0x24] >= 3 && (unsigned char)blocks[b][0x24] <= 5 && *(InvNode **)(blocks[b] + 0x30)
         && exact_tree(*(InvNode **)(blocks[b] + 0x30), &t) )
    {
      say("    exit tree ");
      inv_inst_tree_text(&t, t.root, text, 1000);
      say(text);
      say("\n");
    }
  }
}
/* the trees before and after a pass, one pair per nesting level (004502b0 calls the
   wrapped 00441788, 004431d0 and 00468dff) */
#define PASS_TREES 4096
#define PASS_LEVELS 4
static InvTree *pass_trees[PASS_LEVELS][2];
static int pass_depth;
__attribute__((constructor)) static void allocate_pass_trees(void)
{
  int k;
  for ( k = 0; k < PASS_LEVELS; ++k )
    pass_trees[k][0] = calloc(PASS_TREES, sizeof(InvTree)), pass_trees[k][1] = calloc(PASS_TREES, sizeof(InvTree));
}
/* the block chain: each block's action kinds and exit kind (INV_PASS_BLOCKS) */
static void dump_chain(const char *title, void *first_block)
{
  char *block, *a;
  char text[256];
  int b = 0, n;
  say(title);
  for ( block = first_block; block && b < 1024; block = *(char **)block, ++b )
  {
    n = lib_sprintf(text, "  block %d %p:", b, block);
    for ( a = *(char **)(block + 0x10); a && n < 200; a = *(char **)a )
      n += lib_sprintf(text + n, " %d", (unsigned char)a[0x15]);
    lib_sprintf(text + n, " | exit %d\n", (unsigned char)block[0x24]);
    say(text);
    for ( a = *(char **)(block + 0x10); a; a = *(char **)a )
      if ( (unsigned char)a[0x15] == 29 && *(InvNode **)(a + 0x18) )
      {
        static InvTree t;
        static char tree_text[1100];
        if ( exact_tree(*(InvNode **)(a + 0x18), &t) )
          inv_inst_tree_text(&t, t.root, tree_text, 1000);
        else
          lib_sprintf(tree_text, "(outside the model)");
        say("    dead: ");
        say(tree_text);
        say("\n");
      }
  }
}
extern int * __cdecl pass0_real(int *a1, int a2) __asm__("FUN_004415c0_real");
int * __cdecl pass0_wrapper(int *a1, int a2) __asm__("FUN_004415c0");
int * __cdecl pass0_wrapper(int *a1, int a2)
{
  int nb, na;
  InvTree *before, *after;
  int * r;
  fold_parse_done = 0;     /* the next fold_branches call is the function's first */
  chain_folds = 0;
  if ( getenv("INV_FOLD_PARSE") )
    flow_extract(a1, &flow_front);   /* the front end's flow (before remove_tail_recursion) */
  if ( getenv("INV_CFG_DUMP") )
    dump_cfg("CFG FRONT END\n", a1);
  if ( getenv("INV_FLOW_DUMP") )
  {
    flow_extract(a1, &flow_real);
    flow_print("FLOW FRONT END\n", &flow_real);
  }
  if ( getenv("INV_STMT_CHECK") )
  {
    /* the statement round trip: the front end's blocks read back into statements, the
       statements' blocks by the forward model, against the real ones */
    static char why[512];
    int root;
    flow_extract(a1, &flow_real);
    ++stmt_functions;
    root = inv_statement_list(&flow_real, &flow_stmts, why, sizeof(why));
    if ( root < 0 )
    {
      ++stmt_unread;
      if ( stmt_printed++ < 6 )
      {
        say("STATEMENTS NOT READ: ");
        say(why);
        say("\n");
        if ( getenv("INV_STMT_DEBUG") )
          flow_print("", &flow_real);
      }
    }
    else if ( !inv_statement_list_emit(&flow_stmts, root, &flow_real, &flow_model) || !inv_statement_flow_equal(&flow_real, &flow_model, why, sizeof(why)) )
    {
      ++stmt_differ;
      if ( stmt_printed++ < 6 )
      {
        say("STATEMENTS MODEL DIFFERS: ");
        say(why);
        say("\n");
        if ( getenv("INV_STMT_DEBUG") )
        {
          flow_print("  real\n", &flow_real);
          flow_print("  modelled\n", &flow_model);
        }
      }
    }
    else
      ++stmt_recovered;
  }
  chain_flow_print(0, (void *)a1);
  if ( !getenv("INV_PASS_DIFF") )
    return pass0_real(a1, a2);
  before = pass_trees[pass_depth][0], after = pass_trees[pass_depth][1];
  nb = snapshot_all((void *)a1, before, PASS_TREES, pass_sizes);
  ++pass_depth;
  r = pass0_real(a1, a2);
  --pass_depth;
  na = snapshot_all((void *)a1, after, PASS_TREES, pass_sizes);
  pass_check(0, before, nb, after, na);
  return r;
}
extern int __cdecl pass1_real(int *a1, int a2, int a3) __asm__("FUN_00441788_real");
int __cdecl pass1_wrapper(int *a1, int a2, int a3) __asm__("FUN_00441788");
static InvFlow fold_flow_before, fold_flow_after;
static int opt_tail_calls, opt_tail_changed;
extern int __cdecl opt_tail_real(int *first) __asm__("FUN_0047d3a0_real");
int __cdecl opt_tail_wrapper(int *first) __asm__("FUN_0047d3a0");
int __cdecl opt_tail_wrapper(int *first)
{
  int r = opt_tail_real(first);
  ++opt_tail_calls;
  opt_tail_changed += r != 0;
  if ( r && getenv("INV_FOLD_FLOW") )
    say("OPT_TAIL CHANGED\n");
  return r;
}
extern int __cdecl derivation_kind_at_real(const InvType *type_header, int index) __asm__("FUN_0048572d");
static void raw_tree(InvNode *n, char *text, int *k, int depth)
{
  int op, d;
  if ( !n || *k > 16000 || depth > 40 )
    return;
  op = (signed char)n->opcode_0a;
  *k += lib_sprintf(text + *k, "(%d:%x", op, n->type.kind_qualifiers);
  for ( d = 0; d < n->type.derivation_count && d < 8; ++d )
    *k += lib_sprintf(text + *k, "^%x", derivation_kind_at_real(&n->type, d));
  if ( n->type.derivation_count )
    *k += lib_sprintf(text + *k, "@%d", n->type.derivation_index);
  if ( n->flags_08 )
    *k += lib_sprintf(text + *k, "/%x", n->flags_08);
  if ( n->unknown_0b )
    *k += lib_sprintf(text + *k, "#%x", n->unknown_0b);
  if ( (n->flags_08 & 4) && n->unknown_2c < 0x100 )
    *k += lib_sprintf(text + *k, "~%x", n->unknown_2c);   /* convert_for_address: the class it had */
  if ( n->unknown_0c && n->unknown_0c < 0x100000 )
    *k += lib_sprintf(text + *k, "c%x", n->unknown_0c);
  if ( n->unknown_14 && n->unknown_14 < 0x100000 )
    *k += lib_sprintf(text + *k, "e%x", n->unknown_14);
  if ( op == OP_CONST )
    *k += lib_sprintf(text + *k, " %x", n->left_1c);
  else if ( op == OP_VARIABLE || op == OP_SYMBOL )
    *k += lib_sprintf(text + *k, " %s", inv_ccm_symbol_text_name((int)n->left_1c));
  else if ( op != OP_REG )
  {
    if ( n->left_1c > 0x1000 )
      raw_tree((InvNode *)n->left_1c, text, k, depth + 1);
    if ( op != OP_CALL && n->right_20 > 0x1000 && !(op >= 16 && op <= 20) && op != OP_CONVERT && op != OP_PUSH )
      raw_tree((InvNode *)n->right_20, text, k, depth + 1);
    if ( (op == OP_CONDITIONAL || op == OP_CONDITIONAL_VALUE) && n->third_24 > 0x1000 )
      raw_tree((InvNode *)n->third_24, text, k, depth + 1);
  }
  *k += lib_sprintf(text + *k, ")");
}

int __cdecl pass1_wrapper(int *a1, int a2, int a3)
{
  int nb, na;
  InvTree *before, *after;
  int r;
  if ( (getenv("INV_CHAIN_STEPS") || getenv("INV_CHAIN")) && !a2 && a3 && chain_folds < 2 )
  {
    /* the first fold's output (the chain's truth); the second's round trip */
    int which = chain_folds++;
    if ( which == 1 && getenv("INV_CHAIN_STEPS") )
      chain_extract(a1, &chain_before);
    r = pass1_real(a1, a2, a3);
    if ( which == 0 && getenv("INV_CHAIN") )
      chain_extract(a1, &chain_truth);
    if ( which == 1 && getenv("INV_CHAIN_STEPS") )
    {
      chain_extract(a1, &chain_after);   /* (no change on the corpus: no inverse) */
      chain_step(2);
    }
    return r;
  }
  if ( getenv("INV_FOLD_PARSE") && !a2 && a3 && !fold_parse_done )
  {
    /* the inverse of fold_branches: the folded flow read into statements, their blocks
       (the statement model) against the real flow before, and folded (the fold model)
       against the real flow after */
    static InvFlow model, refolded;
    static InvStmts st;
    static char why[512];
    int root, k;
    flow_extract(a1, &fold_flow_before);
    r = pass1_real(a1, a2, a3);
    flow_extract(a1, &fold_flow_after);
    if ( getenv("INV_FOLD_TRACE") )
    {
      /* the fold model's phases on the real flow before */
      extern int fold_trace;
      static InvFlow traced;
      fold_trace = 1;
      inv_fold_branches_model(&fold_flow_before, &traced, a2, a3, 0);
      fold_trace = 0;
    }
    ++fold_parse_calls;
    fold_parse_done = 1;
    {
      extern int fcond_debug;
      fcond_debug = getenv("INV_FCOND_DEBUG") != 0;
    }
    root = inv_statement_list_folded(&fold_flow_after, &st, why, sizeof(why));
    if ( root < 0 )
    {
      if ( fold_parse_printed++ < 6 )
      {
        say("FOLDED NOT READ: ");
        say(why);
        say("\n");
        if ( getenv("INV_FOLD_DEBUG") )
        {
          flow_print("  front end\n", &flow_front);
          flow_print("  folded (groups detached)\n", inv_statement_list_folded_flow());
        }
      }
      return r;
    }
    ++fold_parse_read;
    if ( getenv("INV_RAW_SYMBOLS") )
    {
      /* the variables' symbol entries (classes 96..111): their words */
      extern int identifier_buckets_real[256] __asm__("DAT_004bc820");
      static char text[512];
      int b, e;
      extern int current_function_symbol_real __asm__("DAT_004bd6a8");
      if ( current_function_symbol_real )
        for ( e = *(int *)current_function_symbol_real; e; e = *(int *)e )
        {
          lib_sprintf(text, "TEMP %s class %d w8 %x w36 %x\n", (const char *)(e + 48), *(signed char *)(e + 20), *(int *)(e + 8), *(int *)(e + 36));
          say(text);
        }
      for ( b = 0; b < 251; ++b )
        for ( e = identifier_buckets_real[b]; e; e = *(int *)(e + 32) )
        {
          int c = *(signed char *)(e + 20);
          if ( c < 96 || c > 111 )
            continue;
          lib_sprintf(text, "SYM %s class %d w4 %x w8 %x w12 %x w16 %x w36 %x w40 %x w44 %x\n", (const char *)(e + 48), c,
                      *(int *)(e + 4), *(int *)(e + 8), *(int *)(e + 12), *(int *)(e + 16), *(int *)(e + 36), *(int *)(e + 40) > 0x100000 ? 1 : *(int *)(e + 40),
                      *(int *)(e + 44) > 0x100000 ? 1 : *(int *)(e + 44));
          say(text);
        }
    }
    if ( getenv("INV_ACTION_WORDS") )
    {
      static char text[300];
      char *block, *x;
      int b = 0, shown = 0, w;
      for ( block = (char *)a1; block && shown < 40; block = *(char **)block, ++b )
        for ( x = *(char **)(block + 0x10); x && shown < 40; x = *(char **)x )
        {
          int *r = (int *)x, n = lib_sprintf(text, "ACTION B%d kind %d:", b, (unsigned char)x[0x15]);
          if ( (unsigned char)x[0x15] != 4 || shown > 40 )
            continue;
          {
            /* an asm action: its +0x18 words and what they point to */
            int *q = *(int **)(x + 0x18), z;
            n += lib_sprintf(text + n, " asm +18 -> ");
            for ( z = 0; q && z < 8; ++z )
              n += lib_sprintf(text + n, " %x", q[z]);
            if ( q )
              n += lib_sprintf(text + n, " str '%.40s'", (char *)q);
          }
          for ( w = 0; w < 12; ++w )
            n += lib_sprintf(text + n, " %x", r[w] > 0x1000000 ? 0x7777 : r[w]);
          if ( r[3] > 0x1000000 )
          {
            int *q = (int *)r[3];
            n += lib_sprintf(text + n, " | rec:");
            for ( w = 0; w < 12; ++w )
              n += lib_sprintf(text + n, " %x", q[w] > 0x1000000 ? 0x7777 : q[w]);
          }
          lib_sprintf(text + n, "\n");
          say(text);
          ++shown;
        }
    }
    if ( getenv("INV_LABEL_WORDS") )
    {
      static char text[300];
      int q, w;
      for ( q = 0; q < fold_flow_before.nitems && q < 40; ++q )
        if ( fold_flow_before.item[q].kind == INV_IT_LABEL && fold_flow_before.item[q].ident )
        {
          int *r = (int *)fold_flow_before.item[q].ident, n = lib_sprintf(text, "LABEL %d cls %d:", q, fold_flow_before.item[q].value);
          for ( w = 0; w < 12; ++w )
            n += lib_sprintf(text + n, " %x", r[w] > 0x1000000 ? 0x7777 : r[w]);
          lib_sprintf(text + n, "\n");
          say(text);
        }
    }
    if ( getenv("INV_RAW_TREES") )
    {
      /* the trees' nodes with their raw type headers (kind byte, derivations) and flags */
      static char text[16384];
      int q;
      for ( q = 0; q < fold_flow_before.nitems; ++q )
        if ( fold_flow_before.item[q].kind == INV_IT_EXPR && fold_flow_before.item[q].ident )
        {
          int n = lib_sprintf(text, "RAW item %d: ", q);
          raw_tree((InvNode *)fold_flow_before.item[q].ident, text, &n, 0);
          text[n++] = '\n', text[n] = 0;
          say(text);
        }
      for ( q = 0; q < fold_flow_before.nblocks; ++q )
        if ( fold_flow_before.block[q].tree )
        {
          int n = lib_sprintf(text, "RAW exit B%d: ", q);
          raw_tree((InvNode *)fold_flow_before.block[q].tree, text, &n, 0);
          text[n++] = '\n', text[n] = 0;
          say(text);
        }
    }
    if ( getenv("INV_FOLD_TREES") )
    {
      /* the front end's trees of the function: each expression item's and exit tree */
      static char text[4096];
      int q;
      for ( q = 0; q < fold_flow_before.nitems; ++q )
        if ( fold_flow_before.item[q].kind == INV_IT_EXPR && fold_flow_before.item[q].ident )
        {
          static InvTree t;
          char head[32];
          lib_sprintf(head, "TREE item %d B%d: ", q, fold_flow_before.item[q].block);
          say(head);
          if ( exact_tree((InvNode *)fold_flow_before.item[q].ident, &t) )
            inv_inst_tree_text(&t, t.root, text, sizeof(text)), say(text);
          else
            say("(not captured)");
          say("\n");
        }
      for ( q = 0; q < fold_flow_before.nblocks; ++q )
        if ( fold_flow_before.block[q].tree )
        {
          static InvTree t;
          char head[32];
          lib_sprintf(head, "TREE exit B%d %d: ", q, fold_flow_before.block[q].exit);
          say(head);
          if ( exact_tree((InvNode *)fold_flow_before.block[q].tree, &t) )
            inv_inst_tree_text(&t, t.root, text, sizeof(text)), say(text);
          else
            say("(not captured)");
          say("\n");
        }
    }
    if ( getenv("INV_C_OUT") )
    {
      /* the function's C text (the parser's inverse), appended as a block "@@ name" */
      extern int current_function_symbol __asm__("DAT_004bd6a8");
      static char text[262144];
      int ok = inv_parse_operator_c_function(&st, root, inv_statement_list_folded_flow(), getenv("INV_C_ORIGINAL_DECLS") ? "/*DECLS*/\n" : 0, text, sizeof(text));
      extern int open(const char *path, int flags, ...);
      extern int close(int fd);
      int fd = open(getenv("INV_C_OUT"), 01 | 0100 | 02000, 0644);
      char head[300];
      ++fold_c_calls;
      if ( ok )
        ++fold_c_printed;
      if ( fd >= 0 )
      {
        int hn = lib_sprintf(head, "@@ %s%s\n", (const char *)(current_function_symbol + 48), ok ? "" : " (not printed)"), tn = 0;
        while ( text[tn] )
          ++tn;
        write(fd, head, hn);
        write(fd, text, tn);
        close(fd);
      }
    }
    if ( getenv("INV_FOLD_TEXT") )
    {
      static char text[65536];
      inv_statement_list_text(&st, root, text, sizeof(text));
      say(text);
    }
    inv_statement_list_emit(&st, root, inv_statement_list_folded_flow(), &model);
    if ( inv_statement_flow_equal(&flow_front, &model, why, sizeof(why)) )
      ++fold_parse_exact, ++fold_parse_exact_expressions;
    else if ( inv_statement_flow_equal_expressions(&flow_front, &model, why, sizeof(why)) )
      ++fold_parse_exact_expressions;
    else if ( fold_parse_printed++ < 6 )
    {
      say("FOLDED READ, NOT THE FRONT END'S: ");
      say(why);
      say("\n");
      if ( getenv("INV_FOLD_DEBUG") )
      {
        flow_print("  front end\n", &flow_front);
        flow_print("  modelled\n", &model);
        flow_print("  folded\n", &fold_flow_after);
      }
    }
    {
      /* a valid preimage: the statements' blocks through remove_tail_recursion and the
         fold model are the folded flow */
      int exit_block = -1, q;
      for ( q = 0; q < model.nitems; ++q )
        if ( model.item[q].kind == INV_IT_LABEL && model.item[q].value == 17 )
          exit_block = model.item[q].block;
      inv_fold_branches_tail_model(&model, exit_block);
      {
        extern int fold_trace;
        fold_trace = getenv("INV_REFOLD_TRACE") ? atoi(getenv("INV_REFOLD_TRACE")) : 0;
        inv_fold_branches_model(&model, &refolded, 0, 1, 0);
        fold_trace = 0;
      }
      if ( inv_statement_flow_equal(&fold_flow_after, &refolded, why, sizeof(why)) )
        ++fold_parse_valid;
      else if ( fold_parse_printed++ < 6 )
      {
        say("FOLDED READ, ITS FOLD DIFFERS: ");
        say(why);
        say("\n");
        if ( getenv("INV_FOLD_DEBUG") )
        {
          flow_print("  folded (real)\n", &fold_flow_after);
          flow_print("  refolded\n", &refolded);
        }
      }
    }
    (void)k;
    return r;
  }
  if ( getenv("INV_LATE_FOLD") && a2 )
  {
    /* the round trip of analyze_flow's fold_branches(1, x): the flow after back into the
       flow before */
    static InvFlow late_before, late_after, late_back, late_before_back;
    static char why[512];
    flow_extract(a1, &late_before);
    r = pass1_real(a1, a2, a3);
    flow_extract(a1, &late_after);
    ++late_calls;
    if ( !inv_statement_flow_equal(&late_before, &late_after, why, sizeof(why)) )
    {
      ++late_changed;
      /* each call undone modulo the earlier calls' changes (the chain undoes them all at
         once: they commute with the passes between): the flows before and after the
         same once both are given back */
      if ( inv_fold_branches_late_fold(&late_after, &late_back) && inv_fold_branches_late_fold(&late_before, &late_before_back)
           && inv_statement_flow_equal(&late_before_back, &late_back, why, sizeof(why)) )
        ++late_recovered;
      else
      {
        say("LATE FOLD NOT RECOVERED: "), say(why), say("\n");
        if ( getenv("INV_FOLD_DEBUG") )
          flow_print("  before given back\n", &late_before_back), flow_print("  after given back\n", &late_back);
      }
    }
    return r;
  }
  if ( getenv("INV_FOLD_MODEL") )
  {
    /* the fold model against the real fold_branches */
    static InvFlow model;
    static char why[512];
    static InvTree x, y, cands[16];
    int rules[32], k, ok;
    flow_extract(a1, &fold_flow_before);
    r = pass1_real(a1, a2, a3);
    flow_extract(a1, &fold_flow_after);
    inv_fold_branches_model(&fold_flow_before, &model, a2, a3, rules);
    ++fold_model_calls;
    for ( k = 0; k < 32; ++k )
      fold_model_rules[k] += rules[k];
    /* a negated condition: the real tree is make_logical_not of the model's; an
       effects expression: the real one there */
    for ( k = 0; k < model.nblocks && k < fold_flow_after.nblocks; ++k )
      if ( model.block[k].tree_negated && model.block[k].tree && fold_flow_after.block[k].tree )
      {
        int m, q, found = 0;
        if ( exact_tree((InvNode *)fold_flow_after.block[k].tree, &x) && exact_tree((InvNode *)model.block[k].tree, &y) )
        {
          m = inv_make_logical_not(&x, cands, 16);
          for ( q = 0; q < m && !found; ++q )
            found = inv_inst_tree_matches(&cands[q], cands[q].root, &y, y.root);
        }
        if ( found )
          model.block[k].tree = fold_flow_after.block[k].tree, ++fold_model_negations;
      }
    for ( k = 0; k < model.nitems && k < fold_flow_after.nitems; ++k )
      if ( model.item[k].kind == INV_IT_EXPR && model.item[k].ident < 0 && fold_flow_after.item[k].kind == INV_IT_EXPR )
        model.item[k].ident = fold_flow_after.item[k].ident;
    ok = inv_statement_flow_equal(&fold_flow_after, &model, why, sizeof(why));
    if ( ok )
      ++fold_model_equal;
    else if ( fold_model_printed++ < 4 )
    {
      char text[600];
      lib_sprintf(text, "FOLD MODEL DIFFERS (fold_branches %d %d, opt_tail %d): %s\n", a2, a3, opt_tail_changed, why);
      say(text);
      if ( getenv("INV_FOLD_DEBUG") )
      {
        flow_print("  before\n", &fold_flow_before);
        flow_print("  real\n", &fold_flow_after);
        flow_print("  model\n", &model);
      }
    }
    return r;
  }
  if ( getenv("INV_FOLD_FLOW") && pass_depth == 0 )
  {
    /* the flow before and after fold_branches: the items lost, the items kept in order */
    int k, q, lost = 0, moved = 0;
    char text[200];
    flow_extract(a1, &fold_flow_before);
    r = pass1_real(a1, a2, a3);
    flow_extract(a1, &fold_flow_after);
    for ( k = 0, q = 0; k < fold_flow_before.nitems; ++k )
    {
      const InvFlowItem *x = &fold_flow_before.item[k];
      int j;
      for ( j = q; j < fold_flow_after.nitems && !(fold_flow_after.item[j].kind == x->kind && fold_flow_after.item[j].value == x->value && fold_flow_after.item[j].ident == x->ident); ++j )
        ;
      if ( j == fold_flow_after.nitems )
        ++lost;
      else
      {
        moved += j != q;
        q = j + 1;
      }
    }
    lib_sprintf(text, "FOLD FLOW (fold_branches %d %d): %d blocks %d items before, %d blocks %d items after; %d items lost, %d skips\n", a2, a3,
                fold_flow_before.nblocks, fold_flow_before.nitems, fold_flow_after.nblocks, fold_flow_after.nitems, lost, moved);
    say(text);
    if ( getenv("INV_FOLD_FLOW_PRINT") )
    {
      flow_print("  before\n", &fold_flow_before);
      flow_print("  after\n", &fold_flow_after);
    }
    return r;
  }
  chain_flow_print(1, (void *)a1);
  if ( !getenv("INV_PASS_DIFF") )
    return pass1_real(a1, a2, a3);
  before = pass_trees[pass_depth][0], after = pass_trees[pass_depth][1];
  nb = snapshot_all((void *)a1, before, PASS_TREES, pass_sizes);
  ++pass_depth;
  r = pass1_real(a1, a2, a3);
  --pass_depth;
  na = snapshot_all((void *)a1, after, PASS_TREES, pass_sizes);
  pass_check(1, before, nb, after, na);
  return r;
}
static void *split_actions_before[PASS_TREES];
extern int __cdecl pass2_real(int *a1) __asm__("FUN_00459663_real");
int __cdecl pass2_wrapper(int *a1) __asm__("FUN_00459663");
int __cdecl pass2_wrapper(int *a1)
{
  int nb, na;
  InvTree *before, *after;
  int r;
  if ( getenv("INV_CHAIN_STEPS") )
  {
    chain_extract(a1, &chain_before);
    r = pass2_real(a1);
    chain_extract(a1, &chain_after);
    inv_split_calls_chain(&chain_after);
    chain_step(3);
    return r;
  }
  chain_flow_print(2, (void *)a1);
  if ( !getenv("INV_PASS_DIFF") )
    return pass2_real(a1);
  before = pass_trees[pass_depth][0], after = pass_trees[pass_depth][1];
  nb = snapshot_all((void *)a1, before, PASS_TREES, pass_sizes);
  snapshot_actions((void *)a1, split_actions_before, PASS_TREES);
  ++pass_depth;
  r = pass2_real(a1);
  --pass_depth;
  na = snapshot_all((void *)a1, after, PASS_TREES, pass_sizes);
  pass_check(2, before, nb, after, na);
  {
    /* the round trip of the argument splits: inv_split_calls on the trees after the pass
       gives the trees before it (all blocks in order) */
    extern int inv_split_debug;
    int m, k, same;
    static void *actions_after[PASS_TREES];
    static int ids[PASS_TREES];
    int right, unmoved;
    inv_split_debug = getenv("INV_SPLIT_DEBUG") != 0;
    /* the statement numbers (inv_split_calls_ids): each tree's index after the pass moved with it; right when every
       tree's number names the action it was before the pass (split_calls keeps the call's action, inserts the pushes'
       before it); the mutation leaves the numbers unmoved */
    snapshot_actions((void *)a1, actions_after, PASS_TREES);
    for ( k = 0; k < na; ++k )
      ids[k] = k;
    m = inv_split_calls_ids(after, ids, na);
    same = m == nb;
    right = unmoved = m == nb;
    for ( k = 0; right && k < m; ++k )
      right = actions_after[ids[k]] == split_actions_before[k];
    for ( k = 0; unmoved && k < m; ++k )
      unmoved = actions_after[k] == split_actions_before[k];
    split_ids_right += right, split_ids_mutation += unmoved;
    for ( k = 0; same && k < m; ++k )
      same = (before[k].root < 0 && after[k].root < 0)
             || (before[k].root >= 0 && after[k].root >= 0
                 && inv_inst_tree_equal(&before[k], before[k].root, &after[k], after[k].root));
    ++split_checks;
    if ( same )
      ++split_recovered;
    else if ( split_printed++ < 4 )
    {
      char text[2200];
      lib_sprintf(text, "SPLIT NOT RECOVERED: %d trees before, %d after the inverse\n", nb, m);
      say(text);
      for ( k = 0; k < nb && k < m; ++k )
        if ( !(before[k].root >= 0 && after[k].root >= 0
               && inv_inst_tree_equal(&before[k], before[k].root, &after[k], after[k].root)) )
        {
          inv_inst_tree_text(&before[k], before[k].root, text, 1000);
          say("   before ");
          say(text);
          inv_inst_tree_text(&after[k], after[k].root, text, 1000);
          say("\n   undone ");
          say(text);
          say("\n");
          break;
        }
    }
  }
  return r;
}
extern int __cdecl pass3_real(int *a1) __asm__("FUN_004635f9_real");
int __cdecl pass3_wrapper(int *a1) __asm__("FUN_004635f9");
int __cdecl pass3_wrapper(int *a1)
{
  int nb, na;
  InvTree *before, *after;
  int r;
  chain_flow_print(3, (void *)a1);
  if ( !getenv("INV_PASS_DIFF") )
    return pass3_real(a1);
  before = pass_trees[pass_depth][0], after = pass_trees[pass_depth][1];
  nb = snapshot_all((void *)a1, before, PASS_TREES, pass_sizes);
  ++pass_depth;
  r = pass3_real(a1);
  --pass_depth;
  na = snapshot_all((void *)a1, after, PASS_TREES, pass_sizes);
  pass_check(3, before, nb, after, na);
  return r;
}
extern int __cdecl pass4_real(void *a1) __asm__("FUN_004502b0_real");
int __cdecl pass4_wrapper(void *a1) __asm__("FUN_004502b0");
int __cdecl pass4_wrapper(void *a1)
{
  int nb, na;
  InvTree *before, *after;
  int r;
  if ( getenv("INV_CHAIN_STEPS") )
  {
    int debug = getenv("INV_CHAIN_DEBUG") != 0;
    chain_extract(a1, &chain_before);
    r = pass4_real(a1);
    if ( debug )
      say("chain: analyze_flow ran\n");
    chain_extract(a1, &chain_after);
    if ( debug )
      say("chain: extracted\n");
    inv_rebuild_items(&chain_after.flow);
    inv_scrub_expressions_chain(&chain_after);
    if ( debug )
      say("chain: scrub undone\n");
    inv_fold_complex_chain(&chain_after);
    if ( debug )
      say("chain: fold_complex undone\n");
    inv_fold_branches_late_split(&chain_after.flow);
    inv_fold_expressions_entry_conditions_chain(&chain_after);
    if ( debug )
      say("chain: entries undone\n");
    chain_step(1);
    return r;
  }
  chain_flow_print(4, (void *)a1);
  if ( !getenv("INV_PASS_DIFF") )
    return pass4_real(a1);
  before = pass_trees[pass_depth][0], after = pass_trees[pass_depth][1];
  nb = snapshot_all((void *)a1, before, PASS_TREES, pass_sizes);
  ++pass_depth;
  if ( getenv("INV_PASS_BLOCKS") )
    dump_chain("CHAIN before lifetimes\n", a1);
  r = pass4_real(a1);
  if ( getenv("INV_PASS_BLOCKS") )
    dump_chain("CHAIN after lifetimes\n", a1);
  --pass_depth;
  na = snapshot_all((void *)a1, after, PASS_TREES, pass_sizes);
  pass_check(4, before, nb, after, na);
  return r;
}
extern int __cdecl pass5_real(void *a1) __asm__("FUN_00449a51_real");
int __cdecl pass5_wrapper(void *a1) __asm__("FUN_00449a51");
int __cdecl pass5_wrapper(void *a1)
{
  int nb, na;
  InvTree *before, *after;
  int r;
  chain_flow_print(5, (void *)a1);
  if ( !getenv("INV_PASS_DIFF") )
    return pass5_real(a1);
  before = pass_trees[pass_depth][0], after = pass_trees[pass_depth][1];
  nb = snapshot_all((void *)a1, before, PASS_TREES, pass_sizes);
  ++pass_depth;
  r = pass5_real(a1);
  --pass_depth;
  na = snapshot_all((void *)a1, after, PASS_TREES, pass_sizes);
  pass_check(5, before, nb, after, na);
  return r;
}
extern int __cdecl pass6_real(void *a1) __asm__("FUN_0046157c_real");
int __cdecl pass6_wrapper(void *a1) __asm__("FUN_0046157c");
int __cdecl pass6_wrapper(void *a1)
{
  int nb, na;
  InvTree *before, *after;
  int r;
  chain_flow_print(6, (void *)a1);
  if ( !getenv("INV_PASS_DIFF") )
    return pass6_real(a1);
  before = pass_trees[pass_depth][0], after = pass_trees[pass_depth][1];
  nb = snapshot_all((void *)a1, before, PASS_TREES, pass_sizes);
  ++pass_depth;
  r = pass6_real(a1);
  --pass_depth;
  na = snapshot_all((void *)a1, after, PASS_TREES, pass_sizes);
  pass_check(6, before, nb, after, na);
  return r;
}
extern int __cdecl pass7_real(int *a1) __asm__("FUN_00468dff_real");
int __cdecl pass7_wrapper(int *a1) __asm__("FUN_00468dff");
int __cdecl pass7_wrapper(int *a1)
{
  int nb, na;
  InvTree *before, *after;
  int r;
  chain_flow_print(7, (void *)a1);
  if ( !getenv("INV_PASS_DIFF") )
    return pass7_real(a1);
  before = pass_trees[pass_depth][0], after = pass_trees[pass_depth][1];
  nb = snapshot_all((void *)a1, before, PASS_TREES, pass_sizes);
  ++pass_depth;
  r = pass7_real(a1);
  --pass_depth;
  na = snapshot_all((void *)a1, after, PASS_TREES, pass_sizes);
  pass_check(7, before, nb, after, na);
  {
    /* the round trip of scrub_expressions: the trees after back into the trees before */
    static InvTree back[PASS_TREES];
    int nback, k;
    ++scrub_calls;
    if ( nb == na )
      return r;      /* (a mark of an earlier call stays: the chain undoes them once) */
    ++scrub_changed;
    nback = inv_scrub_expressions_trees(after, na, back, PASS_TREES);
    for ( k = 0; k < nb && k < nback && inv_inst_tree_equal(&back[k], back[k].root, &before[k], before[k].root); ++k )
      ;
    if ( nback == nb && k == nb )
      ++scrub_recovered;
    else if ( scrub_printed++ < 4 )
    {
      char text[1200];
      lib_sprintf(text, "SCRUB NOT RECOVERED: %d trees before, %d after, %d given back, first difference at %d\n", nb, na, nback, k);
      say(text);
      if ( k < nb && k < nback )
      {
        inv_inst_tree_text(&before[k], before[k].root, text, 1000), say("   before "), say(text), say("\n");
        inv_inst_tree_text(&back[k], back[k].root, text, 1000), say("   back   "), say(text), say("\n");
      }
    }
  }
  return r;
}
extern int __cdecl pass8_real(int a1, int a2, int a3) __asm__("FUN_004431d0_real");
int __cdecl pass8_wrapper(int a1, int a2, int a3) __asm__("FUN_004431d0");
int __cdecl pass8_wrapper(int a1, int a2, int a3)
{
  int nb, na;
  InvTree *before, *after;
  int r;
  chain_flow_print(8, (void *)a1);
  if ( !getenv("INV_PASS_DIFF") )
    return pass8_real(a1, a2, a3);
  before = pass_trees[pass_depth][0], after = pass_trees[pass_depth][1];
  nb = snapshot_all((void *)a1, before, PASS_TREES, pass_sizes);
  ++pass_depth;
  r = pass8_real(a1, a2, a3);
  --pass_depth;
  na = snapshot_all((void *)a1, after, PASS_TREES, pass_sizes);
  pass_check(8, before, nb, after, na);
  return r;
}
extern int * __cdecl pass9_real(int *a1) __asm__("FUN_004614d0_real");
int * __cdecl pass9_wrapper(int *a1) __asm__("FUN_004614d0");
int * __cdecl pass9_wrapper(int *a1)
{
  int nb, na;
  InvTree *before, *after;
  int * r;
  chain_flow_print(9, (void *)a1);
  if ( !getenv("INV_PASS_DIFF") )
    return pass9_real(a1);
  before = pass_trees[pass_depth][0], after = pass_trees[pass_depth][1];
  nb = snapshot_all((void *)a1, before, PASS_TREES, pass_sizes);
  ++pass_depth;
  r = pass9_real(a1);
  --pass_depth;
  na = snapshot_all((void *)a1, after, PASS_TREES, pass_sizes);
  pass_check(9, before, nb, after, na);
  return r;
}
extern int __cdecl pass11_real(int *a1) __asm__("FUN_00469bed_real");
int __cdecl pass11_wrapper(int *a1) __asm__("FUN_00469bed");
int __cdecl pass11_wrapper(int *a1)
{
  int nb, na;
  InvTree *before, *after;
  int r;
  chain_flow_print(11, (void *)a1);
  if ( !getenv("INV_PASS_DIFF") )
    return pass11_real(a1);
  before = pass_trees[pass_depth][0], after = pass_trees[pass_depth][1];
  nb = snapshot_all((void *)a1, before, PASS_TREES, pass_sizes);
  ++pass_depth;
  r = pass11_real(a1);
  --pass_depth;
  na = snapshot_all((void *)a1, after, PASS_TREES, pass_sizes);
  pass_check(11, before, nb, after, na);
  return r;
}
/* repl_auto's round trip: the trees after opt_freq (kinds 1 and 3, the exits), each
   undone by inv_repl_auto with the homes the home notes (kind 10) and temporary loads
   (kind 2) before it give, against the trees before opt_freq */
static int repl_printed;
static InvHomes repl_homes;
static InvTree repl_after, repl_undone, repl_value;
/* inv_inst_tree_equal with the anonymous temporaries of the inverse (INV_TEMPORARY | id)
   standing for the entries they meet first (one entry per id, one id per entry) */
static int repl_map_id[4096], repl_map_entry[4096], repl_maps;
static int repl_equal(const InvTree *a, int i, const InvTree *b, int j)
{
  const InvTreeNode *x, *y;
  if ( i < 0 || j < 0 )
    return i < 0 && j < 0;
  x = &a->node[i], y = &b->node[j];
  if ( x->opcode != y->opcode || (x->kind != y->kind && !inv_inst_kind_in(y->kind, x->kind)) || !inv_flags_match(y->flags, x->flags) || x->value2 != y->value2 )
  {
    if ( getenv("INV_REPL_DEBUG") )
    {
      char text[300];
      const InvType *tx = inv_inst_kind_type(x->kind), *ty = inv_inst_kind_type(y->kind);
      lib_sprintf(text, "  differs: before op %d kind %x {%x %d %d %p} flags %x value2 %x, undone op %d kind %x {%x %d %d %p} flags %x value2 %x\n",
                  x->opcode, x->kind, tx->kind_qualifiers, tx->derivation_count, tx->derivation_index, (void *)tx->derivation_table, x->flags, x->value2,
                  y->opcode, y->kind, ty->kind_qualifiers, ty->derivation_count, ty->derivation_index, (void *)ty->derivation_table, y->flags, y->value2);
      say(text);
      if ( y->kind >= 0 && (y->kind & INV_KIND_SET) )
      {
        const int *members;
        int c = inv_inst_kind_set_members(y->kind, &members), q;
        for ( q = 0; q < c; ++q )
        {
          const InvType *tm = inv_inst_kind_type(members[q]);
          lib_sprintf(text, "    member %x {%x %d %d %p} matches %d\n", members[q], tm->kind_qualifiers, tm->derivation_count, tm->derivation_index,
                      (void *)tm->derivation_table, inv_inst_kind_in(members[q], x->kind));
          say(text);
        }
      }
    }
    return 0;
  }
  if ( x->opcode == OP_VARIABLE && (y->value & 0xff000000) == INV_TEMPORARY )
  {
    int k;
    for ( k = 0; k < repl_maps; ++k )
      if ( repl_map_id[k] == y->value || repl_map_entry[k] == x->value )
        break;
    if ( k == repl_maps && repl_maps < 4096 )
      repl_map_id[k] = y->value, repl_map_entry[k] = x->value, ++repl_maps;
    if ( k >= 4096 || repl_map_id[k] != y->value || repl_map_entry[k] != x->value )
      return 0;
  }
  else if ( x->value != y->value )
    return 0;
  if ( y->flags & INV_FLAG_EITHER_ORDER )
  {
    int maps = repl_maps;
    if ( repl_equal(a, x->left, b, y->left) && repl_equal(a, x->right, b, y->right) )
      return 1;
    repl_maps = maps;
    return repl_equal(a, x->left, b, y->right) && repl_equal(a, x->right, b, y->left);
  }
  return repl_equal(a, x->left, b, y->left) && repl_equal(a, x->right, b, y->right);
}
/* whether variable `entry` has the location a home note gives: a fixed register (97) or
   frame offset (96) in +0x04, or a variant's (102) location record (byte +0x14 81, the
   class in bits 28-30 of +0x04: 1 register, 2 frame offset; get_local_data) */
static int repl_statement;   /* the statement index of the actions being read (repl_actions' event_index) */
static int note_location(int entry, int note_class, int note_value)
{
  unsigned char storage = *(unsigned char *)(entry + 0x14);
  int value = note_class == 2 ? -note_value : note_value, wanted = note_class == 1 ? 1 : 2;
  int *record;
  if ( note_class != 1 && note_class != 2 && note_class != 3 )
    return 0;
  if ( storage == 97 )
    return note_class == 1 && *(int *)(entry + 4) == value;
  if ( storage == 96 )
    return note_class != 1 && *(int *)(entry + 4) == value;
  {
    /* the variant's location at the note: the last record not after the statement after
       it (get_local_data's walk) */
    int located = 0;
    for ( record = *(int **)entry; record && *((unsigned char *)record + 20) == 81 && record[11] <= repl_statement + 1; record = (int *)*record )
    {
      int location = record[1] & 0xFFFFFFF | ((record[1] & 0x8000000) ? 0xF0000000 : 0);
      located = ((record[1] >> 28) & 7) == wanted && location == value;
    }
    return located;
  }
}
/* the entry a home note names: the local variable of that name (storage class 96, 97
   or 102 at +0x14) whose own location is the note's (the stand-in for the .S scope
   records), else the newest (the hash chain's first) */
static int repl_note_entry(char *a, int count)
{
  int entries[16], m = inv_ccm_symbol_text_entries(*(const char **)(a + 0x20), entries, 16), e, found = 0, locals = 0, located = 0;
  int note_class = (unsigned char)a[0x18], note_value = *(int *)(a + 0x1c);
  for ( e = 0; e < m; ++e )
  {
    unsigned char storage = *(unsigned char *)(entries[e] + 0x14);
    if ( storage == 96 || storage == 97 || storage == 102 )
    {
      if ( !locals++ )
        found = entries[e];
      /* a dead or unused note: the one with a home now */
      if ( (note_class == 4 || note_class == 5 ? inv_repl_auto_homes_has(&repl_homes, entries[e]) : note_location(entries[e], note_class, note_value))
           && !located++ )
        found = entries[e];
    }
  }
  if ( count && locals > 1 )
    ++repl_ambiguous;
  if ( count && !found )
    ++repl_unnamed;
  return found;
}

/* a block's successors (find_block_predecessors' cases): exit 1 the next block; 2, 4, 6,
   7 +0x28; 3 +0x28 and the next; 5 +0x28 and the table's (+0x34) case blocks */
static int repl_successors(char *block, char **out, int max)
{
  int n = 0;
  switch ( (unsigned char)block[0x24] )
  {
    case 1:
      out[n++] = *(char **)block;
      break;
    case 2:
    case 4:
    case 6:
    case 7:
      out[n++] = *(char **)(block + 0x28);
      break;
    case 3:
      out[n++] = *(char **)(block + 0x28);
      out[n++] = *(char **)block;
      break;
    case 5:
    {
      int *m, k;
      out[n++] = *(char **)(block + 0x28);
      for ( m = *(int **)(*(char **)(block + 0x34) + 4); m && n < max; m = (int *)*m )
        for ( k = 0; k < m[1] && n < max; ++k )
          out[n++] = (char *)m[2 * k + 3];
      break;
    }
    default:
      break;
  }
  return n;
}

#define REPL_BLOCKS 1024
#define REPL_LOADS 1024
static char *repl_blocks[REPL_BLOCKS];
static int repl_nblocks, repl_loads, repl_load_reg[REPL_LOADS];
static InvTree repl_load_value[REPL_LOADS];
static short repl_in[REPL_BLOCKS][16], repl_out[REPL_BLOCKS][16], repl_gen[REPL_BLOCKS][16];   /* load + 1, 0 none, -1 two loads meet */
static int repl_index(char *block)
{
  int lo = 0, hi = repl_nblocks - 1;     /* repl_order: the blocks sorted by address */
  extern int repl_order[];
  while ( lo <= hi )
  {
    int mid = (lo + hi) / 2;
    if ( repl_blocks[repl_order[mid]] == block )
      return repl_order[mid];
    if ( repl_blocks[repl_order[mid]] < block )
      lo = mid + 1;
    else
      hi = mid - 1;
  }
  return -1;
}
int repl_order[REPL_BLOCKS];

/* a temporary load action's register and loaded value (after opt_freq), or -1 */
static int repl_load(char *a, InvTree *value)
{
  InvNode *tree = *(InvNode **)(a + 0x18);
  if ( !tree || !exact_tree(tree, &repl_after) || repl_after.node[repl_after.root].opcode != OP_ASSIGN
       || repl_after.node[repl_after.node[repl_after.root].left].opcode != OP_REG )
    return -1;
  inv_make_binary_folded_subtree(&repl_after, repl_after.node[repl_after.root].right, value);
  return repl_after.node[repl_after.node[repl_after.root].left].value;
}

static void repl_round_trip(void *first_block, InvTree *before, int nb)
{
  char *block, *a, *succ[256];
  int b, k = 0, r, changed, i, j;
  repl_maps = 0;
  /* the blocks, sorted by address for the successors' indexes */
  for ( repl_nblocks = 0, block = first_block; block && repl_nblocks < REPL_BLOCKS; block = *(char **)block )
    repl_blocks[repl_nblocks] = block, repl_order[repl_nblocks] = repl_nblocks, ++repl_nblocks;
  for ( i = 1; i < repl_nblocks; ++i )
    for ( j = i; j > 0 && repl_blocks[repl_order[j - 1]] > repl_blocks[repl_order[j]]; --j )
      r = repl_order[j], repl_order[j] = repl_order[j - 1], repl_order[j - 1] = r;
  /* pass A, in order: each temporary load's value undone with the homes before it */
  inv_repl_auto_homes_clear(&repl_homes);
  repl_loads = 0;
  repl_statement = 0;
  for ( b = 0; b < repl_nblocks; ++b )
  {
    for ( r = 0; r < 16; ++r )
      repl_gen[b][r] = 0;
    for ( a = *(char **)(repl_blocks[b] + 0x10); a; a = *(char **)a )
    {
      int kind = (unsigned char)a[0x15], e;
      if ( (kind == 1 || kind == 4 || kind == 0x17 || kind == 0x1c || kind == 0x1d || kind == 0x1e) && *(char **)(a + 0x0c) )
        repl_statement = *(int *)(*(char **)(a + 0x0c) + 24);
      if ( kind == 10 && (e = repl_note_entry(a, 0)) )
        inv_repl_auto_homes_note(&repl_homes, (unsigned char)a[0x18], *(int *)(a + 0x1c), e);
      else if ( kind == 19 && (e = *(int *)(a + 0x18)) && *(unsigned char *)(e + 0x14) == 96 )
        inv_repl_auto_homes_note(&repl_homes, 3, *(int *)(e + 4), e);   /* a parameter in the frame (repl_param keeps its record) */
      else if ( kind == 2 && repl_loads < REPL_LOADS && (r = repl_load(a, &repl_value)) >= 0 && r < 16 )
      {
        inv_repl_auto_homes_temporary(&repl_homes, r, &repl_value);
        repl_load_value[repl_loads] = repl_homes.temp_value[r];
        repl_load_reg[repl_loads] = r;
        repl_gen[b][r] = ++repl_loads;
      }
    }
  }
  /* the loads reaching each block: a register holds one object's value along every path
     to its uses (the flow graph, find_block_predecessors' successors) */
  for ( b = 0; b < repl_nblocks; ++b )
    for ( r = 0; r < 16; ++r )
      repl_in[b][r] = 0, repl_out[b][r] = repl_gen[b][r];
  do
  {
    changed = 0;
    for ( b = 0; b < repl_nblocks; ++b )
    {
      int n = repl_successors(repl_blocks[b], succ, 256), q;
      for ( q = 0; q < n; ++q )
      {
        int t = succ[q] ? repl_index(succ[q]) : -1;
        if ( t < 0 )
          continue;
        for ( r = 0; r < 16; ++r )
        {
          short v = repl_out[b][r], in = repl_in[t][r], merged = !in ? v : !v || v == in ? in : -1;
          if ( merged != in )
          {
            repl_in[t][r] = merged, changed = 1;
            if ( !repl_gen[t][r] )
              repl_out[t][r] = merged;
          }
        }
      }
    }
  }
  while ( changed );
  /* pass B, in order: each tree undone with the homes before it and the loads reaching it */
  inv_repl_auto_homes_clear(&repl_homes);
  repl_statement = 0;
  for ( b = 0; b < repl_nblocks; ++b )
  {
    block = repl_blocks[b];
    for ( r = 0; r < 16; ++r )
    {
      int in = repl_in[b][r];
      repl_homes.temp[r] = in > 0;
      if ( in > 0 )
        repl_homes.temp_value[r] = repl_load_value[in - 1], repl_homes.temp_stamp[r] = ++repl_homes.stamp;
    }
    for ( a = *(char **)(block + 0x10); ; a = *(char **)a )
    {
      int kind, is_exit = !a, e;
      InvNode *tree;
      if ( is_exit )
      {
        unsigned char exit_kind = (unsigned char)block[0x24];
        tree = exit_kind >= 3 && exit_kind <= 5 ? *(InvNode **)(block + 0x30) : 0;
        kind = 1;
      }
      else
      {
        kind = (unsigned char)a[0x15];
        tree = *(InvNode **)(a + 0x18);
        if ( (kind == 1 || kind == 4 || kind == 0x17 || kind == 0x1c || kind == 0x1d || kind == 0x1e) && *(char **)(a + 0x0c) )
          repl_statement = *(int *)(*(char **)(a + 0x0c) + 24);
      }
      if ( getenv("INV_REPL_TRACE") )
      {
        char text[1100];
        int q, uses = 0;
        if ( !is_exit && kind == 10 )
        {
          lib_sprintf(text, "  [%d] note class %d value %d %s\n", b, (unsigned char)a[0x18], *(int *)(a + 0x1c), *(const char **)(a + 0x20));
          say(text);
        }
        else if ( tree && (kind == 1 || kind == 2 || kind == 3) && exact_tree(tree, &repl_after) )
        {
          for ( q = 0; q < repl_after.count; ++q )
            uses += repl_after.node[q].opcode == OP_REG && repl_after.node[q].value == atoi(getenv("INV_REPL_TRACE"));
          if ( uses )
          {
            lib_sprintf(text, "  [%d] kind %d%s: ", b, kind, is_exit ? " (exit)" : "");
            say(text);
            inv_inst_tree_text(&repl_after, repl_after.root, text, 1000);
            say(text);
            say("\n");
          }
        }
      }
      if ( !is_exit && kind == 10 )
      {
        if ( (e = repl_note_entry(a, 1)) )
          inv_repl_auto_homes_note(&repl_homes, (unsigned char)a[0x18], *(int *)(a + 0x1c), e);
      }
      else if ( !is_exit && kind == 19 && (e = *(int *)(a + 0x18)) && *(unsigned char *)(e + 0x14) == 96 )
        inv_repl_auto_homes_note(&repl_homes, 3, *(int *)(e + 4), e);   /* a parameter in the frame (repl_param keeps its record) */
      else if ( !is_exit && kind == 2 )
      {
        if ( (r = repl_load(a, &repl_value)) >= 0 && r < 16 )
          inv_repl_auto_homes_temporary(&repl_homes, r, &repl_value);
      }
      else if ( !is_exit && kind == 3 )
        ++repl_parameter_loads;   /* a register parameter's load (the allocation's): its home note covers it */
      else if ( kind == 1 && tree )
      {
        int ok;
        ++repl_trees;
        ok = exact_tree(tree, &repl_after) && inv_repl_auto(&repl_after, &repl_homes, &repl_undone);
        ok = ok && k < nb && before[k].root >= 0 && repl_equal(&before[k], before[k].root, &repl_undone, repl_undone.root);
        if ( ok )
          ++repl_recovered;
        else if ( repl_printed++ < (getenv("INV_REPL_DEBUG") ? 40 : 8) )
        {
          char text[1100];
          say("REPL NOT RECOVERED: before ");
          if ( k < nb && before[k].root >= 0 )
            inv_inst_tree_text(&before[k], before[k].root, text, 1000), say(text);
          say("\n   after  ");
          if ( exact_tree(tree, &repl_after) )
            inv_inst_tree_text(&repl_after, repl_after.root, text, 1000), say(text);
          say("\n   undone ");
          if ( repl_undone.root >= 0 )
            inv_inst_tree_text(&repl_undone, repl_undone.root, text, 1000), say(text);
          say("\n");
        }
        ++k;
      }
      if ( is_exit )
        break;
    }
  }
  if ( k != nb )
    ++repl_count_differs;
}
extern void __cdecl pass10_real(void *a1) __asm__("FUN_00401cb0_real");
void __cdecl pass10_wrapper(void *a1) __asm__("FUN_00401cb0");
static void raw_flow_dump(void *first_block, const char *tag)
{
  static char text[16384];
  char *block, *a;
  int b = 0;
  for ( block = first_block; block; block = *(char **)block, ++b )
  {
    for ( a = *(char **)(block + 0x10); a; a = *(char **)a )
    {
      int kind = (unsigned char)a[0x15], n;
      if ( kind < 1 || kind > 3 || !*(InvNode **)(a + 0x18) )
        continue;
      n = lib_sprintf(text, "%s B%d k%d: ", tag, b, kind);
      raw_tree(*(InvNode **)(a + 0x18), text, &n, 0);
      text[n++] = '\n', text[n] = 0;
      say(text);
    }
    if ( (unsigned char)block[0x24] >= 3 && (unsigned char)block[0x24] <= 5 && *(InvNode **)(block + 0x30) )
    {
      int n = lib_sprintf(text, "%s B%d exit %d: ", tag, b, (unsigned char)block[0x24]);
      raw_tree(*(InvNode **)(block + 0x30), text, &n, 0);
      text[n++] = '\n', text[n] = 0;
      say(text);
    }
  }
}

void __cdecl pass10_wrapper(void *a1)
{
  int nb, na;
  InvTree *before, *after;
  if ( getenv("INV_CHAIN_STEPS") )
  {
    int trees, undone;
    chain_extract(a1, &chain_before);
    pass10_real(a1);
    chain_extract(a1, &chain_after);
    inv_opt_freq(&chain_after, &trees, &undone);
    chain_step(0);
    return;
  }
  if ( getenv("INV_CHAIN") && !getenv("INV_BACK") )
  {
    pass10_real(a1);
    chain_run(a1);
    return;
  }
  if ( getenv("INV_BACK") )
  {
    /* the chain at opt_freq's output; its trees replaced after genblk by inv_codexp's */
    pass10_real(a1);
    chain_extract(a1, &chain_after);
    back_count = 0, back_capture = 1;
    return;
  }
  if ( getenv("INV_RAW_ALLOC") )
    raw_flow_dump(a1, "ALLOC");
  chain_flow_print(10, (void *)a1);
  if ( !getenv("INV_PASS_DIFF") )
  {
    pass10_real(a1);
    return;
  }
  before = pass_trees[pass_depth][0], after = pass_trees[pass_depth][1];
  nb = snapshot_all(a1, before, PASS_TREES, pass_sizes);
  ++pass_depth;
  if ( getenv("INV_PASS_BLOCKS") )
    dump_chain("CHAIN before opt_freq\n", a1);
  pass10_real(a1);
  if ( getenv("INV_PASS_BLOCKS") )
    dump_chain("CHAIN after opt_freq\n", a1);
  --pass_depth;
  na = snapshot_all(a1, after, PASS_TREES, pass_sizes);
  pass_check(10, before, nb, after, na);
  repl_round_trip(a1, before, nb);
}

/* deadcode_removal (00433cb0): what it does to the actions (kind 1 to 29, a tree
   replaced by effects_of) and to the flags of the variables stored by ASSIGN(INDIRECT(VAR)) */
#define DEAD_ACTIONS 8192
static struct dead_action
{
  char *action;
  int kind;
  void *tree, *entry;
  unsigned int flags;
} dead_before[DEAD_ACTIONS];
static int dead_actions(void *first_block, struct dead_action *out)
{
  char *block, *a;
  int n = 0, b = 0;
  for ( block = first_block; block && b < 1024; block = *(char **)block, ++b )
    for ( a = *(char **)(block + 0x10); a && n < DEAD_ACTIONS; a = *(char **)a )
    {
      char *tree = *(char **)(a + 0x18), *left, *variable;
      out[n].action = a;
      out[n].kind = (unsigned char)a[0x15];
      out[n].tree = tree;
      out[n].entry = 0;
      if ( out[n].kind == 1 && tree && tree[0x0a] == 51 && (left = *(char **)(tree + 0x1c)) && left[0x0a] == 19
           && (variable = *(char **)(left + 0x1c)) && variable[0x0a] == 9 && *(char **)(variable + 0x1c) )
      {
        out[n].entry = *(char **)(variable + 0x1c);
        out[n].flags = *(unsigned int *)((char *)out[n].entry + 8);
      }
      ++n;
    }
  if ( n < DEAD_ACTIONS )
    out[n].action = 0;
  return n;
}
extern int __cdecl pass12_real(int *a1, int *a2) __asm__("FUN_00433cb0_real");
int __cdecl pass12_wrapper(int *a1, int *a2) __asm__("FUN_00433cb0");
int __cdecl pass12_wrapper(int *a1, int *a2)
{
  int nb, na, n, k;
  InvTree *before, *after;
  int r;
  chain_flow_print(12, (void *)a1);
  if ( !getenv("INV_PASS_DIFF") )
    return pass12_real(a1, a2);
  n = dead_actions(a1, dead_before);
  before = pass_trees[pass_depth][0], after = pass_trees[pass_depth][1];
  nb = snapshot_all((void *)a1, before, PASS_TREES, pass_sizes);
  ++pass_depth;
  r = pass12_real(a1, a2);
  --pass_depth;
  na = snapshot_all((void *)a1, after, PASS_TREES, pass_sizes);
  pass_check(12, before, nb, after, na);
  ++dead_calls;
  for ( k = 0; k < n; ++k )
  {
    struct dead_action *d = &dead_before[k];
    int kind = (unsigned char)d->action[0x15];
    if ( d->kind == 1 && kind == 29 )
      ++dead_removed;
    else if ( d->kind == 1 && *(void **)(d->action + 0x18) != d->tree )
      ++dead_replaced;
    if ( d->entry && (d->flags & 0x20002) && !(*(unsigned int *)((char *)d->entry + 8) & 0x20002 & d->flags) )
    {
      ++dead_flags_cleared;
      if ( getenv("INV_DEAD_DEBUG") )
      {
        char text[160];
        lib_sprintf(text, "DEAD FLAGS: entry %p flags %x -> %x (action kind %d -> %d)\n", d->entry, d->flags,
                    *(unsigned int *)((char *)d->entry + 8), d->kind, kind);
        say(text);
      }
    }
  }
  return r;
}
/* fold_complex's round trip: per block, inv_fold_complex on the trees after the pass
   (for a block whose last expression action the pass removed: the folded statement
   genblk prints as a statement label) gives the trees before it */
static int fold_sizes_before[1024], fold_sizes_after[1024];
static int fold_printed;
static void fold_round_trip(void *first_block, InvTree *before, InvTree *after)
{
  char *block, *a;
  int b = 0, ob = 0, oa = 0, k = 0, n;
  for ( block = first_block; block && b < 1024; block = *(char **)block, ++b )
  {
    int sb = fold_sizes_before[b], sa = fold_sizes_after[b], folded = 0, last_kind = 0, same = sb == sa, j;
    unsigned char exit_kind = (unsigned char)block[0x24];
    for ( a = *(char **)(block + 0x10); a; a = *(char **)a )
    {
      int kind = (unsigned char)a[0x15], was = -1;
      for ( n = k; n < DEAD_ACTIONS && dead_before[n].action; ++n )
        if ( dead_before[n].action == a )
        {
          was = dead_before[n].kind;
          k = n + 1;       /* the pass keeps the actions' order */
          break;
        }
      if ( kind == 1 || kind == 2 || kind == 3 || kind == 29 )
        last_kind = kind == 29 && was == 1 ? -29 : kind;
    }
    folded = last_kind == -29;
    for ( j = 0; same && j < sa; ++j )
      same = inv_inst_tree_equal(&before[ob + j], before[ob + j].root, &after[oa + j], after[oa + j].root);
    ++fold_blocks;
    if ( folded && sa > 0 && sb == sa + 1 && (exit_kind == 3 || exit_kind == 4) )
    {
      static InvTree definition, unfolded;
      int ok = inv_fold_complex(&after[oa + sa - 1], exit_kind, &definition, &unfolded);
      ++fold_unfolded;
      for ( j = 0; ok && j < sa - 1; ++j )
        ok = inv_inst_tree_equal(&before[ob + j], before[ob + j].root, &after[oa + j], after[oa + j].root);
      ok = ok && inv_inst_tree_equal(&before[ob + sa - 1], before[ob + sa - 1].root, &definition, definition.root)
           && inv_inst_tree_equal(&before[ob + sa], before[ob + sa].root, &unfolded, unfolded.root);
      if ( ok )
        ++fold_recovered;
      else if ( fold_printed++ < 4 )
      {
        char text[1100];
        say("FOLD NOT RECOVERED: before ");
        inv_inst_tree_text(&before[ob + sa - 1], before[ob + sa - 1].root, text, 1000);
        say(text);
        say(" ; ");
        inv_inst_tree_text(&before[ob + sa], before[ob + sa].root, text, 1000);
        say(text);
        say("\n   after ");
        inv_inst_tree_text(&after[oa + sa - 1], after[oa + sa - 1].root, text, 1000);
        say(text);
        say("\n");
      }
    }
    else if ( same )
      ++fold_same;
    else
      ++fold_other;
    ob += sb, oa += sa;
  }
}
extern int __cdecl pass13_real(int *a1, int a2, int *a3, int a4) __asm__("FUN_004431f6_real");
int __cdecl pass13_wrapper(int *a1, int a2, int *a3, int a4) __asm__("FUN_004431f6");
int __cdecl pass13_wrapper(int *a1, int a2, int *a3, int a4)
{
  int nb, na;
  InvTree *before, *after;
  int r;
  chain_flow_print(13, (void *)a1);
  if ( !getenv("INV_PASS_DIFF") )
    return pass13_real(a1, a2, a3, a4);
  before = pass_trees[pass_depth][0], after = pass_trees[pass_depth][1];
  nb = snapshot_all((void *)a1, before, PASS_TREES, fold_sizes_before);
  dead_actions(a1, dead_before);
  ++pass_depth;
  r = pass13_real(a1, a2, a3, a4);
  --pass_depth;
  na = snapshot_all((void *)a1, after, PASS_TREES, fold_sizes_after);
  pass_check(13, before, nb, after, na);
  fold_round_trip(a1, before, after);
  return r;
}

/* the folds of fold_expressions (004431f6): how often each one changes a block */
extern int __cdecl fold_exp_real(int *block, void *item, int use) __asm__("FUN_00444466_real");
int __cdecl fold_exp_wrapper(int *block, void *item, int use) __asm__("FUN_00444466");
int __cdecl fold_exp_wrapper(int *block, void *item, int use)
{
  int r = fold_exp_real(block, item, use);
  fold_counts[0] += r != 0;
  return r;
}
extern int __cdecl fold_last_real(int *block, void *item, int use) __asm__("FUN_00444704_real");
int __cdecl fold_last_wrapper(int *block, void *item, int use) __asm__("FUN_00444704");
int __cdecl fold_last_wrapper(int *block, void *item, int use)
{
  int r = fold_last_real(block, item, use);
  fold_counts[1] += r != 0;
  return r;
}
extern int __cdecl fold_intermediate_real(int block, int item, int definition, void *use, int *changed) __asm__("FUN_004450a3_real");
int __cdecl fold_intermediate_wrapper(int block, int item, int definition, void *use, int *changed) __asm__("FUN_004450a3");
int __cdecl fold_intermediate_wrapper(int block, int item, int definition, void *use, int *changed)
{
  ++fold_counts[2];
  return fold_intermediate_real(block, item, definition, use, changed);
}
extern int __cdecl fold_complex_real(int block, int item, int definition, void *use, int *changed) __asm__("FUN_00444c43_real");
int __cdecl fold_complex_wrapper(int block, int item, int definition, void *use, int *changed) __asm__("FUN_00444c43");
int __cdecl fold_complex_wrapper(int block, int item, int definition, void *use, int *changed)
{
  const char *d = (const char *)definition, *right = *(const char **)(d + 0x20);
  int constant = d[0x0a] == 51 && right[0x0a] == 8 && !(*(const unsigned short *)(right + 8) & 8);
  int r = fold_complex_real(block, item, definition, use, changed);
  if ( r )
    ++fold_counts[constant ? 3 : 4];
  return r;
}
extern int __cdecl fold_constants_real(int item, int use, int definition, int *changed) __asm__("FUN_004436fc_real");
int __cdecl fold_constants_wrapper(int item, int use, int definition, int *changed) __asm__("FUN_004436fc");
int __cdecl fold_constants_wrapper(int item, int use, int definition, int *changed)
{
  static InvTree t;
  static char text[1100];
  char *next;
  int r;
  if ( getenv("INV_FOLD_DEBUG") )
  {
    say("FOLD CONSTANTS definition ");
    if ( exact_tree((InvNode *)definition, &t) )
      inv_inst_tree_text(&t, t.root, text, 1000), say(text);
    say("\n");
  }
  r = fold_constants_real(item, use, definition, changed);
  fold_counts[5] += r != 0;
  if ( r && getenv("INV_FOLD_DEBUG") )
  {
    /* the item after the definition's: the use it rewrote is one of the later items */
    for ( next = *(char **)((char *)item + 4); next; next = *(char **)(next + 4) )
    {
      char *action = *(char **)(next + 16);
      InvNode *tree = action && (unsigned char)action[0x15] >= 1 && (unsigned char)action[0x15] <= 3 ? *(InvNode **)(action + 0x18) : 0;
      if ( tree && exact_tree(tree, &t) )
      {
        lib_sprintf(text, "   later item (action kind %d): ", (unsigned char)action[0x15]);
        say(text);
        inv_inst_tree_text(&t, t.root, text, 1000);
        say(text);
        say("\n");
      }
    }
  }
  return r;
}

/* opt_fold (00441ae0): what each call (by its rule mask) does to the blocks */
#define FOLD_SNAP 1024
static struct fold_block
{
  char *block, *target, *next;
  int exit, lnot, code;
} fold_snap[FOLD_SNAP];
static int fold_snaps;
static int fold_lnot(char *block)
{
  InvNode *e = *(InvNode **)(block + 0x30);
  unsigned char exit = (unsigned char)block[0x24];
  if ( exit != 3 || !e )
    return -1;
  return e->opcode_0a == 18 ? (int)e->third_24 : 2;
}
static int fold_code(char *block)
{
  char *a;
  int n = 0;
  for ( a = *(char **)(block + 0x10); a; a = *(char **)a )
    n += (unsigned char)a[0x15] >= 1 && (unsigned char)a[0x15] <= 4;
  return n;
}
extern int __cdecl opt_fold_real(int *first, unsigned int mask, int a3) __asm__("FUN_00441ae0_real");
int __cdecl opt_fold_wrapper(int *first, unsigned int mask, int a3) __asm__("FUN_00441ae0");
int __cdecl opt_fold_wrapper(int *first, unsigned int mask, int a3)
{
  char *block;
  int r, k, m, changed = 0;
  if ( !getenv("INV_PASS_DIFF") )
    return opt_fold_real(first, mask, a3);
  for ( fold_snaps = 0, block = (char *)first; block && fold_snaps < FOLD_SNAP; block = *(char **)block, ++fold_snaps )
  {
    struct fold_block *f = &fold_snap[fold_snaps];
    f->block = block, f->target = *(char **)(block + 0x28), f->next = *(char **)block;
    f->exit = (unsigned char)block[0x24], f->lnot = fold_lnot(block), f->code = fold_code(block);
  }
  r = opt_fold_real(first, mask, a3);
  ++opt_fold_calls;
  for ( k = 0; k < fold_snaps; ++k )
  {
    struct fold_block *f = &fold_snap[k];
    for ( block = (char *)first; block && block != f->block; block = *(char **)block )
      ;
    if ( !block )
    {
      ++opt_fold_removed, changed = 1;
      continue;
    }
    if ( (unsigned char)block[0x24] != f->exit )
    {
      if ( f->exit < 8 && (unsigned char)block[0x24] < 8 )
        ++opt_fold_exit_changes[f->exit][(unsigned char)block[0x24]];
      changed = 1;
    }
    else if ( (f->exit == 2 || f->exit == 3 || f->exit == 7) && *(char **)(block + 0x28) != f->target )
      ++opt_fold_retargeted, changed = 1;
    if ( f->exit == 3 && (unsigned char)block[0x24] == 3 && fold_lnot(block) != f->lnot )
      ++opt_fold_flipped, changed = 1;
  }
  for ( m = 0; m < opt_fold_nmasks && opt_fold_mask_value[m] != mask; ++m )
    ;
  if ( m == opt_fold_nmasks && m < 64 )
    opt_fold_mask_value[opt_fold_nmasks++] = mask;
  if ( m < 64 )
    ++opt_fold_masks[m], opt_fold_mask_changed[m] += changed;
  return r;
}

/* the back chain's statements (INV_BACK): per codexp call of the function, its node and
   inv_codexp's first candidate (the code's own reading; whether it is the real tree is
   counted, never used) */
#define BACK_TREES 4096
#define BACK_ALTERNATIVES 8
static struct back_tree
{
  InvNode *node;
  InvTree tree[BACK_ALTERNATIVES];
  int candidates, real_index;
} *back_trees;   /* on the heap (BACK_TREES) */
static int back_count, back_capture;
static void back_record(InvNode *node, const InvTree *found, int m, int real)
{
  if ( !back_capture || back_count >= BACK_TREES )
    return;
  if ( !back_trees )
    back_trees = (struct back_tree *)calloc(BACK_TREES, sizeof(*back_trees));
  back_trees[back_count].node = node;
  back_trees[back_count].candidates = m;
  back_trees[back_count].real_index = real < m ? real : -1;
  {
    int a;
    for ( a = 0; a < m && a < BACK_ALTERNATIVES; ++a )
      back_trees[back_count].tree[a] = found[a];
  }
  ++back_count;
  if ( getenv("INV_BACK_DEBUG") )
  {
    /* the candidates (the real one marked) */
    static char text[1200];
    int k;
    lib_sprintf(text, "BACK STATEMENT %d: %d candidates, the real one %d\n", back_count, m, real < m ? real : -1);
    say(text);
    for ( k = 0; k < m && k < 8; ++k )
    {
      inv_inst_tree_text(&found[k], found[k].root, text, 1000);
      say(k == real ? "  * " : "    ");
      say(text);
      say("\n");
    }
  }
}
static int statement_index;   /* every in-model statement's number (INV_LIST, INV_ONLY) */
int __cdecl codexp_wrapper(void *rule, InvNode *node) __asm__("FUN_00421c63");
int __cdecl codexp_wrapper(void *rule, InvNode *node)
{
  static char line[INV_LINE + 8], lines[64][INV_LINE], text[4096];
  static InvTree original, found[64];
  FILE *capture;
  int ok, result, reason = 0, root = -1, taken = registers_taken, fs = frame_size, fm = frame_pointer_mode, n = 0, k, m;
  double t0;
  phase = "convert";
  original.count = 0;
  ok = !rule && node && convert(node, &original, &root, &reason);
  if ( rule )
    reason = 118;
  if ( skip_capture )
    return phase = "compiler", codexp_real(rule, node);
  /* the statement's lines, printed by a child of the compiler as it is now: the real
     call below changes the state (register contents, busy registers) */
  {
    const char *path = inv_inst_scratch_path("capture.s");
    int pid = fork(), status = -1;
    if ( pid == 0 )
    {
      inv_inst_child_begin();
      asm_output = lib_fopen(path, "w");
      codexp_real(rule, node);
      lib_fclose(asm_output);
      _exit(0);
    }
    waitpid(pid, &status, 0);
    if ( status && printed < 3 )
    {
      lib_sprintf(text, "capture child status %x\n", status);
      say(text);
    }
    if ( status )
    {
      ++scope[117];          /* the statement does not print in a child process */
      return phase = "compiler", codexp_real(rule, node);
    }
  }
  capture = lib_fopen(inv_inst_scratch_path("capture.s"), "r");
  while ( capture && lib_fgets(line, sizeof(line), capture) )
  {
    if ( line[0] != '\n' && n < 64 )
    {
      for ( k = 0; line[k] && k < INV_LINE - 1; ++k )
        lines[n][k] = line[k];
      lines[n][k] = 0;
      inv_lines_register_names(lines[n]);   /* the names peep gives the placeholders */
      ++n;
    }
  }
  if ( capture )
    lib_fclose(capture);
  if ( !ok )
  {
    if ( dump_reason && (reason & 127) == dump_reason )
    {
      if ( ++reason_dumped <= 16 )
      {
        say("STATEMENT\n");
        dump_node(node, 1);
      }
      for ( k = 0; k < n; ++k )
      {
        say("L ");
        say(lines[k]);
      }
    }
    ++scope[reason & 127];
    return phase = "compiler", codexp_real(rule, node);
  }
  if ( skip_inverse == 1 || (limit && statements >= limit) )
    return phase = "compiler", codexp_real(rule, node);
  original.root = root;
  inv_context_set = 1;
  {
    /* the tree as modelled (type representatives) must print the real lines itself */
    static char again[64][INV_LINE];
    int e, j, same;
    phase = "model check";
    for ( exact_types = 0; exact_types < 2; ++exact_types )
    {
      if ( exact_types )
      {
        /* the representatives print other lines: the compiler's types themselves */
        int again_reason = 0;
        original.count = 0;
        if ( !convert(node, &original, &root, &again_reason) )
          break;
        original.root = root;
      }
      e = inv_codexp_emit(&original, again, 64);
      same = e == n;
      for ( j = 0; same && j < n; ++j )
        for ( k = 0; lines[j][k] || again[j][k]; ++k )
          if ( lines[j][k] != again[j][k] )
          {
            same = 0;
            break;
          }
      if ( same )
        break;
    }
    exact_types = 0;
    if ( !same )
    {
      if ( model_mismatch < 8 )
      {
        phase = "model mismatch report";
        say("MODEL PRINTS OTHER LINES ");
        inv_inst_tree_text(&original, original.root, text, sizeof(text));
        say(text);
        say("\n");
        dump_node(node, 1);
        for ( j = 0; j < n; ++j )
          say("   real "), say(lines[j]);
        for ( j = 0; j < e; ++j )
          say("   model "), say(again[j]);
      }
      ++model_mismatch;
      inv_context_set = 0;
      return phase = "compiler", codexp_real(rule, node);
    }
  }
  ++statements, ++statement_index;
  if ( getenv("INV_LIST") )
  {
    /* each in-model statement: its number, tree and lines (the targeted runs' index) */
    int j;
    lib_sprintf(text, "STMT %d ", statement_index);
    say(text);
    inv_inst_tree_text(&original, original.root, text, sizeof(text));
    say(text);
    say(" |");
    for ( j = 0; j < n; ++j )
    {
      int q;
      for ( q = 0; lines[j][q] && lines[j][q] != '\n'; ++q )
        ;
      say(" "), write(2, lines[j], q), say(" ;");
    }
    say("\n");
    /* the tree by kind signatures (process-independent: compared with another compilation's candidates) */
    lib_sprintf(text, "SIG %d ", statement_index);
    say(text);
    inv_inst_tree_signature_text(&original, original.root, text, sizeof(text));
    say(text);
    say("\n");
  }
  if ( getenv("INV_ONLY") )
  {
    /* the inverse only on the listed statements (",n,m,...,") */
    char key[24];
    const char *list = getenv("INV_ONLY");
    int a, b2, hit = 0;
    lib_sprintf(key, ",%d,", statement_index);
    for ( a = 0; list[a] && !hit; ++a )
    {
      for ( b2 = 0; key[b2] && list[a + b2] == key[b2]; ++b2 )
        ;
      hit = !key[b2];
    }
    if ( !hit )
    {
      --statements;
      inv_context_set = 0;
      return phase = "compiler", codexp_real(rule, node);
    }
  }
  if ( getenv("INV_FORKBENCH") && statements == 50 )
  {
    /* the cost of a bare check process here: fork, _exit, wait */
    static char bench[64][INV_LINE];
    double b0 = now();
    int q, st;
    for ( q = 0; q < 1000; ++q )
    {
      int child = fork();
      if ( child == 0 )
        _exit(0);
      waitpid(child, &st, 0);
    }
    lib_sprintf(text, "fork bench: %.3f ms per bare check process\n", (now() - b0));
    say(text);
    {
      /* the same from an idle process (a fork server: nothing written after its forks) */
      int server = fork();
      if ( server == 0 )
      {
        double s0 = now();
        for ( q = 0; q < 1000; ++q )
        {
          int child = fork();
          if ( child == 0 )
            _exit(0);
          waitpid(child, &st, 0);
        }
        lib_sprintf(text, "fork bench: %.3f ms per bare check process from an idle server\n", (now() - s0));
        say(text);
        _exit(0);
      }
      waitpid(server, &st, 0);
    }
    b0 = now();
    for ( q = 0; q < 200; ++q )
      inv_codexp_emit(&original, bench, 64);
    lib_sprintf(text, "fork bench: %.3f ms per codexp check of this statement\n", (now() - b0) * 5);
    say(text);
  }
  if ( skip_inverse == 2 )
  {
    inv_context_set = 0;
    return phase = "compiler", codexp_real(rule, node);   /* the model check only */
  }
  inv_context_taken = taken;
  inv_context_frame_size = fs;
  inv_context_frame_mode = fm;
  t0 = now();
  {
    extern int inv_probes, inv_probe_timeouts;
    int probes = inv_probes, timeouts = inv_probe_timeouts;
    static int heavy;
    phase = "inv_codexp";
    {
      /* INV_TRACE=text: trace the inverse itself on statements whose first line has it */
      extern int inv_debug;
      const char *want = getenv("INV_TRACE");
      int a, b2;
      static int traced;
      int line;
      for ( line = 0; line < n && want && !inv_debug; ++line )
        for ( a = 0; lines[line][a] && !inv_debug; ++a )
        {
          for ( b2 = 0; want[b2] && lines[line][a + b2] == want[b2]; ++b2 )
            ;
          inv_debug = !want[b2] && traced < 1;
        }
      traced += inv_debug;
    }
    {
      /* the reuse list now (crunch's register contents cache): register -> expression */
      int r2;
      if ( getenv("INV_NO_CACHE") )
        for ( r2 = 0; r2 < 24; ++r2 )
          inv_codexp_cached_set[r2] = 0;
      else
        inv_codexp_read_reuse_list();
    }
    m = inv_codexp(lines, n, found, 64);
    {
      int r2;
      for ( r2 = 0; r2 < 24; ++r2 )
        inv_codexp_cached_set[r2] = 0;
    }
    {
      extern int inv_debug;
      inv_debug = 0;
    }
    if ( limit || (inv_probes - probes > 2000 && heavy++ < 25) )
    {
      lib_sprintf(text, "statement %d: %d lines, %d candidates, %d checks, %d timeouts, %.2f s\n", statements, n, m,
                  inv_probes - probes, inv_probe_timeouts - timeouts, now() - t0);
      say(text);
      if ( !limit )
        for ( k = 0; k < n; ++k )
          say("   heavy "), say(lines[k]);
    }
  }
  inverse_time += now() - t0;
  {
    /* checks by outcome (diagnostics) */
    extern int inv_probes;
    static int last;
    statement_cost = inv_probes - last;
    last = inv_probes;
  }
  inv_context_set = 0;
  phase = "compiler";
  trace_count = 0;
  tracing = getenv("INV_TRACE_INST") != 0;
  result = codexp_real(rule, node);   /* now the real call, from the same state */
  tracing = 0;
  phase = "comparison";
  if ( getenv("INV_CMP_DEBUG") )
  {
    char t[1200];
    int q;
    lib_sprintf(t, "CMP statement %d: %d candidates\n", statements, m);
    say(t);
    for ( q = 0; q < m && q < 70; ++q )
    {
      lib_sprintf(t, "  cand %d count %d root %d\n", q, found[q].count, found[q].root);
      say(t);
    }
  }
  for ( k = 0; k < original.count; ++k )
    if ( original.node[k].opcode == OP_CALL )
      original.node[k].value2 = 0;   /* +0x20 (split_calls' mark) is not in the code: not compared */
  for ( k = 0; k < m && !inv_inst_tree_equal(&found[k], found[k].root, &original, original.root); ++k )
    ;
  if ( k == m )
  {
    for ( k = 0; k < m && !inv_inst_tree_equivalent(&found[k], found[k].root, &original, original.root); ++k )
      ;
    if ( k < m )
      ++equivalent;
  }
  else
    ++recovered;
  back_record(node, found, m, k);
  if ( k < m )
  {
    cost_recovered += statement_cost;
    if ( statement_cost > cost_max_recovered )
      cost_max_recovered = statement_cost;
  }
  else
    cost_missing += statement_cost;
  if ( k < m )
    ;
  else
  {
    ++missing;
    if ( getenv("INV_MISSES") )
    {
      /* every miss in one line: the tree and the lines (for statistics) */
      int j;
      inv_inst_tree_text(&original, original.root, text, sizeof(text));
      if ( getenv("INV_TRACE_INST") )
      {
        say("TRACE OF THE MISS BELOW\n");
        trace_report();
      }
      if ( getenv("INV_MISS_CANDIDATES") )
      {
        /* the candidates the inverse gave instead */
        int c2;
        char t2[1200];
        for ( c2 = 0; c2 < m && c2 < 4; ++c2 )
        {
          inv_inst_tree_text(&found[c2], found[c2].root, t2, 1000);
          say("  CANDIDATE "), say(t2), say("\n");
        }
      }
      say("MISS "), say(text);
      lib_sprintf(text, " [%d checks] |", statement_cost);
      if ( getenv("INV_ONLY") )
        lib_sprintf(text, " [%d checks, statement %d] |", statement_cost, statement_index);
      say(text);
      for ( j = 0; j < n; ++j )
      {
        int q;
        for ( q = 0; lines[j][q] && lines[j][q] != '\n'; ++q )
          ;
        lines[j][q] = 0;
        say(" "), say(lines[j]), say(" ;");
        lines[j][q] = '\n';
      }
      say("\n");
    }
    if ( printed < 30 && getenv("INV_REPORT") )   /* the detailed report runs checks of its own */
    {
      int j;
      ++printed;
      inv_inst_tree_text(&original, original.root, text, sizeof(text));
      phase = "miss report";
      say("NOT RECOVERED ");
      say(text);
      say("\n");
      for ( j = 0; j < n; ++j )
        say(lines[j]);
      lib_sprintf(text, "  inv_codexp: %d candidates\n", m);
      say(text);
      for ( j = 0; j < m && j < 4; ++j )
      {
        inv_inst_tree_text(&found[j], found[j].root, text, sizeof(text));
        say("   = "), say(text), say("\n");
      }
      if ( getenv("INV_DEBUG") && m )
      {
        extern int inv_inst_kind_signature(int kind);
        int q;
        for ( q = 0; q < original.count && q < found[0].count; ++q )
        {
          lib_sprintf(text, "   signature node %d: original %x (%x), candidate %x (%x)\n", q, inv_inst_kind_signature(original.node[q].kind),
                      original.node[q].kind, inv_inst_kind_signature(found[0].node[q].kind), found[0].node[q].kind);
          say(text);
        }
      }
      {
        static char again[64][INV_LINE];
        static InvTree one[24];
        int e, c;
        inv_context_set = 1;
        e = inv_codexp_emit(&original, again, 64);
        {
          extern int inv_last_status;
          lib_sprintf(text, "  forward check of the original: %d lines (status %x)\n", e, inv_last_status);
        }
        say(text);
        for ( j = 0; j < e && j < 4; ++j )
          say("   | "), say(again[j]);
        if ( original.node[original.root].opcode == OP_ASSIGN && original.node[original.node[original.root].left].opcode == OP_INDIRECT )
        {
          /* inst on the one-node tree with its address typed three ways */
          static const int address_kinds[] = {-1, 4, INV_POINTER | 0xa2, INV_POINTER | 0x22};
          int v;
          for ( v = 0; v < 4; ++v )
          {
            InvTree t = original;
            int a = t.node[t.node[t.root].left].left;
            if ( a >= 0 && address_kinds[v] >= 0 )
              t.node[a].kind = address_kinds[v];
            e = inv_inst_emit(&t, again, 64);
            lib_sprintf(text, "  inst with address kind %x: %d lines%s", address_kinds[v], e, e > 0 ? " | " : "\n");
            say(text);
            if ( e > 0 )
              say(again[0]);
          }
        }
        {
          extern void inv_inst_shape_dump(char (*lines)[INV_LINE], int count);
          inv_inst_shape_dump(lines, n);
        }
        if ( getenv("INV_DEBUG") )
          for ( k = 0; k < original.count; ++k )
          {
            const unsigned int *w = (const unsigned int *)inv_inst_kind_type(original.node[k].kind);
            lib_sprintf(text, "  node %d op %d kind %x type %x %x\n", k, original.node[k].opcode, original.node[k].kind, w[0], w[1]);
            say(text);
          }
        if ( getenv("INV_LOCALS") && printed <= 2 )
        {
          /* the identifier table's entries of inner scopes (diagnostics) */
          extern int identifier_buckets[256] __asm__("DAT_004bc820");
          int b, i;
          for ( b = 0; b < 256; ++b )
            for ( i = identifier_buckets[b]; i; i = *(int *)(i + 32) )
              if ( *(unsigned short *)(i + 16) )
              {
                int w;
                lib_sprintf(text, "  local %-24s", (char *)(i + 48));
                say(text);
                for ( w = 0; w < 12; ++w )
                {
                  lib_sprintf(text, " %x", ((unsigned int *)i)[w]);
                  say(text);
                }
                say("\n");
              }
        }
        for ( k = 0; k < original.count; ++k )
          if ( original.node[k].opcode == OP_SYMBOL )
          {
            int entries[4], ne = inv_ccm_symbol_text_entries(inv_ccm_symbol_text_name(original.node[k].value), entries, 4);
            lib_sprintf(text, "  symbol %s: entry %x, %d by name (%x)\n", inv_ccm_symbol_text_name(original.node[k].value),
                        original.node[k].value, ne, ne ? entries[0] : 0);
            say(text);
          }
        for ( k = 1; k <= n && k <= 4; ++k )
        {
          extern int inv_debug;
          {
            /* INV_DEBUG=text: trace the misses whose first line contains it */
            const char *want = getenv("INV_DEBUG");
            int a, b2;
            inv_debug = 0;
            for ( a = 0; want && lines[0][a] && !inv_debug; ++a )
            {
              for ( b2 = 0; want[b2] && lines[0][a + b2] == want[b2]; ++b2 )
                ;
              inv_debug = !want[b2] && printed <= 12;
            }
          }
          c = inv_inst(lines, k, one, 24);
          inv_debug = 0;
          lib_sprintf(text, "  lines 0-%d: inv_inst candidates %d\n", k - 1, c);
          say(text);
          for ( j = 0; j < c && j < 4; ++j )
          {
            inv_inst_tree_text(&one[j], one[j].root, text, sizeof(text));
            say("   ~ "), say(text), say("\n");
          }
        }
        inv_context_set = 0;
      }
    }
  }
  phase = "compiler";
  return result;
}

int test_main(int argc, const char **argv, const char **envp) __asm__("FUN_00418282");
int test_main(int argc, const char **argv, const char **envp)
{
  const char *compile[3];
  on_exit(report, 0);
  {
    extern int inv_whole_search;
    extern int inv_use_grammar;
    inv_whole_search = getenv("INV_WHOLE") != 0;   /* no dictionary, no memo (diagnostics) */
    inv_use_grammar = getenv("INV_NO_GRAMMAR") == 0;
  }
  signal(11, fault);
  signal(7, fault);
  inv_codexp_function = codexp_real;
  skip_inverse = argc > 3 && argv[3][0] == 'i' ? 1 : argc > 3 && argv[3][0] == 'm' ? 2 : 0;
  skip_capture = argc > 3 && argv[3][0] == 'c';
  if ( argc > 3 && argv[3][0] == 'r' )   /* rN: print the first statements outside the model for reason N */
  {
    int k;
    for ( k = 1; argv[3][k]; ++k )
      dump_reason = dump_reason * 10 + argv[3][k] - '0';
    skip_inverse = 1;
  }
  if ( argc > 3 && argv[3][0] >= '0' && argv[3][0] <= '9' )
  {
    int k;
    for ( k = 0; argv[3][k]; ++k )
      limit = limit * 10 + argv[3][k] - '0';
  }
  compile[0] = "cc68000";
  compile[1] = argv[1];
  compile[2] = argv[2];
  return named_sds_main(3, compile, envp);
}

/* the register shifts (INV_SHIFTS): each shift_register call that moves a register */
extern int __cdecl shift_register_real(int r) __asm__("FUN_00447709_real");
int __cdecl shift_register_wrapper(int r) __asm__("FUN_00447709");
int __cdecl shift_register_wrapper(int r)
{
  int to = shift_register_real(r);
  if ( getenv("INV_SHIFTS") && to != r )
  {
    extern int current_function_symbol_shift __asm__("DAT_004bd6a8");
    char text[200];
    lib_sprintf(text, "SHIFT %s: register %d -> %d\n", (const char *)(current_function_symbol_shift + 48), r, to);
    say(text);
  }
  return to;
}

/* lives off (INV_NO_LIVES): extend_lives and remove_lives skipped, to see what they change */
extern void __cdecl extend_lives_real(void) __asm__("FUN_00451c6a_real");
void __cdecl extend_lives_wrapper(void) __asm__("FUN_00451c6a");
void __cdecl extend_lives_wrapper(void)
{
  if ( !getenv("INV_NO_LIVES") )
    extend_lives_real();
}
extern void *__cdecl remove_lives_real(void) __asm__("FUN_0045312d_real");
void *__cdecl remove_lives_wrapper(void) __asm__("FUN_0045312d");
void *__cdecl remove_lives_wrapper(void)
{
  return getenv("INV_NO_LIVES") ? 0 : remove_lives_real();
}

/* the back chain (INV_BACK): after genblk, the chain captured at opt_freq's output with
   each expression action's tree replaced by inv_codexp's first candidate for its
   statement (by node), then the whole middle chain and the C (INV_CHAIN_C_OUT) */
static int back_functions, back_items, back_replaced, back_first_real, back_no_candidate, back_unmatched;
/* split_calls' mark from its code: a call that pops argument bytes outside an argument
   sequence had its arguments split into statements (+0x20 the callee again) */
static void back_mark_split(InvTree *t, int i, int in_sequence)
{
  InvTreeNode *n;
  if ( i < 0 )
    return;
  n = &t->node[i];
  if ( n->opcode == OP_CALL && n->value > 0 && !in_sequence )
    n->value2 = 1;
  back_mark_split(t, n->left, 0);
  back_mark_split(t, n->right, n->opcode == OP_ARGUMENT_SEQUENCE);
}
extern int __cdecl genblk_real_back(void *first_block) __asm__("FUN_004479d4_real");
int __cdecl genblk_wrapper_back(void *first_block) __asm__("FUN_004479d4");
int __cdecl genblk_wrapper_back(void *first_block)
{
  int r = genblk_real_back(first_block), k, q;
  if ( !getenv("INV_BACK") || !back_capture || !back_count )
    return r;
  back_capture = 0;
  ++back_functions;
  for ( k = 0; k < chain_after.flow.nitems; ++k )
  {
    InvFlowItem *x = &chain_after.flow.item[k];
    if ( x->kind != INV_IT_EXPR )
      continue;
    ++back_items;
    for ( q = 0; q < back_count && back_trees[q].node != (InvNode *)x->ident; ++q )
      ;
    if ( q == back_count )
    {
      ++back_unmatched;      /* not a codexp call's node (the tree changed after opt_freq) */
      continue;
    }
    if ( back_trees[q].candidates <= 0 )
    {
      ++back_no_candidate;
      x->tree = -2;
      continue;
    }
    ++back_replaced;
    back_first_real += back_trees[q].real_index == 0;
    {
      int a, n = back_trees[q].candidates < BACK_ALTERNATIVES ? back_trees[q].candidates : BACK_ALTERNATIVES;
      for ( a = 0; a < n; ++a )
        back_mark_split(&back_trees[q].tree[a], back_trees[q].tree[a].root, 0);
      x->tree = inv_chain_add(&chain_after, &back_trees[q].tree[0]);
      for ( a = 1; a < n; ++a )
        inv_chain_add(&chain_after, &back_trees[q].tree[a]);
      x->alternatives = getenv("INV_BACK_FIRST") ? 1 : n;
    }
  }
  {
    char text[300];
    lib_sprintf(text, "BACK: %d expression actions, %d given inv_codexp's first candidate (%d the real tree), %d without a candidate, %d not a codexp node\n",
                back_items, back_replaced, back_first_real, back_no_candidate, back_unmatched);
    say(text);
  }
  back_items = back_replaced = back_first_real = back_no_candidate = back_unmatched = 0;
  chain_finish();
  return r;
}
