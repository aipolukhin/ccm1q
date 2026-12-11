/* Inverse of alloc_register_binding (00402c7f), from its code: without opt_30 the
   variable's register scope (alloc_reg_scope) and, allocated, the binding recorded in its
   register (record_allocation 97), 1; else: an alias group (flags 0x20: its aliases by
   +0x0c, those without 0x81) ORs its aliases' avail_asn flags as the registers taken (the
   first resetting the event flags; none: the binding recorded 0 and 0, the value 0), one
   binding takes its own avail_asn (frame size and registers); the preferred register the
   first of the owner's bindings (+0x58 chain by +4) unredirected, recorded (flag 1) in a
   register (97) whose mask is free; allocate_rule_register of the variable's class with it;
   none: a group recorded 0 and 0, the value 0; else the binding (and a group's aliases,
   their owners flagged 8; one binding's owner flagged 8) recorded in the register, the
   variable's lives marked there (mark_register_lives), 1.  So the state after gives the
   decisions back: the register the binding's (or -1), the registers taken before the
   allocation the globals' without its mask (inv_allocate_rule_register: the variable's
   class among its classes for the preferred register read with them, the bindings this
   call recorded skipped), the avail_asn readings with the mask ignored (inv_avail_asn
   for one binding; a group's flags read per alias and ORed), the records, the lives.  1
   when the state is the value's (*register_id), else 0. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern char opt_30_register_binding __asm__("DAT_004be670");
extern int frame_size_register_binding __asm__("DAT_004bdc20");
extern unsigned int registers_taken_register_binding __asm__("DAT_004bdc24");
extern unsigned int register_masks_register_binding[24] __asm__("DAT_004bc490");
extern int __cdecl backend_type_class_register_binding(const void *header) __asm__("FUN_00486135");

static int recorded(const unsigned int *binding, int location_class, int value)
{
  return (((const unsigned char *)binding)[0x30] & 1) && ((const unsigned char *)binding)[0x5c] == location_class && (int)binding[22] == value;
}

static int eligible(const unsigned int *alias)
{
  return !(((const unsigned char *)alias)[0x30] & 0x81);
}

/* a group's aliases the call reads: those without 0x81 then; placed (the value 1), the
   ones recorded after the binding on the allocation list (+0x10: record_allocation set
   their flag 1), in the chain's order: their number in aliases[] (-1 when not so) */
static int eligible_aliases(const unsigned int *binding, int value, const unsigned int **aliases, int max)
{
  const unsigned int *alias, *recorded_next = (const unsigned int *)binding[4];
  int n = 0;
  for ( alias = (const unsigned int *)binding[3]; alias; alias = (const unsigned int *)alias[3] )
  {
    int in = value ? alias == recorded_next && !(((const unsigned char *)alias)[0x30] & 0x80) : !(((const unsigned char *)alias)[0x30] & 0x81);
    if ( !in )
      continue;
    if ( n == max )
      return -1;
    aliases[n++] = alias;
    if ( value )
      recorded_next = (const unsigned int *)alias[4];
  }
  return n;
}

/* the preferred register: the owner's first recorded unredirected binding in a free
   register (the bindings this call recorded skipped) */
static int preferred(const unsigned int *binding, unsigned int taken, const unsigned int *const *aliases, int count)
{
  const unsigned int *k;
  int a;
  for ( k = *(const unsigned int *const *)(binding[6] + 0x58); k; k = (const unsigned int *)k[1] )
  {
    int skip = k == binding;
    for ( a = 0; a < count && !skip; ++a )
      skip = aliases[a] == k;
    if ( !skip && !k[8] && (((const unsigned char *)k)[0x30] & 1) && ((const unsigned char *)k)[0x5c] == 97 && k[22] < 24
         && !(register_masks_register_binding[k[22]] & taken) )
      return (int)k[22];
  }
  return -1;
}

int inv_alloc_register_binding(const unsigned char *variable, const unsigned int *binding, int value, int *register_id)
{
  int group = (((const unsigned char *)binding)[0x30] & 0x20) != 0, location, taken_before, class_bit, count = 0, registers[24], n, k, hit = 0;
  unsigned int mask = 0, taken, free_bits;
  const unsigned int *aliases[256];
  *register_id = -1;
  if ( !opt_30_register_binding )
    return value ? inv_alloc_reg_scope(variable, 1) && recorded(binding, 97, (int)*(const unsigned int *)(variable + 4)) && (*register_id = (int)*(const unsigned int *)(variable + 4), 1)
                 : inv_alloc_reg_scope(variable, 0);
  if ( group && (count = eligible_aliases(binding, value, aliases, 256)) < 0 )
    return 0;
  if ( group && !count )
    return !value && !registers_taken_register_binding && recorded(binding, 0, 0);
  if ( value )
  {
    if ( !recorded(binding, 97, (int)binding[22]) || binding[22] >= 24 )
      return 0;
    *register_id = (int)binding[22], mask = register_masks_register_binding[binding[22]];
  }
  taken = registers_taken_register_binding & ~mask;
  /* the avail_asn readings */
  if ( group )
  {
    unsigned int flags = 0, one;
    int minimum;
    for ( k = 0; k < count; ++k )
    {
      if ( !inv_avail_asn_read((const unsigned int *)aliases[k][11], mask, &minimum, &one) )
        return 0;
      flags |= one;
    }
    if ( flags != taken )
      return 0;
  }
  else if ( !inv_avail_asn_masked((const unsigned int *)binding[11], 1, frame_size_register_binding, taken, mask) )
    return 0;
  location = preferred(binding, taken, aliases, value ? count : 0);
  class_bit = 1 << (backend_type_class_register_binding(variable + 24) & 31);
  if ( !(inv_allocate_rule_register(*register_id, location, &taken_before) & (unsigned int)class_bit) || (unsigned int)taken_before != taken )
    return 0;
  if ( !value )
    return !group || recorded(binding, 0, 0);
  /* the records, the owners' flag 8, the lives */
  if ( !group && !(((const unsigned char *)binding[6])[0x14] & 8) )
    return 0;
  for ( k = 0; k < count; ++k )
    if ( !recorded(aliases[k], 97, *register_id) || !(((const unsigned char *)aliases[k][6])[0x14] & 8) )
      return 0;
  for ( n = inv_mark_register_lives(variable, registers, 24, &free_bits), k = 0; k < n; ++k )
    hit |= registers[k] == *register_id;
  return hit;
}

/* --- The owners of the registers several declarations name (phase 12.2 item 7, P12_OWNERS) ------------------------

   The allocator gives each variable's life pieces a register (allocfreq 004030e1: the bindings in cost order,
   cost_order_raise 004042d7; a binding first takes the register another binding of its owner holds when free over its
   life, else the first free one of its class, alloc_register_binding 00402c7f / allocate_rule_register 004340d0), and
   add_sclife 0045195d chains a variable's pieces in statement order, one place at a time.  SDS debug records keeps a variable's
   registers (.dcl, one record per piece: the hypothesis of item 4) but not the statements, so which variable owns a
   register at a statement is lost where several are declared in it.  Taken back from the lines:
     webs: a register's definitions and the uses they reach (reaching definitions over the statements' flow; a
       read-modify-write joins its definition to the web it reads);
     rule 1t, a merged tail: the lines the core copied back from one tail opt_tail merged (copy_of) are the same
       variable's in every copy (find_extent 0047ddb4 merges the same trees only, expressions_equal 00484919), their
       webs one (owners_merged_tail; traced: the original compiler trace analysis/phase12/traces/merged-tail-v1.txt);
     rule 0, a temporary: a web whose definitions all load a constant or a symbol's address (genblk's temporary load,
       opt_freq's address cache) or a call's result registers belongs to no variable;
     rule 2, the entry: a web the function's entry reaches (a use before any definition) or that the parameter's entry
       load defines (repl_param 004055af: its home loaded from its frame slot in the first statement) is the
       parameter's;
     rule 3, the type: a definition of a data register by a byte (word) operation is a complete assignment of a 1 (2)
       byte variable only, by a long one (no zero-extension idiom: MOVEQ, CLR.L, EXT) of a 4-byte one (inst 0044db64
       chooses its rule by the type class); every sized write to the register counts (ADDQ.B, AND.W, CLR.B as MOVE.B),
       a narrower one completed by its idiom at its own width (MOVEQ #0 / CLR.L before it a long's, CLR.W a word's;
       EXT.W after it a word's, EXT.L / EXTB.L a long's), MOVEQ alone none (it assigns a char as well: `MOVEQ.L #0x70,D7`
       for an unsigned char), nor a long register copy (a narrowing conversion copies the register whole: `MOVE.L D0,D7`
       into a short after __dtosl) (owners_write_width);
     rule 3b, the operations' width: a comparison, a test, an arithmetic or logical operation, a shift, a clear or a
       move on the data register itself (not MOVEQ, which is always long, nor EXT, MULx, DIVx, whose widths are not the
       operand's type) is at the variable's own size (inst 0044db64 chooses the instruction's size by the type's:
       `char i` is CLR.B / ADDQ.B / CMP.B, `int i` MOVEQ.L / ADDQ.L / CMP.L; traced: the original compiler trace
       and the register as a long index (`(An,Dn.L*k)`) is a long's: a candidate smaller than the widest goes (a long
       copy into a short's home after a narrowing conversion, `MOVE.L D0,D7`, misleads it; measured: excluding such
       copies loses more, an int given a call's result is the same line);
     rule 3t, a temporary's width: a data register's web written only by long constant loads (MOVE.L #c, opt_freq's
       temporary, alloc_expression 00403754: `*(signed char *) 0xFFFFFC1F` caches the integer constant in a data
       register, MOVE.L #0xFFFFFC1F,D7) with no 4-byte candidate is no variable's, whatever rule 5's count of the
       records would give it: inst 0044db64 prints a byte's or a word's constant at its type's size (MOVE.B, MOVE.W) or
       as MOVEQ, never MOVE.L #c (rule 3's evidence) (traced:
       the original compiler trace analysis/phase12/traces/temp-width-v1.txt: s and m in D7, then "; D7 <-
       (temp 1) = 0xFFFFFC1F (Loading)"; the recorded example);
     rule 3p, a pointer's step: an address register's auto-increment or decrement `(An)+` / `-(An)` of size s steps
       its pointer by s bytes, a multiple of the pointee's size (absorb_increment 0046922f, find_indirect_of 004696e5):
       a pointer whose pointee's size divides no such s goes (owners_pointer_step);
     rule 3m, a scalar pointer's elements: an access through an address register at a displacement (`d(An)`) reads a
       scalar pointee's element, of its size (parse_postfix_expression 0043e553, make_indirection 0048b806): a
       candidate pointing to a scalar of another size goes (owners_member_access; structures not judged);
     rule 4, one place at a time: a variable owning a web cannot own another register's web whose lines overlap it;
     rule 5, the records: SDS debug records's .dcl has one record per variable and register (the compiler's `.S r,0x61,...` /
       `0x66` lines: a variable with two pieces in A5 has one; no name repeats in a CANDIDATES row), so a record says
       the variable owns at least one web there, its pieces not counted: when the records still owning none are as
       many as the webs left, this web is one of theirs (rule 0's count the same);
     rule 8, the signedness the web's code shows (inst 0044db64 and crunch 00421eaf choose an operation's rule by its
       type class): a branch after a comparison of the register at a byte's or a word's width (crunch narrows a
       promoted comparison to the operands' type) is BLT / BGE / BGT / BLE for a signed variable, BLO / BHS / BHI / BLS
       for an unsigned one; at a long's width a signed branch needs both operands signed; a copy of the register
       widened (EXT / EXTB.L after it) is a signed variable's, zero-extended (MOVEQ #0 / CLR before it) an unsigned
       one's; a long copy divided (DIVS / DIVU) or shifted right (ASR / LSR) the same.  The candidates of the other
       signedness go (traced: the original compiler trace analysis/phase12/traces/sign-cmp-v1.txt);
     rule 6, the tie-break (only what rules 0-5 and 8 leave): the first declared candidate (new_owner_binding 004049fa
       numbers the owners as make_lifetimes meets them, and cost_order_raise 004042d7 keeps that order for equal surplus
       and tie); a same-typed owner swap keeps the code (analysis/phase12/owners-permutations).  The owner's preferred
       register (alloc_register_binding at 53-63, 74-84) as a rule was measured and dropped: it reasons from the pieces
       owned so far, and on the gate corpus' functions its 10 decisions were worse than the declaration order
       (inverse-tests/test_real_owners.c against the compiler's binding notes);
     rule 9, D0's records (before all): a variable is given D0 only by the output's shift (the register rules, the
       allocator's, are D7-D2 and A5-A2, A6: init_target_description 0046772f at 298-310; scratch_substitute 0046800a
       gives a shifted binding D1, else D0 when the code's scratch_registers_used lacks it), and dofunc 00445424 shifts
       only in a function without a call or an interrupt return (inv_split_calls_shifting).  An unreferenced variable
       (opt_freq 00401cb0 at 299-303: class 0x66, value 0, no life record; toobj prints `.S 0,0x66`) has SDS debug records's
       `l r "D0"` as well: the converter keeps the value, not the class (example_symbol's ChipRev: A0's code is the
       compile with it unreferenced; traced: the original compiler trace
       analysis/phase12/traces/unreferenced-d0-v1.txt).  So in a function that cannot shift, D0's records are unreferenced variables',
       owning no web (owners_unreferenced_d0; in the gate corpus' 531 compilations no binding is D0's, 5241 `.S 0,0x66`);
       nor where no record is D1's: the shift gives D1 before D0 (owners_unreferenced_d0_order).
   Every decision is logged ("OWNER", "TIEBREAK").  Cost: O(L * D / 32 * S) for the reaching definitions (L lines, D
   definitions of a register, S statements, bitsets), O(W^2) for rule 4 (W webs), O(L * 16) memory. */

/* (the line's instruction an operation at its own size on its operands, .W or .L: a move, compare, test, arithmetic or
   logical one; not a bit operation, whose register operand is a long by the architecture whatever the variable's size
   (`BTST #0,D6` of a byte: the recorded example), nor a shift's count, an extension, a product or a quotient.  O(1)) */
static int sized_operation(const char *line)
{
  static const char *const ops[] = {"MOVE.", "CMP.", "TST.", "ADD.", "SUB.", "AND.", "OR.", "EOR.", "NEG.", "NOT.", 0};
  const char *op = line + strspn(line, "\t");
  int k;
  for ( k = 0; ops[k]; ++k )
    if ( !strncmp(op, ops[k], strlen(ops[k])) )
      return op[strlen(ops[k])] == 'W' || op[strlen(ops[k])] == 'L';
  return 0;
}
/* (data register r an operand of the line's instruction by itself, read at the operation's size, not an index register
   `(An,Dn.W)` that split_calls' line registers count whole.  O(the line)) */
static int bare_operand(const char *line, int r)
{
  const char *at = line + strspn(line, "\t"), *start;
  int depth = 0;
  at += strcspn(at, "\t");
  for ( start = at += *at == '\t'; ; ++at )
    if ( *at == '(' )
      ++depth;
    else if ( *at == ')' )
      --depth;
    else if ( (*at == ',' && !depth) || !*at || *at == '\t' || *at == '\n' || *at == ' ' || *at == ';' )
    {
      if ( at - start == 2 && start[0] == 'D' && start[1] == '0' + r )
        return 1;
      if ( *at != ',' )
        return 0;
      start = at + 1;
    }
}
/* (data register r read only as a word index register `(An,Dn.W)` in the line's operands: the effective address takes
   the index's low word, sign-extended (MC68000 PRM 2.2.8, an index of size .W), and inst 0044db64 prints a short
   variable's index so: the read is the low word's alone, the register's upper part not read (owners_index_word: two
   shorts one register holds in turn are two webs, the recorded example's XD and YD in D6).  O(the line)) */
static int index_word_only(const char *line, int r)
{
  char reg[4];
  const char *at = line + strspn(line, "\t"), *p;
  int all = 0, word = 0;
  snprintf(reg, sizeof(reg), "D%d", r);
  at += strcspn(at, "\t");   /* (the operands) */
  for ( p = at; (p = strstr(p, reg)) != 0; p += 2 )
  {
    if ( p > at && (isalnum((unsigned char)p[-1]) || p[-1] == '_') )
      continue;   /* (a label's text: L1A8D6) */
    ++all;
    word += p[-1] == ',' && !strncmp(p + 2, ".W)", 3);
  }
  return all > 0 && all == word;
}
/* A read of a data register at a width no definition reaching it wrote: its low part reached by a definition, a part
   above it by the function's entry alone (no definition writes it on the way) is no read of that definition's
   variable (inst 0044db64 reads a variable at its type's size, a narrower one widened first: EXT, MOVEQ #0 / CLR before
   it, rule 3's idioms, which write the whole register) but of one no definition reaches: find_vars 00450f00 binds such a
   use at its statement alone (statement_binding 0045154a), the allocator gives it a register free there, the bits of
   the register's last value read (the recorded example's int_buff: `CMP.L D0,D7` / `TST.L D7` / `MOVE.L D7,-(A7)` after
   the parameter i's `MOVE.B %+7(A7),D7`; the original compiler's notes "; dead <- i", "; D7 <- int_buff",
   synthetic-owners-uninitialized.i; trace the original compiler trace analysis/phase12/traces/
   uninitialized-read-v1.txt).  Such reads join a web of their own (node nd + 1), a 4-byte record's by rule 3b; only
   where the register is an operand by itself of an operation at its own size (an index register's parts are counted
   whole: the recorded example's `PEA 0(A0,D5.W)` after `MOVE.W ...,D5`; a bit operation's register is a long: the recorded example's
   `BTST #0,D6` after `MOVE.B ...,D6`).
   set: the parts' reaching definitions (bit nd the entry).  1 when the read is one.  O(parts x words) */
static int uninitialized_read(unsigned int (*set)[INV_OWNER_LINES / 32 + 1], unsigned int rp, int nparts, int nd, int words)
{
  int p, j, defined_low = 0, entry_only_above = 0;
  for ( p = 0; p < nparts; ++p )
  {
    int entry = 0, other = 0;
    if ( !(rp >> p & 1) )
      continue;
    for ( j = 0; j < words; ++j )
      other |= (set[p][j] & ~(j == nd / 32 ? 1u << nd % 32 : 0u)) != 0, entry |= j == nd / 32 && (set[p][j] >> nd % 32 & 1);
    if ( other && !entry_only_above )
      defined_low = 1;
    else if ( entry && !other && defined_low )
      entry_only_above = 1;
  }
  return nparts > 1 && defined_low && entry_only_above;
}
/* rule 5c's matching: Kuhn's augmenting path for record u over the later webs (their candidates), match[] the web's
   record or -1, seen[] this search's visits.  1 when u gets a web.  O(webs x candidates) per call */
static int cover_augment(int u, const int *webs, int nw, int (*cand)[32], const int *ncand, int *match, char *seen)
{
  int j, k;
  for ( j = 0; j < nw; ++j )
  {
    if ( seen[j] )
      continue;
    for ( k = 0; k < ncand[webs[j]] && cand[webs[j]][k] != u; ++k )
      ;
    if ( k == ncand[webs[j]] )
      continue;
    seen[j] = 1;
    if ( match[j] < 0 || cover_augment(match[j], webs, nw, cand, ncand, match, seen) )
      return match[j] = u, 1;
  }
  return 0;
}

static int owner_find(int *parent, int x)
{
  while ( parent[x] != x )
    x = parent[x] = parent[parent[x]];
  return x;
}

static void owner_union(int *parent, int a, int b)
{
  a = owner_find(parent, a), b = owner_find(parent, b);
  if ( a != b )
    parent[a < b ? b : a] = a < b ? a : b;   /* (the smaller node the root: the earlier definition) */
}

static void owner_log(InvOwnerResult *out, const char *text)
{
  int n = (int)strlen(out->log), m = (int)strlen(text);
  if ( n + m + 2 < (int)sizeof(out->log) )
  {
    memcpy(out->log + n, text, (unsigned int)m);
    out->log[n + m] = '\n', out->log[n + m + 1] = 0;
  }
}

static int owner_operands(const char *line, char *op, char *size, char *a, char *b);
/* (two mnemonics' order, lfind's) */
static int owner_by_name(const void *a, const void *b)
{
  return strcmp(*(const char *const *)a, *(const char *const *)b);
}

/* rule 3b: the widest operation on web w's data register itself (1, 2, 4; 0 none): each of its lines naming the
   register as an operand, not inside an address but as a long index.  O(the web's lines) */
static int owner_web_width(const InvOwnerInput *in, const InvOwnerResult *out, int w)
{
  static const char *const sized[] = {"CMP", "TST", "ADD", "ADDQ", "SUB", "SUBQ", "AND", "OR", "EOR", "NOT", "NEG", "CLR", "MOVE", "LSL",
                                      "LSR", "ASL", "ASR", "ROL", "ROR"};
  char reg[8], longer[8], op[16], sz, a[16], b[16];
  int g, widest = 0, r = out->web_register[w];
  if ( r >= 8 )
    return 0;
  snprintf(reg, sizeof(reg), "D%d", r), snprintf(longer, sizeof(longer), "D%d.L", r);
  for ( g = out->web_first[w]; g <= out->web_last[w] && g < in->lines; ++g )
  {
    int n, width;
    if ( out->use_web[g * 16 + r] != w && out->def_web[g * 16 + r] != w )
      continue;
    if ( strstr(in->line[g], longer) && strchr(in->line[g], '(') )
      widest = 4;   /* (a long index) */
    if ( !(n = owner_operands(in->line[g], op, &sz, a, b)) || !(width = sz == 'B' ? 1 : sz == 'W' ? 2 : sz == 'L' ? 4 : 0) )
      continue;
    {
      const char *key = op;
      unsigned int count = sizeof(sized) / sizeof(sized[0]);
      if ( lfind(&key, sized, &count, sizeof(sized[0]), owner_by_name) && (!strcmp(a, reg) || (n == 2 && !strcmp(b, reg))) && width > widest )
        widest = width;
    }
  }
  return widest;
}

/* rule 3w's evidence: a line of web w reading its data register as a long source operand of an arithmetic, logical or
   compare operation (ADD.L Dn,X ...) or as a long index: 1.  inst 0044db64 reads a variable at its type's size, a
   narrower one converted first (MOVEQ #0 / MOVE.W Dn,Dx, EXT): no line reads a short's register as a long.  O(the
   web's lines) */
static int owner_long_read(const InvOwnerInput *in, const InvOwnerResult *out, int w)
{
  static const char *const ops[] = {"ADD", "SUB", "AND", "OR", "EOR", "CMP"};
  char reg[8], longer[8], op[16], sz, a[16], b[16];
  int g, r = out->web_register[w];
  if ( r >= 8 )
    return 0;
  snprintf(reg, sizeof(reg), "D%d", r), snprintf(longer, sizeof(longer), "D%d.L", r);
  for ( g = out->web_first[w]; g <= out->web_last[w] && g < in->lines; ++g )
  {
    const char *key = op;
    unsigned int count = sizeof(ops) / sizeof(ops[0]);
    if ( out->use_web[g * 16 + r] != w )
      continue;
    if ( strstr(in->line[g], longer) && strchr(in->line[g], '(') )
      return 1;   /* (a long index) */
    if ( owner_operands(in->line[g], op, &sz, a, b) == 2 && sz == 'L' && !strcmp(a, reg) && strcmp(b, reg)
         && lfind(&key, ops, &count, sizeof(ops[0]), owner_by_name) )
      return 1;
  }
  return 0;
}

/* (a declared kind's signedness: an integer's (base 2-5, no derivation) 1 signed, 2 unsigned (0x20); 0 another.  O(1)) */
static int owner_kind_sign(int kind)
{
  return kind >= 0 && (kind & 0xf) >= 2 && (kind & 0xf) <= 5 && !(kind & ~0x3f) ? (kind & 0x20 ? 2 : 1) : 0;
}

/* (a branch's condition class: 1 signed, 2 unsigned, 0 another.  O(1)) */
static int owner_branch_sign(const char *line)
{
  static const char *const signed_cc[] = {"\tBLT\t", "\tBGE\t", "\tBGT\t", "\tBLE\t"}, *const unsigned_cc[] = {"\tBLO\t", "\tBHS\t", "\tBHI\t", "\tBLS\t"};
  int k;
  for ( k = 0; k < 4; ++k )
    if ( !strncmp(line, signed_cc[k], 5) )
      return 1;
    else if ( !strncmp(line, unsigned_cc[k], 5) )
      return 2;
  return 0;
}

/* (a line "\t<OP>.<s>\t<a>,<b>": the size letter, the operands split at the comma outside parentheses
   (`(0x3801AC,A0),D6`), each cut to 15 characters; 0 when not that shape.  O(line)) */
static int owner_operands(const char *line, char *op, char *size, char *a, char *b)
{
  char ops[64];
  const char *k;
  int depth = 0;
  if ( sscanf(line, "\t%15[^.\t].%c\t%63[^\n\t ]", op, size, ops) != 3 )
    return 0;
  for ( k = ops; *k && !(*k == ',' && !depth); ++k )
    depth += *k == '(' ? 1 : *k == ')' ? -1 : 0;
  snprintf(a, 16, "%.*s", (int)(k - ops), ops);
  if ( !*k )
    return b[0] = 0, 1;
  snprintf(b, 16, "%s", k + 1);
  return 2;
}

/* rule 8: the signedness web w's code shows, 1 signed, 2 unsigned, 0 none (or both).  Its lines (the uses of its
   register r) against the next or the previous line.  O(the web's lines) */
static int owner_web_sign(const InvOwnerInput *in, const InvOwnerResult *out, int w, int size)
{
  char reg[4], op[16], sz, a[16], b[16], op2[16], sz2, a2[16], b2[16];
  int g, found = 0, r = out->web_register[w];
  if ( r >= 8 )
    return 0;
  snprintf(reg, sizeof(reg), "D%d", r);
  for ( g = out->web_first[w]; g <= out->web_last[w] && g < in->lines; ++g )
  {
    int n, sign = 0, width;
    if ( out->use_web[g * 16 + r] != w || !(n = owner_operands(in->line[g], op, &sz, a, b)) )
      continue;
    width = sz == 'B' ? 1 : sz == 'W' ? 2 : sz == 'L' ? 4 : 0;
    if ( (!strcmp(op, "CMP") && n == 2 && (!strcmp(a, reg) || !strcmp(b, reg))) || (!strcmp(op, "TST") && n == 1 && !strcmp(a, reg)) )
    {
      int c = g + 1 < in->lines ? owner_branch_sign(in->line[g + 1]) : 0;
      if ( width && width == size && size < 4 )
        sign = c;                       /* (a narrowed comparison: the variable's own type) */
      else if ( width == 4 && size == 4 && c == 1 )
        sign = 1;                       /* (a long's: signed only with both operands signed) */
    }
    else if ( !strcmp(op, "MOVE") && n == 2 && !strcmp(a, reg) && b[0] == 'D' && !b[2] && width == size )
    {
      /* a copy of the register into Dk: what the next line does to Dk, or what the previous one did */
      int m = g + 1 < in->lines ? owner_operands(in->line[g + 1], op2, &sz2, a2, b2) : 0;
      if ( m == 1 && !strcmp(a2, b) && (!strcmp(op2, "EXT") || !strcmp(op2, "EXTB")) )
        sign = 1;
      else if ( m == 2 && !strcmp(b2, b) && size == 4 && (!strcmp(op2, "DIVS") || !strcmp(op2, "ASR")) )
        sign = 1;
      else if ( m == 2 && !strcmp(b2, b) && size == 4 && (!strcmp(op2, "DIVU") || !strcmp(op2, "LSR")) )
        sign = 2;
      else if ( g > 0 && size < 4 && (m = owner_operands(in->line[g - 1], op2, &sz2, a2, b2)) > 0
                && ((!strcmp(op2, "MOVEQ") && m == 2 && !strcmp(a2, "#0") && !strcmp(b2, b)) || (!strcmp(op2, "CLR") && m == 1 && !strcmp(a2, b))) )
        sign = 2;                       /* (zero-extended: MOVEQ #0 / CLR then the narrower move) */
    }
    if ( sign )
      found |= sign;
  }
  return found == 3 ? 0 : found;
}

/* rule 3t's evidence: every definition of web w (a data register's) a long constant load "MOVE.L #c,Dn": 1.  O(the web's
   lines) */
static int owner_long_constants(const InvOwnerInput *in, const InvOwnerResult *out, int w)
{
  int g, r = out->web_register[w], defs = 0;
  if ( r >= 8 )
    return 0;
  for ( g = out->web_first[w]; g <= out->web_last[w] && g < in->lines; ++g )
    if ( out->def_web[g * 16 + r] == w )
    {
      if ( strncmp(in->line[g], "\tMOVE.L\t#", 9) )
        return 0;
      ++defs;
    }
  return defs > 0;
}

/* rule 3p's evidence: the sizes of web w's auto-increments and decrements, "(An)+" / "-(An)" accesses through its
   address register (1 byte bit 0, 2 bit 1, 4 bit 2).  absorb_increment 0046922f (at 81) folds a pointer's step `p += c`
   into a neighbouring access only when that access's size is the step's bytes (find_indirect_of 004696e5 with
   abs32(step_size)), the step c times the pointee's size (indexed_address_scale): the pointee's size divides the access's
   (`MOVE.B (A5)+,(A4)+` steps char pointers).  O(the web's lines) */
static unsigned int owner_steps(const InvOwnerInput *in, const InvOwnerResult *out, int w)
{
  int g, r = out->web_register[w];
  unsigned int sizes = 0;
  char post[8], pre[8];
  if ( r < 8 || r > 14 )
    return 0;
  snprintf(post, sizeof(post), "(A%d)+", r - 8), snprintf(pre, sizeof(pre), "-(A%d)", r - 8);
  for ( g = out->web_first[w]; g <= out->web_last[w] && g < in->lines; ++g )
  {
    const char *line = in->line[g], *dot = strchr(line + 1, '.'), *tab = strchr(line + 1, '\t');
    if ( (out->use_web[g * 16 + r] != w && out->def_web[g * 16 + r] != w) || !dot || !tab || dot > tab
         || (!strstr(line, post) && !strstr(line, pre)) )
      continue;
    sizes |= dot[1] == 'B' ? 1u : dot[1] == 'W' ? 2u : dot[1] == 'L' ? 4u : 0u;
  }
  return sizes;
}

/* rule 3m's evidence: web w's accesses through its address register at a displacement, `d(An)` / `(An)` operands of a
   sized operation (not an address's LEA / PEA, not an auto-increment's or an index's), their sizes into sizes[] (at
   most max); their count.  O(the web's lines) */
static int owner_member_accesses(const InvOwnerInput *in, const InvOwnerResult *out, int w, int *sizes, int max)
{
  int g, k, parts, r = out->web_register[w], n = 0;
  char op[16], size, a[16], b[16], base[8], *end;
  if ( r < 8 || r > 14 )
    return 0;
  snprintf(base, sizeof(base), "(A%d)", r - 8);
  for ( g = out->web_first[w]; g <= out->web_last[w] && g < in->lines && n < max; ++g )
  {
    if ( out->use_web[g * 16 + r] != w || !(parts = owner_operands(in->line[g], op, &size, a, b)) || !strcmp(op, "LEA")
         || !strcmp(op, "PEA") || (size != 'B' && size != 'W' && size != 'L') )
      continue;
    for ( k = 0; k < parts && n < max; ++k )
    {
      const char *x = k ? b : a, *at = strstr(x, base);
      if ( !at || at[strlen(base)] || (at > x && (strtol(x, &end, 0), end != at)) )
        continue;   /* (no such operand; an increment's `(An)+` / `-(An)`, an index's) */
      sizes[n++] = size == 'B' ? 1 : size == 'W' ? 2 : 4;
    }
  }
  return n;
}

/* rule 3: the width a definition at line g of its data register completes (1, 2, 4; 0 none): its own sized write's,
   widened by the idiom around it (a clear before, an extension after).  O(1) lines */
static int owner_write_width(const InvOwnerInput *in, int g)
{
  static const char *const sized[] = {"ADD", "ADDQ", "AND", "ASL", "ASR", "CLR", "EOR", "LSL", "LSR", "MOVE", "NEG", "NOT", "OR", "ROL", "ROR", "SUB",
                                      "SUBQ"};
  char op[16], sz, a[16], b[16], op2[16], sz2, a2[16], b2[16];
  const char *reg, *key = op;
  unsigned int count = sizeof(sized) / sizeof(sized[0]);
  int n = owner_operands(in->line[g], op, &sz, a, b), width, m;
  if ( !n || !(width = sz == 'B' ? 1 : sz == 'W' ? 2 : sz == 'L' ? 4 : 0) || !lfind(&key, sized, &count, sizeof(sized[0]), owner_by_name) )
    return 0;
  reg = n == 2 ? b : a;
  if ( reg[0] != 'D' || reg[2] || (!strcmp(op, "MOVE") && width == 4 && (a[0] == '#' || ((a[0] == 'D' || a[0] == 'A') && !a[2]))) )
    return 0;   /* (not a data register's; a long constant: an address or a number, rule 0's; a long register copy: a wider
                   value narrowed into a short's or a char's home is copied whole, `MOVE.L D0,D7` after __dtosl) */
  if ( g + 1 < in->lines && (m = owner_operands(in->line[g + 1], op2, &sz2, a2, b2)) == 1 && !strcmp(a2, reg)
       && (!strcmp(op2, "EXT") || !strcmp(op2, "EXTB")) )
    return sz2 == 'W' ? 2 : 4;   /* (extended in place) */
  if ( width < 4 && g > 0 && (m = owner_operands(in->line[g - 1], op2, &sz2, a2, b2)) > 0 )
  {
    if ( m == 2 && !strcmp(op2, "MOVEQ") && !strcmp(a2, "#0") && !strcmp(b2, reg) )
      return 4;
    if ( m == 1 && !strcmp(op2, "CLR") && !strcmp(a2, reg) && (sz2 == 'L' || (sz2 == 'W' && width == 1)) )
      return sz2 == 'L' ? 4 : 2;
  }
  return width;
}

/* rule 9 (above): the registers among `registers` (the records' registers) a declaration can bind in a function of
   these lines, D0 aside when the function cannot shift, or when no record is D1's: dofunc 00445424 shifts the declared
   variables' registers first (861-888, the symbol chain's order; opt_freq's temporaries after, 890-900) and
   scratch_substitute 0046800a gives D1 before D0, D0 only when D1 is in scratch_registers_used already; the code's own
   temporaries take D0 first (the load lists' pending choice), so D1 is used before the variables' shift only by an
   earlier variable shifted there, a D1 record (the recorded example's temp, the recorded example's heat and MASK: no D1
   record, their D0 records unreferenced variables').  O(n) */
unsigned int inv_alloc_register_binding_declared(char (*lines)[INV_LINE], int n, unsigned int registers)
{
  int shifting = (registers & 1u) ? inv_split_calls_shifting(lines, n) : 0;
  if ( (registers & 1u) && !shifting && !inv_rules_off("owners_unreferenced_d0") )
    registers &= ~1u;
  else if ( (registers & 1u) && shifting && !(registers & 2u) && !inv_rules_off("owners_unreferenced_d0_order") )
    registers &= ~1u;
  return registers;
}

/* rule 4's places, the lives (alloc_register_binding 00402c7f places a binding over its life's statements; two lives of
   one variable never meet): the line boundaries where a web's value is live, the boundary after line p when a use of
   the web follows with no write of its register between (backward from each use over the lines of its statement and
   the statements' predecessors; a write of the register stops it, a read-modify-write of the web goes on).  A web that
   reads its register at a line and another written at that line (a move between registers) do not meet.  Bit p of
   owner_live[w]: the boundary after line p.  O(webs x lines) time, O(webs x lines / 32) memory (calloc once) */
static unsigned int *owner_live;
static int owner_live_words;

static void owner_live_points(const InvOwnerInput *in, const InvOwnerResult *out)
{
  static int pred_first[INV_OWNER_STATEMENTS + 1], pred_list[2 * INV_OWNER_STATEMENTS], statement_of[INV_OWNER_LINES];
  static int stack[INV_OWNER_LINES];
  int s, k, g, w, n = 0;
  owner_live_words = (in->lines + 32) / 32;
  if ( !owner_live && !(owner_live = calloc((unsigned int)INV_OWNER_WEBS * (INV_OWNER_LINES / 32 + 1), sizeof(unsigned int))) )
    return;
  memset(owner_live, 0, sizeof(unsigned int) * (unsigned int)out->webs * (unsigned int)owner_live_words);
  /* (the statements' predecessors, counted then placed) */
  memset(pred_first, 0, sizeof(int) * (unsigned int)(in->statements + 1));
  for ( s = 0; s < in->statements; ++s )
    for ( k = 0; k < 2; ++k )
      if ( in->successors[2 * s + k] >= 0 )
        ++pred_first[in->successors[2 * s + k] + 1];
  for ( s = 0; s < in->statements; ++s )
    pred_first[s + 1] += pred_first[s];
  {
    static int fill[INV_OWNER_STATEMENTS];
    memcpy(fill, pred_first, sizeof(int) * (unsigned int)in->statements);
    for ( s = 0; s < in->statements; ++s )
      for ( k = 0; k < 2; ++k )
        if ( in->successors[2 * s + k] >= 0 )
          pred_list[fill[in->successors[2 * s + k]]++] = s;
  }
  for ( s = 0; s < in->statements; ++s )
    for ( g = in->first[s]; g < in->first[s + 1]; ++g )
      statement_of[g] = s;
  for ( w = 0; w < out->webs; ++w )
  {
    int r = out->web_register[w];
    unsigned int *live = owner_live + (unsigned int)w * (unsigned int)owner_live_words;
    n = 0;
    for ( g = out->web_first[w]; g <= out->web_last[w]; ++g )
      if ( out->use_web[g * 16 + r] == w && n < INV_OWNER_LINES )
        stack[n++] = g;   /* (the boundary before each use) */
    while ( n > 0 )
    {
      /* the boundaries before line q: after q - 1 in its statement, else after each predecessor's last line */
      int q = stack[--n], j = pred_first[statement_of[q]], end = pred_first[statement_of[q] + 1], p;
      if ( q > in->first[statement_of[q]] )
        j = 0, end = 1;
      for ( ; j < end; ++j )
      {
        p = q > in->first[statement_of[q]] ? q - 1 : in->first[pred_list[j] + 1] - 1;
        if ( p < 0 || (q == in->first[statement_of[q]] && in->first[pred_list[j] + 1] == in->first[pred_list[j]]) || live[p / 32] >> p % 32 & 1 )
          continue;
        live[p / 32] |= 1u << p % 32;
        if ( (out->def_web[p * 16 + r] < 0 || out->use_web[p * 16 + r] == w) && n < INV_OWNER_LINES )
          stack[n++] = p;   /* (no write of the register at p, or a read-modify-write of the web: live before p too) */
      }
    }
  }
}

/* two webs' lives meet: a boundary where both values are live.  O(lines / 32) */
static int owner_lives_meet(int x, int w)
{
  const unsigned int *a = owner_live + (unsigned int)x * (unsigned int)owner_live_words, *b = owner_live + (unsigned int)w * (unsigned int)owner_live_words;
  int k;
  for ( k = 0; k < owner_live_words; ++k )
    if ( a[k] & b[k] )
      return 1;
  return 0;
}

static const InvOwnerResult *owner_sorted;
static int owner_by_first(const void *a, const void *b)
{
  int x = owner_sorted->web_first[*(const int *)a], y = owner_sorted->web_first[*(const int *)b];
  return x != y ? (x > y) - (x < y) : (*(const int *)a > *(const int *)b) - (*(const int *)a < *(const int *)b);
}

/* (the registers live after line e: read by a later line before written, along the lines in order (a block's local
   view, as local_subexpressions 00475cc0 works per block).  O(lines)) */
static unsigned int live_after_line(const unsigned int *reads, const unsigned int *writes, int e, int lines)
{
  unsigned int live = 0, written = 0;
  int g;
  for ( g = e + 1; g < lines; ++g )
    live |= reads[g] & ~written, written |= writes[g];
  return live;
}
/* rule 7a, an action's own register (alloc_register_binding 00402c7f binds over the actions' index bitmaps: two
   variables live in one action interfere, so a web whose value the action computes from a read of the register's
   earlier web, the read and the write one action, is that web's variable's (`temp2 = (D6 - 60000 * temp2) / 1000`:
   MULU.L D7,D1 ... MOVE.L D0,D7).  The value's lines traced back from the web's first line in its statement; a
   register the trace meets that a later statement reads (a common subexpression's temporary, local_subexpressions
   00475cc0's action of its own before the statement: `MOVE.L %+4(A7),D6 ... SUB.L D0,D6` read again below) ends the
   action there.  The earlier web, -1 none.  O(the statement's lines) */
static int action_continues(const InvOwnerInput *in, const InvOwnerResult *out, const unsigned int *reads, const unsigned int *writes,
                            const int *statement_of, int w)
{
  int r = out->web_register[w], d = out->web_first[w], s = statement_of[d], g, last[16], x;
  unsigned int want = reads[d] & ~(1u << r), live = live_after_line(reads, writes, in->first[s + 1] - 1, in->lines) & ~(1u << r);
  /* (a register's value another action leaves: its last write in the statement, read after the statement) */
  memset(last, 0xff, sizeof(last));
  for ( g = in->first[s]; g < in->first[s + 1]; ++g )
    for ( x = 0; x < 16; ++x )
      if ( writes[g] >> x & 1 )
        last[x] = g;
  for ( g = d - 1; g >= in->first[s] && want; --g )
  {
    unsigned int flows = writes[g] & want, boundary = 0;
    if ( !flows )
      continue;
    want &= ~writes[g];
    for ( x = 0; x < 16; ++x )
      if ( (flows >> x & 1) && (live >> x & 1) && last[x] == g )
        boundary |= 1u << x;
    if ( boundary )
      continue;   /* (another action's value) */
    if ( (reads[g] >> r & 1) && out->use_web[g * 16 + r] >= 0 && out->use_web[g * 16 + r] != w )
      return out->use_web[g * 16 + r];
    want |= reads[g] & ~(1u << r);
  }
  return -1;
}
/* rule 7b, a common subexpression's operand (local_subexpressions 00475cc0: an expression's temporary is valid while no
   assignment to its operands comes between, scan_block_subexpressions kills it at one): a temporary (an allocatable
   register no record names) written before the web's first line and read after it, not written between, whose value's
   lines read a variable's web: that variable is no owner of this web (example_symbol's D6 = tot_msec - 3600000 * temp
   read by both later statements: the D7 web between them is temp2's, not temp's).  The variables into excluded[]; with
   operand_webs set, the operands' webs (owned or not yet) into it as well (operand_count of them: the CAND rows' NOTSAME).
   O(16 x lines) */
static int *operand_webs, operand_count;
static void subexpression_operands(const InvOwnerInput *in, const InvOwnerResult *out, const unsigned int *reads, const unsigned int *writes,
                                   const int *statement_of, unsigned int registers, int w, char *excluded)
{
  int r = out->web_register[w], d = out->web_first[w], x, g, dx, used;
  for ( x = 2; x < 15; ++x )
  {
    unsigned int want;
    if ( x == r || x == 8 || x == 9 || (registers >> x & 1) )
      continue;   /* (a scratch register or a variable's: no temporary of local_subexpressions) */
    for ( dx = d - 1; dx >= 0 && !(writes[dx] >> x & 1); --dx )
      ;
    if ( dx < 0 )
      continue;
    for ( used = 0, g = d + 1; g < in->lines && !used && !(writes[g] >> x & 1); ++g )
      used = reads[g] >> x & 1;
    for ( g = dx; g < d && used; ++g )
      if ( !strncmp(in->line[g], "\tB", 2) || !strncmp(in->line[g], "\tJMP", 4) || !strncmp(in->line[g], "\tRT", 3) )
        used = 0;   /* (a block's end between: no local subexpression) */
    if ( !used )
      continue;
    want = reads[dx] | (1u << x);
    for ( g = dx; g >= in->first[statement_of[dx]] && want; --g )
    {
      unsigned int y, hit = g == dx || (writes[g] & want);
      if ( !hit )
        continue;
      if ( g != dx )
        want = (want & ~writes[g]) | reads[g];
      for ( y = 0; y < 16; ++y )
      {
        if ( operand_webs && (reads[g] >> y & 1) && (registers >> y & 1) && out->use_web[g * 16 + y] >= 0 && operand_count < 64 )
          operand_webs[operand_count++] = out->use_web[g * 16 + y];
        if ( (reads[g] >> y & 1) && (registers >> y & 1) && out->use_web[g * 16 + y] >= 0 && out->web_owner[out->use_web[g * 16 + y]] >= 0 )
          excluded[out->web_owner[out->use_web[g * 16 + y]]] = 1;
      }
    }
  }
}

/* rule 10's variable read through the cached register as its pointee: fold_constants 004436fc converts the constant to
   each occurrence's type (the variable's: INV_DRIVER_CONVERT above), so a read through the register is a read of the
   pointee or of a part of it (a member, an element, a narrowed low part), never wider than the pointee: `MOVE.L (A5)`
   reads no `unsigned char *`'s object.  the recorded example: opt_freq's temporary of &DecTime, the double read as its
   halves 4(A3) and (A3), beside the unreferenced `unsigned char *rawpt3` (its D0 record); traced:
   the original compiler trace analysis/phase12/traces/fold-width-v1.txt (switch owners_fold_pointee_width).  1
   when every sized access through the register from the load to the last read fits.  O(lines x the line's length) */
static int pointee_reads_fit(const InvOwnerInput *in, int r, int from, int last, int kind)
{
  const InvType *type = inv_inst_kind_type(inv_inst_pointee_kind(kind));
  int size = type ? inv_backend_type_size_bytes_quiet(type) : 0, g;
  char base[8];
  if ( size <= 0 || r < 8 || r > 14 || inv_rules_off("owners_fold_pointee_width") )
    return 1;
  snprintf(base, sizeof(base), "(A%d)", r - 8);
  for ( g = from + 1; g <= last && g < in->lines; ++g )
  {
    const char *line = in->line[g], *dot = strchr(line + 1, '.'), *tab = strchr(line + 1, '\t');
    int width;
    if ( !strstr(line, base) || !strncmp(line, "\tLEA\t", 5) || !strncmp(line, "\tPEA\t", 5) || !dot || !tab || dot > tab )
      continue;   /* (an address, not a read; an unsized operation) */
    width = dot[1] == 'B' ? 1 : dot[1] == 'W' ? 2 : dot[1] == 'L' ? 4 : 0;
    if ( width > size )
      return 0;
  }
  return 1;
}

/* the owners (the rules above).  O(L x D / 32 x S) for the webs, O(W^2) for rule 4 time; O(L x 16) memory */
int inv_alloc_register_binding_owners(const InvOwnerInput *in, InvOwnerResult *out)
{
  static unsigned int reads[INV_OWNER_LINES], writes[INV_OWNER_LINES], read_parts[INV_OWNER_LINES], parts[INV_OWNER_LINES];
  static int address[INV_OWNER_LINES], calls[INV_OWNER_LINES], statement_of[INV_OWNER_LINES];
  static int parent[INV_OWNER_LINES + 1], root_web[INV_OWNER_LINES + 1], plain_size[INV_OWNER_LINES];
  static unsigned int in_set[INV_OWNER_STATEMENTS][3][INV_OWNER_LINES / 32 + 1], set[3][INV_OWNER_LINES / 32 + 1];
  static int defs[INV_OWNER_LINES], def_index[INV_OWNER_LINES];
  static int cand[INV_OWNER_WEBS][32], ncand[INV_OWNER_WEBS];
  int counts[16];
  unsigned int registers = in->registers;
  char text[600];
  int g, r, s, w, k, q, write_width = !inv_rules_off("owners_write_width");
  if ( in->lines > INV_OWNER_LINES || in->statements > INV_OWNER_STATEMENTS || in->variables > INV_OWNER_VARIABLES )
    return -1;
  memset(out->def_web, 0xff, sizeof(int) * 16 * (unsigned int)in->lines);
  memset(out->use_web, 0xff, sizeof(int) * 16 * (unsigned int)in->lines);
  out->webs = out->ambiguities = out->tiebreaks = out->rule5 = 0, out->choices = 1, out->log[0] = 0, out->registers_added = 0;
  for ( s = 0; s < in->statements; ++s )
    for ( g = in->first[s]; g < in->first[s + 1]; ++g )
      statement_of[g] = s;
  for ( g = 0; g < in->lines; ++g )
  {
    calls[g] = 0;
    inv_split_calls_line_registers(in->line[g], &reads[g], &writes[g], &read_parts[g], &parts[g], &address[g], &calls[g]);
    /* a plain move's size (rule 3: inst stores a variable in its type's size): MOVE.B / MOVE.W / MOVE.L, CLR.B /
       CLR.W; 0 for any other write (codexp computing in the home register, the zero-extension idioms) */
    plain_size[g] = !strncmp(in->line[g], "\tMOVE.B\t", 8) || !strncmp(in->line[g], "\tCLR.B\t", 7) ? 1
                    : !strncmp(in->line[g], "\tMOVE.W\t", 8) || !strncmp(in->line[g], "\tCLR.W\t", 7) ? 2
                    : !strncmp(in->line[g], "\tMOVE.L\t", 8) && strncmp(in->line[g], "\tMOVE.L\t#", 9) ? 4 : 0;
  }
  /* rule 9: D0's records in a function that cannot shift, unreferenced variables' */
  memcpy(counts, in->counts, sizeof(counts));
  if ( !((registers = inv_alloc_register_binding_declared(in->line, in->lines, registers)) & 1u) )
    counts[0] = 0;
  /* the webs, register by register: reaching definitions by part (a data register's .B, the rest of .W, the rest of
     .L: a partial write keeps the parts it does not write, so a later wider read reaches both definitions) */
  for ( r = 0; r < 16; ++r )
  {
    int nd = 0, words, changed, first_web = out->webs, nparts = r < 8 ? 3 : 1, p;
    if ( !(registers >> r & 1) )
      continue;
    for ( g = 0; g < in->lines; ++g )
      if ( writes[g] >> r & 1 )
        def_index[g] = nd, defs[nd++] = g;
      else
        def_index[g] = -1;
    for ( k = 0; k <= nd + 1 && k <= INV_OWNER_LINES; ++k )
      parent[k] = k;   /* node nd: the entry (the value the register holds when the function starts); nd + 1: the reads
                          of a variable no definition reaches (owners_uninitialized_read) */
    words = (nd + 1 + 31) / 32;
    memset(in_set, 0, sizeof(in_set[0]) * (unsigned int)in->statements);
    if ( in->statements )
      for ( p = 0; p < nparts; ++p )
        in_set[0][p][nd / 32] |= 1u << nd % 32;
#define OWNER_RPARTS(g) (r < 8 ? read_parts[g] >> 3 * r & 7 : (reads[g] >> r & 1))
#define OWNER_WPARTS(g) (r < 8 ? parts[g] >> 3 * r & 7 : (writes[g] >> r & 1))
    /* to a fixed point: IN[s] the union of its predecessors' OUT, by part */
    do
    {
      changed = 0;
      for ( s = 0; s < in->statements; ++s )
      {
        memcpy(set, in_set[s], sizeof(set[0]) * 3);
        for ( g = in->first[s]; g < in->first[s + 1]; ++g )
          for ( p = 0; p < nparts; ++p )
            if ( (writes[g] >> r & 1) && (OWNER_WPARTS(g) >> p & 1) )
            {
              memset(set[p], 0, sizeof(unsigned int) * (unsigned int)words);
              set[p][def_index[g] / 32] |= 1u << def_index[g] % 32;
            }
        for ( k = 0; k < 2; ++k )
        {
          int t = in->successors[2 * s + k], j;
          if ( t < 0 )
            continue;
          for ( p = 0; p < nparts; ++p )
            for ( j = 0; j < words; ++j )
              if ( set[p][j] & ~in_set[t][p][j] )
                in_set[t][p][j] |= set[p][j], changed = 1;
        }
      }
    } while ( changed );
    /* the uses joined to the definitions reaching the parts they read (a read-modify-write joins its definition) */
    for ( s = 0; s < in->statements; ++s )
    {
      memcpy(set, in_set[s], sizeof(set[0]) * 3);
      for ( g = in->first[s]; g < in->first[s + 1]; ++g )
      {
        int any = -1, j, b;
        unsigned int rp = (reads[g] >> r & 1) ? OWNER_RPARTS(g) : 0, wp = (writes[g] >> r & 1) ? OWNER_WPARTS(g) : 0;
        if ( r < 8 && rp && index_word_only(in->line[g], r) && !inv_rules_off("owners_index_word") )
          rp &= 3;   /* (a word index: the .B and .W parts) */
        if ( (reads[g] >> r & 1) && !rp )
          rp = 1;   /* (an address register's read) */
        if ( uninitialized_read(set, rp, nparts, nd, words) && sized_operation(in->line[g]) && bare_operand(in->line[g], r) && nd + 1 <= INV_OWNER_LINES
             && !inv_rules_off("owners_uninitialized_read") )
          rp = 0, out->use_web[g * 16 + r] = nd + 1;   /* (its own web: no definition's) */
        for ( p = 0; p < nparts; ++p )
          if ( rp >> p & 1 )
            for ( j = 0; j < words; ++j )
              for ( b = 0; b < 32; ++b )
                if ( set[p][j] >> b & 1 )
                {
                  if ( any >= 0 )
                    owner_union(parent, any, j * 32 + b);
                  any = j * 32 + b;
                }
        if ( rp )
          out->use_web[g * 16 + r] = any;   /* (a node; the web after all the unions) */
        if ( writes[g] >> r & 1 )
        {
          if ( any >= 0 && !calls[g] )
            owner_union(parent, any, def_index[g]);   /* a read-modify-write: one web */
          for ( p = 0; p < nparts; ++p )
            if ( wp >> p & 1 || !wp )
            {
              memset(set[p], 0, sizeof(unsigned int) * (unsigned int)words);
              set[p][def_index[g] / 32] |= 1u << def_index[g] % 32;
            }
          out->def_web[g * 16 + r] = def_index[g];
        }
      }
    }
    /* rule 1t, a merged tail's copies: opt_tail 0047d3a0 merges two predecessors' tails only when find_extent 0047ddb4
       finds their trees the same (ccm_same_expression 004848f7 -> expressions_equal 00484919: a VARIABLE (9) the same
       symbol, +0x1c), so the lines the core copied back into each predecessor (the same input row: copy_of) read and
       write the same variable in every copy -- their reaching definitions one web (the copies' own definitions too) */
    if ( in->copy_of && !inv_rules_off("owners_merged_tail") )
      for ( g = 0; g < in->lines; ++g )
      {
        int h = in->copy_of[g], a = out->use_web[g * 16 + r], b = h >= 0 ? out->use_web[h * 16 + r] : -1;
        if ( h < 0 )
          continue;
        if ( a >= 0 && b >= 0 && a <= nd && b <= nd )
          owner_union(parent, a, b);
        if ( def_index[g] >= 0 && def_index[h] >= 0 )
          owner_union(parent, def_index[g], def_index[h]);
      }
#undef OWNER_RPARTS
#undef OWNER_WPARTS
    /* the webs: one per root */
    for ( k = 0; k <= nd + 1 && k <= INV_OWNER_LINES; ++k )
      root_web[k] = -1;
    for ( g = 0; g < in->lines; ++g )
    {
      int *slots[2] = {&out->def_web[g * 16 + r], &out->use_web[g * 16 + r]};
      for ( q = 0; q < 2; ++q )
      {
        int node = *slots[q], root;
        if ( node < 0 )
          continue;
        root = owner_find(parent, node);
        if ( root_web[root] < 0 && out->webs < INV_OWNER_WEBS )
        {
          w = root_web[root] = out->webs++;
          out->web_register[w] = r, out->web_first[w] = g, out->web_last[w] = g, out->web_owner[w] = -1, out->web_rule[w] = 0;
          out->web_entry[w] = 0, out->web_temporary[w] = 1, out->web_size[w] = -1, out->web_conflict[w] = 0;
        }
        if ( root_web[root] < 0 )
          continue;
        w = root_web[root];
        *slots[q] = w;
        if ( g > out->web_last[w] )
          out->web_last[w] = g;
        if ( q == 0 )
        {
          /* rule 3's size: every definition's width one size, else none (the writes' widths; off: plain moves only) */
          int size = write_width ? owner_write_width(in, g) : plain_size[g];
          out->web_temporary[w] &= address[g] || calls[g];
          if ( write_width && !size )
            ;   /* (a write of no width of its own: MOVEQ, an extension, a product) */
          else if ( out->web_size[w] == -1 )
            out->web_size[w] = size;
          else if ( out->web_size[w] != size )
            out->web_size[w] = 0;
        }
      }
    }
    for ( w = first_web; w < out->webs; ++w )
    {
      out->web_entry[w] = root_web[owner_find(parent, nd)] == w;
      if ( out->web_entry[w] )
        out->web_temporary[w] = 0;   /* (the entry's value: a parameter's) */
      if ( out->web_size[w] < 0 )
        out->web_size[w] = 0;
    }
  }
  /* the candidates and the rules, web by web in line order (rule 4's proofs carried along) */
  for ( w = 0; w < out->webs; ++w )
  {
    int r2 = out->web_register[w], c, parameters = 0, entry_load;
    ncand[w] = 0;
    for ( c = 0; c < counts[r2]; ++c )
    {
      int v = in->candidates[r2][c], dup = 0;
      for ( k = 0; k < ncand[w]; ++k )
        dup |= cand[w][k] == v;
      if ( !dup )
        cand[w][ncand[w]++] = v;
    }
    if ( out->web_temporary[w] && !counts[r2] )
    {
      out->web_owner[w] = -2, out->web_rule[w] = 0;   /* rule 0: no variable declared there */
      continue;
    }
    /* rule 2: the entry, or the parameter's entry load (repl_param) in the first statement */
    entry_load = statement_of[out->web_first[w]] == 0 && strstr(in->line[out->web_first[w]], "%+") != 0
                 && out->def_web[out->web_first[w] * 16 + r2] == w;
    for ( k = 0; k < ncand[w]; ++k )
      parameters += in->variable[cand[w][k]].parameter;
    if ( (out->web_entry[w] || entry_load) && parameters )
    {
      int kept = 0;
      for ( k = 0; k < ncand[w]; ++k )
        if ( in->variable[cand[w][k]].parameter )
          cand[w][kept++] = cand[w][k];
      ncand[w] = kept;
      out->web_rule[w] = 2;
    }
    /* rule 3b: the candidates smaller than the widest operation on the register (O(the web's lines + candidates)) */
    if ( ncand[w] > 1 && !inv_rules_off("owners_operation_width") )
    {
      int widest = owner_web_width(in, out, w), kept = 0;
      for ( k = 0; widest && k < ncand[w]; ++k )
        kept += in->variable[cand[w][k]].size >= widest;
      if ( kept && kept < ncand[w] )
      {
        for ( k = kept = 0; k < ncand[w]; ++k )
          if ( in->variable[cand[w][k]].size >= widest )
            cand[w][kept++] = cand[w][k];
        ncand[w] = kept, out->web_rule[w] = 3;
      }
    }
    /* rule 3: the definitions' operation size against the candidates' type sizes */
    if ( out->web_size[w] && ncand[w] > 1 )
    {
      int kept = 0, dropped = 0;
      for ( k = 0; k < ncand[w]; ++k )
        kept += in->variable[cand[w][k]].size == out->web_size[w];
      if ( kept )
      {
        for ( k = kept = 0; k < ncand[w]; ++k )
          if ( in->variable[cand[w][k]].size == out->web_size[w] )
            cand[w][kept++] = cand[w][k];
          else
            ++dropped;
        ncand[w] = kept;
        if ( dropped )
          out->web_rule[w] = 3;
      }
    }
    if ( ncand[w] > 1 && !inv_rules_off("owners_pointer_step") )
    {
      /* rule 3p: an address register's auto-increments step its pointer by a multiple of the pointee's size
         (owner_steps): a pointer candidate whose pointee's size divides no step size goes.  O(candidates) */
      unsigned int steps = owner_steps(in, out, w);
      int kept = 0, fits[32];
      for ( k = 0; steps && k < ncand[w]; ++k )
      {
        int pointee = inv_inst_pointee_kind(in->variable[cand[w][k]].kind), size = 0, step;
        const InvType *type = pointee >= 0 ? inv_inst_kind_type(pointee) : 0;
        size = type ? inv_backend_type_size_bytes_quiet(type) : 0;
        for ( fits[k] = 1, step = 1; size > 0 && step <= 4; step <<= 1 )
          fits[k] &= !(steps & (unsigned int)step) || step % size == 0;
        kept += fits[k];
      }
      if ( steps && kept && kept < ncand[w] )
      {
        for ( k = kept = 0; k < ncand[w]; ++k )
          if ( fits[k] )
            cand[w][kept++] = cand[w][k];
        ncand[w] = kept, out->web_rule[w] = 3;
      }
    }
    if ( ncand[w] > 1 && !inv_rules_off("owners_member_access") )
    {
      /* rule 3m: a scalar pointer's accesses at a displacement are its elements: parse_postfix_expression 0043e553 types
         `p[i]` (and `*p`) the pointee's, make_indirection 0048b806 reads it, so each access of web w's register
         (owner_member_accesses) is of the pointee's size; another size needs a cast.  A candidate pointing to a scalar of
         another size than one of the accesses goes when another candidate is left (the recorded example's
         `MOVE.L 0x18(A5),D0`, GLine_Pntr's Next_Line, not pntr's unsigned short).  A structure's members are not judged:
         the gate corpus' sources read them through casts (`*(int *)(p + 4)`), measured worse.  Traced:
         the original compiler trace analysis/phase12/traces/member-access-v1.txt.  O(candidates x accesses) */
      int sizes[64], n = owner_member_accesses(in, out, w, sizes, 64), kept = 0, fits[32], j;
      for ( k = 0; n && k < ncand[w]; ++k )
      {
        int pointee = inv_inst_pointee_kind(in->variable[cand[w][k]].kind), whole, judged;
        const InvType *type = pointee >= 0 ? inv_inst_kind_type(pointee) : 0;
        whole = type ? inv_backend_type_size_bytes_quiet(type) : 0;
        judged = pointee >= 0 && whole > 0 && inv_inst_kind_class(pointee) != 19;   /* (a scalar pointee) */
        for ( fits[k] = 1, j = 0; judged && fits[k] && j < n; ++j )
          fits[k] = sizes[j] == whole;
        kept += fits[k];
      }
      if ( n && kept && kept < ncand[w] )
      {
        for ( k = kept = 0; k < ncand[w]; ++k )
          if ( fits[k] )
            cand[w][kept++] = cand[w][k];
        ncand[w] = kept, out->web_rule[w] = 3;
      }
    }
    if ( out->web_size[w] && ncand[w] && out->web_register[w] < 8 && !inv_rules_off("owners_narrow_definitions") )
    {
      /* rule 3n: every candidate a pointer wider than the web's definitions (one width, rule 3's): no variable's.  make_assignment
         0040f033 converts the value assigned to the variable's type (convert_for_assignment 0040bcb5), so its code
         writes the variable's whole size (an extension idiom counts so, owner_write_width); a definition writing fewer
         bytes is a temporary's, the recorded example's `MOVE.B D1,D0` of `Count--` against UserSize's D0 record (a pointer,
         4 bytes: fold_constants 004436fc substituted it, `.S 0,0x66`, register 0).  A data register's: a word written to
         an address register is sign-extended whole (MOVE.W #c,An); pointers alone: an integer's operations SDS narrows
         to the width its uses read (its width rewrites: the recorded example's int delt_index given `MOVE.W #9,D7`), an
         address never.  O(candidates) */
      for ( k = 0; k < ncand[w] && in->variable[cand[w][k]].size > out->web_size[w] && inv_inst_pointee_kind(in->variable[cand[w][k]].kind) >= 0; ++k )
        ;
      if ( k == ncand[w] )
        out->web_owner[w] = -2, out->web_rule[w] = 3;
    }
    if ( ncand[w] && !inv_rules_off("owners_long_read") && owner_long_read(in, out, w) )
    {
      /* rule 3w: a web read as a long (owner_long_read) with no 4-byte candidate is no variable's: a common
         subexpression's temporary of a long value (local_subexpressions 00475cc0: the scaled index (long) cn << 2 in D7,
         ADD.L D7,D0, where the short MASK lives after it: the recorded example; traced: the original compiler trace
         wide_temporary.c, analysis/phase12/traces/wide-temporary-v1.txt).  O(candidates) */
      for ( k = 0; k < ncand[w] && in->variable[cand[w][k]].size < 4; ++k )
        ;
      if ( k == ncand[w] )
        out->web_owner[w] = -2, out->web_rule[w] = 3;
    }
    if ( out->web_temporary[w] && ncand[w] && !inv_rules_off("owners_temporary_width") && owner_long_constants(in, out, w) )
    {
      /* rule 3t: a temporary's width (no 4-byte candidate for the long constant loads.  O(candidates)) */
      for ( k = 0; k < ncand[w] && in->variable[cand[w][k]].size != 4; ++k )
        ;
      if ( k == ncand[w] )
        out->web_owner[w] = -2, out->web_rule[w] = 3;
    }
  }
  /* rules 4-6 in the order of the webs' first lines (qsort) */
  if ( !inv_rules_off("owners_one_place_live") )
    owner_live_points(in, out);   /* (rule 4's lives) */
  {
    static int order[INV_OWNER_WEBS], demand[16][INV_OWNER_VARIABLES], last_owner[16], owned[INV_OWNER_VARIABLES][64], nowned[INV_OWNER_VARIABLES];
    int records_web = !inv_rules_off("owners_records_web"), pieces_one = !inv_rules_off("owners_one_place_pieces");
    int n = 0, i, remaining[16], total[16];
    for ( w = 0; w < out->webs; ++w )
      order[n++] = w;
    owner_sorted = out;
    qsort(order, (unsigned int)n, sizeof(int), owner_by_first);
    memset(demand, 0, sizeof(demand));
    memset(nowned, 0, sizeof(nowned));
    for ( r = 0; r < 16; ++r )
    {
      last_owner[r] = -1, remaining[r] = total[r] = 0;
      for ( k = 0; k < counts[r]; ++k )
        ++demand[r][in->candidates[r][k]], ++total[r];   /* rule 5: a variable's records in the register, each a piece */
      /* (CONVERT lists a non-home range at every event it spans (analysis/convert-ab-v1/README.md): a repeated name's
         records in one register, its pieces there, are one range or more, so one web owed by the variable, not one a
         record (owners_records_events; the recorded example's i, two D7 records of its loops' ranges).  O(records^2)) */
      for ( k = 0; pieces_one && !inv_rules_off("owners_records_events") && k < counts[r]; ++k )
      {
        int v = in->candidates[r][k], g = in->variable[v].source >= 0 ? in->variable[v].source : v, j;
        for ( j = 0; j < k && demand[r][v] > 0; ++j )
        {
          int u = in->candidates[r][j];
          if ( (in->variable[u].source >= 0 ? in->variable[u].source : u) == g && u != v )
            demand[r][v] = 0;
        }
      }
    }
    for ( w = 0; w < out->webs; ++w )
      remaining[out->web_register[w]] += out->web_owner[w] != -2;   /* (a possible temporary counted: it may be a piece) */
    /* (rule 4 also against the webs whose variable is certain before the walk: one candidate and no temporary, the
       rules before it never empty a candidate list (owners_one_place_certain; the recorded example's sec_offset in D5 6-72
       from the entry, so its D7 piece not over 3-64).  O(webs)) */
    for ( w = 0; !inv_rules_off("owners_one_place_certain") && w < out->webs; ++w )
      if ( out->web_owner[w] != -2 && !out->web_temporary[w] && ncand[w] == 1 )
      {
        int g = pieces_one && in->variable[cand[w][0]].source >= 0 ? in->variable[cand[w][0]].source : cand[w][0];
        if ( nowned[g] < 64 )
          owned[g][nowned[g]++] = w;
      }
    for ( i = 0; i < n; ++i )
    {
      int r2, kept = 0, rule = 0, c;
      w = order[i], r2 = out->web_register[w];
      if ( out->web_owner[w] == -2 )
        continue;
      if ( out->web_temporary[w] )
      {
        /* rule 0 with rule 5's count: a temporary when the records owning no web yet fit in the webs left after it (a
           variable assigned a constant address prints the same load); under the lossy reading RECORDS_OPEN rule 5's
           premise is gone, a record need not own a web, so the count binds nothing and the web is opt_freq's
           temporary (alloc_expression 00403754's binding: `; D3 <- (temp 2) = 0xEA60 (Loading)`; the recorded example's
           0xEA60 and 0x81F4 in D3 and D6, whose seven block records each, x2 / x1, outnumber the webs; switch
           owners_records_open_temporary) */
        int owed = 0, c2;
        for ( c2 = 0; c2 < in->variables; ++c2 )
          owed += records_web ? demand[r2][c2] > 0 : demand[r2][c2] > 0 ? demand[r2][c2] : 0;
        if ( owed <= remaining[r2] - 1
             || (in->records_open && !inv_rules_off("owners_records_open") && !inv_rules_off("owners_records_open_temporary")) )
        {
          out->web_owner[w] = -2, out->web_rule[w] = 0;
          --remaining[r2];
          continue;
        }
      }
      if ( ncand[w] > 1 )
        ++out->ambiguities;
      if ( ncand[w] > 1 && !inv_rules_off("owners_web_sign") )
      {
        /* rule 8: the candidates of the signedness the web's code shows, before the counting rules 4 and 5 (the code's
           evidence is the web's own; the counts read the owners given before, a tie-break's among them; when a count
           would leave none of the evidence's, the evidence stands).  Each candidate's own size: O(candidates x the
           web's lines) */
        int still[32];
        for ( k = kept = 0; k < ncand[w]; ++k )
        {
          const InvOwnerVariable *x = &in->variable[cand[w][k]];
          int sign = owner_kind_sign(x->kind), shown = sign ? owner_web_sign(in, out, w, x->size) : 0;
          if ( !shown || shown == sign )
            still[kept++] = cand[w][k];
        }
        if ( kept && kept < ncand[w] )
          memcpy(cand[w], still, sizeof(int) * (unsigned int)kept), ncand[w] = kept, rule = 8, kept = 0;
      }
      if ( ncand[w] > 1 )
      {
        /* (the web's candidates the rules of its own code leave, before the counting rules 4-6: "CAND r=<register>
           web=<first>-<last> candidates=<names>", and rule 4's premise as pairs, "MEET r=<register> web=<first>-<last>
           r=<register> web=<first>-<last>": another register's web whose lives meet this one's and whose candidates
           share a variable with it (a piece its variable); the original compiler trace domains.  O(candidates + webs x
           candidates^2)) */
        int at = snprintf(text, sizeof(text), "CAND r=%d web=%d-%d candidates=", r2, out->web_first[w], out->web_last[w]), x, y;
        for ( k = 0; k < ncand[w] && at < (int)sizeof(text) - 80; ++k )
          at += snprintf(text + at, sizeof(text) - (unsigned int)at, "%s%s", k ? "," : "", in->variable[cand[w][k]].name);
        owner_log(out, text);
        for ( x = 0; owner_live && x < out->webs; ++x )
        {
          int shared = 0;
          if ( out->web_register[x] == r2 || out->web_owner[x] == -2 || !owner_lives_meet(x, w) )
            continue;
          for ( k = 0; k < ncand[w] && !shared; ++k )
            for ( y = 0; y < ncand[x] && !shared; ++y )
            {
              /* (a repeated name's pieces one variable of the printed C: rule 4 over all of them) */
              int u = cand[x][y], v = cand[w][k];
              shared = (in->variable[u].source >= 0 ? in->variable[u].source : u) == (in->variable[v].source >= 0 ? in->variable[v].source : v);
            }
          if ( shared )
            snprintf(text, sizeof(text), "MEET r=%d web=%d-%d r=%d web=%d-%d", r2, out->web_first[w], out->web_last[w], out->web_register[x],
                     out->web_first[x], out->web_last[x]), owner_log(out, text);
        }
        if ( !inv_rules_off("owners_subexpression_operand") )
        {
          /* (rule 7b's relation: "NOTSAME <web> <web>", this web no owner of a common subexpression's operand web) */
          static char excluded[INV_OWNER_VARIABLES];
          static int webs[64];
          operand_webs = webs, operand_count = 0;
          subexpression_operands(in, out, reads, writes, statement_of, registers, w, excluded);
          for ( k = 0; k < operand_count; ++k )
            if ( webs[k] != w )
              snprintf(text, sizeof(text), "NOTSAME r=%d web=%d-%d r=%d web=%d-%d", r2, out->web_first[w], out->web_last[w], out->web_register[webs[k]],
                       out->web_first[webs[k]], out->web_last[webs[k]]), owner_log(out, text);
          operand_webs = 0;
        }
        if ( !inv_rules_off("owners_action_continuation") )
        {
          /* (rule 7a's relation: "SAME <web> <web>", this web the continuing action's web's owner's when a candidate) */
          int u = action_continues(in, out, reads, writes, statement_of, w);
          if ( u >= 0 )
            snprintf(text, sizeof(text), "SAME r=%d web=%d-%d r=%d web=%d-%d", r2, out->web_first[w], out->web_last[w], out->web_register[u],
                     out->web_first[u], out->web_last[u]), owner_log(out, text);
        }
      }
      kept = 0;
      /* rule 4: a candidate owning an overlapping web of another register (its owned webs, O(its webs)); a repeated
         name's pieces (InvOwnerVariable.source, the core's ALIAS rows) are one variable of the printed C, one place at a
         time over all of them (owners_one_place_pieces; the recorded example's D6 15-18 not min_offset_4's while min_offset
         holds D7 3-64) */
      for ( k = 0; k < ncand[w]; ++k )
      {
        int v = cand[w][k], g = pieces_one && in->variable[v].source >= 0 ? in->variable[v].source : v, busy = 0, x, y;
        for ( y = 0; y < nowned[g] && !busy; ++y )
          x = owned[g][y], busy = out->web_register[x] != r2
                                 && (owner_live && !inv_rules_off("owners_one_place_live") ? owner_lives_meet(x, w)
                                     : out->web_first[x] < out->web_last[w] && out->web_first[w] < out->web_last[x]);
        if ( !busy || ncand[w] == 1 )
          cand[w][kept++] = v;
        else
          rule = 4;
      }
      if ( kept )
        ncand[w] = kept;
      /* rule 5: the records owning no web yet (U) against the webs left (m, this one included): a candidate already
         owning one keeps U <= m - 1, one owning none any.  (Off: item 4's hypothesis, one record a piece, a run of
         consecutive webs each: a measurement's negative control.)  Not under the lossy reading RECORDS_OPEN
         (records_open: a record whose web the code no longer shows; lossy_rules.md, switch owners_records_open) */
      if ( !(in->records_open && !inv_rules_off("owners_records_open")) )
      {
        int owed = 0, m = remaining[r2];
        for ( c = 0; c < in->variables; ++c )
          owed += records_web ? demand[r2][c] > 0 : demand[r2][c] > 0 ? demand[r2][c] : 0;
        for ( k = kept = 0; k < ncand[w]; ++k )
        {
          int v = cand[w][k], ok = records_web ? demand[r2][v] > 0 || owed <= m - 1
                                               : last_owner[r2] == v ? owed <= m - 1 : demand[r2][v] > 0 && owed - 1 <= m - 1;
          if ( ok || ncand[w] == 1 || total[r2] == 0 )
            cand[w][kept++] = v;
          else
            rule = 5;
        }
      }
      if ( kept )
      {
        if ( rule == 5 && ncand[w] > 1 && (kept == 1 || (kept < ncand[w] && !inv_rules_off("owners_records_open_asked"))) )
          ++out->rule5;   /* (a web rule 5 decided or narrowed: the reading RECORDS_OPEN asked; narrowed, the recorded example's D7
                             second web without its first's owner while an asm function's unreferenced locals own no web,
                             alloc_reg_scope 00403013 giving them the register) */
        ncand[w] = kept;
      }
      if ( ncand[w] > 1 && records_web && !(in->records_open && !inv_rules_off("owners_records_open")) && !inv_rules_off("owners_records_cover") )
      {
        /* rule 5c: rule 5's premise (each record owns a web) over the webs left: a candidate v keeps this web only when
           the records owning none after it each own a later web of the register, distinct webs whose candidates hold
           them (a matching, cover_augment); the recorded example's D7, its first web (MOVEQ #87,D7 ... MOVE.B D7,D0 /
           EXTB.L) dir's because its second (MOVE.L D0,D7 of sprintf's int) can only be strl's (traced:
           the original compiler trace analysis/phase12/traces/records-cover-v1.txt).  O(candidates x the
           records x the later webs x candidates) */
        static int later[INV_OWNER_WEBS], match[INV_OWNER_WEBS];
        static char seen[INV_OWNER_WEBS];
        int nl = 0, j, still[32], nstill = 0;
        for ( j = i + 1; j < n; ++j )
          if ( out->web_register[order[j]] == r2 && out->web_owner[order[j]] != -2 )
            later[nl++] = order[j];
        for ( k = 0; k < ncand[w]; ++k )
        {
          int v = cand[w][k], ok = 1, u;
          memset(match, 0xff, sizeof(int) * (unsigned int)nl);
          for ( u = 0; u < in->variables && ok; ++u )
            if ( u != v && demand[r2][u] > 0 )
            {
              memset(seen, 0, (unsigned int)nl);
              ok = cover_augment(u, later, nl, cand, ncand, match, seen);
            }
          if ( ok )
            still[nstill++] = v;
        }
        if ( nstill && nstill < ncand[w] )
          memcpy(cand[w], still, sizeof(int) * (unsigned int)nstill), ncand[w] = nstill, rule = 5;
      }
      if ( ncand[w] > 1 && !inv_rules_off("owners_subexpression_operand") )
      {
        /* rule 7b (above, subexpression_operands) */
        static char excluded[INV_OWNER_VARIABLES];
        int kept2 = 0;
        memset(excluded, 0, (unsigned int)in->variables);
        subexpression_operands(in, out, reads, writes, statement_of, registers, w, excluded);
        for ( k = 0; k < ncand[w]; ++k )
          kept2 += !excluded[cand[w][k]];
        if ( kept2 && kept2 < ncand[w] )
        {
          for ( k = kept2 = 0; k < ncand[w]; ++k )
            if ( !excluded[cand[w][k]] )
              cand[w][kept2++] = cand[w][k];
          ncand[w] = kept2, rule = 7;
        }
      }
      if ( ncand[w] > 1 && !inv_rules_off("owners_action_continuation") )
      {
        /* rule 7a (above, action_continues) */
        int u = action_continues(in, out, reads, writes, statement_of, w), v = u >= 0 ? out->web_owner[u] : -1;
        for ( k = 0; v >= 0 && k < ncand[w] && cand[w][k] != v; ++k )
          ;
        if ( v >= 0 && k < ncand[w] )
          cand[w][0] = v, ncand[w] = 1, rule = 7;
      }
      if ( ncand[w] == 1 )
      {
        out->web_owner[w] = cand[w][0];
        if ( rule )
          out->web_rule[w] = rule;
      }
      else
      {
        /* rule 6: the first declared, unless the core names another of the candidates (the tie's register and its web's
           first line given, in->forced: the core's P12_OWNER_CHOICES, decomp_e2e's reading at the lossy point,
           lossy_rules.md; switch owners_order_choice; a variable named where only its pieces are candidates: its first
           piece, one variable of the printed C).  O(candidates + forced) */
        int choice = 0, f, at;
        for ( k = 1; k < ncand[w]; ++k )
          if ( in->variable[cand[w][k]].declared < in->variable[cand[w][choice]].declared )
            choice = k;
        for ( f = 0; f < in->forced && !inv_rules_off("owners_order_choice"); ++f )
        {
          int exact = -1, piece = -1;
          for ( k = 0; in->forced_register[f] == r2 && in->forced_line[f] == out->web_first[w] && k < ncand[w]; ++k )
            if ( cand[w][k] == in->forced_variable[f] )
              exact = k;
            else if ( piece < 0 && in->variable[cand[w][k]].source == in->forced_variable[f] )
              piece = k;
          if ( exact >= 0 || piece >= 0 )
            choice = exact >= 0 ? exact : piece;
        }
        out->choices *= ncand[w];
        out->web_owner[w] = cand[w][choice], out->web_rule[w] = 6;
        ++out->tiebreaks;
        at = snprintf(text, sizeof(text), "TIEBREAK r=%d web=%d-%d candidates=", r2, out->web_first[w], out->web_last[w]);
        for ( k = 0; k < ncand[w] && at < (int)sizeof(text) - 80; ++k )
          at += snprintf(text + at, sizeof(text) - (unsigned int)at, "%s%s", k ? "," : "", in->variable[cand[w][k]].name);
        snprintf(text + at, sizeof(text) - (unsigned int)at, " chose=%s", in->variable[out->web_owner[w]].name);
        owner_log(out, text);
      }
      if ( records_web )
      {
        int o = out->web_owner[w], g = in->variable[o].source >= 0 ? in->variable[o].source : o, x;
        demand[r2][o] = 0;   /* (its record owns a web) */
        for ( x = 0; pieces_one && !inv_rules_off("owners_records_events") && x < in->variables; ++x )
          if ( (in->variable[x].source >= 0 ? in->variable[x].source : x) == g )
            demand[r2][x] = 0;   /* (and its variable's other pieces' records there: one range) */
      }
      else if ( last_owner[r2] != out->web_owner[w] )
        --demand[r2][out->web_owner[w]];
      last_owner[r2] = out->web_owner[w];
      --remaining[r2];
      {
        int o = out->web_owner[w], g = pieces_one && in->variable[o].source >= 0 ? in->variable[o].source : o;
        if ( nowned[g] < 64 )
          owned[g][nowned[g]++] = w;
      }
    }
  }
  {
    /* rule 10: a local fold_constants 004436fc substituted (inv_fold_constants_generate: an address register no record
       names, loaded with a symbol's address and read through displacements in its block): the variable its copy defines
       (the destination's web's owner, a pointer), the reads after the copy its; with no copy, the dead assignment's
       variable, a pointer recorded in register 0 alone (`.S 0,0x66`, its SDS debug records D0) that owns no web, the reads after
       the load; of several, the first declared (the compiler keeps no trace of which: the original compiler trace
       O(found x variables x (webs + 16 x 32) + the web's lines) */
    static int reg[16], load[16], copy[16], into[16], last[16], taken[INV_OWNER_VARIABLES];
    int m = inv_fold_constants_generate(in->line, in->lines, in->first, in->successors, in->statements, in->registers, reg, load, copy, into,
                                        last, 16), j, v, x;
    memset(taken, 0, sizeof(int) * (unsigned int)in->variables);
    for ( w = 0; w < out->webs; ++w )
      if ( out->web_owner[w] >= 0 )
        taken[out->web_owner[w]] = 1;
    for ( j = 0; j < m && out->webs < INV_OWNER_WEBS; ++j )
    {
      int choice = -1, from = copy[j] >= 0 ? copy[j] : load[j];
      if ( copy[j] >= 0 )
      {
        int dw = out->def_web[copy[j] * 16 + into[j]];
        if ( dw >= 0 && out->web_owner[dw] >= 0 && inv_inst_pointee_kind(in->variable[out->web_owner[dw]].kind) >= 0 )
          choice = out->web_owner[dw];
      }
      else
        for ( v = 0; v < in->variables; ++v )
        {
          int only_d0 = 0, elsewhere = 0;
          for ( r = 0; r < 16; ++r )
            for ( k = 0; k < in->counts[r]; ++k )
              if ( in->candidates[r][k] == v )
              {
                if ( r )
                  elsewhere = 1;
                else
                  only_d0 = 1;
              }
          if ( only_d0 && !elsewhere && !taken[v] && inv_inst_pointee_kind(in->variable[v].kind) >= 0
               && pointee_reads_fit(in, reg[j], load[j], last[j], in->variable[v].kind)
               && (choice < 0 || in->variable[v].declared < in->variable[choice].declared) )
            choice = v;
        }
      if ( choice < 0 )
        continue;
      w = out->webs++, taken[choice] = 1, r = reg[j];
      out->web_register[w] = r, out->web_first[w] = copy[j] >= 0 ? copy[j] + 1 : load[j], out->web_last[w] = last[j], out->web_owner[w] = choice;
      out->web_rule[w] = 10, out->web_entry[w] = 0, out->web_temporary[w] = 1, out->web_size[w] = 4, out->web_conflict[w] = 0;
      if ( copy[j] < 0 )
        out->def_web[load[j] * 16 + r] = w;
      for ( x = from + 1; x <= last[j]; ++x )
        if ( reads[x] >> r & 1 )
          out->use_web[x * 16 + r] = w;
      out->registers_added |= 1u << r;
    }
  }
  for ( w = 0; w < out->webs; ++w )
  {
    snprintf(text, sizeof(text), "OWNER r=%d web=%d-%d owner=%s rule=%d temporary=%d first=%.*s", out->web_register[w], out->web_first[w],
             out->web_last[w], out->web_owner[w] >= 0 ? in->variable[out->web_owner[w]].name : "-", out->web_rule[w], out->web_temporary[w],
             (int)strcspn(in->line[out->web_first[w]] + 1, "\n"), in->line[out->web_first[w]] + 1);
    owner_log(out, text);
  }
  snprintf(text, sizeof(text), "OWNERS webs=%d ambiguities=%d tiebreaks=%d rule5=%d alternatives=%d", out->webs, out->ambiguities,
           out->tiebreaks, out->rule5, out->choices);
  owner_log(out, text);
  snprintf(text, sizeof(text), "RECORDS_OPEN %d", out->rule5);   /* (the webs rule 5 decided: the lossy reading RECORDS_OPEN asks) */
  owner_log(out, text);
  return out->webs;
}

/* The registers a variable's binding holds at statement s by the webs (inv_alloc_register_binding_owners): each
   register the statement's lines touch, its first touching line's web (the one it reads, else the one it writes)
   owned by a variable; an opt_freq temporary's web (owner -2: alloc_expression 00403754's binding, mark_register_lives
   without a variable) none.  O(the statement's lines x 16) */
unsigned int inv_alloc_register_binding_variable_registers(const InvOwnerInput *in, const InvOwnerResult *out, int s)
{
  unsigned int mask = 0;
  int r, q;
  if ( s < 0 || s >= in->statements || !out->def_web || !out->use_web )
    return 0;
  for ( r = 0; r < 16; ++r )
    for ( q = in->first[s]; q < in->first[s + 1]; ++q )
    {
      int web = out->use_web[q * 16 + r] >= 0 ? out->use_web[q * 16 + r] : out->def_web[q * 16 + r];
      if ( web < 0 )
        continue;
      if ( web < out->webs && out->web_owner[web] >= 0 )
        mask |= 1u << r;
      break;
    }
  return mask;
}
