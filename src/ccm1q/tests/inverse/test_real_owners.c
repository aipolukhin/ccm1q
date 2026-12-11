/* inv_alloc_register_binding_owners on the real functions of a compilation (the generating direction, Phase 12 task 12).

   The truth: the allocator itself.  Each function's final text (dofunc 00445424's peepholer output, captured) carries
   the compiler's own binding notes ("; D7 <- i", "; dead <- i": the register a variable's binding holds from that line
   on, add_home_reg 00409798's notes).  From the code alone, as the core has
   SDS debug records's lines, the input is built the core's way: the instruction lines; the statements the blocks A0's code shows
   (a referenced label starts one, a branch, jump or return ends one) and their flow; per register the variables
   declared in it, one record each (as SDS debug records's .dcl and the compiler's `.S r,0x61,...` records: not one per piece;
   an unreferenced variable's `.S 0,0x66` a D0 record, as SDS debug records's converter writes it), their sizes
   (backend_type_class's size of the declared type) and whether a parameter (a frame note `%+`).  Every web the inverse
   gives an owner is checked against the note in force at its first line, a wrong one counted apart when the two
   variables' types differ (a same-typed swap keeps the code).  A measurement of the owners' rules; the input's
   `@expect owners_wrong <n>`, when it has one, is the most wrong owners allowed (exit 1 above it); `@expect owners_folded
   <n>` the fewest webs rule 10 gives a substituted local (fold_constants 004436fc's: its note `unused`, the register's
   at the load an opt_freq temporary), `@expect owners_folded_most <n>` the most (an unreferenced local beside a
   temporary: the notes the same, the source's); `@expect owners_line_notes any` checks every line of a web against
   the note in force there; `@expect owners_forced_notes any` gives each rule 6 tie the note's variable (the core's
   choices read back from the allocation's order) and checks the owners follow it; `@expect frame_webs <n>` the fewest webs of temporary-area slots several variables' bindings
   share (inv_opt_freq_frame_webs against add_location_life's notes "%-_998-N(A7) <- name") checked, none wrong.
   `@expect owners_merged_tail <n>` the fewest lines of opt_tail's tails taken back as the core does (its copies)
   checked to read their first copy's web, none in another.  `@expect owners_records_open <n>` the fewest registers
   checked under the lossy reading RECORDS_OPEN (an unreferenced variable's further record given no web);
   `@expect owners_records_open_temporary <n>` the fewest opt_freq temporaries' webs kept temporaries under it;
   `@expect fold_dead_constant <c>` a dead constant assignment of c read back from the temporaries' load order.
   `@expect frame_scopes <n>` the fewest block-scoped records over overlapping homes given a block, none over another's.
   `@expect return_tails <n>` the fewest return statements found that opt_tail's merged copies' branches reach.
   `@expect owners_records_open_asked <n>` the fewest functions whose owners ask the reading RECORDS_OPEN (rule 5's
   webs, rule 5c's narrowed ones).  `@expect owners_scope_block <n>` the fewest asm functions' unreferenced locals whose block read back from their
   register (inv_alloc_reg_scope_generate) holds their note.
   Usage: test_real_owners OPTIONS INPUT */
#include "ccm1q_raw.h"
#include "inverse.h"
extern int named_sds_main(int argc, const char **argv, const char **envp) __asm__("named_sds_main");
extern FILE *asm_output __asm__("DAT_004a26c0");
extern FILE *final_output __asm__("DAT_004a26bc");   /* (dofunc's final stream: the peepholer's output) */
extern FILE *__cdecl lib_fopen(const char *name, const char *mode) __asm__("FUN_00497720");
extern int __cdecl lib_fclose(FILE *stream) __asm__("FUN_00498b60");
extern char *__cdecl lib_fgets(char *buffer, int size, FILE *stream) __asm__("_fgets");
int write(int fd, const void *buffer, unsigned int size);
int on_exit(void (*function)(int, void *), void *argument);
void _exit(int code);
char *getenv(const char *name);
FILE *fopen(const char *path, const char *mode);
int fclose(FILE *stream);
char *fgets(char *buffer, int size, FILE *stream);

#define OW_TEXT 20000
static char text[OW_TEXT][INV_LINE];
static char lines[INV_OWNER_LINES][INV_LINE], labels[INV_OWNER_STATEMENTS][64], names[INV_OWNER_VARIABLES][64];
static int first[INV_OWNER_STATEMENTS + 1], successors[2 * INV_OWNER_STATEMENTS], truth_line[INV_OWNER_LINES][16];
static int def_web[INV_OWNER_LINES * 16], use_web[INV_OWNER_LINES * 16];
static InvOwnerVariable variables[INV_OWNER_VARIABLES];
static InvOwnerInput in;
static InvOwnerResult out;
static int functions, webs_checked, wrong, typed_wrong, relevant_wrong, allowed_wrong = -1;
static int line_notes = 0;
static int home[INV_OWNER_VARIABLES];   /* (`@expect owners_pieces`: a variable's first note's register) */
static char wanted_dead_variable[64];   /* (`@expect fold_dead_variable <name>`) */
static char forced_dead_variable[64];   /* (`@expect fold_dead_forced <name>`: the reading P12_DEAD_CHOICE given that variable) */
static int pieces_mode = 0;    /* (`@expect owners_pieces <n>`: a variable's notes outside its home register read as the
                                  core reads SDS debug records's repeated name: n records there (CONVERT lists a range at each event
                                  it spans), a piece `name_r_k` each (InvOwnerVariable.source, the core's ALIAS rows),
                                  declared before the variables as the core's DECL rows give them) */
static int forced_notes = 0;   /* (`@expect owners_forced_notes any`: rule 6's ties given the notes' variables) */   /* (`@expect owners_line_notes any`: every line of a web checked, not its first alone) */
static int owner_temps_seen, owner_temps_wrong, wanted_owner_temps = -1;   /* (an opt_freq temporary's load into a register
                                                                         a record names, its web the owners' no variable's:
                                                                         its own action, split_calls_owner_temporary) */
static int pairs_seen, pairs_wrong, wanted_pairs = -1;   /* (D1's / A1's shifted temporary's load with D0 / A0 shifted too: its
                                                            own action, split_calls_shifted_pair) */
static int shifted_seen, shifted_wrong, wanted_shifted = -1;   /* (D0 / A0 given an opt_freq temporary by the output's
                                                                   shift: inv_split_calls_shifted_registers' second) */
static int kinds[INV_OWNER_VARIABLES];   /* (a variable's declared kind, -1 unknown) */
#define OW_SLOTS 16
static int slot_offset[OW_SLOTS], slot_bindings[OW_SLOTS], slot_current[OW_SLOTS], slot_count;   /* (the frame notes' slots:
                                                                   the variable each holds, its bindings counted) */
static short truth_slot[INV_OWNER_LINES][OW_SLOTS];
static int frame_webs_checked, frame_wrong, wanted_frame_webs = -1, frame_mixed_checked, wanted_frame_mixed = -1;
static int slot_size[OW_SLOTS], slot_records[OW_SLOTS];   /* (a slot's widest record and its records) */
static char source_start[INV_OWNER_LINES];   /* (a line a line label `_8n` precedes: a source statement's first, as SDS debug records's
                                               line records cut the core's statements) */
static int unused_note[INV_OWNER_VARIABLES], folded, wanted_folded = -1, most_folded = -1;   /* (rule 10's webs: the owner's note `unused`, the
                                                                             register's at the load an opt_freq temporary) */

static void say(const char *s)
{
  write(2, s, strlen(s));
}

/* (whether the web's code depends on which of two variables owns it: an operation on register r at the variable's own
   width whose instruction depends on its signedness or its size: a comparison or a test of r and the branch after it
   (signed or unsigned), a copy of r extended or zero-extended, divided or shifted right; or, the sizes differing, a
   sized write of r (not MOVEQ).  An operation at another width is a cast's, alike for both.  O(the web's lines)) */
static int code_depends(int from, int to, int r, int size_a, int size_b)
{
  static const char *const branches[] = {"\tBLT\t", "\tBGE\t", "\tBGT\t", "\tBLE\t", "\tBLO\t", "\tBHS\t", "\tBHI\t", "\tBLS\t"};
  char reg[4], op[16], args[64], sz;
  int g, k;
  snprintf(reg, sizeof(reg), "%c%d", r < 8 ? 'D' : 'A', r & 7);
  for ( g = from; g <= to && g < in.lines; ++g )
  {
    int width;
    if ( sscanf(lines[g], "\t%15[^.\t].%c\t%63s", op, &sz, args) != 3 || !strstr(args, reg) || strchr(args, '(') )
      continue;
    width = sz == 'B' ? 1 : sz == 'W' ? 2 : sz == 'L' ? 4 : 0;
    if ( size_a != size_b && width && strcmp(op, "MOVEQ") && (!strcmp(op, "CLR") || !strcmp(op, "NEG") || !strcmp(op, "NOT")
                                                               || !strcmp(strchr(args, ',') ? strchr(args, ',') + 1 : "", reg)) )
      return 1;   /* (a write of r at a width: its size; a read at a narrower width is a cast's, alike for both) */
    if ( width != size_a )
      continue;
    if ( (!strcmp(op, "CMP") || !strcmp(op, "TST")) && g + 1 < in.lines )
      for ( k = 0; k < (width == 4 ? 4 : 8); ++k )
        if ( !strncmp(lines[g + 1], branches[k], 5) )
          return 1;   /* (a long's unsigned branch is the other operand's too: alike for both, `i < u`) */
    if ( !strcmp(op, "MOVE") && g + 1 < in.lines && args[0] == reg[0] && args[1] == reg[1] && args[2] == ','
         && (!strncmp(lines[g + 1], "\tEXT", 4) || !strncmp(lines[g + 1], "\tDIV", 4) || !strncmp(lines[g + 1], "\tASR", 4)
             || !strncmp(lines[g + 1], "\tLSR", 4) || (g > 0 && (!strncmp(lines[g - 1], "\tMOVEQ.L\t#0,", 12) || !strncmp(lines[g - 1], "\tCLR", 4)))) )
      return 1;
  }
  return 0;
}

/* (a register's number from its name "D0".."A7", -1 none.  O(1)) */
static int register_number(const char *name)
{
  return (name[0] == 'D' || name[0] == 'A') && name[1] >= '0' && name[1] <= '7' && !name[2] ? (name[0] == 'A') * 8 + name[1] - '0' : -1;
}

/* (a variable's index by name, a new one in first-note order with its declared size.  O(variables)) */
static int variable_of(const char *name)
{
  int v, entries[8];
  for ( v = 0; v < in.variables; ++v )
    if ( !strcmp(names[v], name) )
      return v;
  if ( in.variables >= INV_OWNER_VARIABLES )
    return -1;
  v = in.variables++;
  snprintf(names[v], sizeof(names[v]), "%s", name);
  memset(&variables[v], 0, sizeof(variables[v]));
  variables[v].name = names[v], variables[v].declared = 0x7fff0000 + v, variables[v].kind = -1;
  variables[v].source = -1;
  kinds[v] = -1, unused_note[v] = 0, home[v] = -1;
  if ( inv_ccm_symbol_text_entries(name, entries, 8) > 0 )
  {
    int kind = inv_inst_type_kind((const InvType *)(entries[0] + 24));
    variables[v].size = kind >= 0 ? inv_inst_kind_signature(kind) >> 8 : 0;
    variables[v].kind = kind;
    variables[v].declared = entries[0] & 0x7fffffff;   /* (the symbol's record: the table's entries are made in the
                                                          declarations' order, as SDS debug records's DECL rows give it) */
    kinds[v] = kind;
  }
  return v;
}

/* (the variable a piece is of, the variable itself else.  O(1)) */
static int base_variable(int v)
{
  return v >= 0 && variables[v].source >= 0 ? variables[v].source : v;
}

/* (`@expect owners_pieces <n>`: v's pieces in register r, the n records' (new the first time: v's size and kind,
   declared before every variable), each a candidate of r; the first returned.  O(n x variables)) */
static int piece_of(int v, int r)
{
  char piece[80];
  int p, first = -1, k, c;
  for ( k = 1; k <= pieces_mode; ++k )
  {
    snprintf(piece, sizeof(piece), "%s_%d_%d", names[v], r, k);
    if ( (p = variable_of(piece)) < 0 )
      return first;
    if ( variables[p].source < 0 )
    {
      variables[p].size = variables[v].size, variables[p].kind = kinds[p] = kinds[v];
      variables[p].declared = r * 4096 + v * 16 + k, variables[p].source = v;   /* (by register, variable, record) */
    }
    for ( c = 0; c < in.counts[r] && in.candidates[r][c] != p; ++c )
      ;
    if ( c == in.counts[r] && c < 32 )
      in.candidates[r][in.counts[r]++] = p, in.registers |= 1u << r;
    first = first < 0 ? p : first;
  }
  return first;
}

/* (labels ordered for bsearch: a statement's label, its index) */
static int by_label(const void *a, const void *b)
{
  return strcmp(labels[*(const int *)a], labels[*(const int *)b]);
}

/* (variables by their declarations' order: the symbol records'.  O(1)) */
static int by_declared(const void *a, const void *b)
{
  int x = variables[*(const int *)a].declared, y = variables[*(const int *)b].declared;
  return (x > y) - (x < y);
}

/* `@expect frame_scopes <n>`: block-scoped locals whose frame homes overlap at mixed offsets (a double at -8 and a float
   at -4, the recorded example's): inv_opt_freq_frame_scopes' blocks against add_location_life's notes.  At least n
   records given a block; at each statement mentioning a record's slot under its note, no record of another home over
   those bytes in its block (a block over them moves the record's home, allocate_frame_slot 00434378).
   O(lines x slots x records + the inverse's cost) */
static int scopes_checked, scopes_wrong, wanted_scopes = -1;
static void frame_scopes_check(const InvOwnerInput *source, const int *cut)
{
  static char active[64 * INV_OWNER_STATEMENTS];
  static int record_of[INV_OWNER_VARIABLES];
  int record[64], offset[64], size[64], firsts[64], lasts[64], n = 0, i, j, k, q, t, o, mixed = 0;
  char text_of[32], row[200];
  memset(record_of, 0xff, sizeof(record_of));
  for ( j = 0; j < source->lines; ++j )
    for ( q = 0; q < slot_count; ++q )
      if ( (t = truth_slot[j][q]) >= 0 && record_of[t] < 0 && variables[t].size > 0 && n < 64 )
        record_of[t] = 0, record[n++] = t;
  qsort(record, (unsigned int)n, sizeof(int), by_declared);   /* (the records in the declarations' order: SDS debug records's rows) */
  for ( i = 0; i < n; ++i )
  {
    record_of[record[i]] = i, size[i] = variables[record[i]].size;
    for ( j = 0; j < source->lines; ++j )
      for ( q = 0; q < slot_count; ++q )
        if ( truth_slot[j][q] == record[i] )
          offset[i] = slot_offset[q];
  }
  for ( i = 0; i < n; ++i )
    for ( o = 0; o < n; ++o )
      mixed |= o != i && offset[o] != offset[i] && -offset[i] < -offset[o] + size[o] && -offset[o] < -offset[i] + size[i];
  if ( !mixed )
    return;
  scopes_checked += inv_opt_freq_frame_scopes(source, n, offset, size, firsts, lasts, active);
  for ( k = 0; k < source->statements; ++k )
    for ( j = cut[k]; j < cut[k + 1]; ++j )
      for ( q = 0; q < slot_count; ++q )
      {
        snprintf(text_of, sizeof(text_of), slot_offset[q] < 10 ? "%%-_998-%d(" : "%%-_998-0x%X(", slot_offset[q]);
        if ( (t = truth_slot[j][q]) < 0 || record_of[t] < 0 || !strstr(lines[j], text_of) )
          continue;
        i = record_of[t];
        for ( o = 0; o < n; ++o )
          if ( (offset[o] != offset[i] || size[o] != size[i]) && -offset[i] < -offset[o] + size[o] && -offset[o] < -offset[i] + size[i]
               && active[o * source->statements + k] )
            snprintf(row, sizeof(row), "WRONG FRAME SCOPE statement %d line %d: %s's slot under its note, %s's block over it\n", k, j,
                     names[t], names[record[o]]), say(row), ++scopes_wrong;
      }
}

/* the temporary area's slots two or more variables' bindings share: inv_opt_freq_frame_webs against the notes (as
   many webs as bindings; at each statement of a web, the note in force there its record's, the records in the
   declarations' order; a statement mentioning the slot under a variable's note a web's).  O(slots x (lines + statements + variables log variables)) */
static void frame_check(int s, int g)
{
  static int owner[INV_OWNER_STATEMENTS], seen[INV_OWNER_VARIABLES], cut[INV_OWNER_STATEMENTS + 1], flow[2 * INV_OWNER_STATEMENTS];
  static char cut_labels[INV_OWNER_STATEMENTS][64];
  InvOwnerInput source;
  int q, k, j, m, size, webs, t, records[INV_OWNER_VARIABLES], test_statement = 0, after_jump = 0;
  char row[200], text_of[32];
  /* (the core's statements: a source line's (its line label), a jump label's, the one after a branch; not the owners'
     cut after each call) */
  for ( j = k = 0; j < g && k < INV_OWNER_STATEMENTS; ++j )
  {
    const char *label = "";
    for ( ; test_statement < s && first[test_statement] <= j; ++test_statement )
      if ( first[test_statement] == j && labels[test_statement][0] )
        label = labels[test_statement];   /* (a jump label at the line) */
    if ( j == 0 || source_start[j] || label[0] || after_jump )
      snprintf(cut_labels[k], 64, "%s", label), cut[k++] = j;
    after_jump = lines[j][1] == 'B' && strncmp(lines[j], "\tBSR", 4) && strncmp(lines[j], "\tBTST", 5) && strncmp(lines[j], "\tBCLR", 5)
                 && strncmp(lines[j], "\tBSET", 5) && strncmp(lines[j], "\tBCHG", 5);
    after_jump |= !strncmp(lines[j], "\tJMP", 4) || !strncmp(lines[j], "\tRT", 3);
  }
  cut[k] = g;
  source = in, source.statements = k, source.first = cut, source.successors = flow;
  inv_lines_statement_flow(lines, cut, k, (const char (*)[64])cut_labels, flow);
  for ( q = 0; q < slot_count; ++q )
  {
    /* (each slot's records and widest size, for inv_opt_freq_frame_webs_wanted) */
    memset(seen, 0, sizeof(seen));
    for ( j = slot_records[q] = slot_size[q] = 0; j < g; ++j )
      if ( (t = truth_slot[j][q]) >= 0 && !seen[t] )
        seen[t] = 1, ++slot_records[q], slot_size[q] = variables[t].size > slot_size[q] ? variables[t].size : slot_size[q];
  }
  for ( q = 0; q < slot_count; ++q )
  {
    int need = inv_opt_freq_frame_webs_wanted(slot_offset, slot_size, slot_records, slot_count, q);
    memset(seen, 0, sizeof(seen));
    for ( j = m = size = 0; j < g; ++j )
      if ( (t = truth_slot[j][q]) >= 0 && !seen[t] )
        seen[t] = 1, records[m++] = t, size = variables[t].size > size ? variables[t].size : size;
    if ( !need || !m )
      continue;
    qsort(records, (unsigned int)m, sizeof(int), by_declared);
    webs = inv_opt_freq_frame_webs(&source, slot_offset[q], size ? size : 4, need == 1 ? -m : m, owner);
    frame_webs_checked += webs;
    frame_mixed_checked += need == 1 ? webs : 0;   /* (`@expect frame_webs_mixed <n>`: a slot another offset's overlaps) */
    for ( k = 0; k < source.statements && getenv("OW_TRACE"); ++k )
      snprintf(row, sizeof(row), "  FW slot %d statement %d lines %d-%d owner %d: %s", slot_offset[q], k, cut[k], cut[k + 1] - 1, owner[k],
               cut[k + 1] > cut[k] ? lines[cut[k]] : "\n"), say(row);   /* (diagnostics: the webs' records per statement) */
    if ( need != 1 && webs != slot_bindings[q] )   /* (a slot another offset's overlaps: one record, its statements its
                                                        own; a definition reaching another life's uses joins them) */
      snprintf(row, sizeof(row), "WRONG FRAME WEBS slot %d: %d webs, %d bindings\n", slot_offset[q], webs, slot_bindings[q]), say(row), ++frame_wrong;
    snprintf(text_of, sizeof(text_of), slot_offset[q] < 10 ? "%%-_998-%d(" : "%%-_998-0x%X(", slot_offset[q]);
    for ( k = 0; k < source.statements && (need == 1 || webs == slot_bindings[q]); ++k )
    {
      int truth = -1, mixed = 0, mentioned = 0;
      for ( j = cut[k]; j < cut[k + 1]; ++j )
        mentioned |= truth_slot[j][q] >= 0 && strstr(lines[j], text_of) != 0;
      if ( owner[k] < 0 && mentioned )
        snprintf(row, sizeof(row), "WRONG FRAME UNOWNED slot %d statement %d: a binding's line, no record\n", slot_offset[q], k), say(row), ++frame_wrong;
      if ( owner[k] < 0 )
        continue;
      for ( j = cut[k]; j < cut[k + 1]; ++j )
        if ( (t = truth_slot[j][q]) >= 0 )
          mixed |= truth >= 0 && truth != t, truth = t;
      if ( !mixed && truth >= 0 && records[owner[k]] != truth )
        snprintf(row, sizeof(row), "WRONG FRAME OWNER slot %d statement %d: %s, the note %s\n", slot_offset[q], k, names[records[owner[k]]], names[truth]),
          say(row), ++frame_wrong;
    }
  }
  if ( wanted_scopes >= 0 )
    frame_scopes_check(&source, cut);
}

/* `@expect return_tails <n>`: opt_tail 0047d3a0's merged return copies.  split_tail 0047d9bd wrapped (its calls the
   forward's new branch points); in a function where it ran, inv_opt_tail_return_tails over the code's statements (the
   epilogue's empty statements taken off: a branch to its label the exit) finds the return statements branches reach;
   at least n found in such functions (where no split ran a found one would be a goto's: the lossy point).
   O(statements log statements + lines) */
static int tail_splits, tails_found, tails_checked, wanted_tails = -1;
extern int __cdecl split_tail_real(int block, int count) __asm__("FUN_0047d9bd_real");
int __cdecl split_tail_wrapper(int block, int count) __asm__("FUN_0047d9bd");
int __cdecl split_tail_wrapper(int block, int count)
{
  ++tail_splits;
  return split_tail_real(block, count);
}
/* (the check of one function.  O(statements log statements + lines)) */
static void return_tails_check(int s, int g)
{
  static int flow[2 * INV_OWNER_STATEMENTS], tails[INV_OWNER_STATEMENTS];
  InvOwnerInput source = in;
  int n = s;
  if ( !tail_splits )
    return;
  while ( n > 0 && first[n - 1] == first[n] )
    --n;   /* (the epilogue's statements: no lines, their labels the exit's) */
  inv_lines_statement_flow(lines, first, n, (const char (*)[64])labels, flow);
  source.statements = n, source.successors = flow, source.lines = g;
  ++tails_checked, tails_found += inv_opt_tail_return_tails(&source, tails);
}

/* the function's input built from its code, the owners deduced, each web against the notes.  O(lines x 16 + the
   inverse's cost) */
static unsigned int temp_second;
static int loading[INV_OWNER_LINES];   /* (a line a "(temp n) ... (Loading)" note precedes: its register + 1) */

/* `@expect owners_records_open <n>`: the lossy reading RECORDS_OPEN (records_open: rule 5 off).  An unreferenced
   variable (its note `unused`, the compiler's `.S 0,0x66`) is given as a further record of a register whose webs one
   variable owns (SDS debug records's record of a variable whose web the code no longer shows); under the reading it owns none
   of them, each web the note's variable.  At least n such registers checked, none wrong.  O(the owners') */
static int open_checked, open_wrong, wanted_open = -1;
static InvOwnerInput open_in;
static InvOwnerResult open_out;
static int open_def[INV_OWNER_LINES * 16], open_use[INV_OWNER_LINES * 16];
static void records_open_check(void)
{
  int r, u, w, k;
  for ( u = 0; u < in.variables && !unused_note[u]; ++u )
    ;
  if ( u >= in.variables )
    return;
  for ( r = 1; r < 16; ++r )
  {
    if ( !(in.registers >> r & 1) || in.counts[r] != 1 || in.candidates[r][0] == u )
      continue;
    open_in = in, open_in.records_open = 1, open_in.forced = 0;
    open_in.candidates[r][open_in.counts[r]++] = u;
    open_out.def_web = open_def, open_out.use_web = open_use;
    if ( inv_alloc_register_binding_owners(&open_in, &open_out) < 0 )
      continue;
    for ( w = k = 0; w < open_out.webs; ++w )
      k += open_out.web_register[w] == r && open_out.web_owner[w] == u;
    ++open_checked;
    if ( k )
      ++open_wrong, say("WRONG RECORDS OPEN: the unreferenced record given a web\n");
  }
}

/* `@expect owners_records_open_temporary <n>`: rule 0 under the reading RECORDS_OPEN (records_open).  The unreferenced
   variable is given as a further record of each data register that has an opt_freq temporary's web (its first line a
   "(temp n) = c (Loading)" note's, loading[]) and a variable's: rule 5's count then gives the temporary's web a record;
   under the reading the web stays the temporary's (owner -2).  At least n such webs checked, none wrong.  O(the owners'
   per register) */
static int temp_open_checked, temp_open_wrong, wanted_temp_open = -1;
static void records_open_temporary_check(void)
{
  int r, u, w;
  for ( u = 0; u < in.variables && !unused_note[u]; ++u )
    ;
  if ( u >= in.variables )
    return;
  for ( r = 0; r < 8; ++r )
  {
    if ( !(in.registers >> r & 1) || in.counts[r] < 1 )
      continue;
    open_in = in, open_in.records_open = 1, open_in.forced = 0;
    open_in.candidates[r][open_in.counts[r]++] = u;
    open_out.def_web = open_def, open_out.use_web = open_use;
    if ( inv_alloc_register_binding_owners(&open_in, &open_out) < 0 )
      continue;
    for ( w = 0; w < open_out.webs; ++w )
      if ( open_out.web_register[w] == r && loading[open_out.web_first[w]] == r + 1 )
      {
        ++temp_open_checked;
        if ( open_out.web_owner[w] != -2 )
          ++temp_open_wrong, say("WRONG RECORDS OPEN TEMPORARY: an opt_freq temporary's web given a record\n");
      }
  }
}

/* `@expect owners_scope_block <n>`: an asm function's unreferenced local (a register's record whose variable owns no web
   under the reading RECORDS_OPEN, rule 6's ties given the notes' variables) placed by inv_alloc_reg_scope_generate (the
   registers the webs hold at each statement, a web's lines from its first to its last): a run read back holds a line where the variable's note `; Dn <- v` is in force
   (alloc_reg_scope 00403013's home over its block): one of the runs, the family (the core takes them in the
   declarations' order; any gives the register).  At least n variables checked, none wrong.  O(the owners' + lines +
   webs x statements) */
static int scope_checked, scope_wrong, wanted_scope = -1;
static int asked, wanted_asked = -1;   /* (functions whose RECORDS_OPEN count is above 0: rule 5's webs, 5c's narrowed) */
static void scope_block_check(int s, int n)
{
  static unsigned int taken[INV_OWNER_STATEMENTS];
  static int line_statement[INV_OWNER_LINES];
  static char owned[INV_OWNER_VARIABLES];
  int k, w, r, v, q, a, b, j, asm_line = 0;
  for ( q = 0; q < n; ++q )
    asm_line |= text[q][0] == ' ';   /* (the final text's inline assembly line: has_inline_asm) */
  open_in = in, open_in.records_open = 1, open_in.forced = 0;
  open_out.def_web = open_def, open_out.use_web = open_use;
  if ( !asm_line || inv_alloc_register_binding_owners(&open_in, &open_out) < 0 )
    return;
  for ( w = 0; w < open_out.webs && open_in.forced < 64; ++w )
    if ( open_out.web_rule[w] == 6 && truth_line[open_out.web_first[w]][open_out.web_register[w]] >= 0 )
      open_in.forced_register[open_in.forced] = open_out.web_register[w], open_in.forced_line[open_in.forced] = open_out.web_first[w],
      open_in.forced_variable[open_in.forced++] = truth_line[open_out.web_first[w]][open_out.web_register[w]];
  if ( open_in.forced && inv_alloc_register_binding_owners(&open_in, &open_out) < 0 )
    return;
  memset(taken, 0, sizeof(taken)), memset(owned, 0, sizeof(owned));
  for ( k = 0; k < s; ++k )
    for ( q = first[k]; q < first[k + 1]; ++q )
      line_statement[q] = k;
  for ( w = 0; w < open_out.webs; ++w )
  {
    if ( open_out.web_owner[w] >= 0 )
      owned[open_out.web_owner[w]] = 1;
    for ( k = line_statement[open_out.web_first[w]]; k <= line_statement[open_out.web_last[w]]; ++k )
      taken[k] |= 1u << open_out.web_register[w];
  }
  for ( v = 0; v < in.variables; ++v )
    for ( r = 1; r < 16; ++r )
      for ( k = 0; k < in.counts[r]; ++k )
      {
        int hit = 0;
        if ( in.candidates[r][k] != v || owned[v] || unused_note[v] || kinds[v] < 0 )
          continue;
        ++scope_checked;
        for ( j = 0; !hit && inv_alloc_reg_scope_generate(inv_inst_kind_class(kinds[v]), r, taken, s, j, &a, &b); ++j )
          for ( q = first[a]; q < first[b + 1] && !hit; ++q )
            hit = truth_line[q][r] == v;   /* (the family: any run gives the register and the code, lossy_rules.md) */
        if ( !hit )
          ++scope_wrong, say("WRONG SCOPE BLOCK: "), say(names[v]), say("\n");
      }
}

/* `@expect fold_dead_constant <c>`: fold_constants' dead constant assignment (inv_fold_constants_dead_constants) read
   back from the allocation's load order; the input assigns c to a local nothing reads before the statements that read
   c (its owner made first): some function's finding the constant c, its variable one the input declares owning no web.
   O(the inverse's) */
static unsigned int wanted_dead = 0;
static int dead_found, dead_wanted_set;
static void dead_constant_check(void)
{
  int variable[8], n, k;
  unsigned int value[8];
  memset(inv_fold_constants_dead_forced, -1, sizeof(inv_fold_constants_dead_forced));
  for ( k = 0; forced_dead_variable[0] && k < in.variables; ++k )
    if ( !strcmp(names[k], forced_dead_variable) )
      inv_fold_constants_dead_forced[0] = k;
  n = inv_fold_constants_dead_constants(&in, &out, 0, 0, variable, value, 8);
  for ( k = 0; k < n; ++k )
    dead_found += value[k] == wanted_dead && (!wanted_dead_variable[0] || !strcmp(names[base_variable(variable[k])], wanted_dead_variable));
}

/* the statements' flow: a statement falls into the next unless its last line is a BRA, JMP or return; a branch's
   target is the statement its label starts (bsearch over the labels in order).  O(statements log labels) */
static void statement_flow(char (*ls)[INV_LINE], const int *fs, int ns, const int *order, int nlabels, int *succ)
{
  int k;
  for ( k = 0; k < ns; ++k )
  {
    const char *last = fs[k + 1] > fs[k] ? ls[fs[k + 1] - 1] : "";
    char op[16], target[64];
    int c = -1;
    succ[2 * k] = !strncmp(last, "\tBRA", 4) || !strncmp(last, "\tJMP", 4) || !strncmp(last, "\tRT", 3) || k + 1 >= ns ? -1 : k + 1;
    succ[2 * k + 1] = -1;
    if ( sscanf(last, "\t%15s %63s", op, target) == 2 && op[0] == 'B' && strcmp(op, "BSR") )
    {
      const int *hit;
      snprintf(labels[INV_OWNER_STATEMENTS - 1], 64, "%s", target);
      c = INV_OWNER_STATEMENTS - 1;
      if ( (hit = bsearch(&c, order, (unsigned int)nlabels, sizeof(int), by_label)) )
        succ[2 * k + 1] = *hit;
    }
  }
}

/* `@expect owners_merged_tail <n>`: opt_tail 0047d3a0's tails taken back as the core does (inv_opt_tail_generate, the
   tail's block to tail_end; inv_opt_tail_generate_rows: a tail's lines before its predecessor's jump, or after its last
   line when it falls, the tail's own lines out, the predecessor's jump gone when the tail ends in its own), each copy's
   line copy_of the first copy's
   (the core's tail_copies); the owners again: every copy's register in the first copy's web (rule 1t,
   owners_merged_tail: one variable, the note's at the line copied, a same-typed swap of the owners keeping the code).
   At least n copied lines checked, none wrong.  O(lines + the owners') */
static int merged_checked, merged_wrong, wanted_merged = -1;
static char mlines[INV_OWNER_LINES][INV_LINE];
static int mfirst[INV_OWNER_STATEMENTS + 1], msucc[2 * INV_OWNER_STATEMENTS], mcopy[INV_OWNER_LINES], morig[INV_OWNER_LINES];
static int mdef[INV_OWNER_LINES * 16], muse[INV_OWNER_LINES * 16];
static InvOwnerInput min_;
static InvOwnerResult mout;
static void merged_check(int s, const int *order, int nlabels)
{
  static int tail_of[INV_OWNER_STATEMENTS], tail_end[INV_OWNER_STATEMENTS], emptied[INV_OWNER_STATEMENTS], seen[INV_OWNER_LINES];
  int k, q, n = 0, cc, r, u;
  char label[64];
  if ( inv_opt_tail_generate(&in, (const char (*)[64])labels, tail_of, tail_end) <= 0 )
    return;
  memset(emptied, 0, sizeof(int) * (unsigned int)s), memset(seen, 0xff, sizeof(int) * (unsigned int)in.lines);
  for ( k = 0; k < s; ++k )
    for ( u = tail_of[k]; tail_of[k] >= 0 && u <= tail_end[tail_of[k]]; ++u )
      emptied[u] = 1;
  for ( k = 0; k < s && n < INV_OWNER_LINES - 64; ++k )
  {
    int last = first[k + 1] - 1, t = tail_of[k], jumps = last >= first[k] && inv_lines_branch(lines[last], &cc, label) && cc == 11, own = 0;
    mfirst[k] = n;
    for ( q = first[k]; !emptied[k] && q < first[k + 1] - (t >= 0 && jumps); ++q )
      snprintf(mlines[n], INV_LINE, "%s", lines[q]), mcopy[n] = -1, morig[n++] = q;
    if ( t < 0 )
      continue;
    for ( q = first[t]; q < first[tail_end[t] + 1]; ++q )
    {
      snprintf(mlines[n], INV_LINE, "%s", lines[q]), mcopy[n] = seen[q], morig[n] = q;
      if ( seen[q] < 0 )
        seen[q] = n;
      ++n;
    }
    own = first[tail_end[t] + 1] > first[tail_end[t]] && inv_lines_branch(lines[first[tail_end[t] + 1] - 1], &cc, label) && cc == 11;
    if ( jumps && !own )
      snprintf(mlines[n], INV_LINE, "%s", lines[last]), mcopy[n] = -1, morig[n++] = last;   /* (to the emptied tail, falling on) */
  }
  for ( q = 0; q < n; ++q )
    if ( mcopy[q] < 0 && seen[morig[q]] >= 0 && seen[morig[q]] != q )
      mcopy[q] = -1;
  mfirst[s] = n;
  min_ = in, min_.lines = n, min_.line = mlines, min_.first = mfirst, min_.successors = msucc, min_.copy_of = mcopy, min_.forced = 0;
  statement_flow(mlines, mfirst, s, order, nlabels, msucc);
  mout.def_web = mdef, mout.use_web = muse;
  if ( inv_alloc_register_binding_owners(&min_, &mout) < 0 )
    return;
  for ( q = 0; q < n; ++q )
    for ( r = 0; mcopy[q] >= 0 && r < 16; ++r )
    {
      int h = mcopy[q], a = muse[q * 16 + r] >= 0 ? muse[q * 16 + r] : mdef[q * 16 + r], b = muse[h * 16 + r] >= 0 ? muse[h * 16 + r] : mdef[h * 16 + r];
      int truth = truth_line[morig[q]][r];
      if ( !(min_.registers >> r & 1) || (a < 0 && b < 0) )
        continue;
      ++merged_checked;
      if ( a != b )
      {
        char row[300];
        snprintf(row, sizeof(row), "WRONG MERGED TAIL r=%d line %d (copy of %d): webs %d / %d, owner %s, the note %s\n", r, q, h, a, b,
                 a >= 0 && mout.web_owner[a] >= 0 ? names[mout.web_owner[a]] : "-", truth >= 0 ? names[truth] : "-");
        say(row), ++merged_wrong;
      }
    }
}

/* a function's final text: the input built the core's way, the owners and their checks.  O(the text + the owners') */
static void check(int n)
{
  static int order[INV_OWNER_STATEMENTS], current[16];
  int k, g = 0, s = 0, w, r, nlabels = 0, ends = 1, pending_load = 0, off, q, pending_source = 0, data = 0;
  char reg[8], name[64];
  memset(&in, 0, sizeof(in));
  in.variable = variables, in.line = lines, in.first = first, in.successors = successors;
  memset(current, 0xff, sizeof(current));   /* (-1: no binding) */
  temp_second = 0;
  slot_count = 0;
  for ( k = 0; k < n && g < INV_OWNER_LINES && s < INV_OWNER_STATEMENTS; ++k )
  {
    const char *l = text[k];
    int v;
    if ( sscanf(l, "\t\t\t\t; %%-_998%i(A7) <- %63s", &off, name) == 2 && (v = variable_of(name)) >= 0 )
    {
      /* (a frame binding's start, add_location_life 004518f0's note: the slot its variable's from here) */
      for ( q = 0; q < slot_count && slot_offset[q] != -off; ++q )
        ;
      if ( q == slot_count && slot_count < OW_SLOTS )
        slot_offset[slot_count] = -off, slot_bindings[slot_count] = 0, ++slot_count;
      if ( q < slot_count )
        slot_current[q] = v, ++slot_bindings[q];
      continue;
    }
    if ( sscanf(l, "\t\t\t\t; dead <- %63s", name) == 1 )
    {
      /* (a binding's end: its register no variable's from here, its slot neither) */
      for ( r = 0; r < 16; ++r )
        if ( current[r] >= 0 && !strcmp(names[base_variable(current[r])], name) )
          current[r] = -1;
      for ( q = 0; q < slot_count; ++q )
        if ( slot_current[q] >= 0 && !strcmp(names[slot_current[q]], name) )
          slot_current[q] = -1;
      continue;
    }
    if ( sscanf(l, "\t\t\t\t; %7s <- %63s", reg, name) == 2 )
    {
      r = register_number(reg);
      if ( reg[0] == '%' && reg[1] == '+' && (v = variable_of(name)) >= 0 )
        variables[v].parameter = 1;   /* (a parameter's frame home) */
      else if ( !strcmp(reg, "unused") && (v = variable_of(name)) >= 0 && in.counts[0] < 32 )
        in.candidates[0][in.counts[0]++] = v, in.registers |= 1u, unused_note[v] = 1;   /* (an unreferenced variable: opt_freq 00401cb0
                                                                       gives it class 0x66 with no location, `.S 0,0x66`;
                                                                       SDS debug records's converter writes that `l r "D0"`) */
      else if ( r >= 0 && strcmp(name, "unused") && name[0] != '(' && (v = variable_of(name)) >= 0 )
      {
        int c;
        if ( home[v] < 0 )
          home[v] = r;   /* (its first note's register: the register its pieces are not in) */
        if ( pieces_mode && home[v] != r && (c = piece_of(v, r)) >= 0 )
          v = c;
        for ( c = 0; c < in.counts[r] && in.candidates[r][c] != v; ++c )
          ;
        if ( c == in.counts[r] && c < 32 )
          in.candidates[r][in.counts[r]++] = v, in.registers |= 1u << r;   /* (SDS debug records's record: one per variable and
                                                                              register, its pieces not counted) */
        current[r] = v;
      }
      else if ( r >= 0 )
      {
        current[r] = -2;   /* (a temporary's binding: "(temp n) = ...") */
        if ( !strncmp(name, "(temp", 5) && strstr(l, "(Loading)") )
          pending_load = r + 1;   /* (genblk's action 2: the temporary's load, the next line) */
        if ( (r == 0 || r == 8) && !strncmp(name, "(temp", 5) )
          temp_second |= 1u << r;   /* (the notes after the shift: D0 / A0 an opt_freq temporary's) */
      }
      continue;
    }
    if ( !strncmp(l, "\tSECTION\t", 9) )
    {
      data = !strstr(l, "\tcode");
      continue;
    }
    if ( data )
      continue;   /* (a constant the code takes by its label (`PEA _305`, a double's 1.0): A0 keeps the constants apart, SDS debug records's
                     code lines have none, and its label starts no statement) */
    if ( l[0] == '_' && l[1] != '8' && (l[1] >= '0' && l[1] <= '7') )
    {
      /* (an internal label: a statement starts there) */
      if ( g > first[s] || (s > 0 && !ends) )
        first[++s] = g;
      snprintf(labels[s], sizeof(labels[s]), "%.*s", (int)strcspn(l, "\t\n"), l);
      ends = 0;
      if ( !strchr(l, '\t') )
        continue;
      l += strcspn(l, "\t");
    }
    else if ( l[0] == '_' && !strchr(l, '\t') )
    {
      pending_source |= l[1] == '8';
      continue;   /* (a statement label: A0 has none) */
    }
    else if ( l[0] == '_' )
      pending_source |= l[1] == '8', l += strcspn(l, "\t");
    if ( l[0] != '\t' || l[1] == ';' || l[1] == '\t' || l[1] == '.' )
      continue;   /* (a note, a directive: A0's code has neither) */
    if ( !strncmp(l, "\tLINK\t", 6) || !strncmp(l, "\tUNLK\t", 6) || !strncmp(l, "\tRTS", 4) || !strncmp(l, "\tRTD", 4)
         || !strncmp(l, "\tMOVE.L \t", 9) || (!strncmp(l, "\tMOVEM.L\t", 9) && (strstr(l, ",-(A7)") || strstr(l, "(A7)+,")))
         || (g == 0 && (!strncmp(l, "\tSUBQ.L\t", 9) || !strncmp(l, "\tLEA\t-", 6) || !strncmp(l, "\tSUB.L\t#", 9)) && strstr(l, ",A7")) )
      continue;   /* (the frame: begin_frame / save_registers / restore_registers / endfrm's lines, which decomp_e2e takes off
                     before the core) */
    if ( ends && g > first[s] )
      first[++s] = g, labels[s][0] = 0;
    snprintf(lines[g], INV_LINE, "%s", l);
    loading[g] = pending_load, pending_load = 0;
    source_start[g] = (char)pending_source, pending_source = 0;
    for ( r = 0; r < 16; ++r )
      truth_line[g][r] = current[r];
    for ( q = 0; q < OW_SLOTS; ++q )
      truth_slot[g][q] = (short)(q < slot_count ? slot_current[q] : -1);
    ++g;
    ends = !strncmp(l, "\tB", 2) || !strncmp(l, "\tJMP", 4) || !strncmp(l, "\tRT", 3);
  }
  first[++s] = g;
  in.lines = g, in.statements = s;
  if ( temp_second )
  {
    /* the second temporary the output's shift gave D0 (A0): in inv_split_calls_shifted_registers' mask */
    unsigned int mask = inv_split_calls_shifted_registers(lines, g, in.registers);
    for ( r = 0; r < 16; r += 8 )
      if ( (temp_second >> r & 1) && !(in.registers >> r & 1) )   /* (a register a record names too: the owners' webs tell the
                                                                       temporary apart, owner_temporary below) */
      {
        ++shifted_seen;
        if ( !(mask >> r & 1) )
          ++shifted_wrong, say(r ? "WRONG SHIFTED: A0's temporary not in the mask\n" : "WRONG SHIFTED: D0's temporary not in the mask\n");
      }
  }
  {
    /* D1's (A1's) shifted temporary's load where D0 (A0) holds the other shifted temporary: its own action (an emission
       of its line alone, the temporary's role), D0 (A0) read after it or not (split_calls_shifted_pair) */
    unsigned int mask = inv_split_calls_shifted_registers(lines, g, in.registers);
    int ends_at[64], roles[64], q, c;
    inv_split_calls_shifted = mask, inv_split_calls_bindings = 0;
    for ( q = 0, k = 0; q < g; ++q )
    {
      while ( k + 1 < s && first[k + 1] <= q )
        ++k;
      r = loading[q] - 1;
      if ( (r != 1 && r != 9) || !(mask >> r & 1) || !(mask >> (r - 1) & 1) )
        continue;
      ++pairs_seen;
      c = inv_split_calls_emissions(lines + q, first[k + 1] - q, in.registers, 0, ends_at, roles, 64);
      if ( c < 1 || ends_at[0] != 1 || roles[0] != INV_EMISSION_TEMPORARY )
        ++pairs_wrong, say("WRONG SHIFTED PAIR: the load not its own action: "), say(lines[q]);
    }
  }
  for ( k = 0; k < s; ++k )
    if ( labels[k][0] )
      order[nlabels++] = k;
  qsort(order, (unsigned int)nlabels, sizeof(int), by_label);
  statement_flow(lines, first, s, order, nlabels, successors);
  if ( getenv("OW_TRACE") )
  {
    /* (diagnostics: the function's text and the input's lines) */
    char row[INV_LINE + 32];
    for ( k = 0; k < n; ++k )
      say("  T "), say(text[k]);
    for ( k = 0; k < g; ++k )
      snprintf(row, sizeof(row), "  L %d %s", k, lines[k]), say(row);
  }
  if ( g )
    frame_check(s, g);
  if ( g && wanted_tails >= 0 )
    return_tails_check(s, g);
  if ( !g || !in.registers )
    return;
  out.def_web = def_web, out.use_web = use_web;
  in.forced = 0;
  if ( inv_alloc_register_binding_owners(&in, &out) < 0 )
    return;
  if ( getenv("OW_LOG") )
    say(out.log);   /* (diagnostics: the owners' log, OWNER / TIEBREAK) */
  if ( forced_notes )
  {
    /* (`@expect owners_forced_notes any`: each rule 6 tie given the note's variable, as the core's P12_OWNER_CHOICES
       (decomp_e2e's reading), and the owners again: owners_order_choice honours it.  O(webs + the owners') */
    int round, before, f;
    for ( round = 0; round < 8; ++round )
    {
      /* (until no tie is new: a choice given may leave a later web a tie the first owners did not.  O(rounds x
         (webs x forced + the owners'))) */
      before = in.forced;
      for ( w = 0; w < out.webs && in.forced < 64; ++w )
      {
        for ( f = 0; f < in.forced && !(in.forced_register[f] == out.web_register[w] && in.forced_line[f] == out.web_first[w]); ++f )
          ;
        if ( f == in.forced && out.web_rule[w] == 6 && truth_line[out.web_first[w]][out.web_register[w]] >= 0 )
          in.forced_register[in.forced] = out.web_register[w], in.forced_line[in.forced] = out.web_first[w],
          in.forced_variable[in.forced++] = truth_line[out.web_first[w]][out.web_register[w]];
      }
      if ( in.forced == before )
        break;
      if ( inv_alloc_register_binding_owners(&in, &out) < 0 )
        return;
    }
    if ( getenv("OW_LOG") )
      say(out.log);   /* (diagnostics: the owners' log under the notes' choices) */
  }
  ++functions;
  {
    /* a "(temp n) ... (Loading)" load into a register a record names whose web the owners found no variable's (the core's
       owners_temporaries): with that mask inv_split_calls_emissions must make the load its own action */
    int ends_at[64], roles[64], q, c, kk;
    for ( q = 0, kk = 0; q < g; ++q )
    {
      unsigned int mask = 0;
      int r2, j;
      while ( kk + 1 < s && first[kk + 1] <= q )
        ++kk;
      r = loading[q] - 1;
      if ( r < 0 || !(in.registers >> r & 1) || (w = def_web[q * 16 + r]) < 0 || out.web_owner[w] >= 0 )
        continue;
      for ( j = first[kk]; j < first[kk + 1]; ++j )
        for ( r2 = 0; r2 < 16; ++r2 )
          if ( def_web[j * 16 + r2] >= 0 && out.web_owner[def_web[j * 16 + r2]] < 0 )
            mask |= 1u << r2;
      ++owner_temps_seen;
      inv_split_calls_temporary_webs = mask, inv_split_calls_shifted = 0, inv_split_calls_bindings = 0;
      c = inv_split_calls_emissions(lines + q, first[kk + 1] - q, in.registers, 0, ends_at, roles, 64);
      inv_split_calls_temporary_webs = 0;
      if ( c < 1 || ends_at[0] != 1 || roles[0] != INV_EMISSION_TEMPORARY )
        ++owner_temps_wrong, say("WRONG OWNER TEMPORARY: the load not its own action: "), say(lines[q]);
    }
  }
  if ( getenv("OW_TRACE") )
  {
    /* (diagnostics: each line's webs, the registers with a declaration) */
    char row[INV_LINE + 160];
    for ( k = 0; k < g; ++k )
      for ( r = 0; r < 16; ++r )
        if ( (in.registers >> r & 1) && (def_web[k * 16 + r] >= 0 || use_web[k * 16 + r] >= 0) )
          snprintf(row, sizeof(row), "  W %d r=%d def=%d use=%d %s", k, r, def_web[k * 16 + r], use_web[k * 16 + r], lines[k]), say(row);
    for ( w = 0; w < out.webs; ++w )
      snprintf(row, sizeof(row), "  WEB %d r=%d %d-%d temporary=%d owner=%d\n", w, out.web_register[w], out.web_first[w], out.web_last[w],
               out.web_temporary[w], out.web_owner[w]), say(row);
  }
  for ( w = 0; w < out.webs; ++w )
    if ( out.web_rule[w] == 10 )
    {
      /* (a local fold_constants substituted: right when the register's note at the web is an opt_freq temporary and the
         local's says `unused`, or the line before the web copies the register into the local's home (its note there)) */
      int o = out.web_owner[w], a, x, f = out.web_first[w];
      char c, rest[8];
      int copy_home = f > 0 && sscanf(lines[f - 1], "\tMOVE.L\tA%d,%c%d%7s", &a, &c, &x, rest) == 3 && 8 + a == out.web_register[w]
                      && (c == 'A' || c == 'D') && x >= 0 && x < 8 && truth_line[f][(c == 'A' ? 8 : 0) + x] == o;
      if ( o >= 0 && (unused_note[o] || copy_home) && truth_line[f][out.web_register[w]] == -2 )
        ++folded;
      else
      {
        char row[160];
        ++wrong;
        snprintf(row, sizeof(row), "WRONG FOLDED r=%d lines %d-%d: %s\n", out.web_register[w], out.web_first[w], out.web_last[w], o >= 0 ? names[o] : "-");
        say(row);
      }
    }
  for ( w = 0; w < out.webs; ++w )
  {
    int t = base_variable(truth_line[out.web_first[w]][out.web_register[w]]), o = base_variable(out.web_owner[w]);
    if ( o == -1 || !in.counts[out.web_register[w]] )
      continue;   /* (no declaration in the register: a temporary's alone) */
    if ( t == -1 )
      t = -2;     /* (no note in force: a temporary) */
    ++webs_checked;
    if ( o != t )
    {
      char row[300];
      int typed = o < 0 || t < 0 || kinds[o] != kinds[t] || kinds[o] < 0;   /* (a same-typed swap keeps the code) */
      int relevant = typed && o >= 0 && t >= 0 && code_depends(out.web_first[w], out.web_last[w] + 1, out.web_register[w], variables[o].size,
                                                                variables[t].size);
      ++wrong, typed_wrong += typed, relevant_wrong += relevant;
      snprintf(row, sizeof(row), "WRONG OWNER r=%d lines %d-%d: %s, the notes %s (rule %d)%s%s kinds %x %x\n", out.web_register[w], out.web_first[w],
               out.web_last[w], o >= 0 ? names[o] : "a temporary", t >= 0 ? names[t] : "a temporary", out.web_rule[w], typed ? " TYPED" : "",
               relevant ? " RELEVANT" : "", o >= 0 ? kinds[o] : -2, t >= 0 ? kinds[t] : -2);
      say(row);
    }
    else if ( line_notes && o >= 0 )
    {
      /* (each line of the web, a definition or a use: the note in force there the owner's too; a web joining two
         variables' lines, an uninitialized read reached by another's definition, wrong) */
      int q, r = out.web_register[w];
      for ( q = out.web_first[w]; q <= out.web_last[w]; ++q )
        if ( (def_web[q * 16 + r] == w || use_web[q * 16 + r] == w) && truth_line[q][r] >= 0 && base_variable(truth_line[q][r]) != o )
        {
          char row[300];
          snprintf(row, sizeof(row), "WRONG LINE NOTE r=%d line %d: the web's %s, the note %s\n", r, q, names[o], names[truth_line[q][r]]);
          say(row), ++wrong;
          break;
        }
    }
  }
  if ( wanted_merged >= 0 )
    merged_check(s, order, nlabels);
  if ( wanted_open >= 0 )
    records_open_check();
  if ( wanted_temp_open >= 0 )
    records_open_temporary_check();
  if ( dead_wanted_set )
    dead_constant_check();
  if ( wanted_scope >= 0 )
    scope_block_check(s, n);
  asked += out.rule5 > 0;   /* (`@expect owners_records_open_asked <n>`: the reading RECORDS_OPEN asked, its count) */
}

/* dofunc: the function's final text (registers named, shift_register 00447709 applied, the notes as printed: the
   peepholer's output, final_output) into a scratch file, then copied to the output; the input built from it.
   O(the function) */
extern char __cdecl dofunc_real(InvType *declarator_type, int storage_class, int (*parse_body)(int)) __asm__("FUN_00445424_real");
char __cdecl dofunc_wrapper(InvType *declarator_type, int storage_class, int (*parse_body)(int)) __asm__("FUN_00445424");
extern int __cdecl lib_fputs(const char *s, FILE *stream) __asm__("_fputs");
char __cdecl dofunc_wrapper(InvType *declarator_type, int storage_class, int (*parse_body)(int))
{
  const char *path = inv_inst_scratch_path("owners.s");
  FILE *real = final_output, *f;
  int n = 0, k;
  char value;
  if ( !real )
    return dofunc_real(declarator_type, storage_class, parse_body);
  tail_splits = 0;   /* (opt_tail's splits in this function: return_tails_check) */
  final_output = lib_fopen(path, "w");
  value = dofunc_real(declarator_type, storage_class, parse_body);   /* (its peepholer writes to final_output, dofunc at 957) */
  lib_fclose(final_output);
  if ( asm_output == final_output )
    asm_output = real;
  final_output = real;
  f = lib_fopen(path, "r");
  while ( f && n < OW_TEXT && lib_fgets(text[n], INV_LINE, f) )
    ++n;
  if ( f )
    lib_fclose(f);
  for ( k = 0; k < n; ++k )
    lib_fputs(text[k], real);
  if ( n )
    check(n);
  return value;
}

/* (the input's `@expect owners_wrong <n>`.  O(the input)) */
static void read_expectations(const char *path)
{
  static char line[512];
  FILE *f = fopen(path, "r");
  const char *at;
  while ( f && fgets(line, sizeof(line), f) )
    if ( (at = strstr(line, "@expect owners_wrong ")) )
      allowed_wrong = (int)strtol(at + 21, 0, 10);
    else if ( sscanf(line, " @expect fold_dead_forced %63s", forced_dead_variable) == 1 )
      snprintf(wanted_dead_variable, sizeof(wanted_dead_variable), "%s", forced_dead_variable);
    else if ( sscanf(line, " @expect fold_dead_variable %63s", wanted_dead_variable) == 1 )
      ;   /* (the dead constant's variable, the source's) */
    else if ( strstr(line, "@expect owners_line_notes ") )
      line_notes = 1;
    else if ( (at = strstr(line, "@expect owners_pieces ")) )
      pieces_mode = (int)strtol(at + 22, 0, 10) > 0 ? (int)strtol(at + 22, 0, 10) : 1;
    else if ( strstr(line, "@expect owners_forced_notes ") )
      forced_notes = 1;
    else if ( (at = strstr(line, "@expect shifted_second ")) )
      wanted_shifted = (int)strtol(at + 23, 0, 10);
    else if ( (at = strstr(line, "@expect owners_folded ")) )
      wanted_folded = (int)strtol(at + 22, 0, 10);
    else if ( (at = strstr(line, "@expect owners_folded_most ")) )
      most_folded = (int)strtol(at + 27, 0, 10);
    else if ( (at = strstr(line, "@expect shifted_pair ")) )
      wanted_pairs = (int)strtol(at + 21, 0, 10);
    else if ( (at = strstr(line, "@expect owner_temporary ")) )
      wanted_owner_temps = (int)strtol(at + 24, 0, 10);
    else if ( (at = strstr(line, "@expect frame_webs ")) )
      wanted_frame_webs = (int)strtol(at + 19, 0, 10);
    else if ( (at = strstr(line, "@expect frame_webs_mixed ")) )
      wanted_frame_mixed = (int)strtol(at + 25, 0, 10);
    else if ( (at = strstr(line, "@expect frame_scopes ")) )
      wanted_scopes = (int)strtol(at + 21, 0, 10);
    else if ( (at = strstr(line, "@expect return_tails ")) )
      wanted_tails = (int)strtol(at + 21, 0, 10);
    else if ( (at = strstr(line, "@expect owners_merged_tail ")) )
      wanted_merged = (int)strtol(at + 27, 0, 10);
    else if ( (at = strstr(line, "@expect owners_records_open ")) )
      wanted_open = (int)strtol(at + 28, 0, 10);
    else if ( (at = strstr(line, "@expect owners_records_open_temporary ")) )
      wanted_temp_open = (int)strtol(at + 38, 0, 10);
    else if ( (at = strstr(line, "@expect owners_records_open_asked ")) )
      wanted_asked = (int)strtol(at + 34, 0, 10);
    else if ( (at = strstr(line, "@expect owners_scope_block ")) )
      wanted_scope = (int)strtol(at + 27, 0, 10);
    else if ( (at = strstr(line, "@expect fold_dead_constant ")) )
      wanted_dead = (unsigned int)strtoul(at + 27, 0, 0), dead_wanted_set = 1;
  if ( f )
    fclose(f);
}

/* the counts at the compiler's exit.  O(1) */
static void report(int status, void *argument)
{
  char row[320];
  (void)status, (void)argument;
  snprintf(row, sizeof(row), "owners: %d functions, %d webs in a register a declaration names, %d wrong, %d of another type, %d in a web whose code depends on it\n",
           functions, webs_checked, wrong, typed_wrong, relevant_wrong);
  say(row);
  snprintf(row, sizeof(row), "shifted temporaries: %d in D0 / A0, %d not in the mask; pairs' D1 / A1 loads %d, %d not their own action; "
           "substituted locals' webs: %d; owners' temporaries' loads %d, %d not their own action\n", shifted_seen, shifted_wrong, pairs_seen,
           pairs_wrong, folded, owner_temps_seen, owner_temps_wrong);
  say(row);
  snprintf(row, sizeof(row), "frame webs: %d checked, %d wrong\n", frame_webs_checked, frame_wrong);
  say(row);
  snprintf(row, sizeof(row), "frame scopes: %d records given a block, %d wrong\n", scopes_checked, scopes_wrong);
  say(row);
  snprintf(row, sizeof(row), "return tails: %d functions opt_tail split, %d return statements branches reach found\n", tails_checked, tails_found);
  say(row);
  snprintf(row, sizeof(row), "merged tails: %d copied lines checked, %d wrong\n", merged_checked, merged_wrong);
  say(row);
  snprintf(row, sizeof(row), "records open: %d registers checked, %d wrong; temporaries %d checked, %d wrong\n", open_checked, open_wrong,
           temp_open_checked, temp_open_wrong);
  say(row);
  snprintf(row, sizeof(row), "dead constants: %d found of 0x%X\n", dead_found, wanted_dead);
  say(row);
  snprintf(row, sizeof(row), "scope blocks: %d unreferenced locals checked, %d wrong\n", scope_checked, scope_wrong);
  say(row);
  snprintf(row, sizeof(row), "records open asked: %d functions\n", asked);
  say(row);
  if ( (wanted_frame_mixed >= 0 && (frame_wrong || frame_mixed_checked < wanted_frame_mixed))
       || (wanted_frame_webs >= 0 && (frame_wrong || frame_webs_checked < wanted_frame_webs)) || (wanted_tails >= 0 && tails_found < wanted_tails) || (wanted_scopes >= 0 && (scopes_wrong || scopes_checked < wanted_scopes))
 || (allowed_wrong >= 0 && wrong > allowed_wrong) || shifted_wrong || (wanted_shifted >= 0 && shifted_seen < wanted_shifted)
       || (wanted_folded >= 0 && folded < wanted_folded) || (most_folded >= 0 && folded > most_folded) || (wanted_pairs >= 0 && (pairs_wrong || pairs_seen < wanted_pairs))
       || (wanted_owner_temps >= 0 && (owner_temps_wrong || owner_temps_seen < wanted_owner_temps))
       || (wanted_merged >= 0 && (merged_wrong || merged_checked < wanted_merged))
       || (wanted_open >= 0 && (open_wrong || open_checked < wanted_open))
       || (wanted_temp_open >= 0 && (temp_open_wrong || temp_open_checked < wanted_temp_open))
       || (wanted_scope >= 0 && (scope_wrong || scope_checked < wanted_scope))
       || (wanted_asked >= 0 && asked < wanted_asked)
       || (dead_wanted_set && !dead_found) )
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
  compile[0] = "cc68000";
  compile[1] = argv[1];
  compile[2] = argv[2];
  return named_sds_main(3, compile, envp);
}
