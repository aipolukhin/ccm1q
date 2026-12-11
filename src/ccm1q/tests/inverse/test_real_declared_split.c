/* inv_split_calls_emissions on two actions joined as A0's code joins them (the generating direction, Phase 12 task 12).

   The truth: genblk 004479d4 and codexp 00421c63 themselves.  A child prints each function's code with a marker around
   every codexp call (an action, as test_real_genblk.c does); the declared variables' registers are the ones the code's
   notes bind ("; A5 <- RLH": a variable's name, not a temporary's).  Two actions one after the other with only
   statement labels, notes or blank lines between them are one statement in A0's code (its image keeps no statement
   label); where the first ends writing a declared variable's register whole and the second reads that register,
   inv_split_calls_emissions on their lines joined must end an emission where the first action ends (remove_sides
   00457e30 splits an assignment off its expression; traced: the original compiler trace  Exit 1 when one does
   not, or when the input holds no such pair.  With the input's `@expect condition_splits <n>`: condition_code 00421dc1's
   calls marked too, and an expression action followed by a condition's (only invisible lines between: one statement in
   A0's code) whose last line stores to memory the condition reads again (remove_sides split the assignment off the
   condition, bb_ebcc 00408da0) must end an emission where the first action ends, the condition split as one
   (inv_split_calls_emissions with its condition); at least n such pairs (the declared pairs then not required).  With
   `@expect temporary_splits <n>`: a first action ending writing a saved register whole that no note names a variable's
   (opt_freq 00401cb0's temporary of an expression, alloc_expression 00403754: no "(Loading)" note, its assignment the
   action before the first reader's) and read by the second must end an emission there too; at least n such pairs.
   With `@expect slot_wholes <n>`: an action's store of a data register to a frame slot the next line loads (inst's last
   gasp materializing a helper's operand) is no emission's end; at least n such stores.
   With `@expect temporary_readers <n>`: a run of opt_freq temporary loads and the action after it (at least n) split
   with no emission ending inside the action (alloc_expression 00403754 loads each before its first reader).
   With `@expect subexpression_splits <n>`: a first action ending writing a saved register no note names whole that the
   second reads twice or more (local_subexpressions 00475cc0's temporary) must end an emission there; at least n.
   With `@expect nested_pushes <n>`: a push right before a call (no helper's) after a helper's call in one action (the
   call inside a floating operation, its arguments crunch's) is no emission's end; at least n such pushes.
   With `@expect chain_splits <n>`: a first action ending storing a location the second's first line moves on whole (`a = b
   = v`: remove_sides splits b = v off, then a = b reads b again; or ending with an internal function's call writing it
   through its last pushed address, `PEA _g / BSR __divd`) must end an emission there; at least n such pairs.
   With `@expect junction_splits <n>`: an action ending writing a data register the next action's first line moves on,
   joined after a junction ".R" (opt_tail's inverse taking a tail back), must end an emission at the junction; at least n.
   Usage: test_real_declared_split OPTIONS INPUT */
#include "ccm1q_raw.h"
#include "inverse.h"
extern int __cdecl genblk_real(void *first_block) __asm__("FUN_004479d4_real");
extern int __cdecl codexp_real(void *rule, InvNode *node) __asm__("FUN_00421c63_real");
extern int named_sds_main(int argc, const char **argv, const char **envp) __asm__("named_sds_main");
extern FILE *asm_output __asm__("DAT_004a26c0");
extern FILE *__cdecl lib_fopen(const char *name, const char *mode) __asm__("FUN_00497720");
extern int __cdecl lib_fclose(FILE *stream) __asm__("FUN_00498b60");
extern char *__cdecl lib_fgets(char *buffer, int size, FILE *stream) __asm__("_fgets");
extern int __cdecl lib_fputs(const char *text, FILE *stream) __asm__("_fputs");
int write(int fd, const void *buffer, unsigned int size);
int fork(void);
int waitpid(int pid, int *status, int options);
int on_exit(void (*function)(int, void *), void *argument);
void _exit(int code);
char *getenv(const char *name);
FILE *fopen(const char *path, const char *mode);
int fclose(FILE *stream);
char *fgets(char *buffer, int size, FILE *stream);

#define DS_LINES 20000
#define DS_REGIONS 4096
static char code[DS_LINES][INV_LINE];
static int marking, functions, pairs, found, wrong, condition_pairs, wanted_condition = -1, temporary_pairs, wanted_temporary = -1, chain_pairs, wanted_chain = -1;
static int wholes, wanted_whole = -1;   /* (`@expect condition_whole <n>`: a condition writing a saved register no binding
                                           holds, its intermediate, one emission: split_calls_condition_scratch_saved) */
static int spill_cuts, wanted_spill = -1;   /* (`@expect spill_splits <n>`: crunch's spill stores, split_calls_spill_store) */
static int slot_wholes, wanted_slots = -1;   /* (`@expect slot_wholes <n>`: inst's last-gasp slots, split_calls_materialized_slot) */
static int temporary_readers, wanted_readers = -1;   /* (`@expect temporary_readers <n>`) */
static int junction_pairs, wanted_junction = -1;   /* (`@expect junction_splits <n>`: split_calls_junction_root) */
static int nested_pushes, wanted_nested = -1, subexpression_pairs, wanted_subexpression = -1;   /* (`@expect nested_pushes <n>`: a call's pushes inside a floating
                                                    operation's action, split_calls_nested_float_call) */

static void say(const char *text)
{
  write(2, text, strlen(text));
}

/* codexp: in the capture child, a marker line around the call (an action).  O(the call) */
int __cdecl codexp_wrapper(void *rule, InvNode *node) __asm__("FUN_00421c63");
int __cdecl codexp_wrapper(void *rule, InvNode *node)
{
  int r;
  if ( !marking )
    return codexp_real(rule, node);
  lib_fputs("\001codexp\n", asm_output);
  r = codexp_real(rule, node);
  lib_fputs("\001end\n", asm_output);
  return r;
}

/* condition_code: in the capture child, a marker line around the call (a condition's action).  O(the call) */
extern int __cdecl condition_code_real(void *node, int labels) __asm__("FUN_00421dc1_real");
int __cdecl condition_code_wrapper(void *node, int labels) __asm__("FUN_00421dc1");
int __cdecl condition_code_wrapper(void *node, int labels)
{
  int r;
  if ( !marking || (wanted_condition < 0 && wanted_whole < 0) )
    return condition_code_real(node, labels);
  lib_fputs("\001condition\n", asm_output);
  r = condition_code_real(node, labels);
  lib_fputs("\001end\n", asm_output);
  return r;
}

/* (a register's number from its name "D0".."A7", -1 none.  O(1)) */
static int register_number(const char *name)
{
  return (name[0] == 'D' || name[0] == 'A') && name[1] >= '0' && name[1] <= '7' ? (name[0] == 'A') * 8 + name[1] - '0' : -1;
}

/* (a line between two actions A0's code has no trace of: blank, a note, a statement label "_8<octal>".  O(line)) */
static int invisible(const char *line)
{
  return line[0] == '\n' || !strncmp(line, "\t\t\t\t;", 5) || (line[0] == '_' && line[1] == '8' && line[strspn(line + 2, "01234567") + 2] == '\n');
}

/* (the lines of [from, from + n) A0 sees.  O(n)) */
static int visible_lines(int from, int n)
{
  int j, v = 0;
  for ( j = from; j < from + n; ++j )
    v += code[j][0] != 1 && !invisible(code[j]);
  return v;
}

/* the function's actions, its declared registers, each pair checked.  O(lines + pairs x the pair's split) */
static void check(int n)
{
  static int first[DS_REGIONS], count[DS_REGIONS], joinable[DS_REGIONS], noted[DS_REGIONS], is_condition[DS_REGIONS];
  static char joined[256][INV_LINE];
  unsigned int declared = 0;
  int k, regions = 0, open = -1, gap = 1, notes = 1, q;
  for ( k = 0; k < n; ++k )
  {
    char reg[4], name[64];
    int r;
    if ( sscanf(code[k], "\t\t\t\t; %3[DA0-7] <- %63s", reg, name) == 2 && (r = register_number(reg)) >= 0 && strcmp(name, "dead") && strcmp(name, "unused")
         && name[0] != '(' )
      declared |= 1u << r;   /* (a variable's register; "(temp n)" a temporary's) */
    if ( code[k][0] == 1 )
    {
      if ( code[k][1] == 'c' )
        open = k + 1, is_condition[regions < DS_REGIONS ? regions : 0] = code[k][2] == 'o' && code[k][3] == 'n';
      else if ( open >= 0 && regions < DS_REGIONS )
      {
        first[regions] = open, count[regions] = k - open, joinable[regions] = gap, noted[regions] = notes, ++regions;
        open = -1, gap = 1, notes = 1;
      }
      continue;
    }
    if ( open < 0 && !invisible(code[k]) )
    {
      gap = 0;   /* (a line A0 sees between the actions: a label, a branch, a condition's lines) */
      notes &= code[k][0] == '?' && !strncmp(code[k] + 1, "\t\t\t;", 4);   /* (only genblk's home notes between) */
      if ( getenv("DS_TRACE") )
        say("  seen: "), say(code[k]);
    }
  }
  if ( getenv("DS_TRACE") )
  {
    /* (diagnostics: the declared registers and the actions) */
    char text[96];
    snprintf(text, sizeof(text), "DECLARED %x REGIONS %d\n", declared, regions), say(text);
    for ( q = 0; q < regions; ++q )
      snprintf(text, sizeof(text), "  region %d..%d joinable %d\n", first[q], first[q] + count[q], joinable[q]), say(text);
    for ( k = 0; getenv("DS_LINES") && k < n; ++k )
      snprintf(text, sizeof(text), "%4d ", k), say(text), say(code[k][0] == 1 ? "<marker>\n" : code[k]);
  }
  for ( q = 0; wanted_condition >= 0 && q + 1 < regions; ++q )
  {
    /* (an expression action, then a condition's: its last line a memory store the condition's lines read again) */
    char stored[INV_LINE], *comma;
    int j, m = 0, cut, ends[64], roles[64], c;
    if ( is_condition[q] || !is_condition[q + 1] || !joinable[q + 1] || !count[q] )
      continue;
    for ( j = first[q] + count[q] - 1; j >= first[q] && invisible(code[j]); --j )
      ;
    if ( j < first[q] || !(comma = strrchr(code[j], ',')) || comma[1] == 'D' || comma[1] == 'A' || !strncmp(comma + 1, "-(A7)", 5) )
      continue;   /* (no store to memory) */
    snprintf(stored, sizeof(stored), "%.*s", (int)strcspn(comma + 1, "\n"), comma + 1);
    for ( c = 0, j = first[q + 1]; j < first[q + 1] + count[q + 1]; ++j )
      c |= strstr(code[j], stored) != 0;
    if ( !c )
      continue;
    for ( j = first[q]; j < first[q] + count[q] && m < 256; ++j )
      if ( !invisible(code[j]) )
        snprintf(joined[m++], INV_LINE, "%s", code[j] + strcspn(code[j], "\t"));   /* (A0's code: no statement label) */
    cut = m;
    for ( j = first[q + 1]; j < first[q + 1] + count[q + 1] && m < 256; ++j )
      if ( !invisible(code[j]) )
        snprintf(joined[m++], INV_LINE, "%s", code[j] + strcspn(code[j], "\t"));
    ++condition_pairs;
    c = inv_split_calls_emissions(joined, m, declared, 1, ends, roles, 64);
    for ( j = 0; j < c && ends[j] != cut; ++j )
      ;
    if ( j < c && roles[c - 1] == INV_EMISSION_CONDITION && ends[c - 2 >= 0 ? c - 2 : 0] == cut )
      ++found;
    else
    {
      ++wrong;
      say("WRONG CONDITION SPLIT: the store before the condition not an emission of its own\n");
      for ( j = 0; j < m; ++j )
        say(j == cut ? "  | " : "    "), say(joined[j]);
    }
  }
  for ( q = 0; wanted_whole >= 0 && q < regions; ++q )
  {
    /* (a condition's lines writing a saved register no note names: condition_code's own intermediate, crunch's free
       register; inv_split_calls_emissions with the condition must give them one emission, no binding live after) */
    unsigned int rd, wr, rp, wp, saved = 0;
    int j, m = 0, ends[64], roles[64], c, load, call;
    if ( !is_condition[q] )
      continue;
    for ( j = first[q]; j < first[q] + count[q] && m < 256; ++j )
      if ( code[j][0] != 1 && !invisible(code[j]) && strncmp(code[j] + strcspn(code[j], "\t"), "\t.", 2)
           && strncmp(code[j] + strcspn(code[j], "\t"), "\tSECTION", 8) && strncmp(code[j] + strcspn(code[j], "\t"), "\tDC.", 4) )
      {
        /* (a literal's data and the directives A0's code has not) */
        snprintf(joined[m], INV_LINE, "%s", code[j] + strcspn(code[j], "\t"));
        if ( inv_split_calls_line_registers(joined[m], &rd, &wr, &rp, &wp, &load, &call) >= 0 && !call )
          saved |= wr & 0x7cfc & ~declared;
        ++m;
      }
    if ( !saved )
      continue;
    ++wholes;
    inv_split_calls_bindings = 0, inv_split_calls_shifted = 0;
    c = inv_split_calls_emissions(joined, m, declared, 1, ends, roles, 64);
    if ( c != 1 )
    {
      ++wrong;
      say("WRONG CONDITION WHOLE: a condition's saved intermediate parts it\n");
      for ( j = 0; j < m; ++j )
        say("    "), say(joined[j]);
    }
  }
  for ( q = 0; wanted_slots >= 0 && q < regions; ++q )
  {
    /* (one action's materialized operand: inst 0044db64's last gasp stores a register to a frame slot no variable homes
       and the retry loads it (`MOVE.L D7,%-_998-0x10(A7)` / `MOVE.L %-_998-0x10(A7),D0` before __sltod): no emission
       ends at the store, the split with the core's homes (none of the input's variables in the frame)) */
    static InvHomes no_homes;
    char stored[INV_LINE], *comma;
    int j, k, m = 0, ends[64], roles[64], c;
    for ( j = first[q]; j < first[q] + count[q] && m < 256; ++j )
      if ( code[j][0] != 1 && !invisible(code[j]) && code[j][strcspn(code[j], "\t")] == '\t' )
        snprintf(joined[m], INV_LINE, "%s", code[j] + strcspn(code[j], "\t")), inv_lines_register_names(joined[m++]);   /* (the core's
                                                                                                                  register names) */
    for ( k = 0; getenv("DS_TRACE") && k < m; ++k )
      say("  slot line: "), say(joined[k]), say("\n");   /* (diagnostics: the action's lines) */
    for ( k = 0; k + 1 < m; ++k )
    {
      if ( strncmp(joined[k], "\tMOVE.L\tD", 9) || !(comma = strrchr(joined[k], ',')) || (strncmp(comma + 1, "%-_998", 6) && strncmp(comma + 1, "{%-_998", 7)) )
        continue;
      snprintf(stored, sizeof(stored), "\tMOVE.L\t%.*s,", (int)strcspn(comma + 1, "\n"), comma + 1);
      if ( strncmp(joined[k + 1], stored, strlen(stored)) )
        continue;
      ++slot_wholes;
      inv_split_calls_homes = &no_homes;
      c = inv_split_calls_emissions(joined, m, declared, 0, ends, roles, 64);
      inv_split_calls_homes = 0;
      for ( j = 0; j < c && ends[j] != k + 1; ++j )
        ;
      if ( j < c )
      {
        ++wrong;
        say("WRONG SLOT SPLIT: a materialized operand's store the end of an emission\n");
        for ( j = 0; j < m; ++j )
          say(j == k + 1 ? "  | " : "    "), say(joined[j]);
      }
    }
  }
  for ( q = 0; wanted_nested >= 0 && q < regions; ++q )
  {
    /* (one action's call whose arguments crunch pushed inside it: find_argument_sequence 0045a44b stops at a binary
       operation of floating classes, so a push after the action's helper calls (their results in frame slots read after
       the call) ends no emission) */
    int j, k, m = 0, ends[64], roles[64], c, helper = 0;
    char name[INV_LINE];
    int bytes, result;
    for ( j = first[q]; j < first[q] + count[q] && m < 256; ++j )
      if ( code[j][0] != 1 && !invisible(code[j]) && code[j][strcspn(code[j], "\t")] == '\t'
           && strncmp(code[j] + strcspn(code[j], "\t"), "\t.", 2) && strncmp(code[j] + strcspn(code[j], "\t"), "\tSECTION", 8)
           && strncmp(code[j] + strcspn(code[j], "\t"), "\tDC.", 4) )
        snprintf(joined[m], INV_LINE, "%s", code[j] + strcspn(code[j], "\t")), inv_lines_register_names(joined[m++]);
    for ( k = 0; k + 1 < m; ++k )
    {
      if ( sscanf(joined[k], "\t%*[BJ]SR\t%255s", name) == 1 && inv_inst_helper(name, &bytes, &result) )
        helper = 1;
      if ( !helper || inv_split_calls_line_push(joined[k]) <= 0 || sscanf(joined[k + 1], "\t%*[BJ]SR\t%255s", name) != 1
           || inv_inst_helper(name, &bytes, &result) )
        continue;   /* (a push right before a call no helper's, after a helper's call in the action) */
      ++nested_pushes;
      inv_split_calls_bindings = 0, inv_split_calls_shifted = 0;
      c = inv_split_calls_emissions(joined, m, declared, 0, ends, roles, 64);
      for ( j = 0; j < c && ends[j] != k + 1; ++j )
        ;
      if ( j < c )
      {
        ++wrong;
        say("WRONG NESTED PUSH: a call's push inside a floating operation's action the end of an emission\n");
        for ( j = 0; j < m; ++j )
          say(j == k + 1 ? "  | " : "    "), say(joined[j]);
      }
    }
  }
  for ( q = 0; wanted_spill >= 0 && q < regions; ++q )
  {
    /* (one action's spill: crunch's ccm_spill_all_temporaries 004211db stores a busy register to a frame slot before a
       later call, the action reading the slot only after that call, the call's argument lines between the store and the
       call: inv_split_calls_emissions must end an emission right after the store, the core's temporary) */
    char stored[INV_LINE], *comma;
    int j, k, m = 0, ends[64], roles[64], c;
    for ( j = first[q]; j < first[q] + count[q] && m < 256; ++j )
      if ( code[j][0] != 1 && !invisible(code[j]) )
        snprintf(joined[m++], INV_LINE, "%s", code[j] + strcspn(code[j], "\t"));
    for ( k = 0; getenv("DS_TRACE") && k < m; ++k )
      say("  spill line: "), say(joined[k]);   /* (diagnostics: the action's lines) */
    for ( k = 0; k + 1 < m; ++k )
    {
      int call = -1, read = -1;
      if ( strncmp(joined[k], "\tMOVE.L\tD", 9) || !(comma = strrchr(joined[k], ',')) || !strstr(comma + 1, "%-_998")
           || !strncmp(joined[k + 1], "\tJSR\t", 5) || !strncmp(joined[k + 1], "\tBSR\t", 5) )
        continue;
      snprintf(stored, sizeof(stored), "%.*s", (int)strcspn(comma + 1, "\n"), comma + 1);
      for ( j = k + 1; j < m && (call < 0 || read < 0); ++j )
      {
        if ( call < 0 && (!strncmp(joined[j], "\tJSR\t", 5) || !strncmp(joined[j], "\tBSR\t", 5)) )
          call = j;
        if ( read < 0 && strstr(joined[j], stored) )
          read = j;
      }
      if ( call < 0 || read < 0 || read < call )
        continue;
      ++spill_cuts;
      c = inv_split_calls_emissions(joined, m, declared, 0, ends, roles, 64);
      for ( j = 0; j < c && ends[j] != k + 1; ++j )
        ;
      if ( j == c )
      {
        ++wrong;
        say("WRONG SPILL SPLIT: the spill's store not the end of an emission\n");
        for ( j = 0; j < m; ++j )
          say(j == k + 1 ? "  | " : "    "), say(joined[j]);
      }
    }
  }
  for ( q = 0; wanted_junction >= 0 && q + 1 < regions; ++q )
  {
    /* (`@expect junction_splits`: an action whose last line writes a data register whole or in part the next action's
       first line moves on, the two joined after a junction ".R" (opt_tail's inverse taking a tail back, the tail's code
       begun at split_tail's label: a statement of its own): inv_split_calls_emissions must end an emission at the
       junction, split_calls_junction_root) */
    char source[INV_LINE];
    const char *comma, *move;
    int j, l, m = 0, cut, ends[64], roles[64], c;
    if ( is_condition[q] || is_condition[q + 1] || !joinable[q + 1] || !count[q] || !count[q + 1] )
      continue;
    for ( j = first[q] + count[q] - 1; j >= first[q] && (invisible(code[j]) || strstr(code[j], "\t.STK\t")); --j )
      ;
    for ( l = first[q + 1]; l < first[q + 1] + count[q + 1] && (invisible(code[l]) || strstr(code[l], "\t.STK\t")); ++l )
      ;
    if ( j < first[q] || l >= first[q + 1] + count[q + 1] || !(comma = strrchr(code[j], ',')) || comma[1] != 'D' || comma[3] != '\n'
         || !(move = strstr(code[l], "\tMOVE.")) || sscanf(move + 8, "\t%[^,]", source) != 1 || strncmp(source, comma + 1, 2) || source[2] )
      continue;
    for ( j = first[q]; j < first[q] + count[q] && m < 255; ++j )
      if ( !invisible(code[j]) && !strstr(code[j], "\t.STK\t") )
        snprintf(joined[m++], INV_LINE, "%s", code[j] + strcspn(code[j], "\t"));
    cut = m;
    snprintf(joined[m++], INV_LINE, ".R\n");   /* (the junction: the tail's label state, inv_opt_tail_generate_rows') */
    for ( j = first[q + 1]; j < first[q + 1] + count[q + 1] && m < 256; ++j )
      if ( code[j][0] != 1 && !invisible(code[j]) && !strstr(code[j], "\t.STK\t") )
        snprintf(joined[m++], INV_LINE, "%s", code[j] + strcspn(code[j], "\t"));
    ++junction_pairs;
    c = inv_split_calls_emissions(joined, m, declared, 0, ends, roles, 64);
    for ( j = 0; j < c && ends[j] != cut && ends[j] != cut + 1; ++j )
      ;
    if ( j < c )
      ++found;
    else
    {
      ++wrong;
      say("WRONG JUNCTION SPLIT: the action before the junction not an emission of its own\n");
      for ( j = 0; j < m; ++j )
        say(j == cut ? "  | " : "    "), say(joined[j]);
    }
  }
  for ( q = 0; wanted_chain >= 0 && q + 1 < regions; ++q )
  {
    /* (an action storing a location, the next one's first line a MOVE of it; opt_freq temporaries' loads between, an
       action each, passed: genblk's action 2 before the reader's) */
    char stored[INV_LINE], source[INV_LINE], *comma;
    int j, l, m = 0, cut, ends[64], roles[64], c, r2 = q + 1, loads;
    for ( ; r2 + 1 < regions && joinable[r2] && joinable[r2 + 1] && !is_condition[r2] && count[r2]; ++r2 )
    {
      for ( loads = 1, j = first[r2]; j < first[r2] + count[r2] && loads; ++j )
        loads = invisible(code[j]) || ((!strncmp(code[j] + strcspn(code[j], "\t"), "\tMOVE.L\t#", 9)
                                        || !strncmp(code[j] + strcspn(code[j], "\t"), "\tLEA\t", 5))
                                       && (comma = strrchr(code[j], ',')) && comma[1] == 'A' && comma[3] == '\n');
      if ( !loads )
        break;
    }
    if ( is_condition[q] || is_condition[r2] || !joinable[q + 1] || !count[q] || !count[r2] )
      continue;
    char name[INV_LINE];
    int bytes, result, helper_end = 0;
    for ( j = first[q] + count[q] - 1; j >= first[q] && (invisible(code[j]) || strstr(code[j], "\t.STK\t")); --j )
      ;
    for ( l = first[r2]; l < first[r2] + count[r2] && invisible(code[l]); ++l )
      ;
    if ( j >= first[q] && sscanf(code[j] + strcspn(code[j], "\t"), "\t%*[BJ]SR\t%255s", name) == 1 && inv_inst_helper(name, &bytes, &result)
         && result == -1 )
    {
      /* (an internal function's call ending the action: its destination the last pushed address, `PEA _g`) */
      const char *t;
      int i;
      for ( i = j - 1; i >= first[q] && (invisible(code[i]) || strstr(code[i], "\t.STK\t")); --i )
        ;
      if ( i < first[q] || !(t = strstr(code[i], "\tPEA\t")) || !strncmp(t + 5, "%-_998", 6) || !strncmp(t + 5, "{%-_998", 7) )
        continue;
      snprintf(stored, sizeof(stored), "%.*s", (int)strcspn(t + 5, "\n"), t + 5), helper_end = 1;
    }
    if ( !helper_end && (j < first[q] || !(comma = strrchr(code[j], ',')) || comma[1] == 'D' || comma[1] == 'A' || !strncmp(comma + 1, "-(A7)", 5)) )
      continue;
    if ( l >= first[r2] + count[r2] || !strstr(code[l], "\tMOVE.") )
      continue;
    if ( !helper_end )
      snprintf(stored, sizeof(stored), "%.*s", (int)strcspn(comma + 1, "\n"), comma + 1);
    if ( sscanf(strstr(code[l], "\tMOVE.") + 8, "\t%[^,]", source) != 1 )
      continue;
    if ( strcmp(source, stored) && !helper_end )
    {
      /* (an 8-byte assignment's two stores: the next action's first line moves the first half, the store before) */
      int i;
      for ( i = j - 1; i >= first[q] && invisible(code[i]); --i )
        ;
      if ( i < first[q] || !(comma = strrchr(code[i], ',')) )
        continue;
      snprintf(stored, sizeof(stored), "%.*s", (int)strcspn(comma + 1, "\n"), comma + 1);
      if ( strcmp(source, stored) )
        continue;
    }
    if ( strcmp(source, stored) )
      continue;
    for ( j = first[q]; j < first[q] + count[q] && m < 256; ++j )
      if ( !invisible(code[j]) && !strstr(code[j], "\t.STK\t") )
        snprintf(joined[m++], INV_LINE, "%s", code[j] + strcspn(code[j], "\t"));   /* (".STK": no bytes, no line of A0's) */
    cut = m;
    for ( j = first[q + 1]; j < first[r2] + count[r2] && m < 256; ++j )
      if ( code[j][0] != 1 && !invisible(code[j]) && !strstr(code[j], "\t.STK\t") )
        snprintf(joined[m++], INV_LINE, "%s", code[j] + strcspn(code[j], "\t"));
    ++chain_pairs;
    c = inv_split_calls_emissions(joined, m, declared, 0, ends, roles, 64);
    for ( j = 0; j < c && ends[j] != cut; ++j )
      ;
    if ( j < c )
      ++found;
    else
    {
      ++wrong;
      say("WRONG CHAIN SPLIT: the assignment before the one reading it again not an emission of its own\n");
      for ( j = 0; j < m; ++j )
        say(j == cut ? "  | " : "    "), say(joined[j]);
    }
  }
  for ( q = 0; wanted_readers >= 0 && q + 1 < regions; ++q )
  {
    /* (`@expect temporary_readers`: a run of opt_freq temporary loads (genblk's "(Loading)" note before each), the
       action after it: alloc_expression 00403754 inserts each load before its first reader (bb_acexp 004082c2), so the
       split of the loads and the action ends no emission inside the action) */
    int a = q, j, m = 0, cut, c, ends[64], roles[64], k2, inside = 0, at_end = 0;
    for ( ; a < regions && visible_lines(first[a], count[a]) == 1 && !is_condition[a] && (a == q || joinable[a]); ++a )
    {
      for ( j = first[a] - 1; j >= 0 && (code[j][0] == 1 || invisible(code[j])) && !strstr(code[j], "(Loading)"); --j )
        ;
      if ( j < 0 || !strstr(code[j], "(Loading)") )
        break;
    }
    if ( a == q || a >= regions || !joinable[a] || is_condition[a] || visible_lines(first[a], count[a]) < 2 )
      continue;
    for ( j = first[q]; j < first[a] + count[a] && m < 256; ++j )
      if ( code[j][0] != 1 && !invisible(code[j]) )
        snprintf(joined[m++], INV_LINE, "%s", code[j] + strcspn(code[j], "\t"));
    for ( cut = 0, j = first[q]; j < first[a]; ++j )
      cut += code[j][0] != 1 && !invisible(code[j]);
    if ( m - cut < 2 )
      continue;
    ++temporary_readers;
    c = inv_split_calls_emissions(joined, m, declared, 0, ends, roles, 64);
    for ( k2 = 0; k2 < c; ++k2 )
      inside += ends[k2] > cut && ends[k2] < m, at_end += ends[k2] == m;
    if ( !inside && at_end )
      ++found;
    else
    {
      ++wrong, say("WRONG TEMPORARY READER: an emission ends inside the action after the temporary loads\n");
      for ( k2 = 0; k2 < m; ++k2 )
        say(k2 == cut ? "  | " : "    "), say(joined[k2]);
    }
    q = a;
  }
  for ( q = 0; q + 1 < regions; ++q )
  {
    unsigned int read, written, read_parts, written_parts, reads = 0, whole, after;
    int j, m = 0, cut = -1, address_load, call, ends[64], roles[64], c, r;
    if ( !joinable[q + 1] && !(wanted_subexpression >= 0 && noted[q + 1]) )
      continue;
    for ( j = first[q]; j < first[q] + count[q] && m < 256; ++j )
      if ( !invisible(code[j]) )
        snprintf(joined[m++], INV_LINE, "%s", code[j]);
    cut = m;
    for ( j = first[q + 1]; j < first[q + 1] + count[q + 1] && m < 256; ++j )
      if ( !invisible(code[j]) )
      {
        inv_split_calls_line_registers(code[j], &read, &written, &read_parts, &written_parts, &address_load, &call);
        reads |= read;
        snprintf(joined[m++], INV_LINE, "%s", code[j]);
      }
    if ( !cut || cut == m )
      continue;
    inv_split_calls_line_registers(joined[cut - 1], &read, &written, &read_parts, &written_parts, &address_load, &call);
    whole = written & 0xff00;
    for ( r = 0; r < 8; ++r )
      if ( (written_parts >> 3 * r & 7) == 7 )
        whole |= 1u << r;
    for ( after = 0, j = first[q + 1] + count[q + 1]; wanted_temporary >= 0 && j < n; ++j )
      if ( code[j][0] != 1 && !invisible(code[j]) )
        inv_split_calls_line_registers(code[j], &read, &written, &read_parts, &written_parts, &address_load, &call), after |= read;
    inv_split_calls_bindings = after & 0x7cfc & ~declared;   /* (a temporary read after the pair: its binding live past it) */
    if ( wanted_subexpression >= 0 && !(whole & (declared | inv_split_calls_bindings) & reads) )
    {
      /* (`@expect subexpression_splits`: local_subexpressions 00475cc0's temporary, a register no note names, the
         second action reading it twice or more: its assignment an action of its own) */
      unsigned int twice = 0, once = 0;
      for ( j = first[q + 1]; j < first[q + 1] + count[q + 1]; ++j )
        if ( !invisible(code[j]) )
        {
          inv_split_calls_line_registers(code[j], &read, &written, &read_parts, &written_parts, &address_load, &call);
          twice |= once & read, once |= read;
        }
      if ( whole & twice & 0x3cfc & ~declared )
      {
        int k2;
        ++subexpression_pairs;
        inv_split_calls_bindings = 0;
        c = inv_split_calls_emissions(joined, m, declared, 0, ends, roles, 64);
        for ( k2 = 0; k2 < c && ends[k2] != cut; ++k2 )
          ;
        if ( k2 < c )
          ++found;
        else
        {
          ++wrong, say("WRONG SUBEXPRESSION SPLIT: a common subexpression's assignment not an emission of its own\n");
          for ( k2 = 0; k2 < m; ++k2 )
            say(k2 == cut ? "  | " : "    "), say(joined[k2]);
        }
      }
      continue;
    }
    if ( !joinable[q + 1] || !(whole & (declared | inv_split_calls_bindings) & reads) )
      continue;   /* (the first action's end no declared register (nor, with temporary_splits, a live temporary's) the second reads) */
    ++*(whole & declared & reads ? &pairs : &temporary_pairs);
    c = inv_split_calls_emissions(joined, m, declared, 0, ends, roles, 64);
    for ( j = 0; j < c && ends[j] != cut; ++j )
      ;
    if ( j < c )
      ++found;
    else
    {
      ++wrong;
      say("WRONG SPLIT: no emission ends after the first action's lines\n");
      for ( j = 0; j < m; ++j )
        say(j == cut ? "  | " : "    "), say(joined[j]);
    }
  }
}

/* genblk: the code with its markers from a child's run, then the real run.  O(the function) */
int __cdecl genblk_wrapper(void *first_block) __asm__("FUN_004479d4");
int __cdecl genblk_wrapper(void *first_block)
{
  const char *path = inv_inst_scratch_path("declared-split.s");
  int pid = fork(), status = -1, n = 0;
  FILE *in;
  if ( pid == 0 )
  {
    inv_inst_child_begin();
    marking = 1;
    asm_output = lib_fopen(path, "w");
    genblk_real(first_block);
    lib_fclose(asm_output);
    _exit(0);
  }
  waitpid(pid, &status, 0);
  in = status == 0 ? lib_fopen(path, "r") : 0;
  while ( in && n < DS_LINES && lib_fgets(code[n], INV_LINE, in) )
    ++n;
  if ( in )
    lib_fclose(in);
  ++functions;
  if ( n )
    check(n);
  return genblk_real(first_block);
}

/* the counts at the compiler's exit.  O(1) */
static void report(int status, void *argument)
{
  char text[320];
  (void)status, (void)argument;
  snprintf(text, sizeof(text), "declared splits: %d functions, %d action pairs ending at a declared register, %d at a temporary's, %d condition pairs, "
           "%d chained assignments, %d spill stores, %d conditions with a saved intermediate, %d nested pushes, %d common subexpressions, %d temporary readers, %d split there, %d not\n",
           functions, pairs, temporary_pairs, condition_pairs, chain_pairs, spill_cuts, wholes, nested_pushes, subexpression_pairs, temporary_readers,
           found, wrong);
  say(text);
  if ( wrong || (wanted_spill >= 0 && spill_cuts < wanted_spill) || (wanted_slots >= 0 && slot_wholes < wanted_slots)
       || (wanted_nested >= 0 && nested_pushes < wanted_nested) || (wanted_subexpression >= 0 && subexpression_pairs < wanted_subexpression)
       || (wanted_readers >= 0 && temporary_readers < wanted_readers)
       || (wanted_condition < 0 && wanted_temporary < 0 && wanted_chain < 0 && wanted_spill < 0 && wanted_whole < 0 && wanted_slots < 0 && wanted_nested < 0
           && wanted_subexpression < 0 && wanted_readers < 0 && wanted_junction < 0 && !pairs) || (wanted_chain >= 0 && chain_pairs < wanted_chain) || (wanted_condition >= 0 && condition_pairs < wanted_condition)
       || (wanted_temporary >= 0 && temporary_pairs < wanted_temporary) || (wanted_whole >= 0 && wholes < wanted_whole)
       || (wanted_junction >= 0 && junction_pairs < wanted_junction) )
    _exit(1);
}

/* the compiler on OPTIONS INPUT with the wrappers in place.  O(the compilation) */
int test_main(int argc, const char **argv, const char **envp) __asm__("FUN_00418282");
int test_main(int argc, const char **argv, const char **envp)
{
  const char *compile[3];
  (void)argc;
  on_exit(report, 0);
  {
    /* (the input's `@expect condition_splits <n>`, `@expect temporary_splits <n>`) */
    static char line[512];
    FILE *f = fopen(argv[2], "r");
    const char *at;
    while ( f && fgets(line, sizeof(line), f) )
      if ( (at = strstr(line, "@expect condition_splits ")) )
        wanted_condition = (int)strtol(at + 25, 0, 10);
      else if ( (at = strstr(line, "@expect temporary_splits ")) )
        wanted_temporary = (int)strtol(at + 25, 0, 10);
      else if ( (at = strstr(line, "@expect chain_splits ")) )
        wanted_chain = (int)strtol(at + 21, 0, 10);
      else if ( (at = strstr(line, "@expect junction_splits ")) )
        wanted_junction = (int)strtol(at + 24, 0, 10);
      else if ( (at = strstr(line, "@expect temporary_readers ")) )
        wanted_readers = (int)strtol(at + 26, 0, 10);
      else if ( (at = strstr(line, "@expect subexpression_splits ")) )
        wanted_subexpression = (int)strtol(at + 29, 0, 10);
      else if ( (at = strstr(line, "@expect nested_pushes ")) )
        wanted_nested = (int)strtol(at + 22, 0, 10);
      else if ( (at = strstr(line, "@expect slot_wholes ")) )
        wanted_slots = (int)strtol(at + 20, 0, 10);
      else if ( (at = strstr(line, "@expect spill_splits ")) )
        wanted_spill = (int)strtol(at + 21, 0, 10);
      else if ( (at = strstr(line, "@expect condition_whole ")) )
        wanted_whole = (int)strtol(at + 24, 0, 10);
    if ( f )
      fclose(f);
  }
  compile[0] = "cc68000";
  compile[1] = argv[1];
  compile[2] = argv[2];
  return named_sds_main(3, compile, envp);
}
