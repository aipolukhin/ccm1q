/* inv_gen_to_tree's read kinds on the real statements of a compilation (the generating direction, Phase 12 task 12).

   The truth: the tree codexp 00421c63 receives (inv_inst_tree_of_node with exact types), its reads (INDIRECT) typed by
   parse_postfix_expression 0043e553 (`p->m`: INDIRECT(ADD(p, the member's offset)), offset 0 folded) and narrowed by
   backend_convert_expression_type 00489c3c (lines 393-407: a read converted to a narrower integer is the read of its
   low part, the address plus low_part_offset).  The wrapper prints the statement in a child process (as
   test_real_codexp.c does), takes its lines as the input adapter gives SDS debug records's code (a const section's label a
   constant address, its DC.L words the core's DATA rows: inv_gen_literals_set), generates them (inv_codexp_generate)
   and reads each preimage as a tree of kinds (inv_gen_to_tree; a narrowed read's explicit conversion of a wider read,
   narrowed_read's, taken as the read it narrows to, as 00489c3c makes it).  The reads in preorder are the signature
   (their classes; the shape: their number): a statement reading a member or a part of an object (member_read) whose
   truth's reads some preimage has in number must have the truth's classes in one of them; else wrong (exit 1).
   Others are counted.  A branch's condition reading a part of an object (condition_code 00421dc1, crunch's AND
   narrowed under it): some preimage of inv_condition_code_generate must read the truth's classes (the generation's
   class sets: a short read narrowed to its low byte, AND.B 1(A0), the short's read of crunch's widened AND).
   Usage: test_real_read_kinds OPTIONS INPUT (synthetic-member-reads.i) */
#include "ccm1q_raw.h"
#include "inverse.h"
#include "tree_probe.h"
extern int __cdecl codexp_real(void *rule, InvNode *node) __asm__("FUN_00421c63_real");
extern int named_sds_main(int argc, const char **argv, const char **envp) __asm__("named_sds_main");
extern FILE *asm_output __asm__("DAT_004a26c0");
extern FILE *__cdecl lib_fopen(const char *name, const char *mode) __asm__("FUN_00497720");
extern int __cdecl lib_fclose(FILE *stream) __asm__("FUN_00498b60");
extern char *__cdecl lib_fgets(char *buffer, int size, FILE *stream) __asm__("_fgets");
extern unsigned int __cdecl lib_fread(void *buffer, unsigned int size, unsigned int count, FILE *stream) __asm__("_fread");
int open(const char *path, int flags, ...);
int close(int fd);
extern int __cdecl lib_fputs(const char *text, FILE *stream) __asm__("_fputs");
int write(int fd, const void *buffer, unsigned int size);
int fork(void);
int waitpid(int pid, int *status, int options);
int on_exit(void (*function)(int, void *), void *argument);
void _exit(int code);
char *getenv(const char *name);
char *strtok_r(char *text, const char *delimiters, char **rest);

extern int __cdecl genblk_real(void *first_block) __asm__("FUN_004479d4_real");
extern int registers_taken_rk __asm__("DAT_004bdc24");
#define FK_LINES 64
#define FK_LITERALS 64
#define FK_SIGNATURE 32
static int statements, members, shaped, matched, wrong, unread, long_ones;
static InvGenTree trees[INV_GEN_TREES];

static void say(const char *text)
{
  write(2, text, strlen(text));
}

/* the input's expectations (its comments `@expect <check> <name> <text>`: the checks below take their names and texts
   from the input, none from this file): check, name, text ('|' between alternatives).  O(1) a lookup of a few */
#define FK_EXPECTS 32
static struct { char check[32], name[64], text[160]; int front_hits; } expects[FK_EXPECTS];
static int expect_count;
static const char *expect_name(const char *check)
{
  int k;
  for ( k = 0; k < expect_count; ++k )
    if ( !strcmp(expects[k].check, check) )
      return expects[k].name;
  return 0;
}
/* (the expectation's text, 0 none.  O(expectations)) */
static const char *expect_text(const char *check)
{
  int k;
  for ( k = 0; k < expect_count; ++k )
    if ( !strcmp(expects[k].check, check) )
      return expects[k].text;
  return 0;
}
/* (a printed text holding one of the expectation's alternatives: 1.  O(the text x alternatives)) */
static int expect_holds(const char *check, const char *printed)
{
  const char *text = expect_text(check), *at;
  char one[160];
  for ( at = text; at && *at; at += strcspn(at, "|"), at += *at == '|' )
  {
    snprintf(one, sizeof(one), "%.*s", (int)strcspn(at, "|"), at);
    if ( one[0] && strstr(printed, one) )
      return 1;
  }
  return 0;
}
/* the input's `@expect` comments read.  O(the input's lines) */
static void read_expectations(const char *path)
{
  static char line[512];
  FILE *in = lib_fopen(path, "r");
  const char *at;
  while ( in && expect_count < FK_EXPECTS && lib_fgets(line, sizeof(line), in) )
    if ( (at = strstr(line, "@expect ")) )
    {
      char *end = strstr(line, "*/");
      if ( end )
        *end = 0;
      if ( sscanf(at + 8, "%31s %63s %159[^\n]", expects[expect_count].check, expects[expect_count].name, expects[expect_count].text) >= 2 )
      {
        char *t = expects[expect_count].text;
        int n = (int)strlen(t);
        while ( n > 0 && t[n - 1] == ' ' )
          t[--n] = 0;
        ++expect_count;
      }
    }
  if ( in )
    lib_fclose(in);
}

/* a tree's reads in preorder: their classes, an integer's signedness aside (kinds 0: 1 each, the shape); a narrowed read's explicit conversion
   (CONVERT 0x100 of a wider integer read) counted as the read it narrows to.  The count.  O(nodes) */
static int signature(const InvTree *t, int i, int kinds, int *out, int n)
{
  const InvTreeNode *x;
  if ( i < 0 || n >= FK_SIGNATURE )
    return n;
  x = &t->node[i];
  if ( x->opcode == OP_CONVERT && (x->flags & 0x100) && x->left >= 0 && t->node[x->left].opcode == OP_INDIRECT
       && (x->kind & 0x0f) >= 2 && (x->kind & 0x0f) < (t->node[x->left].kind & 0x0f) )
  {
    out[n++] = kinds == 2 ? inv_inst_kind_class(x->kind | 0x20) : kinds ? inv_inst_kind_class(x->kind & ~0x20) : 1;
    return signature(t, t->node[x->left].left, kinds, out, n);
  }
  if ( x->opcode == OP_INDIRECT )
    out[n++] = kinds == 2 ? inv_inst_kind_class(x->kind | 0x20) : kinds ? inv_inst_kind_class(x->kind & ~0x20) : 1;   /* (an
                integer's signedness aside: a move reads either alike; kinds 2 the unsigned one's class) */
  n = signature(t, x->left, kinds, out, n);
  return signature(t, x->right, kinds, out, n);
}

/* a tree reading a member or a part of an object: an INDIRECT whose address is a sum with a constant (no frame
   offset), a register other than the frame's, or a symbol at a nonzero offset (parse_postfix_expression's member
   reads, 00489c3c's narrowed ones).  O(nodes) */
static int member_read(const InvTree *t, int i)
{
  const InvTreeNode *x;
  if ( i < 0 )
    return 0;
  x = &t->node[i];
  if ( x->opcode == OP_INDIRECT && x->left >= 0 )
  {
    const InvTreeNode *s = &t->node[x->left];
    if ( (s->opcode == OP_ADD && s->left >= 0 && s->right >= 0
          && ((t->node[s->left].opcode == 8 && !(t->node[s->left].flags & 8)) || (t->node[s->right].opcode == 8 && !(t->node[s->right].flags & 8))))
         || (s->opcode == 10 && s->value != 14 && s->value != 15) || ((s->opcode == 12 || s->opcode == 13) && s->value2) )
      return 1;
  }
  return member_read(t, x->left) || member_read(t, x->right);
}

/* the image's string literals of a statement (a string section's labels at addresses of their own, their DC.B
   characters: the core's STRING rows, inv_gen_strings_set) */
static InvGenString string_table_rk[FK_LITERALS];
static int string_count_rk;
static char prepass_label[FK_LITERALS][16];            /* (string_prepass's: the input's string literals' labels) */
static unsigned char prepass_bytes[FK_LITERALS][256];
static int prepass_length[FK_LITERALS], prepass_count, prepass_running;
static int by_address_rk(const void *a, const void *b)
{
  unsigned int x = ((const InvGenLiteral *)a)->address, y = ((const InvGenLiteral *)b)->address;
  return x < y ? -1 : x > y;
}

/* the statement's lines as SDS debug records's: a const section's labels constant addresses (their DC.L words the literals'
   table), the input's string literals' labels addresses of the image's (string_prepass: their characters the strings'
   table, their first words the literals'), a displacement's product term its number (the instruction's displacement field the
   disassembly prints: "4*1(A5,D7.L*4)" assembled is "4(A5,D7.L*4)"), the code lines alone.  The count.
   O(lines x labels + labels log labels) */
static int adapted(char (*lines)[INV_LINE], int n, char (*out)[INV_LINE], InvGenLiteral *literal, int *literals)
{
  static char names[FK_LITERALS][32];
  int k, m = 0, section = 0, q;
  *literals = 0, string_count_rk = 0;
  for ( k = 0; k < prepass_count && *literals < FK_LITERALS; ++k )
  {
    /* (the input's string literals, string_prepass: each label an address of the image's, its characters the strings'
       table, its first words the literals') */
    int j;
    InvGenLiteral *x = &literal[*literals];
    snprintf(names[*literals], 32, "%s", prepass_label[k]);
    x->address = 0x30000u + 0x100u * (unsigned int)k, x->words[0] = x->words[1] = 0;
    for ( j = 0; j < 8; ++j )
      x->words[j / 4] |= (unsigned int)(j < prepass_length[k] ? prepass_bytes[k][j] : 0) << (24 - 8 * (j % 4));
    string_table_rk[string_count_rk].address = x->address, string_table_rk[string_count_rk].length = prepass_length[k];
    string_table_rk[string_count_rk++].bytes = prepass_bytes[k];
    ++*literals;
  }
  for ( k = 0; k < n; ++k )
  {
    const char *l = lines[k];
    unsigned int words[2] = {0, 0};
    if ( strstr(l, "\tSECTION\t") )
    {
      section = strstr(l, "\tSECTION\tconst") != 0;
      continue;
    }
    if ( section == 1 && l[0] == '_' && *literals < FK_LITERALS )
    {
      snprintf(names[*literals], 32, "%.*s", (int)strcspn(l, "\t\n"), l);
      literal[*literals].address = 0x10000u + 8u * (unsigned int)*literals, literal[*literals].words[0] = literal[*literals].words[1] = 0;
      ++*literals;
      continue;
    }
    if ( section == 1 && *literals && sscanf(l, "\tDC.L\t%i,%i", (int *)&words[0], (int *)&words[1]) >= 1 )
    {
      literal[*literals - 1].words[0] = words[0], literal[*literals - 1].words[1] = words[1];
      continue;
    }
    if ( section || l[0] != '\t' || l[strspn(l, "\t")] == '.' || m >= FK_LINES )
      continue;
    snprintf(out[m], INV_LINE, "%.*s", (int)strcspn(l, "\n"), l);
    for ( q = 0; q < *literals; ++q )
    {
      char *at = strstr(out[m], names[q]);
      unsigned int length = (unsigned int)strlen(names[q]);
      if ( at && !(at[length] >= '0' && at[length] <= '9') )
      {
        char rest[INV_LINE];
        snprintf(rest, sizeof(rest), "%s", at + length);
        snprintf(at, (unsigned int)(INV_LINE - (at - out[m])), "0x%X%s", literal[q].address, rest);
      }
    }
    for ( q = 1; out[m][q]; ++q )
      if ( out[m][q] >= '0' && out[m][q] <= '9' && (out[m][q - 1] == '\t' || out[m][q - 1] == ',') )
      {
        char *end, *end2, rest[INV_LINE];
        long a = strtol(out[m] + q, &end, 0), b;
        if ( *end != '*' || !(end[1] >= '0' && end[1] <= '9') || ((b = strtol(end + 1, &end2, 0)), *end2 != '(') )
          continue;
        snprintf(rest, sizeof(rest), "%s", end2);
        snprintf(out[m] + q, (unsigned int)(INV_LINE - q), "%ld%s", a * b, rest);
      }
    ++m;
  }
  return m;
}

/* a store of an unsigned constant with its top bit set (`@expect unsigned_immediate <global or register>`): A0's adapter
   (the original compiler trace constant_text 00471302's two spellings) prints its immediate signed first, the bytes carry
   no type; the store generates from the other spelling, inv_constant_text_unsigned_line, as the core's gen_candidates
   reads it where the signed one gives no preimage, and that spelling is the forward's line */
static int unsigned_statement, unsigned_stores, unsigned_generated, unsigned_wrong;
/* a read at a symbol's offset typed as no member there (`@expect offset_read <destination> <text>`: a pointer member
   read as the destination's pointer): the forward's tree without the front end's flags, as the core prints a generated
   one, prints the read through its cast address (parse_operator's inverse, print_offset_read_cast) */
static int offset_reads, offset_reads_wrong;
/* (a value printed: `@expect member_address <name> <text>|...`, each statement printing the variable's name holds one) */
static int member_addresses, member_addresses_wrong;
/* (an expression statement printed (inv_parse_operator_c_statement): `@expect statement_increment <name> <text>|...`, each
   statement printing the name holds one) */
static int statement_increments, statement_increments_wrong;
/* (`@expect statement_mask <name> <text>|...` likewise: the masks' hex) */
static int statement_masks, statement_masks_wrong;
/* (`@expect statement_char <name> <text>|...` likewise: the characters) */
static int statement_chars, statement_chars_wrong;
/* (the input's `@expect device_lvalues NAME=TYPE@ADDRESS,...`: a device header's `#define NAME (*(TYPE *)ADDRESS)`) */
static InvDeviceName device_table[16];
static char device_text[16][3][32];
/* (the input's device_lvalues row as the core's DEVICES table (NAME=TYPE@ADDRESS a register, NAME=TYPE[COUNT]@ADDRESS an
   array, NAME=TYPE[COUNT][ROW]@ADDRESS its rows, REG_BIT=bit@VALUE a register's bit; the extent by SDS 7.4's sizes as the
   core's), handed to the printer and to 00489c3c's casts' default.  O(the row)) */
static void read_device_lvalues(void)
{
  static char row[256];
  const char *at;
  int n = 0, count, rows, used;
  unsigned int address;
  if ( !expect_name("device_lvalues") )
    return;
  snprintf(row, sizeof(row), "%s %s", expect_name("device_lvalues"), expect_text("device_lvalues"));
  for ( at = row; *at && n < 16; at += strcspn(at, ","), at += *at == ',' )
  {
    count = rows = used = 0;
    if ( sscanf(at, "%31[^=]=%31[^@[]%n", device_text[n][0], device_text[n][1], &used) != 2 )
      continue;
    if ( at[used] == '[' && sscanf(at + used, "[%d][%d]@%x", &count, &rows, &address) != 3
         && (rows = 0, sscanf(at + used, "[%d]@%x", &count, &address) != 2) )
      continue;
    if ( at[used] == '@' && sscanf(at + used, "@%x", &address) != 1 )
      continue;
    device_table[n].address = address, device_table[n].name = device_text[n][0], device_table[n].type = device_text[n][1];
    device_table[n].count = count, device_table[n].row = rows, device_table[n].reg = 0;
    if ( !strcmp(device_text[n][1], "bit") && strrchr(device_text[n][0], '_') )
      snprintf(device_text[n][2], sizeof(device_text[n][2]), "%.*s", (int)(strrchr(device_text[n][0], '_') - device_text[n][0]), device_text[n][0]),
      device_table[n].reg = device_text[n][2], device_table[n].type = 0;
    device_table[n].bytes = count * (rows ? rows : 1) * (strstr(device_text[n][1], "char") ? 1 : strstr(device_text[n][1], "short") ? 2 : 4);
    ++n;
  }
  inv_parse_operator_device_names(device_table, n), inv_backend_convert_expression_type_device_registers(device_table, n);
}
/* a store of a value doubled (`@expect shift_self <destination>`: crunch's shift by 1 in a register, "ADD.L Dn,Dn" of
   op 68): a preimage of the truth's kinds has the truth's operation (the value's root opcode), and none is a sum of
   the register's earlier value (both operands in one temporary register: crunch_busy_leaf) */
static int shift_self_statement, shift_self_opcode, shift_selves, shift_selves_found, shift_selves_sums;
/* a value computed into a variable's register (`@expect destination_value <register>`: crunch's register destination,
   ASSIGN(REG r, o(a, b)) as o'(ASSIGN(REG r, a), b)): a preimage is the assignment with the truth's operation */
static int destination_statement, destination_opcode, destinations, destinations_found;
extern char *__cdecl format_number_rk(char *out, unsigned int number, int is_signed) __asm__("FUN_0048f510");
/* (a line's unsigned immediate with its top bit set at the operation's width spelled signed, the adapter's first
   spelling: 1, 0 none.  O(line)) */
static int signed_spelling(char *line)
{
  const char *dot = strchr(line + 1, '.'), *tab = strchr(line + 1, '\t');
  char *hash = strchr(line, '#'), rest[INV_LINE], number[16];
  int value, read, bits;
  if ( !hash || !dot || !tab || tab - dot != 2 || hash[1] == '-' || (read = inv_format_number(hash + 1, &value)) <= 0 )
    return 0;
  bits = dot[1] == 'B' ? 8 : dot[1] == 'W' ? 16 : dot[1] == 'L' ? 32 : 0;
  if ( !bits || (bits < 32 && ((unsigned int)value >> bits || !((unsigned int)value >> (bits - 1) & 1))) || (bits == 32 && value >= 0) )
    return 0;
  format_number_rk(number, bits < 32 ? (unsigned int)value | ~0u << bits : (unsigned int)value, 1);
  snprintf(rest, sizeof(rest), "%s", hash + 1 + read);
  snprintf(hash + 1, (size_t)(INV_LINE - (hash + 1 - line)), "%s%s", number, rest);
  return 1;
}

/* a tree with a 16 / 8-bit multiply (MUL_WORDS 77, MUL_BYTES 76: ccm1q_construct_74's `*` of half-width operands): 1.
   O(nodes) */
static int has_mul_words(const InvTree *t, int i)
{
  return i >= 0 && (t->node[i].opcode == OP_MUL_WORDS || t->node[i].opcode == OP_MUL_BYTES || has_mul_words(t, t->node[i].left)
                    || has_mul_words(t, t->node[i].right));
}
static int mul_words_printed, mul_words_wrong;
/* the input's narrow_member statements (a read of `hs` at offset 6 or 7, an int member's low part): 1.  O(nodes) */
static int narrowed_member_statement, narrowed_members, narrowed_members_printed;
/* a shift whose left operand the source cast to another kind than its promotion (construct_81_82 0040d1b4: the
   promotion only): 1 (the truth's CONVERT under 81 / 82).  O(nodes) */
static int cast_shift_statement, cast_shift_first, cast_shift_verdict, cast_shifts, cast_shifts_printed;
/* a floating global stored as an integer's bits (the source's `*(int *) &f = ...`: make_assignment converts a value
   between the two, so only the cast address stores the bits): 1 (the truth's INDIRECT of an integer kind at a floating
   symbol, offset 0).  O(nodes) */
static int float_bits_statement, float_bits, float_bits_printed;
static int has_float_bits(const InvTree *t, int i)
{
  const InvTreeNode *n;
  if ( i < 0 )
    return 0;
  n = &t->node[i];
  if ( n->opcode == OP_INDIRECT && n->left >= 0 && (t->node[n->left].opcode == 12 || t->node[n->left].opcode == 13) && !t->node[n->left].value2
       && inv_make_assignment_converts(inv_inst_type_kind((const InvType *)(t->node[n->left].value + 24)), n->kind) )
    return 1;
  return has_float_bits(t, n->left) || has_float_bits(t, n->right);
}
/* (an operand converted twice, the inner conversion over a call's value: make_binary_converted's operand with the
   source's cast below its conversion.  O(1)) */
static int narrowed_call_operand(const InvTree *t, int i)
{
  int b = i >= 0 && t->node[i].opcode == OP_CONVERT ? t->node[i].left : -1, v = b >= 0 && t->node[b].opcode == OP_CONVERT ? t->node[b].left : -1;
  return v >= 0 && (t->node[v].opcode == OP_CALL || t->node[v].opcode == OP_ARGUMENT_SEQUENCE);
}
/* a narrowing cast below an argument's promotion, an assignment's conversion or a binary operator's (`@expect
   narrow_cast <name> <texts>`): the truth regenerated from its tree without the cast marks (the code shows none), back
   through inv_gen_to_tree and printed: the cast is the source's (inv_convert_call_argument_explicit 0040c4c5,
   inv_make_assignment_explicit 0040f033, inv_make_binary_converted_explicit 0040c8a4).  O(nodes) */
static int narrow_casts, narrow_casts_wrong;
static void narrow_cast_check(const InvTree *truth, int root)
{
  static InvGenTree g;
  static InvTree back;
  static char c[512];
  const InvTreeNode *r = &truth->node[root];
  int top = r->opcode == OP_PUSH ? r->left : r->opcode == OP_ASSIGN ? r->right : -1, below, k, binary = top;
  InvNode *nodes;
  while ( binary >= 0 && truth->node[binary].opcode == OP_CONVERT )
    binary = truth->node[binary].left;
  if ( binary >= 0 && (truth->node[binary].opcode == OP_ADD || (truth->node[binary].opcode >= OP_AND && truth->node[binary].opcode <= OP_OR))
       && (narrowed_call_operand(truth, truth->node[binary].left) || narrowed_call_operand(truth, truth->node[binary].right)) )
    ;   /* (a binary operator's operand cast below its conversion) */
  else if ( !expect_name("narrow_cast") || top < 0 || truth->node[top].opcode != OP_CONVERT || (below = truth->node[top].left) < 0
       || !(truth->node[below].opcode == OP_CONVERT || (((truth->node[below].opcode >= 72 && truth->node[below].opcode <= 85)
                                                          || truth->node[below].opcode == 16 || truth->node[below].opcode == 17)
                                                         && (inv_inst_kind_signature(truth->node[below].kind) >> 8) < 4)) )
    return;   /* (the source's conversion below the call's or the assignment's: a conversion node, or the narrowed operation
                 backend_convert_expression_type rebuilds) */
  if ( !expect_name("narrow_cast") )
    return;
  g.count = 0, g.after = -1, back.count = 0;
  if ( (g.root = inv_gen_from_tree(truth, root, &g)) < 0 )
    return;
  for ( k = 0; k < g.count; ++k )
    g.node[k].flags &= ~0x100;   /* (the code shows no cast) */
  if ( (back.root = inv_gen_to_tree(&g, g.root, &back)) < 0 || !(nodes = inv_inst_tree_nodes(&back)) )
    return;
  if ( nodes->opcode_0a == OP_PUSH && nodes->left_1c )
    nodes = (InvNode *)nodes->left_1c;   /* (an argument: its value) */
  c[0] = 0;
  inv_parse_operator_c_expression(nodes, c, sizeof(c));
  ++narrow_casts;
  if ( !expect_holds("narrow_cast", c) )
    ++narrow_casts_wrong, ++wrong, say("WRONG NARROW CAST: "), say(c), say("\n");
}

/* a floating array's element copied (`@expect element_bits <name> <texts>`): the truth's statement an assignment to an
   element of a floating array; each preimage generated from its lines (inst prints a float's 4-byte copy with its
   integer rule as well, MOVE.L) resolved and printed as the core does (declared representatives, inv_chain_choose): an
   integer-kind element through its cast address (print_cast_element_read 00440cf0), never the subscript alone, which
   reads the float and converts the integer (`fa[k] = *((signed int *) &fb)` is __sltos).  O(preimages x nodes) */
static int element_bits_seen, element_bits_wrong, element_copy_statement;
/* (node i an INDIRECT at a sum with a floating array's symbol: 1.  O(1)) */
static int float_element_at(const InvTree *t, int i)
{
  const InvTreeNode *n = &t->node[i];
  int q;
  for ( q = 0; n->opcode == OP_INDIRECT && n->left >= 0 && t->node[n->left].opcode == OP_ADD && q < 2; ++q )
  {
    const InvTreeNode *a = &t->node[n->left], *b = &t->node[q ? a->right : a->left];
    const InvType *declared = (b->opcode == 12 || b->opcode == 13) ? (const InvType *)(b->value + 24) : 0;
    if ( declared && declared->derivation_count == 1 && (declared->kind_qualifiers & 0x0f) >= 6 && (declared->kind_qualifiers & 0x0f) <= 8 )
      return 1;
  }
  return 0;
}
/* (the check described above on one statement's preimages.  O(preimages x nodes)) */
static void element_bits_check(const InvTree *truth, int root, const InvGenTree *gen, int count)
{
  static InvTree kinds;
  static char c[512];
  InvNode *nodes;
  int j;
  if ( !expect_name("element_bits") || truth->node[root].opcode != OP_ASSIGN || truth->node[root].left < 0
       || !float_element_at(truth, truth->node[root].left) )
    return;
  for ( j = 0; j < count; ++j )
  {
    kinds.count = 0;
    if ( (kinds.root = inv_gen_to_tree(&gen[j], gen[j].root, &kinds)) < 0 )
      continue;
    inv_make_assignment_declared_representatives(&kinds);
    inv_chain_choose(&kinds);
    if ( !(nodes = inv_inst_tree_nodes(&kinds)) )
      continue;
    c[0] = 0;
    if ( inv_parse_operator_c_expression(nodes, c, sizeof(c)) <= 0 )
      continue;
    ++element_bits_seen;
    if ( !expect_holds("element_bits", c) )
      ++element_bits_wrong, ++wrong, say("WRONG ELEMENT BITS: "), say(c), say("\n");
  }
}

static int has_cast_shift(const InvTree *t, int i)
{
  const InvTreeNode *n;
  if ( i < 0 )
    return 0;
  n = &t->node[i];
  if ( (n->opcode == 81 || n->opcode == 82) && n->left >= 0 && t->node[n->left].opcode == OP_CONVERT && t->node[n->left].left >= 0
       && inv_backend_convert_expression_type_promoted_kind(t->node[t->node[n->left].left].kind) != t->node[n->left].kind )
    return 1;
  return has_cast_shift(t, n->left) || has_cast_shift(t, n->right);
}
/* (a read of the expected symbol at an offset, `@expect narrowed_member <symbol> <text>`: 1.  O(nodes)) */
static int reads_expected_member(const InvTree *t, int i)
{
  const InvTreeNode *n;
  if ( i < 0 )
    return 0;
  n = &t->node[i];
  if ( n->opcode == OP_INDIRECT && n->left >= 0 && (t->node[n->left].opcode == 12 || t->node[n->left].opcode == 13)
       && t->node[n->left].value2 && expect_name("narrowed_member") && !strcmp(inv_ccm_symbol_text_name(t->node[n->left].value), expect_name("narrowed_member")) )
    return 1;
  return reads_expected_member(t, n->left) || reads_expected_member(t, n->right);
}
/* a postfix increment in a call's argument (traced: the original compiler trace genblk's actions of a function
   are the pushes, the increment remove_sides 00457e30 / split_calls 00459663 left after them and the call; the
   statement trees in order (the truths, the CALLs marked split as the core marks them) through inv_split_calls_ids must
   give the call with the increment its COMMA head (hoisted_effect), and the printer (the register read as its
   variable, the input's `@expect postfix <variable> <text>`) the call with the expected text (its COMMA rule).  O(the function's
   trees x nodes) */
static InvTree postfix_acts[64];
static int postfix_count, postfix_heads, postfix_wrong, postfix_entry, postfix_register = -1;
static void postfix_note(const InvTree *truth)
{
  const InvTreeNode *r = &truth->node[truth->root];
  int entries[8];
  if ( postfix_count < 64 )
  {
    int i;
    postfix_acts[postfix_count] = *truth;
    for ( i = 0; i < postfix_acts[postfix_count].count; ++i )
      if ( postfix_acts[postfix_count].node[i].opcode == OP_CALL && postfix_acts[postfix_count].node[i].value > 0 )
        postfix_acts[postfix_count].node[i].value2 = 1;
    ++postfix_count;
  }
  if ( r->opcode == OP_ADD_ASSIGN && !postfix_entry && expect_name("postfix") && inv_ccm_symbol_text_entries(expect_name("postfix"), entries, 8) > 0 )
    postfix_entry = entries[0];   /* (the input's variable; its register the merged head's) */
}
/* (the tree with register r's reads and its increment's destination as the variable's: INDIRECT(VARIABLE entry)).
   O(nodes) */
static int postfix_variable(InvTree *out, const InvTree *t, int i)
{
  const InvTreeNode *n = &t->node[i];
  int l, r, v;
  if ( n->opcode == OP_REG && n->value == postfix_register )
  {
    v = inv_inst_tree_add(out, OP_VARIABLE, INV_POINTER | (n->kind & 0xff), postfix_entry, -1, -1);
    return v < 0 ? -1 : inv_inst_tree_add(out, OP_INDIRECT, n->kind, 0, v, -1);
  }
  l = n->left >= 0 ? postfix_variable(out, t, n->left) : -1;
  r = n->right >= 0 ? postfix_variable(out, t, n->right) : -1;
  if ( (n->left >= 0 && l < 0) || (n->right >= 0 && r < 0) )
    return -1;
  return inv_inst_tree_add_like(out, n, l, r);
}
/* (the function's trees merged, each COMMA of an increment printed).  O(trees x nodes) */
static void postfix_check(void)
{
  int k, n, expected = 0, heads = postfix_heads;
  for ( k = 0; k + 1 < postfix_count; ++k )
    expected += postfix_acts[k].root >= 0 && postfix_acts[k].node[postfix_acts[k].root].opcode == OP_ADD_ASSIGN
                && postfix_acts[k + 1].root >= 0 && postfix_acts[k + 1].node[postfix_acts[k + 1].root].opcode == OP_CALL;
  n = postfix_entry ? inv_split_calls_ids(postfix_acts, 0, postfix_count) : 0;
  for ( k = 0; k < n; ++k )
  {
    const InvTree *t = &postfix_acts[k];
    const InvTreeNode *q = t->root >= 0 && t->node[t->root].opcode == OP_ARGUMENT_SEQUENCE && t->node[t->root].left >= 0 ? &t->node[t->node[t->root].left] : 0;
    /* (the front end's form, (48 (49 list (52 r c)) callee): the effect the argument list's COMMA tail) */
    if ( q && q->opcode == OP_COMMA && q->right >= 0 && t->node[q->right].opcode == OP_ADD_ASSIGN && t->node[q->right].left >= 0
         && t->node[t->node[q->right].left].opcode == OP_REG )
    {
      postfix_register = t->node[t->node[q->right].left].value;
      static InvTree front;
      static char c[512];
      InvNode *node;
      ++postfix_heads;
      front.count = 0;
      front.root = postfix_variable(&front, t, t->root);
      c[0] = 0;
      if ( front.root >= 0 && (node = inv_inst_tree_nodes(&front)) )
        inv_parse_operator_c_expression(node, c, sizeof(c));   /* (the other registers stay the backend's: unprinted) */
      if ( !expect_holds("postfix", c) || strstr(c, "+=") )
      {
        static char row[2000];
        ++postfix_wrong, ++wrong, say("WRONG POSTFIX ARGUMENT: "), say(c), say("\n");
        inv_inst_tree_text(t, t->root, row, sizeof(row)), say("  merged "), say(row), say("\n");
        if ( front.root >= 0 )
          inv_inst_tree_text(&front, front.root, row, sizeof(row)), say("  front "), say(row), say("\n");
      }
    }
  }
  if ( postfix_entry && postfix_heads - heads < expected )
    ++postfix_wrong, ++wrong, say("WRONG POSTFIX ARGUMENT: an increment before a call not merged as its head\n");
  postfix_count = 0, postfix_register = -1, postfix_entry = 0;
}
static InvHomes temp_homes;   /* (the temporaries' loads noted: codexp_wrapper's) */
/* each call of a function in the truth (CALL 31, ARGUMENT_SEQUENCE 48: bcall 0040ff38 types it the function's result),
   as the generation has it with every integer class open (inv_gen_from_tree, the classes widened: a comparison's or a
   narrowing's alternatives), read back as kinds (inv_gen_to_tree) must have the truth's class.  O(nodes) */
static int calls_checked, calls_wrong;
static void call_kinds(const InvTree *t, int i)
{
  const InvTreeNode *x;
  if ( i < 0 )
    return;
  x = &t->node[i];
  if ( (x->opcode == OP_CALL || x->opcode == OP_ARGUMENT_SEQUENCE) && (x->kind & 0x0f) >= 2 && (x->kind & 0x0f) <= 5 && !(x->kind & ~0xff) )
  {
    static InvGenTree g;
    static InvTree back;
    g.count = 0, g.after = -1, back.count = 0;
    if ( (g.root = inv_gen_from_tree(t, i, &g)) >= 0 )
    {
      g.node[g.root].classes |= 0xfcu;   /* (char, short, int, signed or not) */
      inv_gen_homes = &temp_homes;   /* (a call through a temporary's register: its noted load, as the core's) */
      back.root = inv_gen_to_tree(&g, g.root, &back);
      inv_gen_homes = 0;
      ++calls_checked;
      if ( back.root < 0 || inv_inst_kind_class(back.node[back.root].kind) != inv_inst_kind_class(x->kind) )   /* (its class: the
                                                                                                             qualifiers aside) */
      {
        char text[96];
        ++calls_wrong, ++wrong;
        snprintf(text, sizeof(text), "WRONG CALL KIND: want %x got %x\n", x->kind, back.root >= 0 ? back.node[back.root].kind : -1);
        say(text);
      }
    }
  }
  call_kinds(t, x->left);
  call_kinds(t, x->right);
}
/* a floating global given a constant (`@expect float_const <symbol>`): the code stores the literal's bits with an
   integer's move (MOVE.L #bits), so the generation's integer constant is no value make_assignment would convert but the
   literal of those bits: inv_make_assignment_converts(the declaration's kind, int) must say the two convert (the core's
   declared_representatives then takes the constant as the declaration's literal).  O(1) */
static int float_consts, float_consts_wrong;
static void float_const_check(const InvTree *t)
{
  const InvTreeNode *r = &t->node[t->root], *l, *a;
  int declared;
  if ( r->opcode != OP_ASSIGN || r->left < 0 || r->right < 0 || t->node[r->right].opcode != OP_CONST || !expect_name("float_const") )
    return;
  l = &t->node[r->left];
  if ( l->opcode != OP_INDIRECT || l->left < 0 || ((a = &t->node[l->left])->opcode != 12 && a->opcode != 13) || a->value2
       || strcmp(inv_ccm_symbol_text_name(a->value), expect_name("float_const")) )
    return;
  declared = inv_inst_type_kind((const InvType *)(a->value + 24));
  ++float_consts;
  if ( !inv_make_assignment_converts(declared, 4) )
    ++float_consts_wrong, ++wrong, say("WRONG FLOAT CONSTANT: an integer's value would stand for the literal's bits\n");
}

/* (a store to the named global, ASSIGN(INDIRECT(SYMBOL)), or to the named register ("D7"), ASSIGN(REG); with updates
   (preimage_print) a += / -= too, a store through an opt_freq temporary holding the global's address and through the
   global pointer's absorbed post-increment: 1.  O(1)) */
/* (a data register the input names as opt_freq's temporary, `@expect temporary_register Dn`: its constant load is the
   temporary's, as the core's TEMP row; an address register's constant load is one anyway.  O(1)) */
static int data_temporary_named(int reg)
{
  char text[8];
  return reg >= 0 && reg < 8 && expect_name("temporary_register") && (snprintf(text, sizeof(text), "D%d", reg), !strcmp(text, expect_name("temporary_register")));
}
/* (the store test described above; with updates an array element's store, ASSIGN(INDIRECT(ADD(SYMBOL, index))), names
   the array.  O(1)) */
/* (`@expect argument_print <symbol> <text>`: a push of an address in the symbol, the value of its first printed preimage
   the text (all of it), e.g. a structure member's address `&fx.time`, inverse_gen's gen_symbol_member_argument.  O(1)) */
static int pushes_symbol(const InvTree *t, const char *name)
{
  const InvTreeNode *r = &t->node[t->root];
  return r->opcode == OP_PUSH && r->left >= 0 && (t->node[r->left].opcode == OP_SYMBOL || t->node[r->left].opcode == OP_SYMBOL_PCREL)
         && !strcmp(inv_ccm_symbol_text_name(t->node[r->left].value), name);
}
/* (a push of a pointer's sum with a constant (`@expect push_print any <text>|...`: a call's argument at an offset, printed
   as the call prints it).  O(1)) */
static int pushes_pointer_sum(const InvTree *t)
{
  const InvTreeNode *r = &t->node[t->root], *a;
  if ( r->opcode != OP_PUSH || r->left < 0 || (a = &t->node[r->left])->opcode != OP_ADD || a->left < 0 || a->right < 0 )
    return 0;
  return t->node[a->left].opcode == OP_CONST || t->node[a->right].opcode == OP_CONST;
}
/* (a bitwise update of the device register the input's device_lvalues names: `SPSR &= ~SPSR_SPIF`.  O(names)) */
static int updates_device(const InvTree *t, const char *name)
{
  const InvTreeNode *r = &t->node[t->root], *l, *a;
  int k;
  if ( (r->opcode != OP_AND_ASSIGN && r->opcode != OP_OR_ASSIGN && r->opcode != OP_XOR_ASSIGN) || r->left < 0
       || (l = &t->node[r->left])->opcode != OP_INDIRECT || l->left < 0 )
    return 0;
  for ( a = &t->node[l->left]; a->opcode == OP_CONVERT && a->left >= 0; a = &t->node[a->left] )
    ;
  for ( k = 0; k < 16 && a->opcode == OP_CONST && device_table[k].name; ++k )
    if ( !strcmp(device_table[k].name, name) && device_table[k].address == (unsigned int)a->value )
      return 1;
  return 0;
}
/* (the store test: a store to the named global or register, with updates the forms above.  O(1)) */
static int stores_named_or_updates(const InvTree *t, const char *name, int updates)
{
  const InvTreeNode *r = &t->node[t->root], *l, *a;
  char text[8];
  if ( (r->opcode != OP_ASSIGN && !(updates && (r->opcode == OP_ADD_ASSIGN || r->opcode == OP_SUB_ASSIGN))) || r->left < 0 )
    return 0;   /* (a store, or for preimage_print a pointer's += / -= too: synthetic-pointer-bytes.i) */
  if ( (l = &t->node[r->left])->opcode == OP_REG && l->value >= 0 && l->value < 16 )
    return snprintf(text, sizeof(text), "%c%d", l->value < 8 ? 'D' : 'A', l->value & 7), !strcmp(text, name);
  if ( l->opcode != OP_INDIRECT || l->left < 0 )
    return 0;
  a = &t->node[l->left];
  if ( updates && a->opcode == OP_ADD && a->left >= 0 && a->right >= 0
       && (t->node[a->left].opcode == OP_SYMBOL || t->node[a->right].opcode == OP_SYMBOL) )
    a = &t->node[t->node[a->left].opcode == OP_SYMBOL ? a->left : a->right];   /* (an array element's store: the sum's
                                                                                  array, synthetic-zero-sum.i) */
  else if ( updates && a->opcode == OP_ADD && a->left >= 0 && a->right >= 0 )
  {
    /* (a store through a pointer's absorbed post-increment, 72(-c, 52(19(p), c)): absorb_increment's regular form) */
    const InvTreeNode *s = &t->node[t->node[a->left].opcode == OP_ADD_ASSIGN ? a->left : a->right];
    if ( s->opcode != OP_ADD_ASSIGN || s->left < 0 || t->node[s->left].opcode != OP_INDIRECT || t->node[s->left].left < 0 )
      return 0;
    a = &t->node[t->node[s->left].left];
  }
  if ( updates && a->opcode == OP_REG && a->value >= 0 && a->value < 15 && temp_homes.temp[a->value] && temp_homes.temp_value[a->value].root >= 0 )
    a = &temp_homes.temp_value[a->value].node[temp_homes.temp_value[a->value].root];   /* (an address or a data
                                                       register's: synthetic-symbol-integer-access.i's integer-cast address) */
  return (a->opcode == OP_SYMBOL || a->opcode == OP_SYMBOL_PCREL) && !a->value2 && !strcmp(inv_ccm_symbol_text_name(a->value), name);
}
static int stores_named(const InvTree *t, const char *name)
{
  return stores_named_or_updates(t, name, 0);
}

/* A front-end store/update to an input-declared device, no reference IR lookup.
   O(devices) time, O(1) memory. */
static int front_device_store(const InvTree *t, const char *name)
{
  const InvTreeNode *r = &t->node[t->root], *a;
  int k;
  if ( r->opcode < OP_ASSIGN || r->opcode > OP_OR_ASSIGN || r->left < 0 || t->node[r->left].opcode != OP_INDIRECT )
    return 0;
  a = &t->node[t->node[r->left].left];
  for ( k = 0; a->opcode == OP_CONST && k < 16 && device_table[k].name; ++k )
    if ( !strcmp(device_table[k].name, name) && device_table[k].address == (unsigned int)a->value )
      return 1;
  return 0;
}

/* the front end's own tree of a call with a postfix argument (`@expect postfix <variable> <text>`), at
   split_calls_in_tree 0045a397's entry (tree_probe.h): it must print with the expected text (the printer's COMMA rule
   on the forward's form, not the inverse's).  O(nodes) */
static int postfix_fronts, postfix_fronts_wrong;
static int names_variable(const InvTree *t, int i, const char *name)
{
  const InvTreeNode *n;
  if ( i < 0 )
    return 0;
  n = &t->node[i];
  if ( n->opcode == OP_VARIABLE && inv_ccm_symbol_text_known(n->value) && !strcmp(inv_ccm_symbol_text_name(n->value), name) )
    return 1;
  return names_variable(t, n->left, name) || names_variable(t, n->right, name);
}
static int has_opcode_rk(const InvTree *t, int i, int opcode)
{
  return i >= 0 && (t->node[i].opcode == opcode || has_opcode_rk(t, t->node[i].left, opcode) || has_opcode_rk(t, t->node[i].right, opcode));
}
/* (`@expect push_operands any`: no tree takes a push's value.  The front end makes a push (33) only of a call's argument
   (convert_call_argument 0040c4c5 at 149-156) or of a conditional argument's arm as its own statement
   (split_argument_sequence 0045a685 at 59-64): the forward's tree of every statement generated is checked to have none
   under a value operation (16-30, 72-91), and so every preimage generated for it (inverse_gen's misplaced_push, switch
   gen_push_argument_only).  O(statements x preimages x nodes)) */
static int push_trees, push_preimages, push_wrong;
static int push_operand_truth(const InvTree *t, int i, int parent)
{
  return i >= 0 && ((t->node[i].opcode == OP_PUSH && ((parent >= 16 && parent <= 30) || (parent >= 72 && parent <= 91)))
                    || push_operand_truth(t, t->node[i].left, t->node[i].opcode) || push_operand_truth(t, t->node[i].right, t->node[i].opcode));
}
static int push_operand_preimage(const InvGenTree *t, int i, int parent)
{
  return i >= 0 && ((t->node[i].opcode == OP_PUSH && ((parent >= 16 && parent <= 30) || (parent >= 72 && parent <= 91)))
                    || push_operand_preimage(t, t->node[i].left, t->node[i].opcode)
                    || push_operand_preimage(t, t->node[i].right, t->node[i].opcode));
}
/* (the statement's forward tree and its preimages checked.  O(preimages x nodes)) */
static void push_operands(const InvTree *truth, int root, const InvGenTree *g, int count)
{
  char row[160];
  int j;
  ++push_trees;
  if ( push_operand_truth(truth, root, -1) )
    ++push_wrong, ++wrong, say("WRONG PUSH OPERAND: the forward's own tree takes a push's value\n");
  for ( j = 0; j < count; ++j, ++push_preimages )
    if ( push_operand_preimage(&g[j], g[j].root, -1) )
      snprintf(row, sizeof(row), "WRONG PUSH OPERAND: preimage %d of %d takes a push's value\n", j, count), say(row), ++push_wrong, ++wrong;
}
/* (`@expect helper_register_view any`: a statement ending in a helper's call and a move of its result register into
   another one (`BSR __dtoul / MOVE.B D0,D7`): the lines before the move crunched with the view the result register
   alone (crunch_lines' helper branch, the assignment's right operand) must give the conversion itself, not its
   assignment (412-430's helper path: crunch's register load).  O(the generation)) */
static int helper_views, helper_views_wrong;
static void helper_register_view(char (*code)[INV_LINE], int m, const InvGenState *state)
{
  InvGenTree after, *out = malloc(sizeof(InvGenTree) * INV_GEN_TREES);
  InvGenNode r;
  unsigned int rd, wr, rp, wp;
  int load, call, n, k, total, reg;
  if ( !out || m < 3 || strncmp(code[m - 2], "\tBSR\t__", 7) || strncmp(code[m - 1], "\tMOVE.", 6)
       || inv_split_calls_line_registers(code[m - 1], &rd, &wr, &rp, &wp, &load, &call) < 0 || !rd || (rd & (rd - 1)) || __builtin_ctz(rd) >= 8 )
  {
    free(out);
    return;
  }
  reg = __builtin_ctz(rd);
  memset(&r, 0, sizeof(r));
  r.opcode = 10, r.value = reg, r.classes = 0xffffffffu, r.sign = -1, r.left = r.right = -1;
  after.count = 0, after.after = -1, after.root = inv_gen_add(&after, &r);
  n = inv_crunch_generate(code, m - 1, &after, after.root, state, out, INV_GEN_TREES, &total);
  ++helper_views;
  for ( k = 0; k < n && out[k].node[out[k].root].opcode == 51; ++k )
    ;
  if ( k == n )
    ++helper_views_wrong, ++wrong, say("WRONG HELPER REGISTER VIEW: no preimage of the operation itself\n");
  free(out);
}
/* (`@expect pending_taken_bound any`: a statement generated under its registers_taken generates under the core's state too,
   A7 alone blocked (the live registers the code shows are a lower bound of genblk's registers_taken): load_slot's pending
   choice blocks the registers taken but the chosen one, inst_pending_taken_bound.  The scratch registers the lines read
   before writing them busy, as the core's claimed reused values (the recorded example 78's D1 holding a compare's 1).  O(one
   generation + lines)) */
static int taken_bounds, taken_bounds_wrong;
static void taken_bound(char (*code)[INV_LINE], int m)
{
  InvGenTree *out = malloc(sizeof(InvGenTree) * INV_GEN_TREES);
  InvGenState state;
  unsigned int rd, wr, rp, wp, written = 0, before = 0;
  int total, load, call, j;
  if ( !out )
    return;
  for ( j = 0; j < m; ++j )
    if ( inv_split_calls_line_registers(code[j], &rd, &wr, &rp, &wp, &load, &call) >= 0 )
      before |= rd & ~written, written |= wr;
  memset(&state, 0, sizeof(state)), state.wanted = -1, state.known = 1, state.blocked = 1u << 15, state.busy = before & 0x303u;
  ++taken_bounds;
  if ( !inv_codexp_generate(code, m, -1, &state, out, INV_GEN_TREES, &total) )
    ++taken_bounds_wrong, ++wrong, say("WRONG PENDING TAKEN BOUND: no preimage under the core's state\n");
  free(out);
}
/* (`@expect remove_sides_fits any`: a statement's action has a preimage the core keeps, inv_remove_sides_fits: an
   action tree the front end gives (remove_sides 00457e30's) has its form: the kept leaf assignment of a chain's root
   pair, remove_sides_kept_leaf_assignment.  O(preimages x nodes)) */
static int sides_fits, sides_fits_wrong;
static void sides_fit(InvGenTree *trees, int g)
{
  int k, fits = 0;
  for ( k = 0; k < g && !fits; ++k )
    fits = inv_remove_sides_fits(&trees[k]);
  ++sides_fits;
  if ( !fits )
    ++sides_fits_wrong, ++wrong, say("WRONG REMOVE SIDES FITS: no preimage of an action tree's form\n");
}
/* (`@expect wide_product <destination>`: a store whose truth multiplies by MULTIPLY 74 alone, no MUL_WORDS 77 /
   MUL_BYTES 76 node: ccm1q_construct_74 0040d7ed made no half-width product of its operands, so no preimage may hold
   one.  A preimage's node of either opcode below i.  O(nodes)) */
static int wide_product_statement, wide_products, wide_products_wrong;
static int half_product_gen(const InvGenTree *t, int i)
{
  return i >= 0 && (t->node[i].opcode == 76 || t->node[i].opcode == 77 || half_product_gen(t, t->node[i].left) || half_product_gen(t, t->node[i].right));
}
/* (`@expect chain_links <texts>`: the run of a block's expression actions (kind 1) ending in remove_sides' kept root
   pair ASSIGN(a, ASSIGN(b, c)): the forward's own split of an assignment chain; inv_remove_sides_merge must give them
   back as one tree, printed as the input's text: remove_sides_chain_links.  O(run x nodes)) */
#define RK_RUN 16
static InvTree chain_run[RK_RUN];
static int chain_count, chain_checked, chain_wrong;
static void chain_check(int kind, const InvTree *tree)
{
  const InvTreeNode *p;
  static char c[512];
  int k;
  if ( kind != 1 || tree->root < 0 )
  {
    chain_count = 0;
    return;
  }
  if ( chain_count == RK_RUN )
    memmove(chain_run, chain_run + 1, sizeof(InvTree) * (RK_RUN - 1)), --chain_count;
  chain_run[chain_count++] = *tree;
  p = &tree->node[tree->root];
  if ( chain_count < 2 || p->opcode != OP_ASSIGN || p->right < 0 || tree->node[p->right].opcode != OP_ASSIGN )
    return;
  k = inv_remove_sides_merge(chain_run, 0, chain_count);
  c[0] = 0;
  if ( k == 1 )
  {
    InvNode *node = inv_inst_tree_nodes(&chain_run[0]);
    if ( node )
      inv_parse_operator_c_expression(node, c, sizeof(c));
  }
  ++chain_checked;
  if ( k != 1 || !expect_holds("chain_links", c) )
    ++chain_wrong, ++wrong, say("WRONG CHAIN LINKS: "), say(k == 1 ? c : "several trees"), say("\n");
  chain_count = 0;
}
/* (`@expect copy_chain <text>`: a run ending in remove_sides' kept root pair ASSIGN(a, ASSIGN(b, INDIRECT(VAR x))) of a
   chain copied link to link (the inner links each its action, a plain copy of the link before).  The pair's code is
   the two copies b = x, a = b: the run with the pair taken apart (as the core reads the code) under the reading
   inv_remove_sides_copy_chain_reading must merge back into one tree printed as the input's text, and be counted:
   remove_sides_copy_chain.  O(run x nodes)) */
static InvTree copy_run[RK_RUN], copy_apart[RK_RUN + 1];
static int copy_count, copy_checked, copy_wrong;
static void copy_check(int kind, const InvTree *tree)
{
  const InvTreeNode *p, *q;
  static char c[512];
  int k, l, r, counted;
  if ( kind != 1 || tree->root < 0 )
  {
    copy_count = 0;
    return;
  }
  if ( copy_count == RK_RUN )
    memmove(copy_run, copy_run + 1, sizeof(InvTree) * (RK_RUN - 1)), --copy_count;
  copy_run[copy_count++] = *tree;
  p = &tree->node[tree->root];
  if ( copy_count < 2 || p->opcode != OP_ASSIGN || p->left < 0 || p->right < 0 || (q = &tree->node[p->right])->opcode != OP_ASSIGN
       || q->left < 0 || q->right < 0 || tree->node[q->right].opcode != OP_INDIRECT )
    return;
  /* (the pair apart: b = x, then a = b, b's read the INDIRECT(VAR b) its store names) */
  memcpy(copy_apart, copy_run, sizeof(InvTree) * (unsigned int)(copy_count - 1));
  copy_apart[copy_count - 1].count = 0;
  copy_apart[copy_count - 1].root = inv_make_binary_folded_tree_copy_into(&copy_apart[copy_count - 1], tree, p->right);
  copy_apart[copy_count].count = 0;
  l = inv_make_binary_folded_tree_copy_into(&copy_apart[copy_count], tree, p->left);
  r = inv_make_binary_folded_tree_copy_into(&copy_apart[copy_count], tree, q->left);
  copy_apart[copy_count].root = l < 0 || r < 0 ? -1 : inv_inst_tree_add(&copy_apart[copy_count], OP_ASSIGN, p->kind, 0, l, r);
  counted = inv_remove_sides_copy_chains;
  inv_remove_sides_copy_chain_reading = 1;
  k = copy_apart[copy_count - 1].root < 0 || copy_apart[copy_count].root < 0 ? -1 : inv_remove_sides_merge(copy_apart, 0, copy_count + 1);
  inv_remove_sides_copy_chain_reading = 0;
  c[0] = 0;
  if ( k == 1 )
  {
    InvNode *node = inv_inst_tree_nodes(&copy_apart[0]);
    if ( node )
      inv_parse_operator_c_expression(node, c, sizeof(c));
  }
  ++copy_checked;
  if ( k != 1 || inv_remove_sides_copy_chains != counted + 1 || !expect_holds("copy_chain", c) )
    ++copy_wrong, ++wrong, say("WRONG COPY CHAIN: "), say(k == 1 ? c : "several trees"), say("\n");
  copy_count = 0;
}
static InvTree comma_run[RK_RUN], comma_try[RK_RUN];
static int comma_count, comma_found;
/* (lfind's equality of two symbols.  O(1)) */
static int by_symbol_rk(const void *a, const void *b)
{
  return *(const int *)a != *(const int *)b;
}
/* (the front end's temporaries, mkinter 00455682's "_t_<n>" symbols, as the core's anonymous ones (INV_TEMPORARY | k,
   the k-th distinct symbol of the run), as inv_repl_auto reads an unhomed frame slot.  O(nodes x temporaries)) */
static void anonymous_temporaries(InvTree *trees, int n)
{
  static int symbols[64];
  unsigned int count = 0;
  int q, k, *at;
  for ( q = 0; q < n; ++q )
    for ( k = 0; k < trees[q].count; ++k )
    {
      InvTreeNode *x = &trees[q].node[k];
      if ( x->opcode != OP_VARIABLE || x->value < 0x10000 || (x->value & 0xff000000) == INV_TEMPORARY || strncmp((const char *)(x->value + 48), "_t_", 3) )
        continue;
      if ( !(at = lfind(&x->value, symbols, &count, sizeof(int), by_symbol_rk)) && count < 64 )
        at = &symbols[count], symbols[count++] = x->value;
      if ( at )
        x->value = INV_TEMPORARY | (int)(at - symbols);
    }
}
/* (`@expect comma_calls <texts>`: a block's run of expression actions with a call's value kept in remove_sides'
   temporary across a void call (the forward's split of `f() * (g(), c)`): inv_remove_sides_merge must give a tree
   printing the input's text; at least one such run, remove_sides_comma_calls.  O(run^2 x nodes)) */
static void comma_check(int kind, const InvTree *tree)
{
  static char c[512];
  int k;
  if ( kind != 1 || tree->root < 0 )
  {
    comma_count = 0;
    return;
  }
  if ( comma_count == RK_RUN )
    memmove(comma_run, comma_run + 1, sizeof(InvTree) * (RK_RUN - 1)), --comma_count;
  comma_run[comma_count++] = *tree;
  if ( comma_count < 3 )
    return;
  memcpy(comma_try, comma_run, sizeof(InvTree) * (unsigned int)comma_count);
  anonymous_temporaries(comma_try, comma_count);
  for ( k = inv_remove_sides_merge(comma_try, 0, comma_count); k-- > 0; )
  {
    /* (the run's trees after the merge: the reader with the calls under its COMMA among them) */
    InvNode *node = inv_inst_tree_nodes(&comma_try[k]);
    c[0] = 0;
    if ( node && getenv("RK_COMMA") )
      inv_parse_operator_c_expression(node, c, sizeof(c)), say("COMMA "), say(c), say("\n");   /* (diagnostics) */
    if ( node && inv_parse_operator_c_expression(node, c, sizeof(c)) > 0 && expect_holds("comma_calls", c) )
    {
      ++comma_found, comma_count = 0;
      return;
    }
  }
}
/* A display layout must replace only printer-marked spaces: unfolding its
   newlines/indentation reproduces the flat text byte for byte, including
   literal escapes and internal spaces. O(text), O(text) memory. */
static int front_layout_check(const char *flat)
{
  char *marked = inv_parse_operator_c_layout_mark(flat), *wrapped = inv_parse_operator_c_layout(marked, 64);
  char *restored = malloc(strlen(wrapped) + 1), *out = restored;
  const char *p = wrapped;
  int ok = strchr(wrapped, '\n') != 0;
  while ( *p )
  {
    unsigned int n = strcspn(p, "\n");
    ok &= n <= 64;
    memcpy(out, p, n), out += n, p += n;
    if ( *p )
      *out++ = ' ', ++p, p += strspn(p, " ");
  }
  *out = 0, ok &= !strcmp(flat, restored);
  free(marked), free(wrapped), free(restored);
  return ok;
}

/* (the probe's actions, RK_ACTIONS: each printed, the front end's trees at split_calls' entry.
   front_statement checks each requested global store independently.
   O(expectations x nodes + printed text) time, O(nodes + text) memory.) */
void tree_probe_action(const char *address, int block, int action, int kind, const InvTree *tree)
{
  static char row[2000];
  int q;
  (void)block, (void)action;
  for ( q = 0; kind == 1 && tree->root >= 0 && q < expect_count; ++q )
    if ( (!strcmp(expects[q].check, "front_statement") || !strcmp(expects[q].check, "front_layout")) && stores_named(tree, expects[q].name) )
    {
      InvNode *nodes = inv_inst_tree_nodes(tree);
      ++expects[q].front_hits;
      row[0] = 0;
      if ( !nodes || !inv_parse_operator_c_statement(nodes, row, sizeof(row)) || (!strstr(row, expects[q].text) || (!strcmp(expects[q].check, "front_layout") && !front_layout_check(row))) )
        ++wrong, say("WRONG FRONT STATEMENT: "), say(expects[q].name), say(" | "), say(row), say("\n");
    }
  for ( q = 0; kind == 1 && tree->root >= 0 && q < expect_count; ++q )
    if ( !strcmp(expects[q].check, "front_device") && front_device_store(tree, expects[q].name) )
    {
      InvNode *nodes = inv_inst_tree_nodes(tree);
      row[0] = 0;
      if ( nodes && inv_parse_operator_c_statement(nodes, row, sizeof(row)) && strstr(row, expects[q].text) )
        ++expects[q].front_hits;
    }
  if ( expect_name("chain_links") )
    chain_check(kind, tree);
  if ( expect_name("copy_chain") )
    copy_check(kind, tree);
  if ( expect_name("comma_calls") )
    comma_check(kind, tree);
  if ( kind == 1 && tree->root >= 0 && expect_name("postfix") && has_opcode_rk(tree, tree->root, OP_ARGUMENT_SEQUENCE)
       && has_opcode_rk(tree, tree->root, OP_ADD_ASSIGN) && names_variable(tree, tree->root, expect_name("postfix")) )
  {
    /* (the front end's own call with the argument's effect: printed with the expected text, the printer's list rule) */
    static char c[512];
    InvNode *node = inv_inst_tree_nodes(tree);
    c[0] = 0;
    if ( node )
      inv_parse_operator_c_expression(node, c, sizeof(c));
    ++postfix_fronts;
    if ( !expect_holds("postfix", c) || strstr(c, "+=") )
      ++postfix_fronts_wrong, ++wrong, inv_inst_tree_text(tree, tree->root, row, sizeof(row)), say("WRONG POSTFIX FRONT: "), say(c), say(" | "),
      say(row), say("\n");
  }
  if ( getenv("RK_ACTIONS") )
  {
    char head[64];
    snprintf(head, sizeof(head), "ACTION %s kind %d ", address, kind);
    if ( tree->root >= 0 )
      inv_inst_tree_text(tree, tree->root, row, sizeof(row));
    else
      snprintf(row, sizeof(row), "(none)");
    say(head), say(row), say("\n");
  }
}
PROBE_BLOCKS("00459663", __asm__("FUN_00459663"), __asm__("FUN_00459663_real"), int, split_calls_probe, (int *block), (block), block)

/* opt_freq's temporaries holding a global's address (a temporary load: codexp's ASSIGN(REG r, SYM + offset)), as the
   core's TEMP notes give them (inv_repl_auto_homes_temporary); cleared at each function (genblk).  Each read through such
   a register in the truth, as the generation has it (inv_gen_from_tree: its classes), read back as a tree of kinds with
   the notes (inv_gen_to_tree, the member at the symbol's offset) must have the truth's type.  O(nodes) */
static InvHomes temp_homes;
static int temp_constant_set, temp_constant_value[16], temp_constants, temp_constants_wrong;   /* (temp_constant_check) */
static int temp_reads_checked, temp_reads_wrong;
static void temp_reads(const InvTree *t, int i)
{
  const InvTreeNode *x;
  if ( i < 0 )
    return;
  x = &t->node[i];
  if ( x->opcode == OP_INDIRECT && x->left >= 0 && t->node[x->left].opcode == OP_REG && t->node[x->left].value >= 0
       && t->node[x->left].value < 16 && temp_homes.temp[t->node[x->left].value] && inv_inst_kind_type(x->kind) )
  {
    static InvGenTree g;
    static InvTree back;
    static char want[96], got[96];
    InvType plain = *inv_inst_kind_type(x->kind);
    plain.kind_qualifiers &= (unsigned char)~0xc0;   /* (no qualifier: a read's classes carry none, a volatile access is the
                                                        statement's rule mode, inv_gen_reads_realize; synthetic-volatile-store.i) */
    g.count = 0, g.after = -1, back.count = 0;
    inv_parse_operator_c_type(&plain, "", want, sizeof(want));
    got[0] = 0;
    if ( (g.root = inv_gen_from_tree(t, i, &g)) >= 0 )
    {
      inv_gen_homes = &temp_homes;
      back.root = inv_gen_to_tree(&g, g.root, &back);
      inv_gen_homes = 0;
      if ( back.root >= 0 && inv_inst_kind_type(back.node[back.root].kind) )
        inv_parse_operator_c_type(inv_inst_kind_type(back.node[back.root].kind), "", got, sizeof(got));
    }
    ++temp_reads_checked;
    if ( strcmp(want, got) )
    {
      ++temp_reads_wrong, ++wrong;
      say("WRONG TEMPORARY READ: want "), say(want), say(" got "), say(got[0] ? got : "none"), say("\n");
    }
  }
  temp_reads(t, x->left);
  temp_reads(t, x->right);
}
/* an array's element through its address (`@expect array_sum <the index's register variable>`): the front end's sum of the
   array's address (decay_operand 004899a0: a pointer to the element; the address an opt_freq temporary's register, its
   note the symbol's, or the symbol) and the index (construct_72 0040d422): the truth's statements with one, the sum's
   type wanted; the statement's lines generated (inv_codexp_generate, the assembler's evaluated displacement: "4*1" 4),
   some preimage read as a tree of kinds with the temporaries' notes (inv_gen_to_tree) must have every such sum of
   that type (the element's pointer, not the array's), none may add a constant to the array's address (the truth's
   form: construct_72 0040d422 folds it into the symbol), and the first one printed (inv_repl_auto, the printer: the
   core's choice) must print as the truth does; else wrong */
static int array_sums, array_sums_wrong, array_sums_printed, array_sum_statement;
static char array_sum_want[96];
/* (node i an array's address: 1.  O(1)) */
static int names_array(const InvTree *t, int i)
{
  const InvTreeNode *x = &t->node[i];
  const InvType *declared;
  if ( x->opcode == OP_REG && x->value >= 0 && x->value < 16 && temp_homes.temp[x->value] && temp_homes.temp_value[x->value].root >= 0 )
    x = &temp_homes.temp_value[x->value].node[temp_homes.temp_value[x->value].root];
  if ( (x->opcode != 12 && x->opcode != 13) || !inv_ccm_symbol_text_known(x->value) )
    return 0;
  declared = (const InvType *)(x->value + 24);
  return declared->derivation_count && declared->derivation_index >= 0 && declared->derivation_table
         && ((const int *)declared->derivation_table)[2 * declared->derivation_index] == 3;
}
/* (the sums of the array's address at and below node i: their number, -1 when one has another type than `want` (the
   truth's: `want` 0 takes the first one's).  O(nodes)) */
static int array_sum_types(const InvTree *t, int i, char *want)
{
  const InvTreeNode *x;
  int l, r, own = 0;
  if ( i < 0 )
    return 0;
  x = &t->node[i];
  if ( x->opcode == OP_ADD && x->left >= 0 && x->right >= 0 && (names_array(t, x->left) || names_array(t, x->right)) )
  {
    char got[96];
    got[0] = 0;
    if ( inv_inst_kind_type(x->kind) )
      inv_parse_operator_c_type(inv_inst_kind_type(x->kind), "", got, sizeof(got));
    if ( !want[0] )
      snprintf(want, 96, "%s", got);
    if ( strcmp(want, got) )
      return -1;
    own = 1;
  }
  if ( (l = array_sum_types(t, x->left, want)) < 0 || (r = array_sum_types(t, x->right, want)) < 0 )
    return -1;
  return own + l + r;
}
/* (a line's displacement "<a>*<b>(" as the assembler evaluates it, the product, spelled by format_number 0048f510;
   strtol.  O(line)) */
static void evaluated_product(char *line)
{
  char *paren, *star, *end, rest[INV_LINE], number[32];
  const char *start;
  long a, b;
  if ( !(paren = strchr(line, '(')) || !(star = memrchr(line, '*', (unsigned int)(paren - line))) )
    return;
  for ( start = star; start > line && start[-1] != '\t' && start[-1] != ','; --start )
    ;
  a = strtol(start, &end, 0);
  if ( end != star || (b = strtol(star + 1, &end, 0), end != paren) )
    return;
  format_number_rk(number, (unsigned int)(a * b < 0 ? -a * b : a * b), 0);
  snprintf(rest, sizeof(rest), "%s%s%s", a * b < 0 ? "-" : "", number, paren);
  snprintf((char *)start, (size_t)(INV_LINE - (start - line)), "%s", rest);
}
/* (the data registers the truth reads that hold no temporary: the expectation's index variable's home, as the core's
   HOME rows give a register variable's.  O(nodes)) */
static void index_homes(const InvTree *t, int i, InvHomes *h, int entry)
{
  const InvTreeNode *n;
  if ( i < 0 )
    return;
  n = &t->node[i];
  if ( n->opcode == OP_REG && n->value >= 0 && n->value < 8 && !h->temp[n->value] )
    inv_repl_auto_homes_note(h, 1, n->value, entry);
  index_homes(t, n->left, h, entry), index_homes(t, n->right, h, entry);
}
/* (the sums of an array's address and a constant (no frame offset) at and below node i: their number (the truth has
   none: construct_72 0040d422 adds the constant to the symbol's offset).  O(nodes)) */
static int array_constant_sums(const InvTree *t, int i)
{
  const InvTreeNode *n;
  if ( i < 0 )
    return 0;
  n = &t->node[i];
  return (n->opcode == OP_ADD && n->left >= 0 && n->right >= 0
          && ((names_array(t, n->left) && t->node[n->right].opcode == OP_CONST && !(t->node[n->right].flags & 8))
              || (names_array(t, n->right) && t->node[n->left].opcode == OP_CONST && !(t->node[n->left].flags & 8))))
         + array_constant_sums(t, n->left) + array_constant_sums(t, n->right);
}
/* (a tree before repl_auto with the temporaries' notes and the index's home (inv_repl_auto) as C: 1, else 0.
   O(nodes)) */
static int array_sum_text(const InvTree *t, const InvHomes *homes, char *c, int size)
{
  static InvTree front;
  InvHomes *h = malloc(sizeof(InvHomes));
  InvNode *nodes;
  int printed = 0;
  c[0] = 0;
  if ( h && (*h = *homes, inv_repl_auto(t, h, &front)) && (nodes = inv_inst_tree_nodes(&front)) )
    printed = inv_parse_operator_c_expression(nodes, c, size) && !strstr(c, "?op");
  free(h);
  return printed;
}
/* (a printed text equal to one of the expectation's alternatives: 1.  O(the text x alternatives)) */
static int expect_equals(const char *check, const char *printed)
{
  char alternatives[160], *one, *rest;
  snprintf(alternatives, sizeof(alternatives), "%s", expect_text(check) ? expect_text(check) : "");
  for ( one = strtok_r(alternatives, "|", &rest); one; one = strtok_r(0, "|", &rest) )
    if ( !strcmp(one, printed) )
      return 1;
  return 0;
}
/* an integer memory read converted to a floating type (`@expect read_conversion any [texts]`: a helper's operand,
   __sltod's long): the statement generated from its lines with the temporaries' notes, the first preimage printed
   (inv_repl_auto, the printer: the core's choice) must have the truth's conversions over the read (none of a narrower
   integer over the full read: backend_convert_expression_type 00489c3c narrows the read itself) and, texts given,
   print as one of them (a source's cast between two conversions).  O(nodes) */
static int read_conversions, read_conversions_wrong, read_conversion_statement;
/* (a floating conversion of an integer read at or below node i: 1.  O(nodes)) */
static int has_read_conversion(const InvTree *t, int i)
{
  const InvTreeNode *n;
  if ( i < 0 )
    return 0;
  n = &t->node[i];
  if ( n->opcode == OP_CONVERT && (n->kind == 6 || n->kind == 7) && n->left >= 0 && t->node[n->left].opcode == OP_INDIRECT
       && !(t->node[n->left].kind & ~0xff) && (t->node[n->left].kind & 0x0f) >= 2 && (t->node[n->left].kind & 0x0f) <= 5 )
    return 1;
  return has_read_conversion(t, n->left) || has_read_conversion(t, n->right);
}
static int array_sum_text(const InvTree *t, const InvHomes *homes, char *c, int size);
/* (the conversions above the first integer read under a conversion, from the root down, as "k,k,": their count, -1
   none.  O(nodes)) */
static int conversion_chain(const InvTree *t, int i, char *out, int size)
{
  const InvTreeNode *n;
  int m;
  if ( i < 0 )
    return -1;
  n = &t->node[i];
  if ( n->opcode == OP_CONVERT && n->left >= 0 )
  {
    char rest[128];
    const InvTreeNode *c = &t->node[n->left];
    if ( c->opcode == OP_INDIRECT && !(c->kind & ~0xff) && (c->kind & 0x0f) >= 2 && (c->kind & 0x0f) <= 5 )
      return snprintf(out, (unsigned int)size, "%x,", (unsigned int)n->kind), 1;
    if ( (m = conversion_chain(t, n->left, rest, sizeof(rest))) >= 0 )
      return snprintf(out, (unsigned int)size, "%x,%s", (unsigned int)n->kind, rest), m + 1;
    return -1;
  }
  if ( (m = conversion_chain(t, n->left, out, size)) >= 0 )
    return m;
  return conversion_chain(t, n->right, out, size);
}
/* (the first printed preimage's conversions over the read against the truth's.  O(preimages x nodes)) */
static void read_conversion_preimages(const InvTree *truth, InvGenTree *g, int count)
{
  static InvTree kinds;
  static char want[128], got[128], text[512];
  int j, first = 0;
  if ( conversion_chain(truth, truth->root, want, sizeof(want)) < 0 )
    return;
  for ( j = 0; j < count && !first; ++j )
  {
    kinds.count = 0;
    inv_gen_homes = &temp_homes;
    kinds.root = inv_gen_to_tree(&g[j], g[j].root, &kinds);
    inv_gen_homes = 0;
    first = kinds.root >= 0 && array_sum_text(&kinds, &temp_homes, text, sizeof(text));
  }
  got[0] = 0;
  if ( first && conversion_chain(&kinds, kinds.root, got, sizeof(got)) < 0 )
    got[0] = 0;
  ++read_conversions;
  if ( first && expect_text("read_conversion") && expect_text("read_conversion")[0] && !expect_equals("read_conversion", text) )
    ++read_conversions_wrong, ++wrong, say("WRONG READ CONVERSION: the first printed preimage "), say(text), say(", not the expected text\n");
  if ( !first || strcmp(want, got) )
    ++read_conversions_wrong, ++wrong, say("WRONG READ CONVERSION: the first printed preimage "), say(first ? text : "none"), say(" converts "),
      say(got), say(", the truth "), say(want), say("\n");
}

/* an assignment operator over a register variable (`@expect register_store <variable> <texts>`): the truth's operator
   node at the statement's root, its left the variable's register (the home noted as the core's HOME rows give it);
   generated from the statement's lines (inst's register store: the left loaded, the template, the store back), the
   first preimage printed must hold one of the texts.  O(preimages x nodes) */
static int register_stores, register_stores_printed, register_store_statement;
/* (the truth an assignment operator of a register: 1.  O(1)) */
static int register_operator(const InvTree *t)
{
  const InvTreeNode *r = &t->node[t->root];
  return expect_name("register_store") && ((r->opcode >= OP_ADD_ASSIGN && r->opcode <= OP_MOD_ASSIGN) || (r->opcode >= OP_RSHIFT_ASSIGN && r->opcode <= OP_OR_ASSIGN))
         && r->left >= 0 && t->node[r->left].opcode == OP_REG && t->node[r->left].value >= 0 && t->node[r->left].value < 15;
}
/* (the first printed preimage against the texts.  O(preimages x nodes)) */
static void register_store_preimages(const InvTree *truth, InvGenTree *g, int count)
{
  static InvTree kinds;
  static InvHomes homes;
  static char got[512];
  int j, first = 0, entries[8];
  homes = temp_homes;
  if ( inv_ccm_symbol_text_entries(expect_name("register_store"), entries, 8) > 0 )
    inv_repl_auto_homes_note(&homes, 1, truth->node[truth->node[truth->root].left].value, entries[0]);
  for ( j = 0; j < count && !first; ++j )
  {
    kinds.count = 0;
    inv_gen_homes = &homes;
    kinds.root = inv_gen_to_tree(&g[j], g[j].root, &kinds);
    inv_gen_homes = 0;
    first = kinds.root >= 0 && array_sum_text(&kinds, &homes, got, sizeof(got));
  }
  ++register_stores;
  if ( first && expect_equals("register_store", got) )
    ++register_stores_printed;
  else
    ++wrong, say("WRONG REGISTER STORE: the first printed preimage "), say(first ? got : "none"), say("\n");
}
/* an integer operation's constant operand (`@expect constant_kind any`): make_binary_converted 0040c8a4 converts both
   operands to the operation's type (a shift's count ccm1q_construct_81_82 0040d1b4 to shift_count_type), so the truth's
   constants under integer operations have those kinds; the statement
   generated from its lines with the temporaries' notes, the first printed preimage must have the same constants' kinds
   (in preorder).  O(preimages x nodes) */
static int constant_kinds, constant_kinds_wrong, constant_kind_statement;
/* (the kinds of the constants directly under integer operations at and below node i, as "k,k,": their count.  O(nodes)) */
static int operation_constants(const InvTree *t, int i, char *out, int size)
{
  const InvTreeNode *n;
  int m = 0, q, ops[2];
  if ( i < 0 || size < 16 )
    return 0;
  n = &t->node[i];
  ops[0] = n->left, ops[1] = n->right;
  if ( ((n->opcode >= OP_ADD && n->opcode <= OP_DIV) || n->opcode == 80 || (n->opcode >= 83 && n->opcode <= 85)
        || n->opcode == OP_RSHIFT || n->opcode == OP_LSHIFT) && !(n->kind & ~0xff) && (n->kind & 0x0f) >= 2 && (n->kind & 0x0f) <= 5 )
    for ( q = n->opcode == OP_RSHIFT || n->opcode == OP_LSHIFT; q < 2; ++q )   /* (a shift: its count, construct_81_82's
                                                                              conversion to shift_count_type) */
      if ( ops[q] >= 0 && t->node[ops[q]].opcode == OP_CONST && !(t->node[ops[q]].flags & 8) )
      {
        int w = snprintf(out, (unsigned int)size, "%x,", (unsigned int)t->node[ops[q]].kind);
        out += w, size -= w, ++m;
      }
  for ( q = 0; q < 2; ++q )
  {
    int k = operation_constants(t, ops[q], out, size), w = (int)strlen(out);
    out += w, size -= w, m += k;
  }
  return m;
}
static int array_sum_text(const InvTree *t, const InvHomes *homes, char *c, int size);
/* (the first printed preimage's constants' kinds against the truth's.  O(preimages x nodes)) */
static void constant_kind_preimages(const InvTree *truth, InvGenTree *g, int count)
{
  static InvTree kinds;
  static char want[128], got[128], text[512];
  int j, first = 0;
  want[0] = got[0] = 0;
  operation_constants(truth, truth->root, want, sizeof(want));
  for ( j = 0; j < count && !first; ++j )
  {
    kinds.count = 0;
    inv_gen_homes = &temp_homes;
    kinds.root = inv_gen_to_tree(&g[j], g[j].root, &kinds);
    inv_gen_homes = 0;
    first = kinds.root >= 0 && array_sum_text(&kinds, &temp_homes, text, sizeof(text));
  }
  if ( first )
    operation_constants(&kinds, kinds.root, got, sizeof(got));
  ++constant_kinds;
  if ( !first || strcmp(want, got) )
    ++constant_kinds_wrong, ++wrong, say("WRONG CONSTANT KIND: the first printed preimage "), say(first ? text : "none"), say(" has "),
      say(got), say(", the truth "), say(want), say("\n");
}
/* conversions of conversions (`@expect conversion_chain any`): backend_convert_expression_type 00489c3c (case 0x19)
   never stacks an integer conversion not wider over another (it retypes the conversion or converts its operand), so a
   statement's preimages generated from its lines (the temporaries' notes as the core's) must have none, as the truth
   (a statement converting a value: one checked).  O(preimages x nodes) */
static int conversion_chains, conversion_chains_wrong, conversion_chain_statement;
/* (an integer basic kind's size, 0 another kind.  O(1)) */
static int integer_size_rk(int kind)
{
  static const int sizes[16] = {0, 0, 1, 2, 4, 4};
  return kind >= 0 && !(kind & ~0xff) && (kind & 0x0f) >= 2 && (kind & 0x0f) <= 5 ? sizes[kind & 0x0f] : 0;
}
/* (an integer conversion not wider than the integer conversion directly below it, at or below node i: 1.  O(nodes)) */
static int stacked_conversion(const InvTree *t, int i)
{
  const InvTreeNode *n;
  int own, below;
  if ( i < 0 )
    return 0;
  n = &t->node[i];
  if ( n->opcode == OP_CONVERT && n->left >= 0 && t->node[n->left].opcode == OP_CONVERT && (own = integer_size_rk(n->kind))
       && (below = integer_size_rk(t->node[n->left].kind)) && own <= below )
    return 1;
  return stacked_conversion(t, n->left) || stacked_conversion(t, n->right);
}
/* (a statement's preimages: none stacking conversions.  O(preimages x nodes)) */
static void conversion_chain_preimages(const InvTree *truth, InvGenTree *g, int count)
{
  static InvTree kinds;
  int j, stacked = 0;
  for ( j = 0; j < count; ++j )
  {
    kinds.count = 0;
    inv_gen_homes = &temp_homes;
    kinds.root = inv_gen_to_tree(&g[j], g[j].root, &kinds);
    inv_gen_homes = 0;
    stacked += kinds.root >= 0 && stacked_conversion(&kinds, kinds.root);
  }
  ++conversion_chains;
  if ( stacked || stacked_conversion(truth, truth->root) )
  {
    static char row[2000];
    inv_inst_tree_text(truth, truth->root, row, sizeof(row));
    ++conversion_chains_wrong, ++wrong, say("WRONG CONVERSION CHAIN: preimages stacking integer conversions of "), say(row), say("\n");
  }
}
/* a floating operation of two integers each converted (`@expect floating_quotient any`; the recorded example's
   `(double) percent / (double) (END_FLASH_BANK - 0x404000)`): the conversion's helper takes a long (__sltod), so no
   preimage narrows an integer under a floating conversion (a narrower value is extended first: gen_floating_operand_width),
   and make_binary_converted 0040c8a4 gives two integers an integer's common type, so the first preimage with a tree of
   kinds has the source's cast on its left operand (0x100, gen_floating_operation_cast).  O(preimages x nodes) */
/* a call through opt_freq's temporary holding a function's address (`@expect call_print <function> <texts>`;
   the recorded example's MOVE.L #_sprintf,A3 / JSR (A3)): the load generated from its code as the core's TEMP row has it, the
   first printed preimage of each call holds one of the texts, the plain call (the load the address's own type,
   gen_function_address_temporary; `(*((int (*)()) sprintf))(...)` a conversion's call).  O(nodes) */
static int call_prints, call_prints_matched, call_print_statement, call_load_register = -1;
/* (the temporary's load as the core's TEMP row has it: the first preimage of its code assigning the register, read back
   with the homes; its value the register's.  O(preimages x nodes)) */
static void call_load_preimages(InvGenTree *g, int count, int r)
{
  static InvTree kinds, value;
  int j;
  for ( j = 0; j < count; ++j )
  {
    kinds.count = 0;
    inv_gen_homes = &temp_homes;
    kinds.root = inv_gen_to_tree(&g[j], g[j].root, &kinds);
    inv_gen_homes = 0;
    if ( getenv("RK_FRONT") )
    {
      /* (diagnostics: each preimage of the load read back) */
      static char row[1200];
      if ( kinds.root >= 0 )
        inv_inst_tree_text(&kinds, kinds.root, row, sizeof(row) - 2);
      else
        snprintf(row, sizeof(row), "none");
      say("LOAD "), say(row), say(" <= ");
      inv_gen_tree_text(&g[j], g[j].root, row, sizeof(row) - 2), say(row), say("\n");
    }
    if ( kinds.root < 0 || kinds.node[kinds.root].opcode != OP_ASSIGN || kinds.node[kinds.root].left < 0
         || kinds.node[kinds.node[kinds.root].left].opcode != OP_REG || kinds.node[kinds.node[kinds.root].left].value != r )
      continue;
    value.count = 0;
    if ( (value.root = inv_inst_tree_graft(&value, &kinds, kinds.node[kinds.root].right)) >= 0 )
      inv_repl_auto_homes_temporary(&temp_homes, r, &value);
    return;
  }
}
/* (the statement's call, at the root or an assignment's value, through a register whose noted temporary load is the
   named function's address: 1.  O(1)) */
static int calls_temporary(const InvTree *t, int root, const char *name)
{
  const InvTreeNode *r = &t->node[root], *f, *v;
  if ( r->opcode == OP_ASSIGN && r->right >= 0 )
    r = &t->node[r->right];
  if ( r->opcode != OP_CALL || r->left < 0 )
    return 0;
  f = &t->node[r->left];
  if ( f->opcode == OP_INDIRECT && f->left >= 0 )
    f = &t->node[f->left];
  if ( f->opcode != OP_REG || f->value < 8 || f->value >= 15 || !temp_homes.temp[f->value] || temp_homes.temp_value[f->value].root < 0 )
    return 0;
  v = &temp_homes.temp_value[f->value].node[temp_homes.temp_value[f->value].root];
  return (v->opcode == OP_SYMBOL || v->opcode == OP_SYMBOL_PCREL) && !strcmp(inv_ccm_symbol_text_name(v->value), name);
}
static int floating_quotients, floating_quotients_wrong, floating_quotient_statement;
static int floating_rk(int kind)
{
  return kind >= 0 && !(kind & ~0xff) && ((kind & 0x0f) == 6 || (kind & 0x0f) == 7);
}
/* (a floating conversion of an integer conversion narrower than its own operand, at or below i: 1.  O(nodes)) */
static int narrowed_floating(const InvTree *t, int i)
{
  const InvTreeNode *n;
  int inner, below;
  if ( i < 0 )
    return 0;
  n = &t->node[i];
  if ( n->opcode == OP_CONVERT && floating_rk(n->kind) && n->left >= 0 && t->node[n->left].opcode == OP_CONVERT && t->node[n->left].left >= 0
       && (inner = integer_size_rk(t->node[n->left].kind)) && (below = inv_backend_type_size_bytes_quiet(inv_inst_kind_type(t->node[t->node[n->left].left].kind)))
       && !floating_rk(t->node[t->node[n->left].left].kind) && inner < below )
    return 1;
  return narrowed_floating(t, n->left) || narrowed_floating(t, n->right);
}
/* (a floating sum, difference, product or quotient of two converted integers at or below i: *seen set, 1 when each such
   has its left conversion cast (0x100).  O(nodes)) */
static int quotient_cast(const InvTree *t, int i, int *seen)
{
  const InvTreeNode *n, *a, *b;
  if ( i < 0 )
    return 1;
  n = &t->node[i];
  if ( n->opcode >= OP_ADD && n->opcode <= OP_DIV && floating_rk(n->kind) && n->left >= 0 && n->right >= 0
       && (a = &t->node[n->left])->opcode == OP_CONVERT && (b = &t->node[n->right])->opcode == OP_CONVERT && a->left >= 0 && b->left >= 0
       && !floating_rk(t->node[a->left].kind) && !floating_rk(t->node[b->left].kind) )
  {
    *seen = 1;
    if ( !(a->flags & 0x100) )
      return 0;
  }
  return quotient_cast(t, n->left, seen) && quotient_cast(t, n->right, seen);
}
/* (the preimages' check, above.  O(preimages x nodes)) */
static void floating_quotient_preimages(InvGenTree *g, int count)
{
  static InvTree kinds;
  int j, narrowed = 0, first = -1, seen = 0, cast = 0;
  for ( j = 0; j < count; ++j )
  {
    kinds.count = 0;
    inv_gen_homes = &temp_homes;
    kinds.root = inv_gen_to_tree(&g[j], g[j].root, &kinds);
    inv_gen_homes = 0;
    if ( kinds.root < 0 )
      continue;
    narrowed += narrowed_floating(&kinds, kinds.root);
    if ( first < 0 )
      first = j, cast = quotient_cast(&kinds, kinds.root, &seen);
  }
  ++floating_quotients;
  if ( narrowed || first < 0 || !seen || !cast )
  {
    static char row[160];
    snprintf(row, sizeof(row), "WRONG FLOATING QUOTIENT: %d preimages narrowing, the first %s\n", narrowed,
             first < 0 ? "none" : !seen ? "without the operation" : cast ? "cast" : "without the cast");
    ++floating_quotients_wrong, ++wrong, say(row);
  }
}
/* a symbol's address opt_freq cached in a data register (`@expect data_temp_address <symbol> <texts>`): the truth's
   store of such a register (its temporary load noted), generated from the statement's lines with the core's
   substitution of the temporaries' values (inv_repl_auto_temporaries: the register's file marked) and its homes: the
   first preimage printed must hold one of the texts (the source's integer cast, alloc_expression 00403754 giving the
   cached node a data register for an integer's class).  O(preimages x nodes) */
static int data_temps, data_temps_printed, data_temp_statement;
/* a pointer sum (`@expect pointer_sum any`): construct_72 0040d422 converts the pointer of `p + i` (not folded into a
   symbol's offset) for the address arithmetic, flag 4 and the pointer's class 0x0b at +0x2c, an int's kind; the truth's
   such sum's operands' kinds and marks, the first preimage's tree of kinds must have a sum with them (the code codexp
   gives follows the marks: the recorded example's `NC[23] << 3` into D7).  O(nodes) */
static int pointer_sums, pointer_sums_wrong, pointer_sum_statement;
/* (the first pointer sum below node i whose read operand is converted for the address (an integer's kind, the truth's
   tree of kinds keeps the kind, not flag 4): its index, -1 none.  O(nodes)) */
static int converted_pointer_sum(const InvTree *t, int i)
{
  const InvTreeNode *x;
  int k, q;
  if ( i < 0 )
    return -1;
  x = &t->node[i];
  for ( q = 0; x->opcode == OP_ADD && inv_inst_kind_type(x->kind) && inv_inst_kind_type(x->kind)->derivation_count && q < 2; ++q )
    if ( (k = q ? x->right : x->left) >= 0 && t->node[k].opcode == OP_INDIRECT && inv_inst_kind_type(t->node[k].kind)
         && !inv_inst_kind_type(t->node[k].kind)->derivation_count )
      return i;   /* (the pointer read converted for the address: an integer's kind under the pointer's sum) */
  return (k = converted_pointer_sum(t, x->left)) >= 0 ? k : converted_pointer_sum(t, x->right);
}
/* (the first preimage with a tree of kinds checked for the converted pointer's sum.  O(preimages x nodes)) */
static void pointer_sum_preimages(InvGenTree *g, int count)
{
  static InvTree kinds;
  int j;
  for ( j = 0; j < count; ++j )
  {
    kinds.count = 0;
    inv_gen_homes = &temp_homes;
    kinds.root = inv_gen_to_tree(&g[j], g[j].root, &kinds);
    inv_gen_homes = 0;
    if ( kinds.root >= 0 )
      break;
  }
  ++pointer_sums;
  if ( j == count || converted_pointer_sum(&kinds, kinds.root) < 0 )
  {
    static char row[2000];
    if ( j < count )
      inv_inst_tree_text(&kinds, kinds.root, row, sizeof(row));
    ++pointer_sums_wrong, ++wrong, say("WRONG POINTER SUM: the first preimage "), say(j < count ? row : "none"), say("\n");
  }
}
/* a pointer element read as an integer (`@expect cast_pointer_read any`): the source's cast `(long) IC[i]` in an integer
   sum or a signed comparison (construct_72 0040d422 would type the sum of a pointer the pointer and scale the integer;
   construct_86_91 compares pointers unsigned), backend_convert_expression_type 00489c3c retyping the read in place:
   the truth's read an integer's kind at an address of a pointer element; the first preimage's tree of kinds must have
   such a read marked converted (flag 4, the pointer's class 0x0b), the recorded example.  O(nodes) */
static int cast_pointer_reads, cast_pointer_reads_wrong, cast_pointer_statement;
/* (the first read below node i of an integer's kind whose address points to a pointer, under an integer sum or a
   relational comparison; `marked` 1: flag 4 and class 0x0b too.  Its index, -1 none.  O(nodes)) */
static int cast_pointer_read(const InvTree *t, int i, int parent, int marked)
{
  const InvTreeNode *x;
  int k, pk;
  if ( i < 0 )
    return -1;
  x = &t->node[i];
  if ( x->opcode == OP_INDIRECT && x->left >= 0 && parent >= 0 && inv_inst_kind_type(x->kind) && !inv_inst_kind_type(x->kind)->derivation_count
       && (pk = inv_inst_pointee_kind(t->node[x->left].kind)) >= 0 && inv_inst_kind_type(pk) && inv_inst_kind_type(pk)->derivation_count
       && ((t->node[parent].opcode == OP_ADD && !inv_inst_kind_type(t->node[parent].kind)->derivation_count)
           || (t->node[parent].opcode >= 86 && t->node[parent].opcode <= 91))
       && (!marked || ((x->flags & 4) && x->converted == 0x0b)) )
    return i;
  return (k = cast_pointer_read(t, x->left, i, marked)) >= 0 ? k : cast_pointer_read(t, x->right, i, marked);
}
/* (the first preimage with a tree of kinds checked for the marked read.  O(preimages x nodes)) */
static void cast_pointer_preimages(InvGenTree *g, int count)
{
  static InvTree kinds;
  int j;
  for ( j = 0; j < count; ++j )
  {
    kinds.count = 0;
    inv_gen_homes = &temp_homes;
    kinds.root = inv_gen_to_tree(&g[j], g[j].root, &kinds);
    inv_gen_homes = 0;
    if ( kinds.root >= 0 )
      break;
  }
  ++cast_pointer_reads;
  if ( j == count || cast_pointer_read(&kinds, kinds.root, -1, 1) < 0 )
  {
    static char row[2000];
    if ( j < count )
      inv_inst_tree_text(&kinds, kinds.root, row, sizeof(row));
    ++cast_pointer_reads_wrong, ++wrong, say("WRONG CAST POINTER READ: the first preimage "), say(j < count ? row : "none"), say("\n");
  }
}
/* an operand spilled across a call (`@expect spilled_operand any`): crunch's ccm_spill_all_temporaries 004211db before
   the call's code stores the busy register holding the operand crunched first in a frame slot, the operation reading
   the slot (`MOVE.L (A3),D0 / MOVE.L D0,%-_998-4(A7) / JSR (A5) / ADD.L %-_998-4(A7),D0`): the truth's commutative
   operation of a call and another operand; the first preimage's tree of kinds must have such an operation with no frame
   slot's read (crunch_call_spill, the recorded example).  O(nodes) */
static int spilled_operands_seen, spilled_operands_wrong, spill_statement;
/* (`@expect preimage_print <destination> <text>`, or `first_preimage` for the first preimage printed or not, the core's T0:
   a store to the destination, its first printed preimage (data_temp_preimages,
   the core's choice) holding the text, e.g. a structure pointer read through as another type, print_struct_pointer_cast_read) */
static int preimage_prints, preimage_prints_matched, preimage_print_statement;
extern int rule_mode_rk __asm__("DAT_004b81c4");
extern int __cdecl set_rule_mode_rk(int mode) __asm__("FUN_004398e0");
/* (a node below i that reads a frame slot: 19 of A7 plus a frame offset (the constant's flag 8).  O(nodes)) */
static int reads_frame_slot(const InvTree *t, int i)
{
  const InvTreeNode *x;
  if ( i < 0 )
    return 0;
  x = &t->node[i];
  if ( x->opcode == OP_INDIRECT && x->left >= 0 && t->node[x->left].opcode == OP_ADD )
  {
    const InvTreeNode *a = &t->node[x->left];
    int q;
    for ( q = 0; q < 2; ++q )
    {
      int b = q ? a->right : a->left, c = q ? a->left : a->right;
      if ( b >= 0 && c >= 0 && t->node[b].opcode == OP_REG && t->node[b].value == 15 && t->node[c].opcode == OP_CONST && (t->node[c].flags & 8) )
        return 1;
    }
  }
  return reads_frame_slot(t, x->left) || reads_frame_slot(t, x->right);
}
/* (a call below i.  O(nodes)) */
static int has_call_rk(const InvTree *t, int i)
{
  return i >= 0 && (t->node[i].opcode == OP_CALL || has_call_rk(t, t->node[i].left) || has_call_rk(t, t->node[i].right));
}
/* (the first commutative operation below i with a call on one side and none on the other: its index, -1 none.  O(nodes)) */
static int call_operation(const InvTree *t, int i)
{
  const InvTreeNode *x;
  int k;
  if ( i < 0 )
    return -1;
  x = &t->node[i];
  if ( (x->opcode == OP_ADD || x->opcode == OP_MUL || x->opcode == OP_AND || x->opcode == OP_OR || x->opcode == OP_XOR) && x->left >= 0 && x->right >= 0
       && has_call_rk(t, x->left) != has_call_rk(t, x->right) )
    return i;
  return (k = call_operation(t, x->left)) >= 0 ? k : call_operation(t, x->right);
}
/* (the first preimage with a tree of kinds checked for the operation and no slot read.  O(preimages x nodes)) */
static void spill_preimages(InvGenTree *g, int count)
{
  static InvTree kinds;
  int j;
  for ( j = 0; j < count; ++j )
  {
    kinds.count = 0;
    inv_gen_homes = &temp_homes;
    kinds.root = inv_gen_to_tree(&g[j], g[j].root, &kinds);
    inv_gen_homes = 0;
    if ( kinds.root >= 0 )
      break;
  }
  ++spilled_operands_seen;
  if ( j == count || call_operation(&kinds, kinds.root) < 0 || reads_frame_slot(&kinds, kinds.root) )
  {
    static char row[2000];
    if ( j < count )
      inv_inst_tree_text(&kinds, kinds.root, row, sizeof(row));
    ++spilled_operands_wrong, ++wrong, say("WRONG SPILLED OPERAND: the first preimage "), say(j < count ? row : "none"), say("\n");
  }
}
/* a condition reading through an opt_freq temporary's register converted narrower (`@expect temporary_narrow <name>
   <texts>`; condition_code's lines generated, the first printed preimage as data_temp_address's): crunch narrows the
   tested AND to the low part (00421eaf at 284-320), a cast of the read (or an assignment's conversion) folds to the low
   part's own address at the parse instead, so the conversion through the temporary is the front end's (`PWR & 15`,
   AND.B 1(A5),D0), printed without a cast */
static int temporary_narrows, temporary_narrows_printed;
/* (`@expect temporary_compare <texts>`: a condition comparing an opt_freq temporary's address register with another
   operand, the first printed preimage holding one of the texts: a pointer constant compared with an integer, the integer
   converted, gen_temporary_pointer_integer) */
static int temporary_compares, temporary_compares_printed;
/* (`@expect integer_reading <texts>`: a condition comparing a read with a constant's immediate, `CMP.L #c,d(An)`, under the
   core's P12_INT_CONSTANTS choice (inv_gen_integer_constants): the first printed preimage holding one of the texts, a
   pointer read retyped as the integer's (backend_convert_expression_type 00489c3c at 189-193), gen_pointer_operand_integer_reading) */
static int integer_readings, integer_readings_printed, bit_tests, bit_tests_printed;
/* (`@expect symbol_compare <texts>`: a condition comparing an integer with a symbol's address cast to it (CMP.L #_f,Dn
   under a signed branch), under the core's state: the first printed preimage holding one of the texts,
   gen_symbol_integer_compare) */
static int symbol_compares, symbol_compares_printed;
/* (`@expect compare_read <texts>`: a condition comparing a register with a read through a constant address (a cast's),
   the register the input's `register_home` variable's: the first printed preimage holding one of the texts, the read in
   the register's class, gen_compare_read_class) */
static int compare_reads, compare_reads_printed;
/* (such a comparison, under the condition's test node or not: the register, -1 none.  O(1)) */
static int compares_read(const InvTree *t, int i)
{
  const InvTreeNode *x = &t->node[i];
  int k, o, r;
  if ( x->opcode == 18 && x->left >= 0 )
    x = &t->node[x->left];
  if ( x->opcode < OP_EQ || x->opcode > OP_GE || x->left < 0 || x->right < 0 )
    return -1;
  for ( k = 0; k < 2; ++k )
    if ( (o = k ? x->right : x->left, r = k ? x->left : x->right, t->node[o].opcode == OP_INDIRECT) && t->node[o].left >= 0
         && t->node[t->node[o].left].opcode == OP_CONST && t->node[r].opcode == OP_REG && t->node[r].value >= 0 && t->node[r].value < 8 )
      return t->node[r].value;
  return -1;
}
/* (a comparison with a symbol's address operand, under the condition's test node or not: 1.  O(1)) */
static int compares_symbol(const InvTree *t, int i)
{
  const InvTreeNode *x = &t->node[i];
  int k, o;
  if ( x->opcode == 18 && x->left >= 0 )
    x = &t->node[x->left];
  if ( x->opcode < OP_EQ || x->opcode > OP_GE )
    return 0;
  for ( k = 0; k < 2; ++k )
    if ( (o = k ? x->right : x->left) >= 0 && (t->node[o].opcode == OP_SYMBOL || t->node[o].opcode == OP_SYMBOL_PCREL) )
      return 1;
  return 0;
}
/* (a comparison with a nonzero constant operand, under the condition's test node or not: 1.  O(1)) */
static int compares_constant(const InvTree *t, int i)
{
  const InvTreeNode *x = &t->node[i];
  if ( x->opcode == 18 && x->left >= 0 )
    x = &t->node[x->left];
  return x->opcode >= OP_EQ && x->opcode <= OP_GE && x->left >= 0 && x->right >= 0
         && ((t->node[x->left].opcode == OP_CONST && t->node[x->left].value) || (t->node[x->right].opcode == OP_CONST && t->node[x->right].value));
}
/* (a comparison with an operand a temporary's address register, under the condition's test node or not: 1.  O(1)) */
static int compares_temporary(const InvTree *t, int i)
{
  const InvTreeNode *x = &t->node[i];
  int k, o;
  if ( x->opcode == 18 && x->left >= 0 )
    x = &t->node[x->left];   /* (the condition's test node over the comparison) */
  if ( x->opcode < OP_EQ || x->opcode > OP_GE )
    return 0;
  for ( k = 0; k < 2; ++k )
    if ( (o = k ? x->right : x->left) >= 0 && t->node[o].opcode == OP_REG && t->node[o].value >= 8 && t->node[o].value < 15
         && temp_homes.temp[t->node[o].value] )
      return 1;
  return 0;
}
/* (the address register of a temporary the truth reads through, -1 none.  O(nodes)) */
static int temporary_read_register(const InvTree *t, int i)
{
  const InvTreeNode *x;
  int r;
  if ( i < 0 )
    return -1;
  x = &t->node[i];
  if ( x->opcode == OP_INDIRECT && x->left >= 0 && t->node[x->left].opcode == OP_REG && t->node[x->left].value >= 8
       && t->node[x->left].value < 15 && temp_homes.temp[t->node[x->left].value] )
    return t->node[x->left].value;
  return (r = temporary_read_register(t, x->left)) >= 0 ? r : temporary_read_register(t, x->right);
}
/* (the truth stores a data register holding the expected symbol's address: 1.  O(1)) */
static int stores_data_temp(const InvTree *t)
{
  const InvTreeNode *r = &t->node[t->root], *v;
  const InvTree *value;
  if ( !expect_name("data_temp_address") || r->opcode != OP_ASSIGN || r->right < 0 || t->node[r->right].opcode != OP_REG
       || t->node[r->right].value < 0 || t->node[r->right].value >= 8 || !temp_homes.temp[t->node[r->right].value] )
    return 0;
  value = &temp_homes.temp_value[t->node[r->right].value];
  v = value->root >= 0 ? &value->node[value->root] : 0;
  return v && (v->opcode == 12 || v->opcode == 13) && inv_ccm_symbol_text_known(v->value)
         && !strcmp(inv_ccm_symbol_text_name(v->value), expect_name("data_temp_address"));
}
/* (the check over a statement's preimages in order, `check` the expectation, the counters its.  O(preimages x nodes)) */
static void data_temp_preimages(InvGenTree *g, int count, const char *check, int *checked, int *matched)
{
  static InvTree kinds, frames[16], front;
  static InvGenTree copy;
  static char c[512];
  InvHomes *h = malloc(sizeof(InvHomes));
  InvNode *nodes;
  int j, printed = 0, tried = 0, first = !strcmp(check, "first_preimage");   /* (the first preimage with a front tree alone: the
                                                                                 core's first candidate, printed or not) */
  for ( j = 0; h && j < count && !printed && !(first && tried); ++j )
  {
    InvAbsorbedIncrement effects[2];
    inv_gen_copy(&copy, &g[j]);
    inv_absorb_increment_generate(&copy, effects, 2);   /* (the core's: scrub_expressions' absorbed increment out, the front form) */
    inv_repl_auto_temporaries(&copy, copy.root, 0, &temp_homes, frames);
    kinds.count = 0;
    inv_gen_homes = &temp_homes;
    kinds.root = inv_gen_to_tree(&copy, copy.root, &kinds);
    inv_gen_homes = 0;
    *h = temp_homes;
    if ( kinds.root >= 0 )
      inv_convert_for_assignment_temporary_class(&kinds);   /* (the core's: a data temporary's integer constant stored to a pointer, cast) */
    inv_backend_convert_expression_type_cast_reading = expect_name("address_cast_reading") != 0;   /* (the input asks the lossy reading) */
    inv_backend_convert_expression_type_device_index_reading = expect_name("device_index_reading") != 0;   /* (a device register's) */
    if ( kinds.root >= 0 )
      inv_backend_convert_expression_type_address_casts(&kinds);   /* (the core's: uncached constant addresses cast under it) */
    if ( kinds.root < 0 || !inv_repl_auto(&kinds, h, &front) )
      continue;
    inv_make_assignment_declared_representatives(&front), inv_chain_choose(&front);   /* (the core's front_c: the declared
                                                                                      types' kinds, choose's resolution) */
    if ( !(nodes = inv_inst_tree_nodes(&front)) )
      continue;
    c[0] = 0;
    tried = 1;
    printed = (strcmp(check, "push_print") ? inv_parse_operator_c_expression : inv_parse_operator_c_argument)(
                nodes->opcode_0a == OP_PUSH && nodes->left_1c ? (InvNode *)nodes->left_1c : nodes, c, sizeof(c))
              && !strstr(c, "?op");   /* (a push: its argument's value; push_print's as its call prints it) */
    if ( getenv("RK_FRONT") )
    {
      /* (diagnostics: each preimage's resolved front tree and its C) */
      static char row[1200];
      inv_inst_tree_text(&front, front.root, row, sizeof(row) - 2), say("FRONT "), say(row), say(" => "), say(c), say("\n");
    }
  }
  free(h);
  ++*checked;
  if ( printed && (strcmp(check, "argument_print") ? expect_holds(check, c) : expect_equals(check, c)) )
    ++*matched;   /* (argument_print: the argument's whole text) */
  else
    ++wrong, say("WRONG "), say(check), say(": the first printed preimage "), say(printed ? c : "none"), say("\n");
}
/* (the preimages of an array sum's statement: one whose sums all have the truth's type; the first one that prints (the
   core's choice, candidates_c) printed as the truth.  O(preimages x nodes)) */
static void array_sum_preimages(const InvTree *truth, InvGenTree *g, int count)
{
  static InvTree kinds;
  static InvHomes homes;
  static char want[512], got[512];
  int j, right = 0, first = 0, entries[8], constants = 0;
  homes = temp_homes;
  if ( inv_ccm_symbol_text_entries(expect_name("array_sum"), entries, 8) > 0 )
    index_homes(truth, truth->root, &homes, entries[0]);
  if ( !array_sum_text(truth, &homes, want, sizeof(want)) )
    want[0] = 0;
  for ( j = 0; j < count; ++j )
  {
    kinds.count = 0;
    inv_gen_homes = &temp_homes;
    kinds.root = inv_gen_to_tree(&g[j], g[j].root, &kinds);
    inv_gen_homes = 0;
    if ( kinds.root < 0 )
      continue;
    right |= array_sum_types(&kinds, kinds.root, array_sum_want) > 0;
    constants += array_constant_sums(&kinds, kinds.root) > 0;
    if ( !first && array_sum_text(&kinds, &homes, got, sizeof(got)) )
    {
      first = 1, ++array_sums_printed;
      if ( strcmp(want, got) )
        ++array_sums_wrong, ++wrong, say("WRONG ARRAY SUM: the first printed preimage "), say(got), say(", the truth "), say(want), say("\n");
    }
  }
  ++array_sums;
  if ( constants || array_constant_sums(truth, truth->root) )
    ++array_sums_wrong, ++wrong, say("WRONG ARRAY SUM: preimages adding a constant to the array's address (no front tree has the sum)\n");
  if ( !right )
    ++array_sums_wrong, ++wrong, say("WRONG ARRAY SUM: no preimage with the sums typed "), say(array_sum_want), say("\n");
}
/* genblk: the function's notes cleared, its postfix arguments checked after.  O(the function) */
int __cdecl genblk_wrapper(void *first_block) __asm__("FUN_004479d4");
int __cdecl genblk_wrapper(void *first_block)
{
  int r;
  inv_repl_auto_homes_clear(&temp_homes);
  temp_constant_set = 0;
  postfix_count = 0, postfix_register = -1, postfix_entry = 0;
  r = genblk_real(first_block);
  postfix_check();
  return r;
}

/* inv_lines_same_code on a statement's lines and their adapter's form (a const section's literal label the image's
   address, adapted): each pair the same code (the literal's label against its address), not with no literal at that
   address in the image's table, and a line against itself with another register not.  O(lines x log literals) */
static int literal_pairs, literal_wrong, term_pairs;   /* (term_pairs: a line without a literal's label the
                                                                         adapter prints otherwise, an index's product term
                                                                         `4*1`: `@expect scaled_term any`) */
static const InvGenLiteral *literal_table;
static int literal_table_count;
static void literal_lines(char (*lines)[INV_LINE], int n, char (*code)[INV_LINE], int m)
{
  int k, j = 0, section = 0;
  for ( k = 0; k < n && j < m; ++k )
  {
    char line[INV_LINE], other[INV_LINE], *d;
    if ( strstr(lines[k], "\tSECTION\t") )
    {
      section = strstr(lines[k], "\tSECTION\tconst") != 0;
      continue;
    }
    if ( section || lines[k][0] != '\t' || lines[k][strspn(lines[k], "\t")] == '.' )
      continue;
    snprintf(line, sizeof(line), "%.*s", (int)strcspn(lines[k], "\n"), lines[k]);
    if ( strcmp(line, code[j]) )
    {
      int labelled = 0, q;
      for ( q = 0; line[q] && !labelled; ++q )
        labelled = line[q] == '_' && line[q + 1] >= '0' && line[q + 1] <= '9' && (!q || !(isalnum((unsigned char)line[q - 1]) || line[q - 1] == '_'));
      snprintf(other, sizeof(other), "%s", line);
      if ( (d = strstr(other, "D0")) )
        d[1] = '1';
      if ( !labelled )
      {
        /* (no literal's label: the adapter's other spelling of the same code, a product term as68000 evaluates) */
        ++term_pairs;
        if ( !inv_lines_same_code(line, code[j]) || (d && inv_lines_same_code(other, code[j])) )
          ++wrong, say("WRONG TERM LINE: "), say(line), say(" | "), say(code[j]), say("\n");
        ++j;
        continue;
      }
      ++literal_pairs;
      if ( !inv_lines_same_code(line, code[j]) || (d && inv_lines_same_code(other, code[j])) )
        ++literal_wrong, ++wrong, say("WRONG LITERAL LINE: "), say(line), say(" | "), say(code[j]), say("\n");
      else
      {
        /* (the same pair with no literal at that address in the image's table: not the same code) */
        inv_gen_literals_set(0, 0), inv_gen_strings_set(0, 0);
        if ( inv_lines_same_code(line, code[j]) )
          ++literal_wrong, ++wrong, say("WRONG LITERAL LINE (no literal there): "), say(line), say(" | "), say(code[j]), say("\n");
        inv_gen_literals_set(literal_table, literal_table_count);
      }
    }
    ++j;
  }
}

/* a constant opt_freq cached in an address register (`@expect temp_pointer_constant any`): the truth's temporary load
   ASSIGN(REG An, CONST c) noted; each later push of that register or sum of it with a non-constant index, as the
   generation has it with the core's substitution of the temporary's value (gen_temporaries: the constant in the
   register's place, its classes an int's and a pointer's, INV_FLAG_TEMP_ADDRESS), read back as kinds
   (inv_gen_to_tree) must give the constant the class of the truth's register node (repl_actions 00404ae0 left it the
   cached expression's type).  O(nodes) */
static void temp_constant_place(const InvTree *t, int i, int r)
{
  static InvGenTree g;
  static InvTree back;
  int k, at = -1, pc = inv_inst_kind_class(INV_POINTER | 2), ic = inv_inst_kind_class(4), want, got;
  g.count = 0, g.after = -1, back.count = 0;
  if ( (g.root = inv_gen_from_tree(t, i, &g)) < 0 )
    return;
  for ( k = 0; k < g.count && at < 0; ++k )
    if ( g.node[k].opcode == 10 && g.node[k].value == r )
      at = k;
  if ( at < 0 || pc < 0 || ic < 0 )
    return;
  g.node[at].opcode = 8, g.node[at].form = '0', g.node[at].value = temp_constant_value[r], g.node[at].value2 = 0;
  g.node[at].classes = 1u << pc | 1u << ic, g.node[at].flags |= INV_FLAG_TEMP_ADDRESS, g.node[at].sign = -1;
  inv_gen_homes = &temp_homes;
  back.root = inv_gen_to_tree(&g, g.root, &back);
  inv_gen_homes = 0;
  want = -1, got = -1;
  for ( k = 0; k < t->count && want < 0; ++k )
    if ( t->node[k].opcode == OP_REG && t->node[k].value == r )
      want = inv_inst_kind_class(t->node[k].kind);
  for ( k = 0; back.root >= 0 && k < back.count && got < 0; ++k )
    if ( back.node[k].opcode == OP_CONST && back.node[k].value == temp_constant_value[r] )
      got = inv_inst_kind_class(back.node[k].kind);
  ++temp_constants;
  if ( want != got )
  {
    char row[120];
    static char tree[1200];
    snprintf(row, sizeof(row), "WRONG TEMPORARY CONSTANT: A%d's 0x%x of class %d, generated %d\n", r - 8, (unsigned int)temp_constant_value[r], want, got);
    ++temp_constants_wrong, ++wrong, say(row);
    inv_inst_tree_text(t, i, tree, sizeof(tree)), say("  truth "), say(tree), say("\n");
    if ( back.root >= 0 )
      inv_inst_tree_text(&back, back.root, tree, sizeof(tree)), say("  generated "), say(tree), say("\n");
  }
}
/* (the truth's pushes and indexed sums of a noted register, each checked.  O(nodes)) */
static void temp_constant_check(const InvTree *t, int i)
{
  const InvTreeNode *x;
  int q;
  if ( i < 0 )
    return;
  x = &t->node[i];
  for ( q = 0; q < 2 && (x->opcode == OP_PUSH || x->opcode == OP_ADD); ++q )
  {
    int a = q ? x->right : x->left, b = q ? x->left : x->right;
    if ( a >= 0 && t->node[a].opcode == OP_REG && t->node[a].value >= 8 && t->node[a].value < 15 && (temp_constant_set >> t->node[a].value & 1)
         && (x->opcode == OP_PUSH || (b >= 0 && t->node[b].opcode != OP_CONST)) )
    {
      temp_constant_place(t, i, t->node[a].value);
      return;
    }
  }
  temp_constant_check(t, x->left);
  temp_constant_check(t, x->right);
}

/* a pointer advanced by an integer (`@expect pointer_assign any <texts>`): the forward's own tree of `p += n` / `p -= n`
   (make_assignment 0040f033 scaled n by the target's size) printed must be one of the texts exactly, n unscaled.
   O(nodes + the text) */
static int pointer_assigns, pointer_assigns_wrong;
static void pointer_assign_check(const InvTree *truth, int root)
{
  static char c[512], alternatives[160];
  const InvTreeNode *r = &truth->node[root];
  const InvType *type;
  char *alternative, *rest;
  InvNode *nodes;
  int same = 0;
  if ( !expect_text("pointer_assign") || (r->opcode != OP_ADD_ASSIGN && r->opcode != OP_SUB_ASSIGN) || !(type = inv_inst_kind_type(r->kind))
       || !type->derivation_count || !(nodes = inv_inst_tree_nodes(truth)) )
    return;
  c[0] = 0;
  inv_parse_operator_c_expression(nodes, c, sizeof(c));
  snprintf(alternatives, sizeof(alternatives), "%s", expect_text("pointer_assign"));
  for ( alternative = strtok_r(alternatives, "|", &rest); alternative && !same; alternative = strtok_r(0, "|", &rest) )
    same = !strcmp(alternative, c);
  ++pointer_assigns;
  if ( !same )
    ++pointer_assigns_wrong, ++wrong, say("WRONG POINTER ASSIGNMENT: "), say(c), say("\n");
}

/* codexp: the truth before the call (its temporary loads noted, its reads through them checked: temp_reads), the lines
   from a child's call, the preimages' kinds.  O(the statement's generation) */
/* the input's string literals as an image has them (the core's STRING rows): a child compiles the input once more
   into a scratch file (the options' output path replaced, as fuzz.py's stage does), its string sections' labels and
   DC.B characters read; the statements' labels of them are then the adapter's addresses (adapted).  O(the output) */
static void string_prepass(const char *options, const char *input, const char **envp)
{
  static char raw[4096], path[512], windows[600], line[INV_LINE];
  const char *compile[3];
  FILE *f;
  int n, k, pid, status = -1, in_string = 0;
  if ( !(f = lib_fopen(options, "rb")) )
    return;
  n = (int)lib_fread(raw, 1, sizeof(raw), f), lib_fclose(f);
  snprintf(path, sizeof(path), "%s", inv_inst_scratch_path("string-prepass.s"));
  snprintf(windows, sizeof(windows), "Z:%s", path);
  for ( k = 0; windows[k]; ++k )
    windows[k] = windows[k] == '/' ? '\\' : windows[k];
  {
    int at = 128 + (int)strlen(raw + 128) + 1;   /* (the bytes after the output path) */
    static char copy[4096];
    int len = (int)strlen(windows);
    memcpy(copy, raw, 128), memcpy(copy + 128, windows, (unsigned int)len + 1), memcpy(copy + 128 + len + 1, raw + at, (unsigned int)(n - at));
    int fd = open(inv_inst_scratch_path("string-prepass.bin"), 01 | 0100 | 01000, 0644);   /* (O_WRONLY | O_CREAT | O_TRUNC) */
    if ( fd < 0 )
      return;
    write(fd, copy, (unsigned int)(128 + len + 1 + n - at)), close(fd);
  }
  if ( (pid = fork()) == 0 )
  {
    prepass_running = 1;
    compile[0] = "cc68000", compile[1] = inv_inst_scratch_path("string-prepass.bin"), compile[2] = input;
    _exit(named_sds_main(3, compile, envp) ? 1 : 0);
  }
  waitpid(pid, &status, 0);
  if ( !(f = lib_fopen(path, "r")) )
    return;
  while ( lib_fgets(line, sizeof(line), f) && prepass_count < FK_LITERALS )
  {
    if ( strstr(line, "\tSECTION\t") )
      in_string = strstr(line, "\tSECTION\tstring") != 0;
    else if ( in_string && line[0] == '_' )
      snprintf(prepass_label[prepass_count], 16, "%.*s", (int)strcspn(line, "\t\n"), line), prepass_length[prepass_count++] = 0;
    else if ( in_string && prepass_count && strstr(line, "\tDC.B\t") )
    {
      /* (emit_string_data 00409c39's line: quoted runs and numbers, the terminating 0) */
      const char *q = strstr(line, "DC.B\t") + 5;
      int *len = &prepass_length[prepass_count - 1];
      unsigned char *b = prepass_bytes[prepass_count - 1];
      while ( *q && *q != '\n' && *len < 255 )
      {
        if ( *q == '"' )
        {
          int run = (int)strcspn(q + 1, "\"");
          memcpy(b + *len, q + 1, (unsigned int)(*len + run < 255 ? run : 255 - *len)), *len += *len + run < 255 ? run : 255 - *len, q += run + 2;
        }
        else
        {
          char *end;
          long v = strtol(q, &end, 0);
          if ( end == q )
            break;
          if ( v )
            b[(*len)++] = (unsigned char)v;
          q = end;
        }
        q += *q == ',';
      }
    }
  }
  lib_fclose(f);
}

int __cdecl codexp_wrapper(void *rule, InvNode *node) __asm__("FUN_00421c63");
/* (the statement's checks, the prepass's compile passed through. A front_only
   fixture checks the typed front-end printer in tree_probe_action, without the
   unrelated machine-preimage checks. O(the statement's lines x the generation)) */
int __cdecl codexp_wrapper(void *rule, InvNode *node)
{
  static char line[INV_LINE + 8], lines[FK_LINES][INV_LINE], code[FK_LINES][INV_LINE], row[2 * INV_LINE];
  static InvTree truth, kinds;
  static InvGenLiteral literal[FK_LITERALS];
  int root = -1, reason = 0, n = 0, m, literals, g, j, total, want[FK_SIGNATURE], shape_of[FK_SIGNATURE], wn, ws, got[FK_SIGNATURE], gn, shape = 0, same = 0;
  FILE *capture;
  InvGenState state;
  if ( prepass_running || expect_name("front_only") )
    return codexp_real(rule, node);
  ++statements;
  truth.count = 0;
  inv_inst_tree_of_node_exact_types = 1;
  if ( rule || !node || !inv_inst_tree_of_node(node, &truth, &root, &reason) )
    return codexp_real(rule, node);
  truth.root = root;
  if ( expect_name("member_address") )
  {
    static char c[512];
    InvNode *nodes = inv_inst_tree_nodes(&truth);
    c[0] = 0;
    if ( nodes )
      inv_parse_operator_c_expression(nodes, c, sizeof(c));
    if ( strstr(c, expect_name("member_address")) )
    {
      ++member_addresses;
      if ( !expect_holds("member_address", c) )
        ++member_addresses_wrong, ++wrong, say("WRONG MEMBER ADDRESS: "), say(c), say("\n");
    }
  }
  if ( expect_name("statement_increment") )
  {
    static char c[512];
    InvNode *nodes = inv_inst_tree_nodes(&truth);
    c[0] = 0;
    if ( nodes )
      inv_parse_operator_c_statement(nodes, c, sizeof(c));
    if ( strstr(c, expect_name("statement_increment")) )
    {
      ++statement_increments;
      if ( !expect_holds("statement_increment", c) )
        ++statement_increments_wrong, ++wrong, say("WRONG STATEMENT INCREMENT: "), say(c), say("\n");
    }
  }
  if ( expect_name("statement_mask") )
  {
    static char c[512];
    InvNode *nodes = inv_inst_tree_nodes(&truth);
    c[0] = 0;
    if ( nodes )
      inv_parse_operator_c_statement(nodes, c, sizeof(c));
    if ( strstr(c, expect_name("statement_mask")) )
    {
      ++statement_masks;
      if ( !expect_holds("statement_mask", c) )
        ++statement_masks_wrong, ++wrong, say("WRONG STATEMENT MASK: "), say(c), say("\n");
    }
  }
  if ( expect_name("statement_char") )
  {
    static char c[512];
    InvNode *nodes = inv_inst_tree_nodes(&truth);
    c[0] = 0;
    if ( nodes )
      inv_parse_operator_c_statement(nodes, c, sizeof(c));
    if ( strstr(c, expect_name("statement_char")) )
    {
      ++statement_chars;
      if ( !expect_holds("statement_char", c) )
        ++statement_chars_wrong, ++wrong, say("WRONG STATEMENT CHAR: "), say(c), say("\n");
    }
  }
  if ( truth.node[root].opcode == OP_ASSIGN && truth.node[root].left >= 0 && truth.node[root].right >= 0
       && truth.node[truth.node[root].left].opcode == OP_REG && (truth.node[truth.node[root].right].opcode == 12 || truth.node[truth.node[root].right].opcode == 13
                                                                 || (truth.node[truth.node[root].right].opcode == OP_CONST
                                                                     && (truth.node[truth.node[root].left].value >= 8 || data_temporary_named(truth.node[truth.node[root].left].value))))
       && truth.node[truth.node[root].left].value >= 0 && truth.node[truth.node[root].left].value < 16 )
  {
    /* (a temporary load: the register's value noted as the core's TEMP row has it, the load's value as generated (its
       classes) read back as kinds: the symbol's address, its offset the constant's; a constant an address register's
       (the recorded example's MOVE.W #-1,A6, synthetic-temp-pointer-operand.i)) */
    static InvTree loaded;
    static InvGenTree generated;
    generated.count = 0, generated.after = -1, loaded.count = 0;
    if ( expect_name("call_print") && truth.node[truth.node[root].right].opcode != OP_CONST
         && !strcmp(inv_ccm_symbol_text_name(truth.node[truth.node[root].right].value), expect_name("call_print")) )
    {
      /* (its code's preimages read below, the register no temporary before: the core's generation of the load) */
      call_load_register = truth.node[truth.node[root].left].value;
      temp_homes.temp[call_load_register] = 0, temp_homes.temp_value[call_load_register].root = -1;
    }
    else if ( (generated.root = inv_gen_from_tree(&truth, truth.node[root].right, &generated)) >= 0
              && (loaded.root = inv_gen_to_tree(&generated, generated.root, &loaded)) >= 0 )
      inv_repl_auto_homes_temporary(&temp_homes, truth.node[truth.node[root].left].value, &loaded);
  }
  if ( expect_name("register_home") )
  {
    /* (`@expect register_home <variable>`: the truth's data registers holding no temporary the variable's home, as the
       core's HOME rows give a register variable's) */
    int e[8];
    if ( inv_ccm_symbol_text_entries(expect_name("register_home"), e, 8) > 0 )
      index_homes(&truth, root, &temp_homes, e[0]);
  }
  if ( expect_name("address_home") && expect_text("address_home") && expect_text("address_home")[0] == 'A' )
  {
    /* (`@expect address_home <variable> An`: the address register the variable's home, as the core's HOME rows give it) */
    int e[8], r = (int)strtol(expect_text("address_home") + 1, 0, 10);
    if ( r >= 0 && r < 7 && inv_ccm_symbol_text_entries(expect_name("address_home"), e, 8) > 0 )
      inv_repl_auto_homes_note(&temp_homes, 1, 8 + r, e[0]);
  }
  temp_reads(&truth, root);
  if ( getenv("RK_TRUTH") )
  {
    static char row[900];
    inv_inst_tree_text(&truth, root, row, sizeof(row) - 2), say("TRUTH "), say(row), say("\n");
  }
  array_sum_want[0] = 0;
  array_sum_statement = expect_name("array_sum") && array_sum_types(&truth, root, array_sum_want) > 0;
  data_temp_statement = stores_data_temp(&truth);
  pointer_sum_statement = expect_name("pointer_sum") && converted_pointer_sum(&truth, root) >= 0;
  cast_pointer_statement = expect_name("cast_pointer_read") && cast_pointer_read(&truth, root, -1, 0) >= 0;
  spill_statement = expect_name("spilled_operand") && call_operation(&truth, root) >= 0;
  preimage_print_statement = (expect_name("preimage_print") && (stores_named_or_updates(&truth, expect_name("preimage_print"), 1)
                                                               || updates_device(&truth, expect_name("preimage_print"))))
                             || (expect_name("push_print") && pushes_pointer_sum(&truth))
                             || (expect_name("first_preimage") && stores_named_or_updates(&truth, expect_name("first_preimage"), 1))
                             || (expect_name("argument_print") && pushes_symbol(&truth, expect_name("argument_print")));
  read_conversion_statement = expect_name("read_conversion") && has_read_conversion(&truth, root);
  register_store_statement = register_operator(&truth);
  conversion_chain_statement = expect_name("conversion_chain") && has_opcode_rk(&truth, root, OP_CONVERT);
  {
    int seen = 0;
    floating_quotient_statement = expect_name("floating_quotient") && (quotient_cast(&truth, root, &seen), seen);
    call_print_statement = expect_name("call_print") && calls_temporary(&truth, root, expect_name("call_print"));
  }
  {
    char k[128];
    k[0] = 0;
    constant_kind_statement = expect_name("constant_kind") && operation_constants(&truth, root, k, sizeof(k)) > 0;
  }
  if ( expect_name("temp_pointer_constant") )
  {
    const InvTreeNode *a = &truth.node[root];
    if ( a->opcode == OP_ASSIGN && a->left >= 0 && a->right >= 0 && truth.node[a->left].opcode == OP_REG && truth.node[a->left].value >= 8
         && truth.node[a->left].value < 15 && truth.node[a->right].opcode == OP_CONST )
      temp_constant_set |= 1u << truth.node[a->left].value, temp_constant_value[truth.node[a->left].value] = (int)truth.node[a->right].value;
    else
      temp_constant_check(&truth, root);
  }
  call_kinds(&truth, root);
  postfix_note(&truth);
  narrow_cast_check(&truth, root);
  pointer_assign_check(&truth, root);
  float_const_check(&truth);
  narrowed_member_statement = reads_expected_member(&truth, root);
  cast_shift_statement = has_cast_shift(&truth, root), cast_shift_first = 0;
  float_bits_statement = has_float_bits(&truth, root);
  unsigned_statement = expect_name("unsigned_immediate") && stores_named(&truth, expect_name("unsigned_immediate"));
  shift_self_statement = expect_name("shift_self") && stores_named(&truth, expect_name("shift_self"));
  wide_product_statement = expect_name("wide_product") && stores_named(&truth, expect_name("wide_product")) && has_opcode_rk(&truth, root, OP_MUL)
                           && !has_opcode_rk(&truth, root, OP_MUL_WORDS) && !has_opcode_rk(&truth, root, OP_MUL_BYTES);
  destination_statement = expect_name("destination_value") && stores_named(&truth, expect_name("destination_value"));
  destination_opcode = destination_statement && truth.node[root].right >= 0 ? truth.node[truth.node[root].right].opcode : -1;
  shift_self_opcode = shift_self_statement && truth.node[root].right >= 0 ? truth.node[truth.node[root].right].opcode : -1;
  if ( expect_name("offset_read") && stores_named(&truth, expect_name("offset_read")) )
  {
    static char c[512];
    InvNode *nodes = inv_inst_tree_nodes(&truth);
    c[0] = 0;
    if ( nodes )
      inv_parse_operator_c_expression(nodes, c, sizeof(c));
    ++offset_reads;
    if ( !expect_holds("offset_read", c) )
      ++offset_reads_wrong, ++wrong, say("WRONG OFFSET READ: "), say(c), say("\n");
  }
  if ( has_mul_words(&truth, root) )
  {
    /* (the printer's text of a MUL_WORDS statement: the parser's `*`, its operands without the half-width
       conversions construct_74 adds: a product, no cast) */
    static char c[512];
    ++mul_words_printed;
    if ( node->opcode_0a == OP_PUSH && node->left_1c )
      node = (InvNode *)node->left_1c;   /* (an argument: its value) */
    int printed = inv_parse_operator_c_expression(node, c, sizeof(c));
    if ( strstr(c, "?op 10") )
      --mul_words_printed;   /* (a register read the backend's: no front tree to print) */
    else if ( !printed || !strstr(c, " * ") || strstr(c, "(unsigned short)") || strstr(c, "(short)") )
      ++mul_words_wrong, ++wrong, say("WRONG MUL_WORDS TEXT: "), say(c), say("\n");
  }
  if ( getenv("RK_DUMP") )
  {
    /* (diagnostics: every statement's truth) */
    inv_inst_tree_text(&truth, root, row, sizeof(row) - 2), say("TRUTH "), say(row), say("\n");
  }
  element_copy_statement = expect_name("element_bits") && truth.node[root].opcode == OP_ASSIGN && truth.node[root].left >= 0
                           && float_element_at(&truth, truth.node[root].left);
  if ( !(member_read(&truth, root) || float_bits_statement || cast_shift_statement || unsigned_statement || shift_self_statement || destination_statement
         || wide_product_statement || element_copy_statement
         || array_sum_statement || data_temp_statement || read_conversion_statement || register_store_statement || constant_kind_statement
         || conversion_chain_statement || pointer_sum_statement || cast_pointer_statement || spill_statement || preimage_print_statement
         || floating_quotient_statement || call_print_statement || call_load_register >= 0 || expect_name("scaled_term")
         || expect_name("helper_register_view") || expect_name("pending_taken_bound") || expect_name("remove_sides_fits")
         || expect_name("push_operands"))
       || (!(wn = signature(&truth, root, 1, want, 0)) && !unsigned_statement && !destination_statement && !register_store_statement && call_load_register < 0
           && !wide_product_statement && !preimage_print_statement && !expect_name("push_operands")) )   /* (a register's store: no read; one the input names kept) */
    return codexp_real(rule, node);
  ++members;
  {
    const char *path = inv_inst_scratch_path("read-kinds.s");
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
    if ( status )
      return ++unread, codexp_real(rule, node);
  }
  capture = lib_fopen(inv_inst_scratch_path("read-kinds.s"), "r");
  while ( capture && n < FK_LINES && lib_fgets(line, sizeof(line), capture) )
    if ( line[0] != '\n' )
      snprintf(lines[n], INV_LINE, "%s", line), inv_lines_register_names(lines[n]), ++n;
  if ( capture )
    lib_fclose(capture);
  m = adapted(lines, n, code, literal, &literals);
  qsort(literal, (unsigned int)literals, sizeof(InvGenLiteral), by_address_rk);   /* (the strings' after the consts') */
  inv_gen_strings_set(string_table_rk, string_count_rk);
  inv_gen_literals_set(literal, literals), literal_table = literal, literal_table_count = literals;
  literal_lines(lines, n, code, m);   /* (the image's literals known: the DATA rows' table) */
  inv_gen_literals_set(0, 0), inv_gen_strings_set(0, 0);
  if ( m > 32 )
    return ++long_ones, codexp_real(rule, node);   /* (a statement of more lines: inv_codexp_generate faults on one of 52 helper lines, base-c1-164; open) */
  inv_gen_strings_set(string_table_rk, string_count_rk);
  inv_gen_literals_set(literal, literals);   /* (sorted above) */
  memset(&state, 0, sizeof(state)), state.wanted = -1;
  state.known = 1, state.blocked = (unsigned int)registers_taken_rk | 1u << 15;   /* (the statement's registers, as the
                                                                                    core's generation has them) */
  if ( getenv("FK_TRACE") )
  {
    /* (diagnostics: the statement before its generation) */
    int k;
    snprintf(row, sizeof(row), "STATEMENT %d (%d lines)\n", statements, m), say(row);
    for ( k = 0; k < m; ++k )
      say("    "), say(code[k]), say("\n");
  }
  for ( j = 0; j < m; ++j )
    inv_lines_register_placeholders(code[j]);   /* (the stream's placeholders where dofunc shifts registers: the core's
                                                   generation reads them so, gen_candidates_blocked) */
  {
    /* (A0's spelling of an unsigned immediate, then the other spelling where it gives no preimage) */
    static char forward[FK_LINES][INV_LINE];
    int respelled = 0;
    for ( j = 0; unsigned_statement && j < m; ++j )
      memcpy(forward[j], code[j], INV_LINE), respelled += signed_spelling(code[j]);
    for ( j = 0; array_sum_statement && j < m; ++j )
      evaluated_product(code[j]);
    if ( array_sum_statement || data_temp_statement || read_conversion_statement || register_store_statement || constant_kind_statement
         || conversion_chain_statement || pointer_sum_statement || cast_pointer_statement || spill_statement || preimage_print_statement
         || floating_quotient_statement || call_print_statement || call_load_register >= 0 || expect_name("push_operands") )
      inv_gen_homes = &temp_homes;   /* (the core's generation has its homes: p12_core's gen_candidates) */
    {
      /* (in rule mode 0, as the core generates with the compiler idle: the hook may run inside crunch's mode 1 for a
         volatile statement, set_rule_mode 004398e0; synthetic-volatile-store.i) */
      int mode = rule_mode_rk;
      set_rule_mode_rk(0);
      g = m ? inv_codexp_generate(code, m, -1, &state, trees, INV_GEN_TREES, &total) : 0;
      set_rule_mode_rk(mode);
    }
    inv_gen_homes = 0;
    if ( array_sum_statement )
      array_sum_preimages(&truth, trees, g);
    if ( data_temp_statement )
      data_temp_preimages(trees, g, "data_temp_address", &data_temps, &data_temps_printed);

    if ( read_conversion_statement )
      read_conversion_preimages(&truth, trees, g);
    if ( register_store_statement )
      register_store_preimages(&truth, trees, g);
    if ( constant_kind_statement )
      constant_kind_preimages(&truth, trees, g);
    if ( conversion_chain_statement )
      conversion_chain_preimages(&truth, trees, g);
    if ( floating_quotient_statement )
      floating_quotient_preimages(trees, g);
    if ( call_print_statement )
      data_temp_preimages(trees, g, "call_print", &call_prints, &call_prints_matched);
    if ( call_load_register >= 0 )
      call_load_preimages(trees, g, call_load_register), call_load_register = -1;
    if ( pointer_sum_statement )
      pointer_sum_preimages(trees, g);
    if ( cast_pointer_statement )
      cast_pointer_preimages(trees, g);
    if ( spill_statement )
      spill_preimages(trees, g);
    if ( preimage_print_statement )
      data_temp_preimages(trees, g, expect_name("preimage_print") ? "preimage_print" : expect_name("first_preimage") ? "first_preimage"
                          : expect_name("push_print") ? "push_print" : "argument_print", &preimage_prints, &preimage_prints_matched);
    if ( expect_name("helper_register_view") )
      helper_register_view(code, m, &state);
    if ( expect_name("pending_taken_bound") && g > 0 )
      taken_bound(code, m);
    if ( expect_name("remove_sides_fits") && g > 0 )
      sides_fit(trees, g);
    if ( expect_name("push_operands") )
      push_operands(&truth, root, trees, g);
    if ( wide_product_statement )
    {
      int q;
      ++wide_products;
      for ( q = 0; q < g; ++q )
        if ( half_product_gen(&trees[q], trees[q].root) )
          ++wide_products_wrong, ++wrong, say("WRONG WIDE PRODUCT: a preimage with a half-width product of the truth's MULTIPLY operands\n");
      if ( !g )
        ++wrong, say("WRONG WIDE PRODUCT: no preimage\n");
    }
    if ( respelled && !g )
    {
      char other[INV_LINE];
      for ( j = 0; j < m; ++j )
        if ( inv_constant_text_unsigned_line(code[j], other, INV_LINE) )
          memcpy(code[j], other, INV_LINE);
      for ( j = 0; j < m && !memcmp(code[j], forward[j], strlen(forward[j]) + 1); ++j )
        ;
      memset(&state, 0, sizeof(state)), state.wanted = -1;
      state.known = 1, state.blocked = (unsigned int)registers_taken_rk | 1u << 15;
      g = j == m ? inv_codexp_generate(code, m, -1, &state, trees, INV_GEN_TREES, &total) : 0;
    }
    unsigned_stores += respelled > 0, unsigned_statement = respelled > 0;
  }
  if ( getenv("FK_TRACE") )
    snprintf(row, sizeof(row), "GENERATED %d\n", g), say(row);
  ws = signature(&truth, root, 0, shape_of, 0) == wn
       && !data_temp_statement && !pointer_sum_statement && !cast_pointer_statement && !spill_statement && !preimage_print_statement && !read_conversion_statement && !register_store_statement && !constant_kind_statement && !conversion_chain_statement && !(array_sum_statement && !(member_read(&truth, root) || float_bits_statement || cast_shift_statement || unsigned_statement
                                     || shift_self_statement || destination_statement));   /* (an array sum's statement alone: its
                                                                                              reads through a temporary's
                                                                                              register, array_sum_preimages) */
  element_bits_check(&truth, root, trees, g);
  for ( j = 0; j < g && ws; ++j )
  {
    int s, equal = 1;
    kinds.count = 0;
    if ( (kinds.root = inv_gen_to_tree(&trees[j], trees[j].root, &kinds)) < 0 )
      continue;
    if ( (gn = signature(&kinds, kinds.root, 0, got, 0)) != wn )
      continue;
    for ( s = 0; s < wn && equal; ++s )
      equal = got[s] == shape_of[s];
    if ( !equal )
      continue;
    shape = 1;
    signature(&kinds, kinds.root, 1, got, 0);
    for ( s = 0, equal = 1; s < wn && equal; ++s )
      equal = got[s] == want[s];
    if ( equal && float_bits_statement )
    {
      /* (the store keeps the bits: the floating literal of them or the cast address, never the integer's value
         converted, inv_make_assignment_converts) */
      static char c[512];
      InvNode *node = inv_inst_tree_nodes(&kinds);
      c[0] = 0;
      if ( node )
        inv_parse_operator_c_expression(node, c, sizeof(c));
      equal = expect_holds("float_bits", c);
      ++float_bits, float_bits_printed += equal;
    }
    if ( equal && cast_shift_statement && !cast_shift_first++ )
    {
      /* (the shift's operand printed with the source's cast: inv_ccm1q_construct_81_82_explicit; the first preimage of
         the truth's shape, the one the core prints) */
      static char c[512];
      InvNode *node = inv_inst_tree_nodes(&kinds);
      c[0] = 0;
      if ( node )
        inv_parse_operator_c_expression(node, c, sizeof(c));
      equal = cast_shift_verdict = expect_holds("cast_shift", c);
      ++cast_shifts, cast_shifts_printed += equal;
    }
    else if ( equal && cast_shift_statement )
      equal = cast_shift_verdict;   /* (the later preimages: the first one's verdict) */
    if ( destination_statement )
      equal = equal && kinds.node[kinds.root].opcode == OP_ASSIGN && kinds.node[kinds.root].left >= 0
              && kinds.node[kinds.node[kinds.root].left].opcode == OP_REG && kinds.node[kinds.root].right >= 0
              && kinds.node[kinds.node[kinds.root].right].opcode == destination_opcode;
    if ( shift_self_statement && kinds.node[kinds.root].right >= 0 )
    {
      /* (the value's operation: the truth's, never ADD of a register leaf, the register's earlier value) */
      const InvTreeNode *v = &kinds.node[kinds.node[kinds.root].right];
      if ( v->opcode == OP_ADD && ((v->left >= 0 && kinds.node[v->left].opcode == OP_REG) || (v->right >= 0 && kinds.node[v->right].opcode == OP_REG)) )
      {
        ++shift_selves_sums;
        inv_inst_tree_text(&kinds, kinds.root, row, sizeof(row) - 2), say("  sum "), say(row), say("\n");
        inv_gen_tree_text(&trees[j], trees[j].root, row, sizeof(row) - 2), say("  preimage "), say(row), say("\n");
      }
      equal = equal && v->opcode == shift_self_opcode;
    }
    if ( equal && narrowed_member_statement )
    {
      /* (a member's low part at its symbol's folded offset: printed as the member's cast read, narrowed_symbol_read) */
      static char c[512];
      InvNode *node = inv_inst_tree_nodes(&kinds);
      c[0] = 0;
      if ( node )
        inv_parse_operator_c_expression(node, c, sizeof(c));
      equal = expect_holds("narrowed_member", c);
      ++narrowed_members, narrowed_members_printed += equal;
    }
    same |= equal;
  }
  inv_gen_literals_set(0, 0), inv_gen_strings_set(0, 0);
  shaped += shape, matched += shape && same;
  unsigned_generated += unsigned_statement && shape && same;
  if ( destination_statement )
  {
    ++destinations, destinations_found += same;
    if ( !same )
      ++wrong, say("WRONG DESTINATION VALUE: no preimage assigning the variable's register the truth's operation\n");
  }
  if ( shift_self_statement )
  {
    ++shift_selves, shift_selves_found += same;
    if ( !same || shift_selves_sums )
      ++wrong, say("WRONG SHIFT SELF: no preimage of the truth's operation, or a sum with the register's earlier value\n");
  }
  if ( unsigned_statement && !(shape && same) )
  {
    int k;
    ++unsigned_wrong, ++wrong;
    say("WRONG UNSIGNED IMMEDIATE: no preimage of the truth's kinds from the adapter's spelling\n");
    for ( k = 0; k < m; ++k )
      say("    "), say(code[k]), say("\n");
  }
  if ( shape && !same && !floating_quotient_statement && !call_print_statement )   /* (a floating quotient's: its own check; the helper's register
                                                             operand is inst's last-gasp slot in its lines, a store the
                                                             truth's tree, codexp's input, has not) */
  {
    int k;
    ++wrong;
    inv_inst_tree_text(&truth, root, row, sizeof(row) - 2);
    say("WRONG KINDS: truth "), say(row), say("\n");
    for ( k = 0; k < m; ++k )
      say("    "), say(code[k]), say("\n");
    for ( j = 0; j < g && j < 8; ++j )
    {
      /* (the first preimages and their kinds) */
      inv_gen_tree_text(&trees[j], trees[j].root, row, sizeof(row) - 2), say("  preimage "), say(row), say("\n");
      kinds.count = 0;
      if ( (kinds.root = inv_gen_to_tree(&trees[j], trees[j].root, &kinds)) >= 0 )
        inv_inst_tree_text(&kinds, kinds.root, row, sizeof(row) - 2), say("    kinds "), say(row), say("\n");
    }
  }
  return codexp_real(rule, node);
}

/* a generated tree's reads in preorder: their class sets (the generation's own, before the kinds).  The count.
   O(nodes) */
static int gen_reads(const InvGenTree *t, int i, unsigned int *out, int n)
{
  if ( i < 0 || n >= FK_SIGNATURE )
    return n;
  if ( t->node[i].opcode == 19 )
    out[n++] = t->node[i].classes;
  n = gen_reads(t, t->node[i].left, out, n);
  return gen_reads(t, t->node[i].right, out, n);
}

/* (t's subtree i with the variable's register read as the variable and the temporary's as an anonymous temporary, as
   inv_repl_auto gives the core's front trees.  O(nodes)) */
static int postfix_vars(InvTree *out, const InvTree *t, int i, int var_reg, int var_entry, int tmp_reg)
{
  const InvTreeNode *n = &t->node[i];
  int l, r, v;
  if ( n->opcode == OP_REG && (n->value == var_reg || n->value == tmp_reg) )
  {
    v = inv_inst_tree_add(out, OP_VARIABLE, INV_POINTER | (n->kind & 0xff), n->value == var_reg ? var_entry : (int)(INV_TEMPORARY | 1), -1, -1);
    return v < 0 ? -1 : inv_inst_tree_add(out, OP_INDIRECT, n->kind, 0, v, -1);
  }
  l = n->left >= 0 ? postfix_vars(out, t, n->left, var_reg, var_entry, tmp_reg) : -1;
  r = n->right >= 0 ? postfix_vars(out, t, n->right, var_reg, var_entry, tmp_reg) : -1;
  if ( (n->left >= 0 && l < 0) || (n->right >= 0 && r < 0) )
    return -1;
  return inv_inst_tree_add_like(out, n, l, r);
}

/* a post-decrement tested (`while (n--)`: remove_sides 00457e30's t = n, n += -1, the test of t; the function's last two
   actions and the condition, the condition as the core takes it: inv_condition_code_generate's first preimage of its
   lines (a TEST of the temporary), their registers read as the core's front trees have them): inv_remove_sides_merge
   must give one tree printing the input's `@expect postfix_condition <variable> <text>`.  O(the trees' nodes) */
static int postfix_conditions, postfix_conditions_wrong;
static void postfix_condition_check(const InvTree *truth, const InvTree *condition)
{
  static InvTree t[3];
  static char c[512];
  const InvTree *in[3];
  const InvTreeNode *a, *e;
  InvNode *node;
  int n, q, var_reg, tmp_reg, entries[8];
  in[0] = &postfix_acts[postfix_count - 2], in[1] = &postfix_acts[postfix_count - 1], in[2] = condition ? condition : truth;
  if ( in[0]->root < 0 || (a = &in[0]->node[in[0]->root])->opcode != OP_ASSIGN || a->left < 0 || a->right < 0 || in[1]->root < 0
       || ((e = &in[1]->node[in[1]->root])->opcode != OP_ADD_ASSIGN && e->opcode != OP_SUB_ASSIGN) || e->left < 0
       || in[0]->node[a->left].opcode != OP_REG || in[0]->node[a->right].opcode != OP_REG || in[1]->node[e->left].opcode != OP_REG
       || (var_reg = in[0]->node[a->right].value) != in[1]->node[e->left].value
       || inv_ccm_symbol_text_entries(expect_name("postfix_condition"), entries, 8) <= 0 )
    return;   /* (t = n, then n += c: the post-decrement's split, the registers the variable's and the temporary's) */
  tmp_reg = in[0]->node[a->left].value;
  for ( q = 0; q < 3; ++q )
  {
    t[q].count = 0;
    if ( (t[q].root = postfix_vars(&t[q], in[q], in[q]->root, var_reg, entries[0], tmp_reg)) < 0 )
      return;
  }
  ++postfix_conditions;
  n = inv_remove_sides_merge(t, 0, 3);
  c[0] = 0;
  if ( n != 1 || !(node = inv_inst_tree_nodes(&t[0])) || inv_parse_operator_c_expression(node, c, sizeof(c)) <= 0 || !expect_holds("postfix_condition", c) )
    ++postfix_conditions_wrong, ++wrong, say("WRONG POSTFIX CONDITION: "), say(c), say("\n");
}

/* (a compared pointer's print: the input's `@expect compared_pointer <name> <text>`, each condition naming it printed with
   inv_parse_operator_c_expression must hold the text; construct_86_91 0040dc5e's own conversion of a compared pointer is
   to the unsigned integer like it, a signed one the C's cast; `@expect high_part_read` the same for a scalar's high part
   read narrower at its own address.  O(the condition's nodes)) */
static int compared_pointers, compared_pointers_wrong;
static void compared_pointer_check(InvNode *node, const char *check)
{
  static char c[512];
  c[0] = 0;
  if ( !node || inv_parse_operator_c_expression(node, c, sizeof(c)) <= 0 || !strstr(c, expect_name(check)) )
    return;
  ++compared_pointers;
  if ( !expect_holds(check, c) )
    ++compared_pointers_wrong, ++wrong, say("WRONG CONDITION PRINT ("), say(check), say("): "), say(c), say("\n");
}
/* (`@expect kept_definition Dn` / `@expect kept_print <text>`: a condition the forward folded a definition of register
   Dn into (fold_complex 00444c43: `if (!(b = *p))`, the variable's web its definition and that test), taken apart as the
   core does: the lines up to the one writing Dn generated alone, then inv_sole_definition_reference_kept with the
   condition's branch (the core's definitions_unread); the first printed preimage must hold the text.  O(the condition's
   generation)) */
extern char *branch_condition_names_rk[23] __asm__("PTR_DAT_004abfe0");
static int kept_prints, kept_prints_matched;
static int kept_register(const InvTree *t, int i, int reg)
{
  const InvTreeNode *x;
  if ( i < 0 )
    return 0;
  x = &t->node[i];
  if ( x->opcode == OP_ASSIGN && x->left >= 0 && t->node[x->left].opcode == OP_REG && t->node[x->left].value == reg )
    return 1;
  return kept_register(t, x->left, reg) || kept_register(t, x->right, reg);
}
static void data_temp_preimages(InvGenTree *g, int count, const char *check, int *checked, int *matched);
/* (the check above on one condition's lines.  O(the definition's generation)) */
static void kept_definition_check(char (*code)[INV_LINE], int m, int cc, int reg)
{
  static InvGenTree trees[INV_GEN_TREES];
  static char branch[INV_LINE], definition[FK_LINES][INV_LINE];
  InvGenState state;
  unsigned int rd, wr, rp, wp;
  int k, ld, cl, g, total, mode = rule_mode_rk, entries[8];
  for ( k = 0; k < m && !(inv_split_calls_line_registers(code[k], &rd, &wr, &rp, &wp, &ld, &cl) >= 0 && (wr >> reg & 1)); ++k )
    ;
  if ( k == m || cc < 0 || cc > 10 )
    return;
  memset(&state, 0, sizeof(state)), state.wanted = -1, state.known = 1, state.blocked = 1u << 15;
  if ( expect_name("register_home") && inv_ccm_symbol_text_entries(expect_name("register_home"), entries, 8) > 0 )
    inv_repl_auto_homes_note(&temp_homes, 1, reg, entries[0]);   /* (the variable's home: the core's HOME rows) */
  set_rule_mode_rk(0);
  inv_gen_homes = &temp_homes;
  for ( ld = 0; ld <= k; ++ld )
    memcpy(definition[ld], code[ld], INV_LINE), inv_lines_register_placeholders(definition[ld]);   /* (the core's lines) */
  g = inv_codexp_generate(definition, k + 1, -1, &state, trees, INV_GEN_TREES, &total);
  inv_gen_homes = 0;
  set_rule_mode_rk(mode);
  snprintf(branch, sizeof(branch), "\tB%s\t_1\n", branch_condition_names_rk[cc]);
  if ( getenv("RK_KEPT") )
  {
    /* (diagnostics: the definition's lines, its preimages' count, the branch) */
    static char row[300];
    for ( ld = 0; ld <= k; ++ld )
      say("KEPT "), say(code[ld]), say("\n");
    snprintf(row, sizeof(row), "KEPT %d preimages, branch %s", g, branch), say(row);
  }
  inv_sole_definition_reference_kept(trees, g, reg, branch);
  data_temp_preimages(trees, g, "kept_print", &kept_prints, &kept_prints_matched);
}
/* condition_code 00421dc1: a branch's condition reading a part of an object (crunch's AND narrowed under the condition,
   00421eaf at 284-320, narrows the read to its low part, backend_convert_expression_type 00489c3c lines 393-407): the
   truth before the call, the lines and the condition code from a child's call, the preimages of
   inv_condition_code_generate; a preimage reading as many must read the truth's classes in order (the read's own class among the
   preimage's set), else wrong.  O(the condition's generation) */
static int conditions, condition_reads, condition_shaped, condition_matched;
extern int __cdecl condition_code_real(InvNode *node, int *labels) __asm__("FUN_00421dc1_real");
int __cdecl condition_code_wrapper(InvNode *node, int *labels) __asm__("FUN_00421dc1");
int __cdecl condition_code_wrapper(InvNode *node, int *labels)
{
  static char line[INV_LINE + 8], lines[FK_LINES][INV_LINE], code[FK_LINES][INV_LINE], row[2 * INV_LINE];
  static InvTree truth;
  static InvGenLiteral literal[FK_LITERALS];
  int root = -1, reason = 0, n = 0, m, literals, g, j, total, want[FK_SIGNATURE], want_unsigned[FK_SIGNATURE], wn = 0, cc = -1, same = 0, shaped_condition = 0, postfix_case,
      narrow_case, compare_case, integer_case, symbol_case, bit_case, kept_case = -1, read_case = -1;
  unsigned int got[FK_SIGNATURE];
  FILE *capture;
  InvGenState state;
  ++conditions;
  if ( expect_name("compared_pointer") )
    compared_pointer_check(node, "compared_pointer");
  if ( expect_name("high_part_read") )
    compared_pointer_check(node, "high_part_read");   /* (a scalar's high part read through its cast address) */
  truth.count = 0;
  inv_inst_tree_of_node_exact_types = 1;
  if ( !node || !inv_inst_tree_of_node(node, &truth, &root, &reason) )
    return condition_code_real(node, labels);
  truth.root = root;
  postfix_case = expect_name("postfix_condition") && postfix_count >= 2 && postfix_acts[postfix_count - 2].root >= 0
                 && postfix_acts[postfix_count - 2].node[postfix_acts[postfix_count - 2].root].opcode == OP_ASSIGN;
  narrow_case = expect_name("temporary_narrow") ? temporary_read_register(&truth, root) : -1;
  compare_case = expect_name("temporary_compare") && compares_temporary(&truth, root);
  integer_case = expect_name("integer_reading") && compares_constant(&truth, root);
  bit_case = expect_name("bit_test") && has_opcode_rk(&truth, root, OP_AND);   /* (`@expect bit_test <text>`: a condition
               testing an AND's bits, its first printed preimage holding the text: print_truth_narrow_and's narrowed read) */
  symbol_case = expect_name("symbol_compare") && compares_symbol(&truth, root);
  if ( expect_name("compare_read") && (read_case = compares_read(&truth, root)) >= 0 && expect_name("register_home") )
  {
    int e[8];
    if ( inv_ccm_symbol_text_entries(expect_name("register_home"), e, 8) > 0 )
      inv_repl_auto_homes_note(&temp_homes, 1, read_case, e[0]);   /* (the variable's home: the core's HOME rows) */
  }
  if ( expect_name("kept_definition") )
  {
    const char *r = expect_name("kept_definition");
    kept_case = (r[0] == 'A' ? 8 : 0) + (r[1] - '0');
    kept_case = kept_register(&truth, root, kept_case) ? kept_case : -1;
  }
  if ( compare_case || integer_case || symbol_case )
    inv_codexp_read_reuse_list();   /* (the compiler's reuse list at the condition's entry: the values the core's model keeps,
                                       a register the condition reads loaded by an earlier statement) */
  cast_pointer_statement = expect_name("cast_pointer_read") && cast_pointer_read(&truth, root, -1, 0) >= 0;
  if ( getenv("RK_DUMP") )
    inv_inst_tree_text(&truth, root, row, sizeof(row) - 2), say("CONDITION "), say(row), say("\n");   /* (diagnostics) */
  if ( !postfix_case && narrow_case < 0 && !compare_case && !integer_case && !symbol_case && !bit_case && !cast_pointer_statement && kept_case < 0 && read_case < 0
       && (!member_read(&truth, root) || !(wn = signature(&truth, root, 1, want, 0))) )
    return condition_code_real(node, labels);
  ++condition_reads;
  {
    const char *path = inv_inst_scratch_path("read-kinds.s");
    int pid = fork(), status = -1;
    if ( pid == 0 )
    {
      int r;
      FILE *f;
      inv_inst_child_begin();
      asm_output = lib_fopen(path, "w");
      r = condition_code_real(node, labels);
      lib_fclose(asm_output);
      if ( (f = lib_fopen(inv_inst_scratch_path("read-kinds.cc"), "w")) )
      {
        snprintf(line, sizeof(line), "%d\n", r);
        lib_fputs(line, f);
        lib_fclose(f);
      }
      _exit(0);
    }
    waitpid(pid, &status, 0);
    if ( status )
      return ++unread, condition_code_real(node, labels);
  }
  capture = lib_fopen(inv_inst_scratch_path("read-kinds.s"), "r");
  while ( capture && n < FK_LINES && lib_fgets(line, sizeof(line), capture) )
    if ( line[0] != '\n' )
      snprintf(lines[n], INV_LINE, "%s", line), inv_lines_register_names(lines[n]), ++n;
  if ( capture )
    lib_fclose(capture);
  if ( (capture = lib_fopen(inv_inst_scratch_path("read-kinds.cc"), "r")) )
  {
    if ( lib_fgets(line, sizeof(line), capture) )
      cc = (int)strtol(line, 0, 10);
    lib_fclose(capture);
  }
  m = adapted(lines, n, code, literal, &literals);
  qsort(literal, (unsigned int)literals, sizeof(InvGenLiteral), by_address_rk);
  inv_gen_strings_set(string_table_rk, string_count_rk);
  inv_gen_literals_set(literal, literals);
  memset(&state, 0, sizeof(state)), state.wanted = -1;
  if ( expect_name("condition_known") )
  {
    /* (`@expect condition_known any`: the core's state, the matcher's pending choices known, A7 blocked, and its
       lines' placeholders; a condition reading parts of objects must then have a preimage of the truth's reads) */
    state.known = 1, state.blocked = 1u << 15;
    for ( j = 0; j < m; ++j )
      inv_lines_register_placeholders(code[j]);
  }
  if ( kept_case >= 0 )
    kept_definition_check(code, m, cc, kept_case);
  g = m && cc >= 0 ? inv_condition_code_generate(code, m, cc, 0, &state, trees, INV_GEN_TREES, &total) : 0;
  if ( cast_pointer_statement )
  {
    /* (a compared cast pointer element: the condition's first preimage as kinds, the branch's either way) */
    if ( !g && m && cc >= 0 )
      g = inv_condition_code_generate(code, m, cc ^ 1, 0, &state, trees, INV_GEN_TREES, &total);
    cast_pointer_preimages(trees, g);
  }
  for ( j = 0; integer_case && j < m && !(strstr(code[j], "\tCMP.L\t#") && strstr(code[j], "(A")); ++j )
    ;
  if ( compare_case || (integer_case && j < m) || symbol_case || bit_case || read_case >= 0 )
  {
    /* (the core's state: the temporary's register no declared variable's, the stack pointer blocked; the branch's condition
       either way.  An integer reading's: the immediate compared with memory, CMP.L #c,d(An), the statement's constants
       read as the integer's) */
    unsigned int incoming = 0, done = 0, rd, wr, rp, wp;
    int ld, cl, r;
    memset(&state, 0, sizeof(state)), state.wanted = -1;
    state.known = 1, state.blocked = 1u << 15;
    for ( j = 0; j < m; ++j )
      if ( inv_split_calls_line_registers(code[j], &rd, &wr, &rp, &wp, &ld, &cl) >= 0 )
        incoming |= rd & ~done, done |= wr;
    for ( r = 0; r < 24 && getenv("RK_REUSE"); ++r )
      if ( inv_codexp_cached_set[r] )
      {
        /* (diagnostics: the reuse list's values at the condition) */
        inv_inst_tree_text(&inv_codexp_cached[r], inv_codexp_cached[r].root, row, sizeof(row) - 2), say("REUSE "), say(row), say("\n");
      }
    for ( r = 0; r < 24; ++r )
      if ( r >= 16 || !(incoming >> r & 1) )
        inv_codexp_cached_set[r] = 0;   /* (the reused values the lines read before writing them alone, as the core keeps) */
    for ( j = 0; j < m; ++j )
      inv_lines_register_placeholders(code[j]);
    state.busy = inv_find_reused_register_claimed(), inv_gen_reuse = 1;   /* (the reused registers' values, as the core's) */
    if ( integer_case || symbol_case )
      state.blocked |= (unsigned int)registers_taken_rk, inv_gen_sign_open = 1;   /* (genblk's: the live bindings'
                     registers, the core's statement_registers; the core's adapter text, the immediate's printed sign lost
                     with the bytes: `#-1` an int's, `#0xFFFFFFFF` a pointer's in the compiler's text) */
    g = m && cc >= 0 ? inv_condition_code_generate(code, m, cc, 0, &state, trees, INV_GEN_TREES, &total) : 0;
    if ( !g && m && cc >= 0 )
      g = inv_condition_code_generate(code, m, cc ^ 1, 0, &state, trees, INV_GEN_TREES, &total);
    inv_gen_reuse = 0, inv_gen_sign_open = 0;
    memset(inv_codexp_cached_set, 0, sizeof(inv_codexp_cached_set));
    for ( j = 0; j < g && getenv("RK_GEN"); ++j )
      inv_gen_tree_text(&trees[j], trees[j].root, row, sizeof(row) - 2), say("GEN "), say(row), say("\n");   /* (diagnostics) */
    for ( j = 0; j < m && getenv("RK_GEN"); ++j )
      say("LINE "), say(code[j]), say("\n");   /* (diagnostics) */
    inv_gen_integer_constants = integer_case;
    if ( integer_case )
      data_temp_preimages(trees, g, "integer_reading", &integer_readings, &integer_readings_printed);
    else if ( symbol_case )
      data_temp_preimages(trees, g, "symbol_compare", &symbol_compares, &symbol_compares_printed);
    else if ( bit_case )
      data_temp_preimages(trees, g, "bit_test", &bit_tests, &bit_tests_printed);
    else if ( read_case >= 0 )
      data_temp_preimages(trees, g, "compare_read", &compare_reads, &compare_reads_printed);
    else
      data_temp_preimages(trees, g, "temporary_compare", &temporary_compares, &temporary_compares_printed);
    inv_gen_integer_constants = 0;
    inv_gen_literals_set(0, 0), inv_gen_strings_set(0, 0);
    return condition_code_real(node, labels);
  }
  if ( integer_case )
    return inv_gen_literals_set(0, 0), inv_gen_strings_set(0, 0), condition_code_real(node, labels);
  if ( narrow_case >= 0 )
  {
    /* (the read narrowed by crunch: a line reading the temporary's register at the low part's displacement; the state the
       core's, the branch's condition either way as the postfix case's) */
    char at[16];
    int k, low = 0;
    for ( k = 1; k <= 3 && !low; ++k )
      for ( j = 0, snprintf(at, sizeof(at), "\t%d(A%d)", k, narrow_case - 8); j < m && !low; ++j )
        low = strstr(code[j], at + 1) != 0;
    memset(&state, 0, sizeof(state)), state.wanted = -1;
    state.known = 1, state.blocked = 1u << 15;
    for ( j = 0; j < m; ++j )
      inv_lines_register_placeholders(code[j]);
    g = m && cc >= 0 ? inv_condition_code_generate(code, m, cc, 0, &state, trees, INV_GEN_TREES, &total) : 0;
    if ( !g && m && cc >= 0 )
      g = inv_condition_code_generate(code, m, cc ^ 1, 0, &state, trees, INV_GEN_TREES, &total);
    if ( getenv("FK_TRACE") )
    {
      /* (diagnostics: the condition's lines and preimages) */
      snprintf(row, sizeof(row), "NARROW CONDITION %d lines cc %d, %d preimages, low %d\n", m, cc, g, low), say(row);
      for ( j = 0; j < m; ++j )
        say("    "), say(code[j]), say("\n");
      for ( j = 0; j < g; ++j )
        inv_gen_tree_text(&trees[j], trees[j].root, row, sizeof(row)), say("    T "), say(row), say("\n");
    }
    if ( low )
      data_temp_preimages(trees, g, "temporary_narrow", &temporary_narrows, &temporary_narrows_printed);
    inv_gen_literals_set(0, 0), inv_gen_strings_set(0, 0);
    return condition_code_real(node, labels);
  }
  if ( postfix_case )
  {
    /* (the first preimage as kinds, the core's deferred condition; the state the core's: the temporary's register no
       declared variable's, the stack pointer blocked) */
    static InvTree first;
    memset(&state, 0, sizeof(state)), state.wanted = -1;
    state.known = 1, state.blocked = 1u << 15;
    for ( j = 0; j < m; ++j )
      inv_lines_register_placeholders(code[j]);   /* (the core's lines: the placeholders where dofunc shifts registers) */
    g = m && cc >= 0 ? inv_condition_code_generate(code, m, cc, 0, &state, trees, INV_GEN_TREES, &total) : 0;
    if ( !g && m && cc >= 0 )
      g = inv_condition_code_generate(code, m, cc ^ 1, 0, &state, trees, INV_GEN_TREES, &total);   /* (the branch genblk
                                                                       prints the condition's negation: a loop's test) */
    first.count = 0;
    if ( g > 0 && (first.root = inv_gen_to_tree(&trees[0], trees[0].root, &first)) >= 0 )
      postfix_condition_check(&truth, &first);
    inv_gen_literals_set(0, 0), inv_gen_strings_set(0, 0);
    return condition_code_real(node, labels);
  }
  signature(&truth, root, 2, want_unsigned, 0);
  for ( j = 0; j < g && !same; ++j )
  {
    int s;
    if ( gen_reads(&trees[j], trees[j].root, got, 0) != wn )
      continue;
    shaped_condition = 1;
    for ( s = 0, same = 1; s < wn && same; ++s )
      same = (want[s] >= 0 && want[s] < 32 && (got[s] >> want[s] & 1))
             || (want_unsigned[s] >= 0 && want_unsigned[s] < 32 && (got[s] >> want_unsigned[s] & 1));   /* (either signedness:
                                                                       a zero extension reads the unsigned one) */
  }
  inv_gen_literals_set(0, 0), inv_gen_strings_set(0, 0);
  condition_matched += same, condition_shaped += shaped_condition;
  if ( !shaped_condition && expect_name("condition_known") )
  {
    ++wrong;
    inv_inst_tree_text(&truth, root, row, sizeof(row) - 2);
    say("WRONG CONDITION KNOWN: no preimage of the truth's reads in number: "), say(row), say("\n");
    for ( j = 0; j < m; ++j )
      say("    "), say(code[j]), say("\n");
    for ( j = 0; j < g && j < 4; ++j )
      inv_gen_tree_text(&trees[j], trees[j].root, row, sizeof(row) - 2), say("  preimage "), say(row), say("\n");
  }
  if ( shaped_condition && !same )
  {
    int k;
    ++wrong;
    inv_inst_tree_text(&truth, root, row, sizeof(row) - 2);
    say("WRONG CONDITION READS: truth "), say(row), say("\n");
    for ( k = 0; k < m; ++k )
      say("    "), say(code[k]), say("\n");
    for ( j = 0; j < g && j < 8; ++j )
      inv_gen_tree_text(&trees[j], trees[j].root, row, sizeof(row) - 2), say("  preimage "), say(row), say("\n");
  }
  return condition_code_real(node, labels);
}

/* the counts at the compiler's exit. O(expectations) time, O(text) memory. */
static void report(int status, void *argument)
{
  char text[240];
  int q;
  (void)status, (void)argument;
  if ( prepass_running )
    return;   /* (string_prepass's child compile: no checks of its own) */
  for ( q = 0; q < expect_count; ++q )
    if ( (!strcmp(expects[q].check, "front_statement") || !strcmp(expects[q].check, "front_device") || !strcmp(expects[q].check, "front_layout")) && !expects[q].front_hits )
      ++wrong, say("WRONG FRONT STATEMENT: missing store to "), say(expects[q].name), say("\n");
  snprintf(text, sizeof(text), "read kinds: %d statements, %d with member reads, %d unread, %d longer than 32 lines, %d of the truth's operations, %d of its kinds, %d wrong\n",
           statements, members, unread, long_ones, shaped, matched, wrong);
  say(text);
  snprintf(text, sizeof(text), "conditions: %d, %d reading a part of an object, %d of the truth's reads in number, %d of its classes\n", conditions,
           condition_reads, condition_shaped, condition_matched);
  say(text);
  snprintf(text, sizeof(text), "temporaries: %d reads through a temporary's register, %d of another type\n", temp_reads_checked, temp_reads_wrong);
  say(text);
  snprintf(text, sizeof(text), "calls through temporaries: %d printed, %d as the input's\n", call_prints, call_prints_matched);
  say(text);
  if ( expect_name("call_print") && !call_prints )
    ++wrong, say("WRONG CALL PRINT: no call through a temporary of the function\n");
  snprintf(text, sizeof(text), "floating quotients: %d statements, %d wrong\n", floating_quotients, floating_quotients_wrong);
  say(text);
  if ( expect_name("floating_quotient") && !floating_quotients )
    ++wrong, say("WRONG FLOATING QUOTIENT: no statement with one\n");
  snprintf(text, sizeof(text), "conversion chains: %d statements, %d with stacked conversions\n", conversion_chains, conversion_chains_wrong);
  say(text);
  if ( expect_name("conversion_chain") && !conversion_chains )
    ++wrong, say("WRONG CONVERSION CHAIN: no statement converting a value\n");
  snprintf(text, sizeof(text), "constant kinds: %d statements, %d of other kinds\n", constant_kinds, constant_kinds_wrong);
  say(text);
  if ( expect_name("constant_kind") && !constant_kinds )
    ++wrong, say("WRONG CONSTANT KIND: no integer operation with a constant\n");
  snprintf(text, sizeof(text), "register stores: %d operators, %d printed as expected\n", register_stores, register_stores_printed);
  say(text);
  if ( expect_name("register_store") && !register_stores )
    ++wrong, say("WRONG REGISTER STORE: no assignment operator of a register\n");
  snprintf(text, sizeof(text), "read conversions: %d statements, %d not printed as the truth\n", read_conversions, read_conversions_wrong);
  say(text);
  if ( expect_name("read_conversion") && !read_conversions )
    ++wrong, say("WRONG READ CONVERSION: no statement converting a read\n");
  snprintf(text, sizeof(text), "data temporaries: %d stores, %d printed with the expected cast\n", data_temps, data_temps_printed);
  say(text);
  snprintf(text, sizeof(text), "pointer sums: %d statements, %d without the converted pointer\n", pointer_sums, pointer_sums_wrong);
  say(text);
  if ( expect_name("pointer_sum") && !pointer_sums )
    ++wrong, say("WRONG POINTER SUM: no statement sums a converted pointer\n");
  snprintf(text, sizeof(text), "cast pointer reads: %d statements, %d without the marked read\n", cast_pointer_reads, cast_pointer_reads_wrong);
  say(text);
  if ( expect_name("cast_pointer_read") && !cast_pointer_reads )
    ++wrong, say("WRONG CAST POINTER READ: no statement casts a pointer element\n");
  snprintf(text, sizeof(text), "spilled operands: %d statements, %d without the operation\n", spilled_operands_seen, spilled_operands_wrong);
  say(text);
  if ( expect_name("spilled_operand") && !spilled_operands_seen )
    ++wrong, say("WRONG SPILLED OPERAND: no statement spills an operand\n");
  snprintf(text, sizeof(text), "pending taken bounds: %d statements, %d without a preimage under the core's state\n", taken_bounds, taken_bounds_wrong);
  say(text);
  snprintf(text, sizeof(text), "chain links: %d chains, %d not merged back\n", chain_checked, chain_wrong);
  say(text);
  if ( expect_name("chain_links") && !chain_checked )
    ++wrong, say("WRONG CHAIN LINKS: no chain\n");
  snprintf(text, sizeof(text), "copy chains: %d chains, %d not merged back\n", copy_checked, copy_wrong);
  say(text);
  if ( expect_name("copy_chain") && !copy_checked )
    ++wrong, say("WRONG COPY CHAIN: no chain\n");
  snprintf(text, sizeof(text), "remove sides fits: %d statements, %d without a kept preimage\n", sides_fits, sides_fits_wrong);
  say(text);
  if ( expect_name("remove_sides_fits") && !sides_fits )
    ++wrong, say("WRONG REMOVE SIDES FITS: no statement generated\n");
  if ( expect_name("pending_taken_bound") && !taken_bounds )
    ++wrong, say("WRONG PENDING TAKEN BOUND: no statement generated\n");
  if ( expect_name("helper_register_view") && !helper_views )
    ++wrong, say("WRONG HELPER REGISTER VIEW: no statement moves a helper's result\n");
  if ( expect_name("compare_read") && !compare_reads )
    ++wrong, say("WRONG compare_read: no condition compares a register with a cast read\n");
  if ( expect_name("kept_print") && !kept_prints )
    ++wrong, say("WRONG kept_print: no condition holds the definition\n");
  if ( (expect_name("preimage_print") || expect_name("first_preimage") || expect_name("argument_print") || expect_name("push_print")) && !preimage_prints )
    ++wrong, say("WRONG preimage_print: no statement stores to the destination\n");
  snprintf(text, sizeof(text), "temporary narrows: %d statements, %d printed as the input's\n", temporary_narrows, temporary_narrows_printed);
  say(text);
  snprintf(text, sizeof(text), "temporary compares: %d conditions, %d printed as the input's\n", temporary_compares, temporary_compares_printed);
  say(text);
  snprintf(text, sizeof(text), "integer readings: %d conditions, %d printed as the input's\n", integer_readings, integer_readings_printed);
  say(text);
  snprintf(text, sizeof(text), "symbol compares: %d conditions, %d printed as the input's\n", symbol_compares, symbol_compares_printed);
  say(text);
  snprintf(text, sizeof(text), "comma calls: %d runs merged as the input's\n", comma_found);
  say(text);
  if ( expect_name("comma_calls") && !comma_found )
    ++wrong, say("WRONG comma_calls: no run merged to the input's text\n");
  if ( expect_name("symbol_compare") && !symbol_compares )
    ++wrong, say("WRONG symbol_compare: no condition compares a symbol's address\n");
  if ( expect_name("bit_test") && !bit_tests )
    ++wrong, say("WRONG BIT TEST: no condition tests an AND's bits\n");
  if ( expect_name("integer_reading") && !integer_readings )
    ++wrong, say("WRONG integer_reading: no condition compares an immediate with memory\n");
  if ( expect_name("temporary_compare") && !temporary_compares )
    ++wrong, say("WRONG temporary_compare: no condition compares a temporary's address register\n");
  if ( expect_name("temporary_narrow") && !temporary_narrows )
    ++wrong, say("WRONG temporary_narrow: no statement narrows a read through a temporary\n");
  if ( expect_name("data_temp_address") && !data_temps )
    ++wrong, say("WRONG DATA TEMPORARY: no store of the expected symbol's data register\n");
  snprintf(text, sizeof(text), "array sums: %d statements, %d first printed, %d wrong\n", array_sums, array_sums_printed, array_sums_wrong);
  if ( expect_name("array_sum") && !array_sums )
    ++wrong, say("WRONG ARRAY SUM: none of the expected array\n");
  say(text);
  snprintf(text, sizeof(text), "half-width products: %d printed, %d not as the parser's product\n", mul_words_printed, mul_words_wrong);
  say(text);
  snprintf(text, sizeof(text), "calls: %d of an integer result, %d of another kind\n", calls_checked, calls_wrong);
  say(text);
  snprintf(text, sizeof(text), "postfix arguments: %d calls merged with an increment head, %d not printed with it\n", postfix_heads, postfix_wrong);
  say(text);
  snprintf(text, sizeof(text), "narrowed members: %d preimages of the truth's classes, %d printed as the member's cast read\n", narrowed_members,
           narrowed_members_printed);
  say(text);
  snprintf(text, sizeof(text), "literal lines: %d against their image's address, %d not the same code; other spellings: %d\n", literal_pairs,
           literal_wrong, term_pairs);
  say(text);
  if ( expect_name("scaled_term") && !term_pairs )
    ++wrong;   /* (`@expect scaled_term any`: a product term seen) */
  snprintf(text, sizeof(text), "cast shifts: %d preimages of the truth's classes, %d printed with the operand's cast\n", cast_shifts, cast_shifts_printed);
  say(text);
  snprintf(text, sizeof(text), "floating bits: %d preimages of the truth's classes, %d printed keeping the bits\n", float_bits, float_bits_printed);
  say(text);
  snprintf(text, sizeof(text), "floating constants: %d stores, %d an integer's value\n", float_consts, float_consts_wrong);
  say(text);
  snprintf(text, sizeof(text), "postfix fronts: %d calls the front end built, %d not printed with the expected text\n", postfix_fronts,
           postfix_fronts_wrong);
  say(text);
  snprintf(text, sizeof(text), "unsigned immediates: %d stores spelled signed, %d generated from the other spelling, %d not\n", unsigned_stores,
           unsigned_generated, unsigned_wrong);
  say(text);
  snprintf(text, sizeof(text), "shifts by one: %d stores, %d with the truth's operation, %d sums of an earlier register value\n", shift_selves,
           shift_selves_found, shift_selves_sums);
  say(text);
  snprintf(text, sizeof(text), "register destinations: %d stores, %d assigned the truth's operation\n", destinations, destinations_found);
  say(text);
  if ( expect_name("destination_value") && !destinations )
    ++wrong, say("WRONG DESTINATION VALUE: no store of the expected register\n");
  snprintf(text, sizeof(text), "wide products: %d stores, %d preimages with a half-width product\n", wide_products, wide_products_wrong);
  say(text);
  if ( expect_name("wide_product") && !wide_products )
    ++wrong, say("WRONG WIDE PRODUCT: no store of the expected destination\n");
  if ( expect_name("shift_self") && !shift_selves )
    ++wrong, say("WRONG SHIFT SELF: no store of the expected destination\n");
  snprintf(text, sizeof(text), "member addresses printed: %d, %d not as expected\n", member_addresses, member_addresses_wrong);
  say(text);
  if ( expect_name("member_address") && !member_addresses )
    ++wrong, say("NO MEMBER ADDRESS PRINTED\n");
  snprintf(text, sizeof(text), "statement increments printed: %d, %d not as expected\n", statement_increments, statement_increments_wrong);
  say(text);
  if ( expect_name("statement_increment") && !statement_increments )
    ++wrong, say("NO STATEMENT INCREMENT PRINTED\n");
  snprintf(text, sizeof(text), "statement masks printed: %d, %d not as expected\n", statement_masks, statement_masks_wrong);
  say(text);
  if ( expect_name("statement_mask") && !statement_masks )
    ++wrong, say("NO STATEMENT MASK PRINTED\n");
  snprintf(text, sizeof(text), "statement chars printed: %d, %d not as expected\n", statement_chars, statement_chars_wrong);
  say(text);
  if ( expect_name("statement_char") && !statement_chars )
    ++wrong, say("NO STATEMENT CHAR PRINTED\n");
  snprintf(text, sizeof(text), "offset reads: %d printed, %d not through the read's cast address\n", offset_reads, offset_reads_wrong);
  say(text);
  if ( expect_name("offset_read") && !offset_reads )
    ++wrong, say("WRONG OFFSET READ: no store of the expected destination\n");
  snprintf(text, sizeof(text), "push operands: %d statements, %d preimages, %d taking a push's value\n", push_trees, push_preimages, push_wrong);
  say(text);
  snprintf(text, sizeof(text), "element bits: %d printed, %d without the element's cast address\n", element_bits_seen, element_bits_wrong);
  say(text);
  if ( expect_name("element_bits") && !element_bits_seen )
    ++wrong;
  snprintf(text, sizeof(text), "narrowing casts: %d printed, %d without the source's cast\n", narrow_casts, narrow_casts_wrong);
  say(text);
  if ( expect_name("narrow_cast") && !narrow_casts )
    ++wrong, say("WRONG NARROW CAST: no argument or assignment with the expected cast\n");
  snprintf(text, sizeof(text), "temporary constants: %d in an address register's place, %d of another class\n", temp_constants, temp_constants_wrong);
  say(text);
  if ( expect_name("temp_pointer_constant") && !temp_constants )
    ++wrong, say("WRONG TEMPORARY CONSTANT: none pushed or indexed\n");
  snprintf(text, sizeof(text), "pointer assignments: %d printed, %d with the index scaled\n", pointer_assigns, pointer_assigns_wrong);
  say(text);
  if ( expect_text("pointer_assign") && !pointer_assigns )
    ++wrong, say("WRONG POINTER ASSIGNMENT: no pointer advanced by an integer\n");
  snprintf(text, sizeof(text), "postfix conditions: %d tested, %d not printed as the input's\n", postfix_conditions, postfix_conditions_wrong);
  say(text);
  snprintf(text, sizeof(text), "compared pointers: %d printed, %d not as the input's\n", compared_pointers, compared_pointers_wrong);
  say(text);
  if ( (expect_name("compared_pointer") || expect_name("high_part_read")) && !compared_pointers )
    ++wrong, say("WRONG COMPARED POINTER: no condition compares it\n");
  if ( expect_name("postfix_condition") && !postfix_conditions )
    ++wrong, say("WRONG POSTFIX CONDITION: no post-decrement tested\n");
  if ( expect_name("unsigned_immediate") && !unsigned_stores )
    ++wrong, say("WRONG UNSIGNED IMMEDIATE: no store of the expected variable spelled signed\n");
  if ( wrong )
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
  /* These checks print parser syntax, including its explicit cast markers. */
  inv_inst_tree_of_node_keep_flag4 = expect_name("front_statement") != 0 || expect_name("front_device") != 0 || expect_name("front_layout") != 0;
  read_device_lvalues();
  {
    extern int inv_debug;
    inv_debug = getenv("RK_GEN_DEBUG") != 0;   /* (diagnostics: the links' generation notes) */
  }
  string_prepass(argv[1], argv[2], envp);
  compile[0] = "cc68000";
  compile[1] = argv[1];
  compile[2] = argv[2];
  return named_sds_main(3, compile, envp);
}
