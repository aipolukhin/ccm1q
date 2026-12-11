/* Inverse of fold_constants (004436fc), from its code: an assignment of a constant (the item's
   tree: its left variable, its right constant) folded into the block's later items (the
   handles from +4 by +4) until one stops it: each handle's rewrite use of the item's action
   (find_rewrite_use, none: the next handle); a use that ends the scan (+0x21): when it reads
   (+0x20), an operator assignment (class flag 4, not 51) of a foldable right operand
   (is_foldable_leaf) to a memory read (19, not a pointer: header_is_pointer) of the folded
   variable (its address's object +0x0c the action) is rewritten l = c op r (the opcode whose
   normalized one it is: backend_normalized_opcodes, not 76/77; copy_expression_tree of both,
   make_node of the operator in the constant's type and of the assignment in the tree's,
   copied over the tree) and evaluated (eval_en: the changed word 1 for the last handle), its
   objects found again (refind_item_objects, lv_repair_action); a use that reads elsewhere: the
   tree's every occurrence of the variable (find_first_same_expression) replaced by a copy of
   the constant (backend_copy_expression_node) in its type (backend_convert_expression_type,
   copy_words48), then evaluated likewise.  The value 1 when anything was folded.  So the
   arguments, the handles and the trace give the value and the changed word before (free where
   it was set) (inv_fold_constants_member: 1, 0, or -1 for the bad operator). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern unsigned char backend_opcode_class_flags_constants[98] __asm__("DAT_004bd5a0");
extern char backend_normalized_opcodes_constants[] __asm__("DAT_004bdb10");

static int record_is(const InvDriverCall *calls, int count, int k, int kind, unsigned int a)
{
  return k < count && calls[k].kind == kind && calls[k].a == a;
}

/* the evaluation of a rewritten tree, the objects found again; the changed word set for the last handle */
static int evaluated(const InvDriverCall *calls, int count, int *at, unsigned int handle, unsigned int next, unsigned int tree, int *set)
{
  int k = *at;
  if ( !record_is(calls, count, k, INV_DRIVER_EVAL_EN, tree) || !record_is(calls, count, k + 1, INV_DRIVER_REFIND_OBJECTS, handle)
       || calls[k + 1].b != tree || !record_is(calls, count, k + 2, INV_DRIVER_LV_ACTION, handle) )
    return 0;
  if ( calls[k].value && !next )
    *set = 1;
  *at = k + 3;
  return 1;
}

int inv_fold_constants_member(const void *block, const void *fold_item, const void *assignment, const unsigned int *changed, int value,
                              const InvDriverCall *calls, int count, unsigned int *care, unsigned int *bits)
{
  unsigned int owner = *(const unsigned int *)((const unsigned char *)fold_item + 16), variable = ((const InvNode *)assignment)->left_1c;
  unsigned int constant = ((const InvNode *)assignment)->right_20, handle, next, use, routing, tree, read, occurrence, right, identity;
  int k = 0, stop = 0, folded = 0, set = 0, opcode, i, j;
  *care = 0xffffffffu, *bits = *changed;
  for ( handle = *(const unsigned int *)((const unsigned char *)block + 4); !stop && handle; handle = next )
  {
    if ( !record_is(calls, count, k, INV_DRIVER_REWRITE_USE, handle) || calls[k].b != owner || calls[k].c != 0 )
      return 0;
    routing = calls[k].d, next = calls[k].e;   /* (the use's flags and the handle's next at the call: the refinds rewrite both) */
    if ( !(use = calls[k++].value) )
      continue;
    if ( routing >> 8 )
    {
      stop = 1;
      if ( !(routing & 0xff) )
        continue;
      if ( !record_is(calls, count, k, INV_DRIVER_ITEM_TREE, handle) )
        return 0;
      if ( !(tree = calls[k++].value) )
        return 0;   /* (the code reads the tree: none faults) */
      opcode = (signed char)((const InvNode *)tree)->opcode_0a;
      if ( k >= count || calls[k].kind != INV_DRIVER_FOLDABLE_LEAF )   /* (not an operator assignment: the tree unchanged) */
      {
        if ( (backend_opcode_class_flags_constants[opcode] & 4) && opcode != 51 )
          return 0;
        continue;
      }
      right = calls[k].a;   /* (the tree's right operand before) */
      if ( !calls[k++].value )
        continue;
      if ( k >= count || calls[k].kind != INV_DRIVER_IS_POINTER )
        return 0;
      read = calls[k].a;
      if ( calls[k++].value || ((const InvNode *)read)->opcode_0a != 19 )
        continue;
      identity = *(const unsigned int *)(((const InvNode *)read)->left_1c + 12);
      if ( !identity || identity != owner )
        continue;
      if ( !record_is(calls, count, k, INV_DRIVER_COPY_TREE, right) || !record_is(calls, count, k + 1, INV_DRIVER_COPY_TREE, constant)
           || k + 2 >= count || calls[k + 2].kind != INV_DRIVER_MAKE_NODE || calls[k + 2].b != calls[k + 1].value || calls[k + 2].c != calls[k].value
           || !record_is(calls, count, k + 3, INV_DRIVER_MAKE_NODE, 0x33) || calls[k + 3].b != read || calls[k + 3].c != calls[k + 2].value )
        return 0;
      i = (int)calls[k + 2].a;   /* (the first opcode, not 76 or 77, whose normalized one is the tree's opcode before) */
      if ( i >= 98 || i == 76 || i == 77 || !backend_normalized_opcodes_constants[i] )
        return 0;
      opcode = (signed char)backend_normalized_opcodes_constants[i];
      for ( j = 0; j < i; ++j )
        if ( j != 76 && j != 77 && (signed char)backend_normalized_opcodes_constants[j] == opcode )
          return 0;
      if ( !(backend_opcode_class_flags_constants[opcode] & 4) || opcode == 51 )
        return 0;
      k += 4;
      if ( !evaluated(calls, count, &k, handle, next, tree, &set) )
        return 0;
      folded = 1;
    }
    else if ( routing & 0xff )
    {
      int replaced = 0;
      if ( !record_is(calls, count, k, INV_DRIVER_ITEM_TREE, handle) )
        return 0;
      if ( !(tree = calls[k++].value) )
        continue;
      for ( ;; replaced = 1 )
      {
        if ( !record_is(calls, count, k, INV_DRIVER_FIRST_SAME, tree) || calls[k].b != variable )
          return 0;
        if ( !(occurrence = calls[k++].value) )
          break;
        if ( !record_is(calls, count, k, INV_DRIVER_COPY_NODE, constant) || !record_is(calls, count, k + 1, INV_DRIVER_CONVERT, calls[k].value) )
          return 0;
        k += 2;
      }
      if ( replaced )
      {
        if ( !evaluated(calls, count, &k, handle, next, tree, &set) )
          return 0;
        folded = 1;
      }
    }
  }
  if ( set )
  {
    if ( *changed != 1 )
      return 0;
    *care = 0, *bits = 0;   /* (set to 1: the word before free) */
  }
  return k == count && folded == value;
}

/* The generating direction (the decompiler, Phase 12 task 12): a local fold_constants substituted.  An assignment of a
   foldable constant to a register-candidate variable, its sole definition, is copied into every later item of its block
   that reads the variable (the second branch above: find_first_same_expression's occurrences replaced by the constant in
   the occurrence's type).  A pointer's reads through a constant subscript or a member keep the sum of the constant and
   the offset unfolded (parse_postfix_expression built ADD(the variable's read, k); construct_72 0040d422 folds a
   symbol's offset only when it builds the sum), so opt_freq caches the constant, its address in an address register
   read through displacements, `MOVE.L #_Ep4XferInfo+0xE,A3 / MOVE.B 3(A3),..`: the same reads written without the
   variable fold to `_Ep4XferInfo+0x11` (traced: the original compiler trace analysis/phase12/traces/
   fold-constant-local-v1.txt).  The assignment itself then dies when nothing else reads the variable (its record
   `.S 0,0x66`: register 0, which SDS debug records's converter writes as D0; the recorded example's UserSize), or stays as a copy of
   the cached constant into the variable's home for the reads past the block (`MOVE.L A6,A5`, the recorded example's
   `pt = &Gdata`, pt->m read 0x14(A6) in the block).  So the lines' webs of that form are the variable's: an address
   register no record names (`registers`), loaded once with a symbol's address and, after the load or one copy of it
   into another register (the variable's home), read only through displacements, one of them not 0, or as a whole value
   pushed or copied (`MOVE.L A5,-(A7)`), up to its last
   read, all in the load's basic block (one successor each, no other predecessor).  Each found: its register into *reg,
   its load's line, the copy's (-1 none) and its destination register (-1), and the last read's line (lines' indexes);
   the count.  O(lines + statements) */
int inv_fold_constants_generate(char (*lines)[INV_LINE], int n, const int *first, const int *successors, int statements,
                                unsigned int registers, int *reg, int *load, int *copy, int *destination, int *last, int max)
{
  static int statement_of[INV_OWNER_LINES], predecessors[INV_OWNER_STATEMENTS];
  int g, s, found = 0;
  if ( n > INV_OWNER_LINES || statements > INV_OWNER_STATEMENTS || inv_rules_off("fold_constants_local") )
    return 0;
  memset(predecessors, 0, sizeof(int) * (unsigned int)statements);
  for ( s = 0; s < statements; ++s )
  {
    for ( g = first[s]; g < first[s + 1]; ++g )
      statement_of[g] = s;
    if ( successors[2 * s] >= 0 )
      ++predecessors[successors[2 * s]];
    if ( successors[2 * s + 1] >= 0 && successors[2 * s + 1] != successors[2 * s] )
      ++predecessors[successors[2 * s + 1]];
  }
  for ( g = 0; g < n && found < max; ++g )
  {
    int a, r, h, end = -1, displaced = 0, ok = 1, copied = -1, into = -1, reads = 0;
    char tail[8];
    if ( strncmp(lines[g], "\tMOVE.L\t#_", 10) || sscanf(strrchr(lines[g], ','), ",A%d%7s", &a, tail) != 1 || a < 0 || a > 6 )
      continue;
    r = 8 + a;
    if ( registers >> r & 1 )
      continue;
    for ( h = g + 1; h < n && ok; ++h )
    {
      unsigned int rd = 0, wr = 0, rp, wp;
      int address, call, x;
      char base[8], c;
      const char *at;
      if ( statement_of[h] != statement_of[h - 1]
           && (successors[2 * statement_of[h - 1]] != statement_of[h] || successors[2 * statement_of[h - 1] + 1] >= 0
               || predecessors[statement_of[h]] != 1) )
        break;   /* (the block ends: a branch, a join) */
      if ( inv_split_calls_line_registers(lines[h], &rd, &wr, &rp, &wp, &address, &call) < 0 )
        ok = 0;
      if ( wr >> r & 1 )
        break;   /* (another value: the web ends before) */
      if ( !(rd >> r & 1) )
        continue;
      snprintf(base, sizeof(base), "A%d,", a);
      if ( !reads++ && !strncmp(lines[h], "\tMOVE.L\t", 8) && !strncmp(lines[h] + 8, base, 3)
           && sscanf(lines[h] + 11, "%c%d%7s", &c, &x, tail) == 2 && (c == 'A' || c == 'D') && x >= 0 && x < 8 && (c == 'D' || x != a) )
      {
        copied = h, into = (c == 'A' ? 8 : 0) + x;   /* (the variable's own home given the constant: its definition) */
        continue;
      }
      if ( !strncmp(lines[h], "\tMOVE.L\t", 8) && !strncmp(lines[h] + 8, base, 3) && !strstr(lines[h] + 11, base) )
      {
        end = h;
        continue;   /* (the variable's whole value pushed or copied: `MOVE.L A5,-(A7)`, the recorded example' ptret) */
      }
      /* (each naming of the register a base alone, "k(An)": its displacement k by strtol from the operand's start) */
      snprintf(base, sizeof(base), "A%d", a);
      for ( at = lines[h]; ok && (at = strstr(at, base)); at += 2 )
      {
        const char *k = at - 1;
        if ( (at > lines[h] && (isalnum((unsigned char)at[-1]) || at[-1] == '_')) || isalnum((unsigned char)at[2]) )
          continue;   /* (in a name) */
        if ( at == lines[h] || at[-1] != '(' || at[2] != ')' )
          ok = 0;   /* (an index, a copy, an operand of its own) */
        else
        {
          while ( k > lines[h] && (isxdigit((unsigned char)k[-1]) || k[-1] == 'x' || k[-1] == '-') )
            --k;
          displaced |= k < at - 1 && strtol(k, 0, 0) != 0;
        }
      }
      end = h;
    }
    if ( ok && displaced && end > g )
      reg[found] = r, load[found] = g, copy[found] = copied, destination[found] = into, last[found] = end, ++found;
  }
  return found;
}

/* (line g a load `MOVE.L #c,Rn` (its number in the line or, a symbol's, in its numeric alternative): its register,
   the constant into *c; -1 none.  O(1)) */
static int dead_load(const char *line, const char *numeric, unsigned int *c)
{
  char kind;
  int number, at = 0;
  long value;
  char name[64];
  int entries[8];
  if ( strncmp(line, "\tMOVE.L\t#", 9) )
    return -1;
  if ( sscanf(line + 9, "%li,%c%d%n", &value, &kind, &number, &at) != 3 || !at )
  {
    at = 0;
    if ( sscanf(line + 9, "_%63[A-Za-z0-9_]", name) == 1 && inv_ccm_symbol_text_entries(name, entries, 8) > 0 )
      return -1;   /* (an object's address: an owner of its own symbol, no constant's) */
    if ( !numeric || strncmp(numeric, "\tMOVE.L\t#", 9) || sscanf(numeric + 9, "%li,%c%d%n", &value, &kind, &number, &at) != 3 || !at )
      return -1;
  }
  if ( (kind != 'D' && kind != 'A') || number < 0 || number > 7 )
    return -1;
  *c = (unsigned int)value;
  return kind == 'D' ? number : number + 8;
}
/* (the statement holding line g: bsearch over the statements' first lines.  O(log statements)) */
static const InvOwnerInput *dead_in;
static int dead_by_line(const void *key, const void *element)
{
  int g = *(const int *)key, s = (int)((const int *)element - dead_in->first);
  return g < dead_in->first[s] ? -1 : g >= dead_in->first[s + 1] ? 1 : 0;
}
/* (line g's statement index, -1 none.  O(log statements)) */
static int dead_statement(const InvOwnerInput *in, int g)
{
  const int *hit;
  dead_in = in;
  hit = bsearch(&g, in->first, (unsigned int)in->statements, sizeof(int), dead_by_line);
  return hit ? (int)(hit - in->first) : -1;
}
/* (the first line after g reading register r before a write of it, the lines' count none.  O(lines)) */
static int dead_first_read(const InvOwnerInput *in, int g, int r)
{
  unsigned int rd, wr, rp, wp;
  int ld, cl;
  for ( ++g; g < in->lines; ++g )
  {
    if ( inv_split_calls_line_registers(in->line[g], &rd, &wr, &rp, &wp, &ld, &cl) < 0 )
      continue;
    if ( rd >> r & 1 )
      return g;
    if ( wr >> r & 1 )
      break;
  }
  return in->lines;
}
/* (line g a load of opt_freq's temporary: a register no declaration names, or the web it starts rule 0's; its register,
   the constant into *c; -1 none.  O(1)) */
static int dead_temporary_load(const InvOwnerInput *in, const InvOwnerResult *res, const char *const *numeric, int g, unsigned int *c)
{
  int r = dead_load(in->line[g], numeric ? numeric[g] : 0, c), w;
  if ( r < 0 )
    return -1;
  if ( !(in->registers >> r & 1) )
    return r;
  w = res->def_web[g * 16 + r];
  return w >= 0 && res->web_owner[w] == -2 ? r : -1;
}
/* fold_constants 004436fc drops an assignment of a constant to a local no later item reads (the first branch above:
   the constant copied into the reads, none here; the assignment dies, the variable `unused`).  The constant's
   expression owner (ccm_get_expression_owner 00462843, its ordinal ccm_assign_owner_ordinal 00449664) was made at that
   assignment, before any statement the code shows reads the constant; opt_freq's candidates of an equal surplus and tie
   keep the owners' order (cost_order_raise 004042d7 moves a binding past a lower surplus only, or an equal one with a
   larger tie) and their loads come out in the allocation's order.  So the first of a statement's consecutive loads of
   opt_freq's temporaries (`MOVE.L #c,Rn`: a register no declaration names, or a web of rule 0) that is read after
   another of them had its constant made before them all (where the two tie; where they do not, the assignment changes
   no order: the owners' order decides only ties): the assignment the code lost; a constant, not an object's address (a
   symbol the compiler knows: its own owner) (traced:
   the original compiler trace analysis/phase12/traces/dead-constant-v1.txt; the recorded example's 0x8000
   loaded into D6 before 0x8AAA into D5, 0x8AAA read first).  Its variable: a declared local of a register record (no
   frame record, no parameter) owning no web, of 4 bytes (a pointer or a long), the first declared (the compiler keeps no
   trace of which: the original compiler trace a local SDS debug records records in D0 (rule 9's unreferenced local, whatever its
   size) first, a repeated name's piece of a used variable none (fold_constants_dead_constant_record: the recorded example's
   set_switch, not x1's piece).  Its candidates (inv_fold_constants_dead_candidates[n], the core's CDEADTIE rows): those
   and, as deadcode_removal 00433cb0 drops an assignment no read follows, a used local of 4 bytes no web of which the
   entry's value reaches (rule 4's web_entry); SDS debug records tells which (the owner the assignment made orders extend_lives
   00451c6a's owners, so the registers one extends into; the reading P12_DEAD_CHOICE gives the n-th one's,
   inv_fold_constants_dead_forced[n]).  Each found: the variable and the constant; the count.
   O(lines x (log statements + the loads' reads) + found x variables) */
int inv_fold_constants_dead_forced[8] = { -1, -1, -1, -1, -1, -1, -1, -1 };
int inv_fold_constants_dead_candidates[8][16], inv_fold_constants_dead_candidate_count[8];
int inv_fold_constants_dead_constants(const InvOwnerInput *in, const InvOwnerResult *res, const char *const *numeric, const char *framed,
                                      int *variable, unsigned int *value, int max)
{
  static char used[INV_OWNER_VARIABLES], recorded[INV_OWNER_VARIABLES], entry[INV_OWNER_VARIABLES];
  int g, w, n = 0, v, r, k;
  if ( inv_rules_off("fold_constants_dead_constant") || in->variables > INV_OWNER_VARIABLES )
    return 0;
  memset(used, 0, sizeof(used)), memset(recorded, 0, sizeof(recorded)), memset(entry, 0, sizeof(entry));
  for ( w = 0; w < res->webs; ++w )
    if ( res->web_owner[w] >= 0 && res->web_entry[w] )
      entry[res->web_owner[w]] = 1;   /* (a web the entry's value reaches: its variable is read before any write) */
  for ( r = 0; r < 16; ++r )
    for ( k = 0; k < in->counts[r]; ++k )
      recorded[in->candidates[r][k]] = 1;
  for ( w = 0; w < res->webs; ++w )
    if ( res->web_owner[w] >= 0 )
      used[res->web_owner[w]] = 1;
  for ( v = 0; v < in->variables && !inv_rules_off("fold_constants_dead_constant_record"); ++v )
    if ( in->variable[v].source >= 0 && used[in->variable[v].source] )
      used[v] = 1;   /* (a repeated name's piece is one of its variable's records (CONVERT lists a range at every event it
                        spans): its variable used, it is no unreferenced local) */
  for ( g = 0; g < in->lines && n < max; ++g )
  {
    int x, s, read_x, earlier = 0, choice = -1, rk, choice_d0;
    unsigned int c, ck;
    if ( (x = dead_temporary_load(in, res, numeric, g, &c)) < 0
         || (g > 0 && dead_temporary_load(in, res, numeric, g - 1, &ck) >= 0 && dead_statement(in, g - 1) == dead_statement(in, g)) )
      continue;   /* (the first load of its statement's run) */
    s = dead_statement(in, g), read_x = dead_first_read(in, g, x);
    for ( k = g + 1; k < in->lines && (rk = dead_temporary_load(in, res, numeric, k, &ck)) >= 0 && dead_statement(in, k) == s; ++k )
      earlier |= dead_first_read(in, k, rk) < read_x;
    if ( !earlier )
      continue;
    inv_fold_constants_dead_candidate_count[n] = 0;
    for ( v = 0, choice_d0 = 0; v < in->variables; ++v )
    {
      const InvOwnerVariable *y = &in->variable[v];
      int d0 = 0, j, live;
      for ( j = 0; j < in->counts[0] && !inv_rules_off("fold_constants_dead_constant_record"); ++j )
        d0 |= in->candidates[0][j] == v;   /* (SDS debug records's D0 record: an unreferenced local, rule 9's, whatever its size) */
      if ( !recorded[v] || (framed && framed[v]) || y->parameter || (y->size != 4 && !d0) )
        continue;
      /* (a used variable whose value the entry does not reach (its first reference on every path a write) takes the
         dead assignment alike: deadcode_removal drops it, the owner it made stays (fold_constants_dead_constant_used:
         the recorded example's `add = 0x8000`, which orders extend_lives' owners)) */
      live = used[v] && (entry[v] || y->size != 4 || y->source >= 0 || inv_rules_off("fold_constants_dead_constant_used"));
      if ( live )
        continue;
      if ( inv_fold_constants_dead_candidate_count[n] < 16 )
        inv_fold_constants_dead_candidates[n][inv_fold_constants_dead_candidate_count[n]++] = v;
      if ( used[v] )
        continue;   /* (the rule's own choice among the unreferenced ones; a used one only as the reading gives it) */
      if ( choice < 0 || (d0 && !choice_d0) || (d0 == choice_d0 && y->declared < in->variable[choice].declared) )
        choice = v, choice_d0 = d0;
    }
    for ( k = 0; k < inv_fold_constants_dead_candidate_count[n]; ++k )
      if ( inv_fold_constants_dead_candidates[n][k] == inv_fold_constants_dead_forced[n] )
        choice = inv_fold_constants_dead_forced[n];   /* (the reading P12_DEAD_CHOICE: the compiler kept no trace of which) */
    if ( choice < 0 )
      continue;
    used[choice] = 1, variable[n] = choice, value[n++] = c;
  }
  return n;
}
