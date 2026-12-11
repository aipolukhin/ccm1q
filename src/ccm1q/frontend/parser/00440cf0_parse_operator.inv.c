/* The front end's expression parser inverted: a function's trees and statements as C
   text the parser reads back into the same trees.

   parse_expression (00441093) -> parse_nested (00440ca1) -> parse_operator (00440cf0):
   operands from parse_unary (00440648: prefix operators by token; the primaries,
   postfix operators, calls, subscripts, members and casts in 0043e553), binary
   operators by the table DAT_004a6750 (per token its priority and node opcode; priority
   2 the assignments, right to left), && and || as make_conditional(a, !!b, 0) /
   make_conditional(a, 1, !!b), ?: at priority 4, the comma at 1.  A variable is read as
   its address with a pending indirection (apply_pending_indirection 004405c0); implicit
   conversions are the builders' (an explicit cast marks its node 0x100); a member
   access (0043e553: the base retyped to a pointer to kind 0, the member's offset a
   constant typed a pointer to the member's type, construct_72, the indirection) folds
   nested members into one offset.

   So a tree prints by its root: an assignment or binary node as its operator between its
   operands (an implicit conversion of an operand dropped: the builder makes it again), a
   conditional as ?: (|| and && by their constant arms), an indirection as the variable,
   member or pointer it reads, a cast (flag 0x100) with its type, a constant as a literal,
   a call as callee(arguments) (the pushes in reverse order, promotions dropped).  The
   types print from their headers (kind byte: 0x80 volatile, 0x40 const, 0x20 unsigned,
   the low nibble 1 void .. 8 long double, 9 enum, 10 struct, 11 bit field, 12 union;
   derivations outermost first: 2 function, 3 array, else a pointer with 1 const and 2
   volatile), a tagged type by a typedef of it from the identifier table (class 99).
   Every function's text is checked by recompiling (recompile_check.py). */
#include "ccm1q_raw.h"
#include "inverse.h"

int lib_sprintf(char *buffer, const char *format, ...) __asm__("_sprintf");
extern int identifier_buckets[256] __asm__("DAT_004bc820");
extern unsigned int __cdecl struct_descriptor(InvType *type_header) __asm__("FUN_00486495");
extern int __cdecl derivation_kind_at(const InvType *type_header, int index) __asm__("FUN_0048572d");
extern int return_in_memory __asm__("DAT_004bd68c");

typedef struct
{
  char *out;
  int size, n, error;
} CText;

/* Whitespace provenance from parse_operator 00440cf0's printed tokens, not a
 * parser of generated C (known-C trace layout-trace-v1.txt: 1..122). The flat
 * expression/protocol stays unchanged. Only the private display rows receive
 * soft spaces (ASCII 31, impossible in the printer's escaped C literals). */
static char *c_layout_active, *c_layout_flat;
static int *c_layout_break, c_layout_breaks, c_layout_size, c_layout_capacity;

/* A space emitted at an expression boundary. O(1) amortized, O(breaks) memory. */
static void c_soft(CText *t)
{
  if ( t->out != c_layout_active || !t->n || t->out[t->n - 1] != ' ' )
    return;
  if ( c_layout_breaks && c_layout_break[c_layout_breaks - 1] == t->n - 1 )
    return;
  if ( c_layout_breaks == c_layout_size )
  {
    c_layout_size = c_layout_size ? c_layout_size * 2 : 32;
    c_layout_break = realloc(c_layout_break, sizeof(*c_layout_break) * (unsigned int)c_layout_size);
  }
  c_layout_break[c_layout_breaks++] = t->n - 1;
}

/* Attach the last printed expression's break positions to its exact suffix in
 * a private row. No C parsing; caller owns result. O(row + breaks), O(row). */
char *inv_parse_operator_c_layout_mark(const char *row)
{
  int n = (int)strlen(row), len = c_layout_flat ? (int)strlen(c_layout_flat) : 0, k;
  char *out = strdup(row);
  if ( inv_rules_off("print_c_layout") || !len || len > n || memcmp(row + n - len, c_layout_flat, (unsigned int)len) )
    return out;
  for ( k = 0; k < c_layout_breaks; ++k )
    if ( c_layout_break[k] >= 0 && c_layout_break[k] < len && out[n - len + c_layout_break[k]] == ' ' )
      out[n - len + c_layout_break[k]] = 31;
  return out;
}

/* Display wrapping at provided token spaces only: rightmost permitted space
 * within width, an indivisible token retained whole if longer. This is a line
 * layout decision, never an instruction/semantic partition or candidate search.
 * O(text + emitted indentation) time/memory; caller owns result. */
char *inv_parse_operator_c_layout(const char *row, int width)
{
  int n = (int)strlen(row), indent = (int)strspn(row, " ") + 4, soft = 0, k, start = 0, at = 0, continuation = 0;
  char *out;
  for ( k = 0; k < n; ++k )
    soft += row[k] == 31;
  out = malloc((unsigned int)(n + (indent + 1) * soft + 1));
  while ( start < n )
  {
    int limit = width - (continuation ? indent : 0), last = -1, cut = n, end;
    if ( limit < 1 )
      limit = 1;
    for ( k = start; k < n; ++k )
    {
      if ( row[k] == 31 )
      {
        if ( k - start <= limit )
          last = k;
        else
        {
          cut = last >= start ? last : k;
          break;
        }
      }
      if ( k - start >= limit && last >= start )
      {
        cut = last;
        break;
      }
    }
    end = cut;
    if ( continuation )
      memset(out + at, ' ', (unsigned int)indent), at += indent;
    memcpy(out + at, row + start, (unsigned int)(end - start));
    for ( k = 0; k < end - start; ++k )
      if ( out[at + k] == 31 )
        out[at + k] = ' ';
    at += end - start;
    if ( cut < n )
      out[at++] = '\n';
    start = cut < n ? cut + 1 : n, continuation = 1;
  }
  out[at] = 0;
  return out;
}

/* Append a printed token and retain permitted whitespace boundaries only.
 * O(token) time, O(1) extra memory plus amortized break storage. */
static void c_put(CText *t, const char *s)
{
  int n = (int)strlen(s), room = t->size - t->n - 1, take = n < room ? n : room;
  if ( take > 0 )
    memcpy(t->out + t->n, s, (unsigned int)take), t->n += take;
  if ( n > room )
    t->error = 1;
  t->out[t->n] = 0;
  if ( !strcmp(s, ", ") || !strcmp(s, " || ") || !strcmp(s, " && ") || !strcmp(s, " | ")
       || !strcmp(s, " ? ") || !strcmp(s, " : ") || !strcmp(s, " + ") || !strcmp(s, " - ") )
    c_soft(t);
}

/* the device addresses' names (the core's DEVICES rows: tools/fw/include's headers, the MC68332UM register map and
   symbolic constants from the target declarations), sorted by address; set for the final C only.  An address constant one names prints as
   that name, a macro whose text is the number's own spelling: the SDS preprocessor (ccpreq, cc68000's first pass)
   gives the compiler the same token.  O(n log n) */
static InvDeviceName *device_names, *device_arrays, *device_bits;
static int device_name_count, device_array_count, device_bit_count, device_names_used;

static int by_device_address(const void *a, const void *b)
{
  unsigned int x = ((const InvDeviceName *)a)->address, y = ((const InvDeviceName *)b)->address;
  return (x > y) - (x < y);
}
/* (an entry's kind: 0 a name, 1 an array, 2 a register's bit) */
static int device_kind(const InvDeviceName *d)
{
  return d->reg ? 2 : d->count > 0;
}
/* (the names first, then the arrays, each by address, then the bits by register and value) */
static int by_device_kind(const void *a, const void *b)
{
  const InvDeviceName *x = a, *y = b;
  int k = device_kind(x), j = device_kind(y), r;
  return k != j ? k - j : k == 2 && (r = strcmp(x->reg, y->reg)) ? r : by_device_address(a, b);
}
/* (an address against an array's extent: inside it 0) */
static int by_device_range(const void *key, const void *entry)
{
  unsigned int x = ((const InvDeviceName *)key)->address, b = ((const InvDeviceName *)entry)->address;
  return x < b ? -1 : x - b >= (unsigned int)((const InvDeviceName *)entry)->bytes;
}

/* (the names, the registers' and the addresses', apart from the arrays (`#define TR (*(short (*)[16])0xfffffd20u)`) and the
   registers' bits (`#define SCSR_RDRF (0x40)`): the names and the arrays sorted by address, an array looked up by its
   extent, the bits by register and value.  O(n log n)) */
void inv_parse_operator_device_names(InvDeviceName *names, int n)
{
  int k = 0, a;
  if ( n > 0 )
    qsort(names, (unsigned int)n, sizeof(*names), by_device_kind);
  while ( k < n && !device_kind(&names[k]) )
    ++k;
  for ( a = k; a < n && device_kind(&names[a]) == 1; ++a )
    ;
  device_names = names, device_name_count = k, device_names_used = 0;
  device_arrays = names + k, device_array_count = a - k;
  device_bits = names + a, device_bit_count = n > a ? n - a : 0;
}

/* (a register's bit of a value: its entry, 0 none.  O(log bits)) */
static const InvDeviceName *device_bit(const char *reg, unsigned int value)
{
  InvDeviceName key;
  key.reg = reg, key.address = value, key.count = 0;
  return device_bit_count ? bsearch(&key, device_bits, (unsigned int)device_bit_count, sizeof(key), by_device_kind) : 0;
}

/* (the device array holding an address, 0 none; switch print_device_array.  O(log arrays)) */
static const InvDeviceName *device_array(unsigned int address)
{
  InvDeviceName key;
  key.address = address;
  return device_array_count && !inv_rules_off("print_device_array")
         ? bsearch(&key, device_arrays, (unsigned int)device_array_count, sizeof(key), by_device_range) : 0;
}

int inv_parse_operator_device_names_used(void)
{
  return device_names_used;
}

/* (an address a device header declares a register's lvalue at, `#define SCSR (*(short *)0xfffffc0cu)`: its name's entry,
   else 0; switch print_device_lvalue.  O(log names)) */
static const InvDeviceName *device_lvalue(unsigned int address)
{
  InvDeviceName key;
  const InvDeviceName *hit;
  key.address = address;
  hit = device_name_count ? bsearch(&key, device_names, (unsigned int)device_name_count, sizeof(key), by_device_address) : 0;
  return hit && hit->type && !inv_rules_off("print_device_lvalue") ? hit : 0;
}

/* an address constant as an unsigned literal: its device's name, else "0x%xu"; under a pointer's cast (pointer) a
   register's lvalue name as its address, `(signed char *) &SPCR1` (the preprocessor's `&(*(short *)0xfffffc1au)`: the
   operand of & an indirection, its address the pointer itself, one tree with `(signed char *) 0xfffffc1au`), as an
   integer the number (`&SPCR1` would be a pointer's).  O(log names) */
static void c_address(CText *t, unsigned int address, int pointer)
{
  char x[16];
  InvDeviceName key;
  const InvDeviceName *hit;
  key.address = address;
  hit = device_name_count ? bsearch(&key, device_names, (unsigned int)device_name_count, sizeof(key), by_device_address) : 0;
  if ( hit && (!hit->type || inv_rules_off("print_device_lvalue")) )
  {
    ++device_names_used;
    c_put(t, hit->name);
    return;
  }
  if ( hit && pointer )
  {
    ++device_names_used;
    c_put(t, "&"), c_put(t, hit->name);
    return;
  }
  /* (an int literal's address as the unsigned one's: the cast to the pointer retypes the constant, one tree (traced:
     the original compiler trace analysis/phase12/traces/address-constant-v1.txt: (CONST:10000 983040)
     each); its digits upper case as the other hex literals, switch print_address_hex) */
  lib_sprintf(x, address <= 0x7fffffffu && !inv_rules_off("print_address_hex") ? "0x%X" : "0x%xu", address);
  c_put(t, x);
}

static void c_fail(CText *t, const char *why)
{
  if ( !t->error )
  {
    c_put(t, "/*?");
    c_put(t, why);
    c_put(t, "*/");
  }
  t->error = 1;
}

/* ---------- types ---------- */

extern int *__cdecl next_member_record(int *cursor, const int *start) __asm__("FUN_00486f3a");

/* a descriptor's members in order (next_member_record: a nested record's definition,
   classes 114 .. 115, skipped) */
static int next_member(int record)
{
  int cursor = record;
  next_member_record(&cursor, &cursor);
  return cursor;
}

static int first_member(unsigned int descriptor)
{
  return descriptor ? next_member((int)descriptor) : 0;
}

/* the type without its derivations (ccm_header_base_step to the end: a tagged type's
   entry follows the derivations in the table; the inline pointer form shares the
   base's table, its other derivations the table's first: ccm_header_base_step 00486a80
   steps an inline index to 0, then one entry a step, so the base at count - 1).  O(1) */
static void base_of(const InvType *type, InvType *out)
{
  *out = *type;
  out->derivation_count = 0;
  out->derivation_index = type->derivation_index >= 0 ? type->derivation_index + type->derivation_count
                                                       : type->derivation_count ? type->derivation_count - 1 : 0;
}

/* the descriptor of a tagged type (struct, union, enum): 00486495's (an incomplete
   declaration's own followed to its definition) */
static unsigned int tag_descriptor(const InvType *type)
{
  InvType copy = *type;
  return struct_descriptor(&copy);
}

/* a name of the tagged base type (its qualifiers aside): a typedef of it (class 99),
   else its tag (class 116) as "struct tag" / "union tag" / "enum tag" */
static const char *typedef_name(const InvType *base)
{
  static char text[300];
  int b, e, pass;
  unsigned int d = tag_descriptor(base);
  for ( pass = 0; pass < 2; ++pass )
    for ( b = 0; b < 251; ++b )
      for ( e = identifier_buckets[b]; e; e = *(int *)(e + 32) )
      {
        const InvType *t = (const InvType *)(e + 24);
        if ( *(signed char *)(e + 20) != (pass ? 116 : 99) || *(int *)(e + 12) || t->derivation_count
             || (t->kind_qualifiers & 0x0f) != (base->kind_qualifiers & 0x0f) || (t->kind_qualifiers & 0x0f) < 9 )
          continue;
        if ( tag_descriptor(t) != d )
          continue;
        if ( !pass )
          return (const char *)(e + 48);
        lib_sprintf(text, "%s %s", (t->kind_qualifiers & 0x0f) == 12 ? "union" : (t->kind_qualifiers & 0x0f) == 9 ? "enum" : "struct",
                    (const char *)(e + 48));
        return text;
      }
  return 0;
}

int write(int fd, const void *buffer, unsigned int size);
char *getenv(const char *name);
static void c_type(CText *t, const InvType *type, const char *declarator);
static void c_debug_tag(const InvType *base)
{
  char text[300];
  int n = lib_sprintf(text, "TAG want kind %x count %d index %d table %x desc %x\n", base->kind_qualifiers, base->derivation_count,
                      base->derivation_index, (unsigned int)base->derivation_table, tag_descriptor(base)), b, e;
  write(2, text, n);
  for ( b = 0; b < 251; ++b )
    for ( e = identifier_buckets[b]; e; e = *(int *)(e + 32) )
    {
      const InvType *t = (const InvType *)(e + 24);
      const char *name = (const char *)(e + 48);
      if ( name[0] == 'c' && name[1] == 'g' && name[2] == '5' && name[3] == '_' && name[4] == 'd' && name[5] == 'u' && (t->kind_qualifiers & 15) >= 9 && !t->derivation_count )
      {
        n = lib_sprintf(text, "  %s class %d num %d kind %x count %d index %d table %x desc %x\n", *(int *)(e + 12) ? "#" : name,
                        *(signed char *)(e + 20), *(int *)(e + 12), t->kind_qualifiers, t->derivation_count, t->derivation_index,
                        (unsigned int)t->derivation_table, t->derivation_count ? 0 : tag_descriptor(t));
        write(2, text, n);
      }
    }
}

/* a type's base as C text: its qualifiers, `unsigned` or (a char's) `signed`, the base's name or its tag.  O(the tag's
   members) */
static void c_base_type(CText *t, const InvType *type)
{
  int k = type->kind_qualifiers, base = k & 0x0f;
  static const char *names[] = {"?0", "void", "char", "short", "int", "long", "float", "double", "long double"};
  if ( k & 0x80 )
    c_put(t, "volatile ");
  if ( k & 0x40 )
    c_put(t, "const ");
  if ( base >= 9 )
  {
    InvType plain;
    const char *name;
    base_of(type, &plain);
    name = typedef_name(&plain);
    if ( name )
      c_put(t, name);
    else if ( (base == 10 || base == 12) && (((const unsigned char *)tag_descriptor(&plain))[8] & 0x40) )
    {
      /* a tagged structure or union: the tag its descriptor carries (flag 0x40, the text at +0x30, as
         complete_struct_descriptor 004864ef reports it) */
      c_put(t, base == 12 ? "union " : "struct ");
      c_put(t, (const char *)tag_descriptor(&plain) + 0x30);
    }
    else if ( base == 10 || base == 12 )
    {
      /* an anonymous structure or union: its definition (the descriptor's members) */
      int r;
      c_put(t, base == 12 ? "union { " : "struct { ");
      for ( r = first_member(tag_descriptor(&plain)); r; r = next_member(r) )
        if ( *(signed char *)(r + 20) == 98 )
        {
          c_type(t, (const InvType *)(r + 24), (const char *)(r + 48));
          c_put(t, "; ");
        }
      c_put(t, "}");
    }
    else
    {
      if ( getenv("INV_C_DEBUG") )
        c_debug_tag(&plain);
      c_fail(t, "untyped tag");
    }
    return;
  }
  if ( (k & 0x20) && base >= 2 && base <= 5 )
    c_put(t, "unsigned ");
  else if ( !(k & 0x10) && base >= 2 && base <= 5 && (base == 2 || inv_rules_off("print_signed_keyword_char")) )
    c_put(t, "signed ");          /* parse_type_specifiers: 0x10 is "no signedness keyword"; a short's, an int's and a
                                     long's `signed` only spelling (C90 6.5.2: the same type), a plain char's sign the
                                     options': printed for a char alone (traced: the original compiler trace
                                     analysis/phase12/traces/signed-spelling-v1.txt: (int) / (signed int), (short) /
                                     (signed short), (long) / (signed long) casts one code each) */
  c_put(t, names[base]);
}

/* the type below d derivations (ccm_header_base_step 00486a80 d times: an inline index 0
   after the first step, one entry more each next).  O(1) */
static void type_below(const InvType *type, int d, InvType *out)
{
  *out = *type;
  out->derivation_count = type->derivation_count - d;
  out->derivation_index = type->derivation_index >= 0 ? type->derivation_index + d : (d ? d - 1 : type->derivation_index);
}

/* an array's element count: its derivation's payload (sizeof_units: its size) over the
   element's size */
static int array_count(const InvType *type, int d)
{
  InvType below, element;
  int size, payload;
  type_below(type, d, &below);
  payload = ((const unsigned int *)below.derivation_table)[2 * below.derivation_index + 1];
  type_below(type, d + 1, &element);
  size = inv_backend_type_size_bytes_quiet(&element);
  return size ? payload / size : 0;
}

/* type text with a declarator (an abstract one: "") */
static void c_type(CText *t, const InvType *type, const char *declarator)
{
  char inner[512], next[600];
  int d;
  lib_sprintf(inner, "%s", declarator);
  for ( d = 0; d < type->derivation_count; ++d )
  {
    int kind = derivation_kind_at(type, d);
    if ( kind == 2 )
      lib_sprintf(next, "(%s)()", inner);
    else if ( kind == 3 )
    {
      int count = type->derivation_index >= 0 ? array_count(type, d) : 0;
      if ( count )
        lib_sprintf(next, inner[0] == '*' ? "(%s)[%d]" : "%s[%d]", inner, count);
      else
        lib_sprintf(next, inner[0] == '*' ? "(%s)[]" : "%s[]", inner);
    }
    else
      lib_sprintf(next, "*%s%s%s", kind & 2 ? " volatile " : "", kind & 1 ? " const " : "", inner);
    lib_sprintf(inner, "%s", next);
  }
  c_base_type(t, type);
  if ( inner[0] )
  {
    c_put(t, " ");
    c_put(t, inner);
  }
}

/* a pointer to the type, as an abstract cast type */
static void c_pointer_to_text(CText *t, const InvType *type)
{
  char inner[8];
  InvType copy = *type;
  /* the type with one more derivation, printed: its text with "*" as declarator */
  lib_sprintf(inner, "*");
  if ( !copy.derivation_count )
  {
    c_base_type(t, &copy);
    c_put(t, " *");
    return;
  }
  c_type(t, &copy, inner);
}

/* ---------- expressions ---------- */

#define NODE(p) ((InvNode *)(p))

/* temporaries of the statement being printed: a struct-valued call's result variable
   and the call it holds (the call builder's hoisted assignment) */
static int c_temp_entry[32], c_temp_count;
static InvNode *c_temp_value[32];

/* mkinter (00455682)'s temporaries: "_t_<n>", class 96, flags 0x40010a */
/* postfix increments of the statement being printed (make_increment: the variable's
   v += 1 / v += -1 a pending side effect, emitted after the expression): printed v++ /
   v-- at the variable's first read */
static int c_post_entry[8], c_post_delta[8], c_post_used[8], c_post_count;
/* (the statement's root being printed, its value unread: inv_parse_operator_c_statement's) */
static InvNode *c_statement_root;
/* (the left operand of the assignment being printed: an lvalue, no cast) */
static InvNode *c_lvalue;
/* (the type of the narrowing cast whose operand is being printed, through the nodes it narrows by their operands; 0
   none: print_narrowed_operands) */
static const InvType *c_narrowing;
static const InvType *c_store_narrowing;   /* (a short assignment's final width, only through 00489c3c's operands) */
/* (an unsigned int constant whose binary operation's other operand is an unsigned int: printed with no suffix,
   print_unsigned_bare) */
static InvNode *c_bare_unsigned;
static InvNode *c_unsigned_store;   /* (a constant stored to an unsigned char or short: print_unsigned_store) */
/* (the node printed as a truth, its value only tested: a conditional expression's condition, an && or ||'s operand,
   a !'s operand; and a narrowed read an AND of a low mask tests there: print_truth_narrow_and) */
static InvNode *c_truth_node, *c_truth_read;
static int c_member_bare;   /* (c_member's narrowed read printed without its cast: the truth's AND's read) */
/* (whether a node is an unsigned int and not a pointer.  O(1)) */
static int unsigned_int(const InvNode *n)
{
  return !n->type.derivation_count && (n->type.kind_qualifiers & 0x20) && ((n->type.kind_qualifiers & 0x0f) == 4 || (n->type.kind_qualifiers & 0x0f) == 5);
}

static int c_postfix_take(int entry)
{
  int k;
  for ( k = 0; k < c_post_count; ++k )
    if ( c_post_entry[k] == entry && !c_post_used[k] )
      return c_post_used[k] = 1, c_post_delta[k];
  return 0;
}

static int is_temporary(int entry)
{
  return entry && (*(int *)(entry + 8) & 0x400000) && *(signed char *)(entry + 20) == 96;
}

static InvNode *temporary_value(int entry)
{
  int k;
  for ( k = 0; k < c_temp_count; ++k )
    if ( c_temp_entry[k] == entry )
      return c_temp_value[k];
  return 0;
}

static void c_expr(CText *t, InvNode *n, int priority);

/* an operand without the conversion its builder adds */
static InvNode *implicit_stripped(InvNode *n)
{
  while ( n && n->opcode_0a == OP_CONVERT && !(n->flags_08 & 0x100) )
    n = NODE(n->left_1c);
  return n;
}

/* a binary operator's text and its priority, 0 none.  O(1) */
static const char *binary_text(int op, int *priority)
{
  switch ( op )
  {
    case OP_ASSIGN: *priority = 2; return "=";
    case OP_ADD_ASSIGN: *priority = 2; return "+=";
    case OP_SUB_ASSIGN: *priority = 2; return "-=";
    case OP_MUL_ASSIGN: *priority = 2; return "*=";
    case OP_DIV_ASSIGN: *priority = 2; return "/=";
    case OP_MOD_ASSIGN: *priority = 2; return "%=";
    case OP_RSHIFT_ASSIGN: *priority = 2; return ">>=";
    case OP_LSHIFT_ASSIGN: *priority = 2; return "<<=";
    case OP_AND_ASSIGN: *priority = 2; return "&=";
    case OP_XOR_ASSIGN: *priority = 2; return "^=";
    case OP_OR_ASSIGN: *priority = 2; return "|=";
    case OP_COMMA: *priority = 1; return ",";
    case OP_ADD: *priority = 13; return "+";
    case OP_SUB: *priority = 13; return "-";
    case OP_MUL: *priority = 14; return "*";
    case OP_MUL_BYTES:
    case OP_MUL_WORDS: *priority = 14; return inv_rules_off("print_mul_words") ? 0 : "*";   /* (ccm1q_construct_74 0040d7ed at 84-125: the parser's `*` of operands
                                                         holding half the type's width, make_node(77 / 76) of their
                                                         conversions; printed stripped of them) */
    case OP_DIV: *priority = 14; return "/";
    case OP_MOD: *priority = 14; return "%";
    case OP_RSHIFT: *priority = 12; return ">>";
    case OP_LSHIFT: *priority = 12; return "<<";
    case OP_AND: *priority = 9; return "&";
    case OP_XOR: *priority = 8; return "^";
    case OP_OR: *priority = 7; return "|";
    case OP_EQ: *priority = 10; return "==";
    case OP_NE: *priority = 10; return "!=";
    case OP_LT: *priority = 11; return "<";
    case OP_GT: *priority = 11; return ">";
    case OP_LE: *priority = 11; return "<=";
    case OP_GE: *priority = 11; return ">=";
    default: return 0;
  }
}

static int is_pointer_type(const InvType *type)
{
  int k;
  if ( !type->derivation_count )
    return 0;
  k = derivation_kind_at(type, 0);
  return k != 2 && k != 3;
}

/* whether a cast printed at an operand's priority needs no parentheses of its own: a cast's operand is
   parse_unary_value 004405fd's (parse_postfix_expression 0043e553 at 693-698), a unary expression, the postfix operators
   binding first, so the cast binds as a unary operator: below a unary operand's priority (15, a postfix operator's base
   or a unary's operand, kept parenthesized) it stands alone, `x = (int) f`, `(int) a < 2` (traced:
   the original compiler trace analysis/phase12/traces/cast-bare-v1.txt; switch print_cast_bare).  O(1) */
static int cast_bare(int priority)
{
  return priority <= 14 && !inv_rules_off("print_cast_bare");
}

/* the type a pointer type points to */
static void pointee(const InvType *p, InvType *out)
{
  *out = *p;
  out->derivation_count = p->derivation_count - 1;
  out->derivation_index = p->derivation_index >= 0 ? p->derivation_index + 1 : 0;
}

static int same_type(const InvType *a, const InvType *b)
{
  int d;
  if ( a->kind_qualifiers != b->kind_qualifiers || a->derivation_count != b->derivation_count )
    return 0;
  for ( d = 0; d < a->derivation_count; ++d )
    if ( derivation_kind_at(a, d) != derivation_kind_at(b, d) )
      return 0;
  if ( (a->kind_qualifiers & 0x0f) >= 9 )
  {
    InvType x, y;
    base_of(a, &x), base_of(b, &y);
    return tag_descriptor(&x) == tag_descriptor(&y);
  }
  return 1;
}

/* a member path of a struct or union type at the offset whose type is `want`: ".a.b";
   `address`: an array member whose elements are `want` too (it decays); path_is_array
   tells which */
static int path_is_array, path_any_qualifiers;

/* (two types C spells alike: equal but for parse_type_specifiers' 0x10 (no signedness keyword) on a short, an int or a
   long: `signed int` and `int` one type, a plain char's signedness the options'.  O(derivations)) */
static int same_c_type(const InvType *a, const InvType *b)
{
  InvType x = *a;
  int base = a->kind_qualifiers & 0x0f;
  if ( !a->derivation_count && base >= 3 && base <= 5 && !(a->kind_qualifiers & 0x20) && !(b->kind_qualifiers & 0x20) )
    x.kind_qualifiers = (unsigned char)((a->kind_qualifiers & ~0x10) | (b->kind_qualifiers & 0x10));
  return same_type(&x, b);
}
/* equal but for the outermost derivation's qualifier bits (add_type_qualifier puts a
   structure's qualifiers there on a derived member) */
static int same_type_outer_qualifiers(const InvType *a, const InvType *b)
{
  int d;
  if ( !a->derivation_count || a->kind_qualifiers != b->kind_qualifiers || a->derivation_count != b->derivation_count )
    return 0;
  if ( (derivation_kind_at(a, 0) & ~3) != (derivation_kind_at(b, 0) & ~3) )
    return 0;
  for ( d = 1; d < a->derivation_count; ++d )
    if ( derivation_kind_at(a, d) != derivation_kind_at(b, d) )
      return 0;
  return 1;
}

static int member_types_match(const InvType *member, const InvType *want)
{
  InvType a, b;
  if ( same_type(member, want) || same_type_outer_qualifiers(member, want) )
    return 1;
  if ( !path_any_qualifiers )
    return 0;
  a = *member, b = *want;
  a.kind_qualifiers &= 0x3f, b.kind_qualifiers &= 0x3f;
  return same_type(&a, &b);
}
static int member_path(const InvType *type, int offset, const InvType *want, char *out, int depth, int address)
{
  unsigned int d;
  int r, qualifiers = type->kind_qualifiers & 0xc0;
  if ( depth > 6 || type->derivation_count || ((type->kind_qualifiers & 0x0f) != 10 && (type->kind_qualifiers & 0x0f) != 12) )
    return 0;
  d = tag_descriptor(type);
  /* this level's members first (a union's members share offsets), then within them */
  for ( r = first_member(d); r; r = next_member(r) )
  {
    InvType mt = *(const InvType *)(r + 24);
    int mo = *(int *)(r + 4);
    if ( *(signed char *)(r + 20) != 98 || mo != offset )
      continue;
    if ( !mt.derivation_count )
      mt.kind_qualifiers |= qualifiers;      /* the access adds the structure's qualifiers */
    lib_sprintf(out, ".%s", (const char *)(r + 48));
    if ( member_types_match(&mt, want) )
      return path_is_array = 0, 1;
    if ( address && mt.derivation_count && derivation_kind_at(&mt, 0) == 3 )
    {
      InvType element;
      pointee(&mt, &element);
      if ( member_types_match(&element, want) )
        return path_is_array = 1, 1;
    }
  }
  for ( r = first_member(d); r; r = next_member(r) )
  {
    InvType mt = *(const InvType *)(r + 24);
    int mo = *(int *)(r + 4), n;
    if ( *(signed char *)(r + 20) != 98 || mo > offset || mt.derivation_count
         || ((mt.kind_qualifiers & 0x0f) != 10 && (mt.kind_qualifiers & 0x0f) != 12) || tag_descriptor(&mt) == d )
      continue;
    if ( !mt.derivation_count )
      mt.kind_qualifiers |= qualifiers;
    n = lib_sprintf(out, ".%s", (const char *)(r + 48));
    if ( member_path(&mt, offset - mo, want, out + n, depth + 1, address) )
      return 1;
  }
  return 0;
}

static int member_path_any(const InvType *type, int offset, const InvType *want, char *out, int address, int cast)
{
  int r;
  path_any_qualifiers = 0;
  if ( member_path(type, offset, want, out, 0, address) )
    return 1;
  if ( cast )
    return 0;
  path_any_qualifiers = 1;
  r = member_path(type, offset, want, out, 0, address);
  path_any_qualifiers = 0;
  return r;
}

/* A scalar member whose low part (low_part_offset: big-endian, the last bytes)
   has want's size and offset. Keep its nominal type, including inherited
   qualifiers. O(type members) time, O(type nesting + path length) memory. */
static int narrowed_member(const InvType *type, int offset, const InvType *want, char *out, int depth, InvType *source)
{
  unsigned int d;
  int r, size = inv_backend_type_size_bytes_quiet(want);
  if ( depth > 6 || type->derivation_count || ((type->kind_qualifiers & 0x0f) != 10 && (type->kind_qualifiers & 0x0f) != 12) )
    return 0;
  d = tag_descriptor(type);
  for ( r = first_member(d); r; r = next_member(r) )
  {
    InvType qualified = *(const InvType *)(r + 24);
    const InvType *mt = &qualified;
    int mo = *(int *)(r + 4), ms, n, base;
    if ( *(signed char *)(r + 20) != 98 || mo > offset )
      continue;
    if ( !mt->derivation_count )
      qualified.kind_qualifiers |= type->kind_qualifiers & 0xc0;
    ms = inv_backend_type_size_bytes_quiet(mt);
    if ( offset >= mo + ms )
      continue;
    n = lib_sprintf(out, ".%s", (const char *)(r + 48));
    base = mt->kind_qualifiers & 0x0f;
    if ( !mt->derivation_count && base >= 2 && base <= 5 && ms > size && mo + ms - size == offset )
      return *source = *mt, 1;
    if ( (base == 10 || base == 12) && !mt->derivation_count && tag_descriptor(mt) != d && narrowed_member(mt, offset - mo, want, out + n, depth + 1, source) )
      return 1;
  }
  return 0;
}

/* an array member holding the offset (its elements dividing it): ".m" and the index */
static int array_member_at(const InvType *type, int offset, char *out, int *index, InvType *element, int depth)
{
  unsigned int d;
  int r;
  if ( depth > 6 || type->derivation_count || ((type->kind_qualifiers & 0x0f) != 10 && (type->kind_qualifiers & 0x0f) != 12) )
    return 0;
  d = tag_descriptor(type);
  for ( r = first_member(d); r; r = next_member(r) )
  {
    const InvType *mt = (const InvType *)(r + 24);
    int mo = *(int *)(r + 4), n, size;
    if ( *(signed char *)(r + 20) != 98 || mo > offset )
      continue;
    size = inv_backend_type_size_bytes_quiet(mt);
    if ( offset >= mo + size )
      continue;
    n = lib_sprintf(out, ".%s", (const char *)(r + 48));
    if ( mt->derivation_count && derivation_kind_at(mt, 0) == 3 )
    {
      int es;
      pointee(mt, element);
      element->kind_qualifiers |= type->kind_qualifiers & 0xc0;
      es = inv_backend_type_size_bytes_quiet(element);
      if ( es > 0 && !((offset - mo) % es) )
        return *index = (offset - mo) / es, 1;
    }
    if ( array_member_at(mt, offset - mo, out + n, index, element, depth + 1) )
      return 1;
  }
  return 0;
}

/* (the sizes by sizeof_units 0048656a: backend_type_size_bytes 004866cd's value without its diagnostic for a zero size,
   a function's or an incomplete type's: no scalar there) */
extern int __cdecl sizeof_units_scalar(const InvType *type) __asm__("FUN_0048656a");
/* the scalar an access of `size` bytes at `offset` into an object of `type` reads (parse_postfix_expression 0043e553:
   a member access types it the member's, a subscript the element's; the structure's qualifiers added to its
   members): 1 and *out, else 0 (no scalar of that size there) */
int inv_parse_operator_c_scalar_at(const InvType *type, int offset, int size, InvType *out)
{
  int base = type->kind_qualifiers & 0x0f;
  if ( type->derivation_count && derivation_kind_at(type, 0) == 3 )
  {
    InvType element;
    int es;
    pointee(type, &element);
    element.kind_qualifiers |= type->kind_qualifiers & 0xc0;
    es = sizeof_units_scalar(&element);
    return es > 0 && offset >= 0 && inv_parse_operator_c_scalar_at(&element, offset % es, size, out);
  }
  if ( !type->derivation_count && (base == 10 || base == 12) )
  {
    unsigned int d = tag_descriptor(type);
    int r;
    for ( r = first_member(d); r; r = next_member(r) )
    {
      InvType mt = *(const InvType *)(r + 24);
      int mo = *(int *)(r + 4);
      if ( *(signed char *)(r + 20) != 98 || mo > offset || offset >= mo + sizeof_units_scalar(&mt) )
        continue;
      if ( !mt.derivation_count )
        mt.kind_qualifiers |= type->kind_qualifiers & 0xc0;
      if ( inv_parse_operator_c_scalar_at(&mt, offset - mo, size, out) )
        return 1;
    }
    return 0;
  }
  if ( offset || sizeof_units_scalar(type) != size )
    return 0;
  *out = *type;
  return 1;
}

/* whether the front end types an access at `offset` into an object of `type` as `want`
   without a cast: the object itself at 0, an array's element, a member (the member
   paths, an array member's element) */
int inv_parse_operator_c_typed_at(const InvType *type, int offset, const InvType *want)
{
  static char path[512];
  InvType element;
  int index, es;
  if ( !offset && (same_type(type, want) || same_type_outer_qualifiers(type, want)) )
    return 1;
  if ( type->derivation_count && derivation_kind_at(type, 0) == 3 )
  {
    pointee(type, &element);
    es = inv_backend_type_size_bytes_quiet(&element);
    return es > 0 && !(offset % es) && inv_parse_operator_c_typed_at(&element, 0, want);
  }
  if ( member_path_any(type, offset, want, path, 1, 0) )
    return 1;
  return array_member_at(type, offset, path, &index, &element, 0) && inv_parse_operator_c_typed_at(&element, 0, want);
}

/* a structure type of the TU with a member of the type (its qualifiers aside: the cast
   adds them): its name, the member's name and offset.  A member access on a cast
   address folds into one constant typed a pointer to the member (make_member_offset_
   constant's inline form); which structure it was is gone, any such one is a preimage */
static int structure_with_member(const InvType *want, const char **type_name, const char **member, int *offset)
{
  int b, e;
  for ( b = 0; b < 251; ++b )
    for ( e = identifier_buckets[b]; e; e = *(int *)(e + 32) )
    {
      const InvType *st = (const InvType *)(e + 24);
      int r, k = st->kind_qualifiers & 0x0f;
      if ( *(signed char *)(e + 20) != 99 || *(int *)(e + 12) || st->derivation_count || (k != 10 && k != 12) )
        continue;
      for ( r = first_member(tag_descriptor(st)); r; r = next_member(r) )
      {
        InvType mt = *(const InvType *)(r + 24);
        if ( *(signed char *)(r + 20) != 98 || mt.derivation_count || (mt.kind_qualifiers & 0x3f) != (want->kind_qualifiers & 0x3f)
             || (mt.kind_qualifiers & 0xc0 & ~want->kind_qualifiers) || !*(int *)(r + 4) )
          continue;     /* (at offset 0 construct_72 would give the base back: p + 0) */
        *type_name = (const char *)(e + 48), *member = (const char *)(r + 48), *offset = *(int *)(r + 4);
        return 1;
      }
    }
  return 0;
}

/* a folded member access on a cast address (an inline pointer type, the cast's flags and
   convert_for_address's pointer class): (*((q S *) (address - offset))).m; `read` its
   value, else its address.  O(the TU's structures' members) */
static int c_folded_member(CText *t, const InvNode *n, int read)
{
  InvType want;
  const char *type_name, *member;
  int offset;
  char x[64];
  if ( n->opcode_0a != OP_CONST || n->type.derivation_count != 1 || n->type.derivation_index != -4 || (n->flags_08 & 0x104) != 0x104
       || n->unknown_2c != 0x0b )
    return 0;
  pointee(&n->type, &want);
  if ( !structure_with_member(&want, &type_name, &member, &offset) || (unsigned int)offset > (unsigned int)n->left_1c )
    return 0;
  c_put(t, read ? "(*((" : "(&(*((");
  if ( want.kind_qualifiers & 0x80 )
    c_put(t, "volatile ");
  if ( want.kind_qualifiers & 0x40 )
    c_put(t, "const ");
  c_put(t, type_name);
  c_put(t, " *) ");
  c_address(t, (unsigned int)n->left_1c - offset, 1);
  lib_sprintf(x, ")).%s%s", member, read ? "" : ")");
  c_put(t, x);
  return 1;
}

/* an address constant's literal: convert_for_address (flag 4) kept the class of what it
   converted at +0x2c: 6 an int literal, 7 an unsigned one, 0x0b a pointer (pointer
   arithmetic, p + 0, after a cast); an unsigned one by its device's name if one has it.  O(log names) */
static void c_address_literal(CText *t, const InvNode *n)
{
  char x[48];
  int cls = (n->flags_08 & 4) ? (int)n->unknown_2c : 7;
  if ( cls == 0x0b )
  {
    c_put(t, "(((char *) "), c_address(t, (unsigned int)n->left_1c, 1), c_put(t, ") + 0)");
    return;
  }
  if ( cls != 6 )
  {
    c_address(t, (unsigned int)n->left_1c, n->type.derivation_count != 0);
    return;
  }
  lib_sprintf(x, "0x%x", (unsigned int)n->left_1c);   /* (an int literal's spelling: no name, its macro's is unsigned) */
  c_put(t, x);
}

/* A floating literal's text is the parser's (parse_postfix_expression 0043e553: convert_decimal_double 00492fd0, then a
   float's narrowing in normalize_constant 004545d9, ccm_narrow_float_encoding 00493705): the decimal text is lost (many
   texts, one value; the compiler's own conversion is not the C library's), so the printed text is read back by those
   functions and must give the words (the original compiler trace  O(the text) */
extern int __cdecl convert_decimal_double_print(unsigned int *result, char **cursor, int left) __asm__("FUN_00492fd0");
extern int __cdecl narrow_float_print(int destination, int source) __asm__("FUN_00493705");
static int literal_reads_back(const char *text, int base, unsigned int high, unsigned int low)
{
  static char copy[64];
  unsigned int words[2] = {0, 0}, narrowed = 0;
  char *cursor = copy;
  int status;
  lib_sprintf(copy, "%s", text);
  status = convert_decimal_double_print(words, &cursor, -1);
  if ( status == 1 || status == -1 )
    return 0;
  if ( base == 6 )
  {
    narrow_float_print((int)&narrowed, (int)words);
    return (cursor[0] == 'f' || cursor[0] == 'F') && !cursor[1] && narrowed == high;
  }
  return !cursor[0] && words[0] == high && words[1] == low;
}

/* a floating constant's text (the literal's text is lost, lossy_rules.md): the shortest "%.*g" that
   convert_decimal_double 00492fd0 (a float's through ccm_narrow_float_encoding 00493705) reads back into the same words,
   6..9 digits for a float, 15..17 for a double; an integral value with its point; a double none of whose 17-digit
   nearest texts reads back (its digits past 17 counted into the exponent, the accumulation rounded on the binary grid)
   the 17-digit neighbours of the nearest, one step at a time out to 16 (the grid's spacing at 17 digits).  The words:
   a float's bits in high, a double's high and low words.  The length, 0 when none reads back (the last text tried in
   x; a NaN's or an infinity's is no number).  O(the texts tried x their length) */
int inv_parse_operator_float_text(unsigned int high, unsigned int low, int base, char *x, int size)
{
  union
  {
    double d;
    unsigned int w[2];
  } v;
  union
  {
    float f;
    unsigned int w;
  } f;
  int precision, read_back = 0;
  if ( size < 64 )
    return 0;
  f.w = high;
  v.w[0] = low, v.w[1] = high;
  for ( precision = base == 6 ? 6 : 15; precision <= (base == 6 ? 9 : 17) && !read_back; ++precision )
  {
    int k, dot = 0;
    if ( base == 6 )
      lib_sprintf(x, "%.*gf", precision, (double)f.f);
    else
      lib_sprintf(x, "%.*g", precision, v.d);
    if ( !(x[0] >= '0' && x[0] <= '9') && x[0] != '-' )
      return 0;
    for ( k = 0; x[k]; ++k )
      if ( x[k] == '.' || x[k] == 'e' || x[k] == 'n' || x[k] == 'i' )
        dot = 1;
    if ( !dot )
    {
      /* an integral value: a double literal needs its point */
      int len = k;
      if ( base == 6 )
        x[len - 1] = 0, lib_sprintf(x + len - 1, ".0f");
      else
        lib_sprintf(x + len, ".0");
    }
    read_back = base == 8 || literal_reads_back(x, base, high, low);
  }
  if ( !read_back && base == 7 && !inv_rules_off("float_text_neighbours") )
  {
    /* (the nearest 17-digit text's mantissa m and exponent e: m +- 1 .. 16 written d.ddddddddddddddddeE) */
    char digits[32], *e;
    unsigned long long m;
    int exponent, step, sign;
    snprintf(digits, sizeof(digits), "%.16e", v.d < 0 ? -v.d : v.d);
    exponent = (int)strtol((e = strchr(digits, 'e')) ? e + 1 : "0", 0, 10);
    m = strtoull(digits, 0, 10) * 10000000000000000ULL + strtoull(digits + 2, 0, 10);
    for ( step = 1; step <= 16 && !read_back; ++step )
      for ( sign = 1; sign >= -1 && !read_back; sign -= 2 )
      {
        unsigned long long n = m + (unsigned long long)(sign * step);
        char mantissa[24];
        snprintf(mantissa, sizeof(mantissa), "%llu", n);
        if ( strlen(mantissa) != 17 )
          continue;
        if ( exponent >= -4 && exponent < 17 )
        {
          /* (%g's fixed form: the point after exponent + 1 digits, trailing zeros of the fraction dropped) */
          char text[64];
          int n = snprintf(text, sizeof(text), "%s", v.d < 0 ? "-" : "");
          if ( exponent < 0 )
            n += snprintf(text + n, sizeof(text) - (unsigned int)n, "0.%.*s%s", -exponent - 1, "0000", mantissa);
          else
            n += snprintf(text + n, sizeof(text) - (unsigned int)n, "%.*s.%s", exponent + 1, mantissa, mantissa + exponent + 1);
          while ( n > 2 && text[n - 1] == '0' && text[n - 2] != '.' )
            text[--n] = 0;
          snprintf(x, (unsigned int)size, "%s", text);
        }
        else
          snprintf(x, (unsigned int)size, "%s%c.%se%+03d", v.d < 0 ? "-" : "", mantissa[0], mantissa + 1, exponent);
        read_back = literal_reads_back(x, base, high, low);
      }
  }
  return read_back ? (int)strlen(x) : 0;
}
/* a constant node as C: an address constant's cast, a folded member, a floating literal (inv_parse_operator_float_text),
   an integer's spelling by its type.  O(the text) */
/* (the constants a bitwise operation takes as its operands (&, |, ^ and their assignments; c_mask_and 1 an AND's, 0
   another's), those a plain char is compared with or assigned (2) and those stored to a device's register (3: hex too),
   mask_constants' before the expression prints: c_constant's hex and characters) */
static InvNode *c_mask_constant[64];
static char c_mask_and[64];
static unsigned char c_mask_bytes[64];
static unsigned int c_mask_register[64];   /* (the device register the mask applies to: its address, 0 none) */
static int c_mask_constants;
static int mask_by_node(const void *a, const void *b)
{
  return *(InvNode *const *)a != *(InvNode *const *)b;
}

/* PLATFORM field schema, shared with the generated C's header. The lexer and
 * make_binary_folded 0040c91a lose names/compositions, make_assignment 0040f033
 * narrows the folded value (register-trace-v3.txt: 1..193). INFERRED spelling;
 * no compiler/firmware function recipes and no trace input. */
typedef struct
{
  const char *reg, *name;
  unsigned int mask, code, unit, scale;
  int zero, force, first, domain;
} CRegisterField;
#define MC68332_FIELD_F(r, n) {#r, #n, n, n, 0, 1, 0, 0, -1, 0},
#define MC68332_FIELD_E(r, m, n, z) {#r, #n, m, n, 0, 1, 0, z, -1, 0},
#define MC68332_FIELD_N(r, n, m, u, s, z, f, a, d) {#r, #n, m, 0xffffffffu, u, s, z, f, a, d},
static CRegisterField c_register_field[] = {
#include "mc68332_fields.h"
};
#undef MC68332_FIELD_F
#undef MC68332_FIELD_E
#undef MC68332_FIELD_N
typedef struct { int domain; unsigned int code; const char *name; } CFieldArgument;
#define MC68332_FIELD_ARG(d, n) {d, n, #n},
static CFieldArgument c_field_argument[] = {
#include "mc68332_fields.h"
};
#undef MC68332_FIELD_ARG
static int c_register_field_sorted;

static int field_by_register(const void *a, const void *b)
{
  return strcmp(((const CRegisterField *)a)->reg, ((const CRegisterField *)b)->reg);
}
static int field_by_mask(const void *a, const void *b)
{
  const CRegisterField *x = a, *y = b;
  int c = field_by_register(a, b);
  return c ? c : x->mask != y->mask ? (x->mask < y->mask) - (x->mask > y->mask) : (x->code > y->code) - (x->code < y->code);
}
static int field_argument_by_code(const void *a, const void *b)
{
  const CFieldArgument *x = a, *y = b;
  return x->domain != y->domain ? x->domain - y->domain : (x->code > y->code) - (x->code < y->code);
}

/* Register's physical view: actual read width, big-endian word high byte or
 * NAME_L low byte. O(name + log devices) time, O(name) memory. */
static int register_view(unsigned int address, int bytes, char *reg, int *shift)
{
  const InvDeviceName *r = device_lvalue(address);
  int len, low, declared;
  if ( !r || bytes < 1 || bytes > 2 )
    return 0;
  declared = strstr(r->type, "char") ? 1 : strstr(r->type, "short") ? 2 : 0;
  if ( !declared || bytes > declared )
    return 0;
  len = (int)strlen(r->name), low = len > 2 && !strcmp(r->name + len - 2, "_L");
  if ( len >= 40 || (low && bytes != 1) )
    return 0;
  snprintf(reg, 40, "%.*s", low ? len - 2 : len, r->name);
  *shift = !low && bytes == 1 && declared == 2 ? 8 : 0;
  return 1;
}

/* Exact field partition, not a search over spellings: every selected field is
 * disjoint and every set bit covered; unknown/reserved values stay numeric.
 * O(log fields + fields of register + text) time after one O(F log F) sort;
 * O(fields of register) memory (at most 32 pieces for a 32-bit value). */
static int c_register_fields(CText *t, unsigned int address, int bytes, unsigned int value, int complement, int assignment)
{
  CRegisterField key, *f, *end = c_register_field + sizeof(c_register_field) / sizeof(c_register_field[0]);
  const CRegisterField *pieces[32];
  unsigned int covered = 0;
  char reg[40], text[128];
  int shift, count = 0, k;
  if ( !value || inv_rules_off("print_register_fields") || !register_view(address, bytes, reg, &shift)
       || (bytes == 1 && value > 255) || (bytes == 2 && value > 65535) )
    return 0;
  if ( !c_register_field_sorted )
  {
    qsort(c_register_field, sizeof(c_register_field) / sizeof(c_register_field[0]), sizeof(c_register_field[0]), field_by_mask);
    qsort(c_field_argument, sizeof(c_field_argument) / sizeof(c_field_argument[0]), sizeof(c_field_argument[0]), field_argument_by_code);
    c_register_field_sorted = 1;
  }
  key.reg = reg;
  f = bsearch(&key, c_register_field, sizeof(c_register_field) / sizeof(c_register_field[0]), sizeof(*f), field_by_register);
  if ( !f )
    return 0;
  while ( f > c_register_field && !strcmp(f[-1].reg, reg) )
    --f;
  value <<= shift;
  for ( ; f < end && !strcmp(f->reg, reg); ++f )
  {
    unsigned int code = value & f->mask;
    if ( (covered & f->mask) || (!code && !(assignment && !complement && f->force)) )
      continue;
    if ( !f->unit && code != f->code )
      continue;
    if ( count == 32 )
      return 0;
    pieces[count++] = f, covered |= f->mask;
  }
  if ( !count || (value & ~covered) )
    return 0;
  if ( complement )
    c_put(t, "~");
  if ( shift || count > 1 )
    c_put(t, "(");
  if ( shift && count > 1 )
    c_put(t, "(");
  for ( k = 0; k < count; ++k )
  {
    f = (CRegisterField *)pieces[k];
    c_put(t, k ? " | " : ""), c_put(t, f->name);
    if ( f->unit )
    {
      CFieldArgument a, *arg;
      unsigned int code = (value & f->mask) / f->unit * f->scale;
      if ( !code && f->zero )
        code = (unsigned int)f->zero;
      c_put(t, "(");
      if ( f->first >= 0 )
        snprintf(text, sizeof(text), "%d, ", f->first), c_put(t, text);
      a.domain = f->domain, a.code = code;
      arg = f->domain ? bsearch(&a, c_field_argument, sizeof(c_field_argument) / sizeof(c_field_argument[0]), sizeof(a), field_argument_by_code) : 0;
      snprintf(text, sizeof(text), f->scale > 1 ? "0x%X" : "%u", code);
      c_put(t, arg ? arg->name : text), c_put(t, ")");
    }
  }
  if ( shift && count > 1 )
    c_put(t, ")");
  if ( shift )
    c_put(t, " >> 8");
  if ( shift || count > 1 )
    c_put(t, ")");
  device_names_used += count;
  return 1;
}

/* (a mask on a device register as the register's bits (the manual's: `#define SCSR_RDRF (0x40)`, a byte register NAME_L
   its word's bits 7-0): `SCSR_RDRF`, several `(SCSR_TDRE | SCSR_TC)`, an AND's complement `~PORTC_PC2` -- the
   preprocessor's `(0x40)` the literal itself, the bits' OR one constant (the parser folds it); 1 printed, 0 a bit no
   name has.  O(bits of the value x log bits); switch print_device_bits) */
static int c_register_bits(CText *t, unsigned int address, int bytes, unsigned int value, int complement)
{
  const InvDeviceName *r = device_lvalue(address), *b;
  char reg[40];
  const char *names[32];
  int n = 0, k, shift;
  if ( !r || !value || !device_bit_count || inv_rules_off("print_device_bits") )
    return 0;
  if ( !register_view(address, bytes, reg, &shift) || (bytes == 1 && value > 255) || (bytes == 2 && value > 65535) )
    return 0;
  value <<= shift;
  for ( k = 31; k >= 0; --k )
    if ( value >> k & 1 )
    {
      if ( !(b = device_bit(reg, 1u << k)) )
        return 0;
      names[n++] = b->name;
    }
  device_names_used += n;
  if ( complement )
    c_put(t, "~");
  if ( n > 1 || shift )
    c_put(t, "(");
  if ( n > 1 && shift )
    c_put(t, "(");
  for ( k = 0; k < n; ++k )
    c_put(t, k ? " | " : ""), c_put(t, names[k]);
  if ( n > 1 && shift )
    c_put(t, ")");
  if ( shift )
    c_put(t, " >> 8");
  if ( n > 1 || shift )
    c_put(t, ")");
  return 1;
}

/* (whether a type prints as the text: a device register's declared type.  O(the type's text)) */
static int type_named(const InvType *type, const char *text)
{
  char buffer[96];
  CText x;
  x.out = buffer, x.size = (int)sizeof(buffer), x.n = 0, x.error = 0;
  c_type(&x, type, "");
  buffer[x.n] = 0;
  return !x.error && !strcmp(buffer, text);
}

/* an integer constant as C text: an address's cast, a float's text, a literal in its type's range (a bitwise operation's
   mask in hex).  O(the masks) */
static void c_constant(CText *t, InvNode *n, int priority)
{
  char x[64];
  int base = n->type.kind_qualifiers & 0x0f, k;
  unsigned int masks = (unsigned int)c_mask_constants;
  InvNode **hit;
  if ( n->type.derivation_count && !(n->flags_08 & 0x100) )
  {
    /* an address constant a subscript or member access left without its cast flag */
    c_put(t, "(&((");
    c_type(t, &n->type, "");
    c_put(t, ") ");
    c_address(t, (unsigned int)n->left_1c, 1);
    c_put(t, ")[0])");
    return;
  }
  if ( c_folded_member(t, n, 0) )
    return;
  if ( n->type.derivation_count || ((n->flags_08 & 0x100)
       && (n != c_unsigned_store || inv_rules_off("print_typed_store_literal"))) )
  {
    int bare = cast_bare(priority);
    const InvDeviceName *r;
    InvType aimed;
    if ( n->type.derivation_count && ((n->flags_08 & 4) ? (int)n->unknown_2c : 7) == 7 && (r = device_array((unsigned int)n->left_1c))
         && r->address == (unsigned int)n->left_1c && !r->row && (pointee(&n->type, &aimed), type_named(&aimed, r->type)) )
    {
      /* (a device array's address as a pointer to its elements: the array itself, `cram_p = CR` (its decay)) */
      ++device_names_used;
      c_put(t, r->name);
      return;
    }
    if ( n->type.derivation_count && ((n->flags_08 & 4) ? (int)n->unknown_2c : 7) == 7 && (r = device_lvalue((unsigned int)n->left_1c))
         && (pointee(&n->type, &aimed), type_named(&aimed, r->type)) )
    {
      /* (a register's address as a pointer to its declared type: `&SCSR`, the cast to its own type none) */
      ++device_names_used;
      c_put(t, bare ? "&" : "(&"), c_put(t, r->name), c_put(t, bare ? "" : ")");
      return;
    }
    c_put(t, bare ? "(" : "((");
    c_type(t, &n->type, "");
    c_put(t, ") ");
    c_address_literal(t, n);
    c_put(t, bare ? "" : ")");
    return;
  }
  if ( base == 6 || base == 7 || base == 8 )
  {
    /* (the literal's text is lost (lossy_rules.md): inv_parse_operator_float_text's) */
    if ( !inv_parse_operator_float_text(n->left_1c, n->right_20, base, x, (int)sizeof(x)) )
      c_fail(t, (x[0] >= '0' && x[0] <= '9') || x[0] == '-' ? "float text" : "float");
    c_put(t, x);
    return;
  }
  hit = masks ? lfind(&n, c_mask_constant, &masks, sizeof(c_mask_constant[0]), mask_by_node) : 0;
  k = hit ? (int)(hit - c_mask_constant) : -1;
  if ( k >= 0 && c_mask_and[k] == 2 && !inv_rules_off("print_char_literal") )
  {
    /* (a plain char's constant: the lexer gives '4' an int 52, the tree one (traced: the original compiler trace
       char_literal.c, analysis/phase12/traces/char-literal-v1.txt): a printable character printed as itself) */
    int v = base == 2 ? (int)(signed char)n->left_1c : (int)n->left_1c;
    if ( v >= 0x20 && v <= 0x7e )
    {
      lib_sprintf(x, v == '\'' || v == '\\' ? "'\\%c'" : "'%c'", v), c_put(t, x);
      return;
    }
  }
  if ( k >= 0 && c_mask_and[k] != 2 && base >= 2 && base <= 5 && !(c_mask_and[k] == 3 ? inv_rules_off("print_device_hex") : inv_rules_off("print_mask_hex")) )
  {
    /* (a bitwise operation's mask: the lexer gave the literal its value, its radix none (the original compiler trace
       hex_mask.c, analysis/phase12/traces/hex-mask-v1.txt: decimal and hex, -9 and ~0x8, one code each): hex, the value
       the same -- a negative one an AND's complement of its positive (`&= ~0x8`), an OR's or XOR's decimal; a device
       register's stored value likewise, a negative one decimal) */
    int bits = base == 2 ? 8 : base == 3 ? 16 : 32, unsig = (n->type.kind_qualifiers & 0x20) != 0;
    unsigned int mask = bits == 32 ? 0xffffffffu : (1u << bits) - 1, u = (unsigned int)n->left_1c & mask;
    int negative = !unsig && (u >> (bits - 1));
    /* PLATFORM macros have int type. An unsigned-32 device mask must retain
       its suffix even beside a read retyped unsigned by implicit conversion:
       the printed narrow register still promotes to signed int. Known C:
       clean_register_unsigned.c, unsigned-field-trace-v1.txt; keep logical >>. */
    int named_int = !(unsig && bits == 32);
    const char *suffix = unsig && bits == 32 && (c_mask_register[k] || !(n == c_bare_unsigned && u <= 0x7fffffffu)) ? "u" : "";
    if ( c_mask_register[k] && named_int && (!negative || c_mask_and[k] == 1
           || (bits < 32 && c_mask_and[k] == 3 && !inv_rules_off("print_device_hex_width"))
           || (bits < 32 && !c_mask_and[k] && !inv_rules_off("print_mask_hex_width")))
         && c_register_fields(t, c_mask_register[k], c_mask_bytes[k], negative && c_mask_and[k] == 1 ? ~u & mask : u,
                              negative && c_mask_and[k] == 1, c_mask_and[k] == 3) )
      return;
    if ( c_mask_register[k] && named_int && (!negative || c_mask_and[k] == 1) && c_register_bits(t, c_mask_register[k], c_mask_bytes[k], negative ? ~u & mask : u, negative) )
      return;
    if ( c_mask_register[k] && named_int && c_mask_and[k] == 1 && !negative && bits < 32 && !inv_rules_off("print_device_bits_narrow")
         && c_register_bits(t, c_mask_register[k], c_mask_bytes[k], ~u & mask, 1) )
      return;   /* (a narrow register's AND mask, the constant of its width: the complement of its bits, `SPSR &= ~SPSR_SPIF` --
                   the int literal converted to the register's type folds to the same constant, 0x7F (as print_device_hex_width's
                   stores; the 23 functions with `SPSR &= 0x7F` compile to the same code either way)) */
    if ( !negative && u > 9 )
    {
      lib_sprintf(x, "0x%X%s", u, suffix), c_put(t, x);
      return;
    }
    if ( negative && c_mask_and[k] == 3 && bits < 32 && !inv_rules_off("print_device_hex_width") )
    {
      /* (a narrow register's value with its high bit set: its own hex at the register's width, `0xA108` for MOVE.W
         #-0x5EF8 -- the int literal converted to the register's type folds to the same constant (traced:
         the original compiler trace analysis/phase12/traces/device-store-v1.txt: (CONST:13 -24312) each)) */
      lib_sprintf(x, "0x%X", u), c_put(t, x);
      return;
    }
    if ( negative && !c_mask_and[k] && bits < 32 && !inv_rules_off("print_mask_hex_width") )
    {
      /* (an OR's or XOR's mask of a narrow type with its high bit set: its hex at the width, `|= 0x80`, `CFSR0 |= 0xEEEE`
         -- the int literal converted to the operand's type folds to the same constant, as print_device_hex_width's) */
      lib_sprintf(x, "0x%X", u), c_put(t, x);
      return;
    }
    if ( negative && c_mask_and[k] && (~u & mask) > 0 )
    {
      lib_sprintf(x, "~0x%X", ~u & mask), c_put(t, x);
      return;
    }
  }
  if ( (n->type.kind_qualifiers & 0x20) && (base == 4 || base == 5) )
    lib_sprintf(x, n == c_bare_unsigned && (unsigned int)n->left_1c <= 0x7fffffffu ? "%u" : "%uu", (unsigned int)n->left_1c);   /* an unsigned int
                                                                                     literal */
  else if ( (n->type.kind_qualifiers & 0x20) && base == 3 )
    lib_sprintf(x, "%d", (int)(unsigned short)n->left_1c);   /* a narrowed int literal */
  else if ( (n->type.kind_qualifiers & 0x20) && base == 2 )
    lib_sprintf(x, "%d", (int)(unsigned char)n->left_1c);
  else if ( base == 3 && n == c_unsigned_store )
    lib_sprintf(x, "%d", (int)(unsigned short)n->left_1c);   /* (the unsigned destination's value) */
  else if ( base == 2 && n == c_unsigned_store )
    lib_sprintf(x, "%d", (int)(unsigned char)n->left_1c);
  else if ( base == 3 )
    lib_sprintf(x, "%d", (int)(short)n->left_1c);
  else if ( base == 2 )
    lib_sprintf(x, "%d", (int)(signed char)n->left_1c);
  else
    lib_sprintf(x, "%d", (int)n->left_1c);
  c_put(t, x);
}

/* a symbol's address (opcode 12): its name (a function or array designator decays) or
   &name, with its offset */
/* an aggregate variable's address at an offset as a pointer of the type: its member's
   address (&name.path; an array member's element name.path + i, its first the array alone), no address of the
   variable itself taken (make_address_of marks it); 0 if none fits.  O(the type's members) */
static int c_aggregate_address(CText *t, int entry, int offset, const InvType *pointer)
{
  const InvType *declared = (const InvType *)(entry + 24);
  InvType want;
  char path[256], x[32];
  int at;
  if ( declared->derivation_count || ((declared->kind_qualifiers & 0x0f) != 10 && (declared->kind_qualifiers & 0x0f) != 12)
       || !is_pointer_type(pointer) )
    return 0;
  pointee(pointer, &want);
  path_any_qualifiers = 1;
  if ( member_path(declared, offset, &want, path, 0, 1) )
  {
    path_any_qualifiers = 0;
    if ( !path_is_array )
      c_put(t, "&");
    c_put(t, inv_ccm_symbol_text_name(entry));
    c_put(t, path);
    return 1;
  }
  path_any_qualifiers = 0;
  if ( array_member_at(declared, offset, path, &at, &want, 0) )
  {
    c_put(t, at ? "(" : "");   /* (the array's first element: the array alone, decaying to its address) */
    c_put(t, inv_ccm_symbol_text_name(entry));
    c_put(t, path);
    lib_sprintf(x, " + %d)", at);
    c_put(t, at ? x : "");
    return 1;
  }
  return 0;
}

static int member_at_offset(const InvType *type, int offset, char *out, int depth, InvType *member);
/* parse_postfix_expression 0043e553 marks even a same-type address cast 0x100
   after convert_for_address 00489c15. With the declared pointee unchanged the
   cast carries no operation; keep integer-class address conversions explicit.
   BINARY/INFERRED; pointer-trace-v1.txt in c-cleanliness-impl-20261117-v1,
   the original compiler trace (address_cast/address_plain).
   O(type derivations + name length) time, O(1) additional memory. */
static int c_identity_address(CText *t, InvNode *n, int entry, int priority)
{
  const InvType *declared = (const InvType *)(entry + 24);
  InvType object;
  int bare = cast_bare(priority);
  if ( !(n->flags_08 & 0x100) || !is_pointer_type(&n->type) || n->right_20
       || ((n->flags_08 & 4) && n->unknown_2c != 0x0b) || inv_rules_off("print_identity_address_cast") )
    return 0;
  pointee(&n->type, &object);
  if ( !same_c_type(declared, &object) )
    return 0;
  c_put(t, bare ? "&" : "(&"), c_put(t, inv_ccm_symbol_text_name(entry)), c_put(t, bare ? "" : ")");
  return 1;
}

/* a symbol's address as C: its name (an array's or a function's decays), `&name`, its cast and byte offset; an
   image's string literal its characters.  O(the aggregate's member path + the literal) */
static void c_symbol_address(CText *t, InvNode *n, int priority)
{
  int entry = (int)n->left_1c;
  const InvType *declared = (const InvType *)(entry + 24);
  char x[32];
  static char literal[1024];
  int decays, bare = (n->flags_08 & 0x100) && cast_bare(priority);
  if ( !inv_rules_off("gen_string_literal") && inv_parse_postfix_expression_string_text((unsigned int)entry, literal, (int)sizeof(literal)) )
  {
    /* (an image's string literal's label, parse_postfix_expression 0043e553's string: its characters; a cast and an
       offset as a symbol's) */
    if ( n->flags_08 & 0x100 )
      c_put(t, bare ? "(" : "(("), c_type(t, &n->type, ""), c_put(t, ") ");
    if ( n->right_20 )
      lib_sprintf(x, " + %d)", (int)n->right_20), c_put(t, "("), c_put(t, literal), c_put(t, x);
    else
      c_put(t, literal);
    if ( (n->flags_08 & 0x100) && !bare )
      c_put(t, ")");
    return;
  }
  decays = declared->derivation_count && (derivation_kind_at(declared, 0) == 2 || derivation_kind_at(declared, 0) == 3);
  if ( c_identity_address(t, n, entry, priority) )
    return;
  if ( n->flags_08 & 0x100 )
  {
    c_put(t, bare ? "(" : "((");
    c_type(t, &n->type, "");
    c_put(t, ") ");
    if ( (n->flags_08 & 4) && n->unknown_2c >= 2 && n->unknown_2c <= 9 && n->type.derivation_count && !inv_rules_off("print_symbol_integer_cast") )
    {
      /* (an address cast to an integer, then to the pointer: the conversion in place kept the integer's class at +0x2c
         under flag 4 (alloc_expression 00403754 at 41-43 reads it); `(T *) (int) &x`.  Traced:
         the original compiler trace */
      InvType integer;
      memset(&integer, 0, sizeof(integer));
      integer.kind_qualifiers = (unsigned char)(n->unknown_2c == inv_inst_kind_class(5) ? 5 : 4);
      c_put(t, "("), c_type(t, &integer, ""), c_put(t, ") ");
    }
    if ( c_aggregate_address(t, entry, (int)n->right_20, &n->type) )
    {
      c_put(t, bare ? "" : ")");
      return;
    }
  }
  /* (an address inside a struct or union variable, no cast: the member's -- parse_postfix_expression 0043e553's `v.m`, its
     address folded into the symbol's offset as construct_72 folds &v + c, the array member decaying to its first
     element's: `PEA _HWD+0x268` is `HWD.number_buff`'s and `((char *) &HWD) + 616`'s alike (traced:
     the original compiler trace analysis/phase12/traces/member-address-v1.txt); the member's text, a.k.a. the
     source's, where one starts there of the pointer's pointee (c_aggregate_address); switch print_symbol_member_address) */
  if ( !(n->flags_08 & 0x100) && n->right_20 && !inv_rules_off("print_symbol_member_address")
       && c_aggregate_address(t, entry, (int)n->right_20, &n->type) )
    return;
  if ( !(n->flags_08 & 0x100) && n->right_20 && decays && derivation_kind_at(declared, 0) == 3 && is_pointer_type(&n->type)
       && !inv_rules_off("print_symbol_array_element") )
  {
    /* (an address inside an array variable, no cast: its element's, `(RB + 2)` -- construct_72 0040d422 folds the scaled
       sum into the symbol's offset, as it does &RB[2] and ((char *) RB) + 2: `PEA _RB+2` each (traced:
       the original compiler trace analysis/phase12/traces/array-element-address-v1.txt); the
       element's the pointer's pointee, the offset whole elements) */
    InvType element, want;
    int es, fits;
    pointee(declared, &element);
    pointee(&n->type, &want);
    es = inv_backend_type_size_bytes_quiet(&element);
    path_any_qualifiers = 1;
    fits = es > 0 && !((int)n->right_20 % es) && member_types_match(&element, &want);
    path_any_qualifiers = 0;
    if ( fits || (es > 0 && !((int)n->right_20 % es) && !inv_rules_off("print_symbol_array_element_cast")) )
    {
      /* (another pointer's: the element's address cast to it, `((unsigned short *) (LH + 4))`, the same tree without
         the char pointer's "different pointer types" warning (traced: the original compiler trace b)) */
      if ( !fits )
        c_put(t, cast_bare(priority) ? "(" : "(("), c_type(t, &n->type, ""), c_put(t, ") ");
      c_put(t, "("), c_put(t, inv_ccm_symbol_text_name(entry));
      lib_sprintf(x, " + %d)", (int)n->right_20 / es);
      c_put(t, x);
      if ( !fits && !cast_bare(priority) )
        c_put(t, ")");
      return;
    }
  }
  if ( !(n->flags_08 & 0x100) && n->right_20 && !decays && is_pointer_type(&n->type) && !inv_rules_off("print_symbol_member_address_cast") )
  {
    /* (an address inside a structure variable as another pointer, no member of its pointee there: the member starting
       there, its address cast, `(unsigned char *) &Ep4XferInfo.UserSize` -- construct_72 0040d422 folds the member's
       offset into the symbol's and the cast retypes the address in place, one tree with the char pointer's sum
       `((char *) &EX) + 8` (traced: the original compiler trace c, analysis/phase12/traces/member-argument-v1.txt)) */
    InvType member;
    char path[256];
    if ( member_at_offset(declared, (int)n->right_20, path, 0, &member) )
    {
      int bare = cast_bare(priority);
      c_put(t, bare ? "(" : "(("), c_type(t, &n->type, ""), c_put(t, ") &"), c_put(t, inv_ccm_symbol_text_name(entry)), c_put(t, path);
      c_put(t, bare ? "" : ")");
      return;
    }
  }
  if ( n->right_20 )
    c_put(t, "(((char *) ");   /* (the offset in bytes: construct_72 folds &v + c into the symbol's offset unscaled) */
  if ( !decays )
    c_put(t, "&");
  c_put(t, inv_ccm_symbol_text_name(entry));
  if ( n->right_20 )
  {
    lib_sprintf(x, ") + %d)", (int)n->right_20);
    c_put(t, x);
  }
  if ( (n->flags_08 & 0x100) && !bare )
    c_put(t, ")");
}

/* construct_72's pointer branch: ADD typed a pointer, the pointer operand converted to
   an integer (flag 4, convert_for_address), the other the integer (a member access: its
   offset unscaled, the ADD typed a pointer to the member; p + n: n scaled by the
   pointee's size, the ADD typed p's type).  The pointer operand, or 0 */
static InvNode *pointer_operand(const InvNode *a, InvNode **other)
{
  InvNode *l = NODE(a->left_1c), *r = NODE(a->right_20);
  if ( a->opcode_0a != OP_ADD || !is_pointer_type(&a->type) || ((a->flags_08 & 4) && a->unknown_2c != 0x0b) )
    return 0;     /* (flag 4 on the sum with an integer class: an integer sum a cast converted to a
                     pointer; with the pointer class, low_part_offset's address again) */
  if ( r->flags_08 & 4 )
    return *other = l, r;
  if ( l->flags_08 & 4 )
    return *other = r, l;
  return 0;
}

/* the type an expression had before a conversion retyped it: a variable's declared
   type, a member's, a call's result */
static void natural_type(InvNode *n, InvType *out)
{
  InvNode *other;
  *out = n->type;
  if ( n->opcode_0a == OP_INDIRECT )
  {
    InvNode *a = NODE(n->left_1c);
    if ( a->opcode_0a == OP_VARIABLE )
    {
      InvNode *v = is_temporary((int)a->left_1c) ? temporary_value((int)a->left_1c) : 0;
      if ( v )
        *out = v->type;
      else
        *out = *(const InvType *)((int)a->left_1c + 24);
    }
    else if ( a->opcode_0a == OP_SYMBOL && !a->right_20 )
      *out = *(const InvType *)((int)a->left_1c + 24);
    else if ( pointer_operand(a, &other) )
      pointee(&a->type, out);
  }
}

/* the structure a member access's base addresses, and the operator: '.' for a variable,
   a global or a struct value, '->' for a pointer */
static int member_base(InvNode *base, InvType *structure, const char **arrow)
{
  InvType p;
  *arrow = ".";
  if ( base->opcode_0a == OP_VARIABLE || (base->opcode_0a == OP_SYMBOL && !base->right_20) )
  {
    *structure = *(const InvType *)((int)base->left_1c + 24);
    return !structure->derivation_count;
  }
  if ( base->opcode_0a == OP_ADDRESS )
  {
    natural_type(NODE(base->left_1c), structure);
    return !structure->derivation_count;
  }
  natural_type(base, &p);
  if ( !is_pointer_type(&p) )
    return 0;
  pointee(&p, structure);
  *arrow = "->";
  return !structure->derivation_count;
}

/* a member access's text: base.path or base->path; `address`: not read (an array member
   decays, another's address). O(the base's subtree + the structure's members) time,
   O(path length) additional memory. */
static int c_member(CText *t, InvNode *a, int address, const InvType *read_type, int priority)
{
  InvNode *off, *base = pointer_operand(a, &off);
  InvType want, structure, element, scalar;
  char path[256];
  const char *arrow;
  int index;
  if ( !base || off->opcode_0a != OP_CONST || off->type.derivation_count || !member_base(base, &structure, &arrow) )
    return 0;
  pointee(&a->type, &want);
  /* 0043e553's array element and 00489c3c's narrowed read can be the same
     byte access. Prefer its actual AB member over a cast of a wider member.
     cast_member_views.c; member-trace-v1.txt, cast_low/member_low. INFERRED. */
  if ( !address && read_type && (structure.kind_qualifiers & 0x0f) == 12 && !inv_rules_off("print_exact_array_member")
       && array_member_at(&structure, (int)off->left_1c, path, &index, &element, 0)
       && same_c_type(&element, read_type)
       && inv_parse_operator_c_scalar_at(&structure, (int)off->left_1c, inv_backend_type_size_bytes_quiet(read_type), &scalar)
       && same_c_type(&scalar, read_type) )
  {
    unsigned int at = strlen(path);
    snprintf(path + at, sizeof(path) - at, "[%d]", index);
  }
  else if ( (a->flags_08 & 0x100) || !member_path_any(&structure, (int)off->left_1c, &want, path, address, 0) )
  {
    /* a member's low part: a narrowing cast of it */
    if ( address || !read_type || !narrowed_member(&structure, (int)off->left_1c, read_type, path, 0, &scalar) )
      return 0;
    if ( c_member_bare )
    {
      /* (the member's own read: print_truth_narrow_and above) */
      if ( base->opcode_0a == OP_VARIABLE || base->opcode_0a == OP_SYMBOL )
        c_put(t, inv_ccm_symbol_text_name((int)base->left_1c));
      else
        c_expr(t, base->opcode_0a == OP_ADDRESS ? NODE(base->left_1c) : base, 15);
      c_put(t, arrow), c_put(t, path + 1);
      return 1;
    }
    c_put(t, cast_bare(priority) ? "(" : "((");
    c_type(t, read_type, "");
    c_put(t, ") ");
    if ( base->opcode_0a == OP_VARIABLE || base->opcode_0a == OP_SYMBOL )
      c_put(t, inv_ccm_symbol_text_name((int)base->left_1c));
    else if ( base->opcode_0a == OP_ADDRESS )
      c_expr(t, NODE(base->left_1c), 15);
    else
      c_expr(t, base, 15);
    c_put(t, arrow);
    c_put(t, path + 1);
    c_put(t, cast_bare(priority) ? "" : ")");
    return 1;
  }
  /* (a member's address as an operand of priority 15 or more, a postfix one's base among them: parenthesized, the
     postfix operators binding tighter than the unary & (parse_postfix_expression 0043e553 takes `&v.m[i]` as the
     address of an element of v.m)) */
  if ( address && !path_is_array )
    c_put(t, priority >= 15 ? "(&" : "&");
  if ( base->opcode_0a == OP_VARIABLE || base->opcode_0a == OP_SYMBOL )
    c_put(t, inv_ccm_symbol_text_name((int)base->left_1c));
  else if ( base->opcode_0a == OP_ADDRESS )
    c_expr(t, NODE(base->left_1c), 15);
  else
    c_expr(t, base, 15);
  c_put(t, arrow);
  c_put(t, path + 1);
  if ( address && !path_is_array && priority >= 15 )
    c_put(t, ")");
  return 1;
}

/* a member path at exactly the offset, of any type (a cast replaced the member's), the member's type in *member when
   given.  O(the type's members x its nesting) */
static int member_at_offset(const InvType *type, int offset, char *out, int depth, InvType *member)
{
  unsigned int d;
  int r;
  if ( depth > 6 || type->derivation_count || ((type->kind_qualifiers & 0x0f) != 10 && (type->kind_qualifiers & 0x0f) != 12) )
    return 0;
  d = tag_descriptor(type);
  for ( r = first_member(d); r; r = next_member(r) )
    if ( *(signed char *)(r + 20) == 98 && *(int *)(r + 4) == offset )
    {
      lib_sprintf(out, ".%s", (const char *)(r + 48));
      if ( member )
        *member = *(const InvType *)(r + 24);
      return 1;
    }
  for ( r = first_member(d); r; r = next_member(r) )
  {
    const InvType *mt = (const InvType *)(r + 24);
    int mo = *(int *)(r + 4), n;
    if ( *(signed char *)(r + 20) != 98 || mo > offset || mt->derivation_count
         || ((mt->kind_qualifiers & 0x0f) != 10 && (mt->kind_qualifiers & 0x0f) != 12) || offset >= mo + inv_backend_type_size_bytes_quiet(mt) )
      continue;
    n = lib_sprintf(out, ".%s", (const char *)(r + 48));
    if ( member_at_offset(mt, offset - mo, out + n, depth + 1, member) )
      return 1;
  }
  return 0;
}

/* the outermost member of a structure or union type starting at offset, its type in *member: 1, else 0 (a member access
   of parse_postfix_expression 0043e553, its address `&v.m` folded into the symbol's offset by construct_72 0040d422).
   O(the type's members x its nesting) */
int inv_parse_operator_member_type_at(const InvType *type, int offset, InvType *member)
{
  char path[256];
  return member_at_offset(type, offset, path, 0, member);
}

/* a basic pointer type text of an element size (the scale a cast's sum used) */
static const char *pointer_of_size(int size)
{
  return size == 1 ? "char *" : size == 2 ? "short *" : size == 4 ? "int *" : size == 8 ? "double *" : 0;
}

/* construct_72's pointer branch inverted: ADD(P', N') typed a pointer (P's type, or a
   cast's: flag 0x100), P' the pointer P converted to an integer (flag 4, its class at
   +0x2c), N' the integer N scaled by the size of P's targets.  Printed as P[N] (`read`)
   or P + N; the scale from the sum's type, else (a cast) from N's form (a shift, a
   multiplication, bytes); an integer the code did not scale, ((T *) ((char *) P + N)).  O(nodes) */
/* (a call's argument, a structure pointer's sum at a member's offset whose type is the base's own structure pointer (the
   reading's: the code keeps no pointer's type -- the push of a variadic argument, a pointer's conversion to the formal's
   pointer or integer type, convert_call_argument 0040c4c5, make no code --; a structure pointer into the middle of a
   structure of its type no value of the source's): the member, an array member decayed `pHSurvey->Survey_Name`, another's
   address `&Last_Survey->Next_Survey` (the recorded example, the recorded example, the recorded example: the same code; an
   assignment's sum keeps its cast, the destination's type, the recorded example's record advance `(struct Grav_Rec *)
   ((char *) p + 32)`); switch print_argument_member.  O(the structure's members x its nesting)) */
static InvNode *c_lost_type, *c_lost_cast;   /* (the argument printed now; a cast of its own over it) */
static int c_argument_member(CText *t, InvNode *a, int priority)
{
  InvNode *off, *base = pointer_operand(a, &off);
  InvType structure, member, cast;
  const char *arrow;
  char path[256];
  int array;
  if ( base && base->opcode_0a == OP_CONVERT && (base->flags_08 & 0x100) && (base->type.kind_qualifiers & 0x0f) == 2 && base->type.derivation_count == 1 )
    base = NODE(base->left_1c);   /* (the source's `(char *) p + n`: its bytes through a char pointer) */
  if ( a != c_lost_type || !base || !off || (off = implicit_stripped(off))->opcode_0a != OP_CONST || off->type.derivation_count
       || !member_base(base, &structure, &arrow) || *arrow != '-' || !member_at_offset(&structure, (int)off->left_1c, path, 0, &member)
       || inv_rules_off("print_argument_member") )
    return 0;
  array = member.derivation_count && derivation_kind_at(&member, 0) == 3;
  pointee(c_lost_cast ? &c_lost_cast->type : &a->type, &cast);
  if ( !same_type(&cast, &structure) && !((a->flags_08 & 0x100) && (cast.kind_qualifiers & 0x0f) == 2 && !cast.derivation_count && !c_lost_cast) )
    return 0;   /* (the sum's type the base's structure pointer (or the source's char bytes): no type of its own) */
  if ( !array )
    c_put(t, priority >= 15 ? "(&" : "&");
  c_expr(t, implicit_stripped(base), 15);
  c_put(t, "->"), c_put(t, path + 1);
  if ( !array && priority >= 15 )
    c_put(t, ")");
  return 1;
}

static int c_pointer_sum(CText *t, InvNode *a, int read)
{
  InvNode *n, *p = pointer_operand(a, &n), *index = 0;
  InvType target, natural;
  int size = 0, cast = (a->flags_08 & 0x100) != 0, offset = 0, form, at;
  char x[64], path[256];
  const char *base_type = 0;      /* a cast's base pointer type (by the scale) */
  enum { SUM, BYTES_OF_VARIABLE, AGGREGATE_ELEMENT, CAST_MEMBER };
  InvType element, structure;
  const char *arrow = ".";
  if ( !p )
    return 0;
  n = implicit_stripped(n);
  form = SUM;
  if ( (p->opcode_0a == OP_VARIABLE || p->opcode_0a == OP_SYMBOL) )
  {
    const InvType *declared = (const InvType *)((int)p->left_1c + 24);
    int array = declared->derivation_count && derivation_kind_at(declared, 0) == 3;
    if ( p->flags_08 & 0x100 )
    {
      /* its address cast: ((char *) &v) + bytes */
      if ( n->opcode_0a != OP_CONST )
        return 0;
      form = BYTES_OF_VARIABLE, offset = (int)n->left_1c;
    }
    else if ( !array )
    {
      if ( n->opcode_0a != OP_CONST )
        return 0;
      offset = (int)n->left_1c;
      if ( array_member_at(declared, offset, path, &at, &element, 0) )
        form = AGGREGATE_ELEMENT;
      else if ( cast && member_at_offset(declared, offset, path, 0, 0) )
        form = CAST_MEMBER;
      else
        form = BYTES_OF_VARIABLE;   /* (no element or member there: construct_72 0040d422 scales an integer added to
                                       &v by v's size, so the bytes are the source's (char *) &v + bytes; traced:
                                       the original compiler trace analysis/phase12/traces/byte-offset-v1.txt) */
    }
    else
    {
      pointee(declared, &target);
      size = inv_backend_type_size_bytes_quiet(&target);
      if ( n->opcode_0a == OP_CONST && size > 1 && ((int)n->left_1c % size) )
      {
        /* (bytes into an array no element starts at: a member of an element, else the source's (char *) &v + bytes,
           construct_72 0040d422 scaling an integer added to the array's address by the element's size) */
        offset = (int)n->left_1c;
        form = array_member_at(declared, offset, path, &at, &element, 0) ? AGGREGATE_ELEMENT : BYTES_OF_VARIABLE;
      }
    }
  }
  if ( form == SUM && !size )
  {
    if ( cast )
    {
      natural_type(p, &natural);
      if ( is_pointer_type(&natural) && p->opcode_0a != OP_CONST )
      {
        pointee(&natural, &target);
        size = inv_backend_type_size_bytes_quiet(&target);
        if ( !inv_backend_type_size_bytes_units(&target) && !inv_rules_off("parse_operator_incomplete_bytes") )
          base_type = pointer_of_size(1);   /* (an incomplete target, as below: the bytes through a char pointer) */
        else if ( n->opcode_0a == OP_CONST && size > 1 && ((int)n->left_1c % size) && member_base(p, &structure, &arrow)
             && member_at_offset(&structure, (int)n->left_1c, path, 0, 0) )
          form = CAST_MEMBER, offset = (int)n->left_1c;
      }
      else
      {
        /* the scale from N's form */
        if ( n->opcode_0a == OP_LSHIFT && NODE(n->right_20)->opcode_0a == OP_CONST )
          size = 1 << NODE(n->right_20)->left_1c;
        else if ( n->opcode_0a == OP_MUL && NODE(n->left_1c)->opcode_0a == OP_CONST )
          size = (int)NODE(n->left_1c)->left_1c;
        else
          size = 1;
        base_type = pointer_of_size(size);
        if ( !base_type )
          return 0;
      }
    }
    else
    {
      pointee(&a->type, &target);
      size = inv_backend_type_size_bytes_quiet(&target);
      if ( !inv_backend_type_size_bytes_units(&target) && n->opcode_0a == OP_CONST && !read && !inv_rules_off("parse_operator_incomplete_bytes") )
      {
        /* (a target of no size -- an incomplete structure, void --: no arithmetic on it in C90, the source's bytes
           through a char pointer, cast back, ((T *) ((char *) p + n)): a pointer to an incomplete structure with field stores at byte offsets 4, 5 and 6) */
        int sum;
        binary_text(OP_ADD, &sum);
        c_put(t, "(("), c_type(t, &a->type, ""), c_put(t, ") ((char *) "), c_expr(t, p, 15), c_put(t, " + "), c_expr(t, n, sum), c_put(t, "))");
        return 1;
      }
    }
  }
  if ( form == SUM )
  {
    if ( size <= 1 )
      index = n;
    else if ( n->opcode_0a == OP_LSHIFT && NODE(n->right_20)->opcode_0a == OP_CONST && (1 << NODE(n->right_20)->left_1c) == size )
      index = NODE(n->left_1c);
    else if ( n->opcode_0a == OP_MUL && NODE(n->left_1c)->opcode_0a == OP_CONST && (int)NODE(n->left_1c)->left_1c == size )
      index = NODE(n->right_20);
    else if ( n->opcode_0a == OP_MUL && NODE(n->right_20)->opcode_0a == OP_CONST && (int)NODE(n->right_20)->left_1c == size )
      index = NODE(n->left_1c);
    else if ( n->opcode_0a == OP_CONST && !((int)n->left_1c % size) )
      index = 0;
    else if ( cast || read || n->opcode_0a == OP_CONST || inv_rules_off("print_pointer_sum_bytes") )
      return 0;
    else
    {
      /* (an integer the code did not scale: the pointer's bytes, ((T *) ((char *) p + n)): construct_72 0040d422 scales
         an integer added to a pointer by its pointee's size, a char pointer's by one.  Traced:
         the original compiler trace analysis/phase12/traces/pointer-bytes-v1.txt (pointer_bytes_sum);
         the recorded example's `Next_Recall_Grav_Rec = pt + pt->Rec_Length`, MOVEQ.L #0,D0 / MOVE.W 2(A5),D0 / ADD.L
         A5,D0) */
      int sum;
      binary_text(OP_ADD, &sum);
      c_put(t, "(("), c_type(t, &a->type, ""), c_put(t, ") ((char *) "), c_expr(t, p, 15), c_put(t, " + "), c_expr(t, n, sum), c_put(t, "))");
      return 1;
    }
  }
  /* printing */
  if ( cast )
    c_put(t, read ? "*((" : "(("), c_type(t, &a->type, ""), c_put(t, ") ");
  if ( form == BYTES_OF_VARIABLE )
  {
    lib_sprintf(x, ") + %d)", offset);
    c_put(t, "(((char *) &"), c_put(t, inv_ccm_symbol_text_name((int)p->left_1c)), c_put(t, x);
  }
  else if ( form == AGGREGATE_ELEMENT )
  {
    c_put(t, read && !cast ? "" : "(");
    c_put(t, inv_ccm_symbol_text_name((int)p->left_1c)), c_put(t, path);
    lib_sprintf(x, read && !cast ? "[%d]" : " + %d)", at);
    c_put(t, x);
  }
  else if ( form == CAST_MEMBER )
  {
    c_put(t, "(&");
    if ( p->opcode_0a == OP_VARIABLE || p->opcode_0a == OP_SYMBOL )
      c_put(t, inv_ccm_symbol_text_name((int)p->left_1c)), c_put(t, path);
    else
      c_expr(t, p, 15), c_put(t, arrow), c_put(t, path + 1);
    c_put(t, ")");
  }
  else
  {
    if ( !read || cast )
      c_put(t, "(");
    if ( base_type )
    {
      c_put(t, "((");
      c_put(t, base_type);
      c_put(t, ") ");
      if ( p->opcode_0a == OP_CONST )
        c_address(t, (unsigned int)p->left_1c, 1), c_put(t, ")");
      else
        c_expr(t, p, 15), c_put(t, ")");
    }
    else if ( p->opcode_0a == OP_CONST )
    {
      /* a cast address: its cast's type is the sum's */
      c_put(t, "((");
      c_type(t, &a->type, "");
      c_put(t, ") ");
      c_address(t, (unsigned int)p->left_1c, 1);
      c_put(t, ")");
    }
    else if ( p->opcode_0a == OP_VARIABLE || p->opcode_0a == OP_SYMBOL )
      c_put(t, inv_ccm_symbol_text_name((int)p->left_1c));     /* an array: its name decays */
    else if ( !cast && (natural_type(p, &natural), is_pointer_type(&natural)) && (pointee(&natural, &element), 1)
              && inv_backend_type_size_bytes_quiet(&element) != size && !inv_rules_off("print_pointer_sum_operand_cast") )
    {
      /* (P of another pointer type: construct_72 0040d422 scales an integer by the pointee of P's own type, so a sum
         scaled by the sum's pointee was over P cast to it, `(unsigned short *) LastLineHeader + 14` (+0x1C, a structure
         of 28 bytes); traced: the original compiler trace analysis/phase12/traces/pointer-narrow-v1.txt
         (the recorded example, the recorded example)) */
      c_put(t, "(("), c_type(t, &a->type, ""), c_put(t, ") "), c_expr(t, p, 15), c_put(t, ")");
    }
    else
      c_expr(t, p, 15);
    c_put(t, read && !cast ? "[" : " + ");
    if ( index )
      c_expr(t, implicit_stripped(index), read && !cast ? 0 : 13);
    else
    {
      lib_sprintf(x, "%d", (int)n->left_1c / size);
      c_put(t, x);
    }
    c_put(t, read && !cast ? "]" : ")");
  }
  if ( cast )
    c_put(t, ")");
  return 1;
}

/* what an indirection reads: a variable, a member, a pointer's target */
static int strlen_c(const char *t)
{
  int n = 0;
  while ( t && t[n] )
    ++n;
  return n;
}
/* an element read through a symbol: name[k] of an array, name.m[k] of an array member (a subscript's element at
   k times its size, parse_postfix_expression 0043e553), the element of the read's type */
static int symbol_element(CText *t, int entry, const InvType *declared, int offset, const InvType *read)
{
  InvType element;
  char path[256], x[32];
  int index, es;
  path[0] = 0;
  if ( declared->derivation_count && derivation_kind_at(declared, 0) == 3 )
  {
    pointee(declared, &element);
    es = inv_backend_type_size_bytes_quiet(&element);
    if ( es <= 0 || offset % es )
      return 0;
    index = offset / es;
  }
  else if ( !array_member_at(declared, offset, path, &index, &element, 0) )
    return 0;
  path_any_qualifiers = 1;   /* (the element's qualifiers aside: the read keeps the declaration's, the cast's own) */
  index = member_types_match(&element, read) ? index : -1;
  path_any_qualifiers = 0;
  if ( index < 0 )
    return 0;
  c_put(t, inv_ccm_symbol_text_name(entry));
  c_put(t, path);
  lib_sprintf(x, "[%d]", index);
  c_put(t, x);
  return 1;
}

/* (a device array's element read at an address in a type (the subscript's pointer constant: TR[1] is
   `((short *) 0xfffffd22u)[0]`'s tree): `TR[1]`, a row's `PRAM[6][2]`, another type's where the offset is a multiple of
   its size `((unsigned short *) RR)[2]`, `((int *) PRAM[6])[1]`; 0 none.  O(log arrays + the type's text)) */
static int c_device_element(CText *t, unsigned int address, const InvType *type)
{
  const InvDeviceName *a = device_array(address);
  const InvDeviceName *named;
  int size = inv_backend_type_size_bytes_quiet(type), off, rowbytes, same, at;
  char x[48];
  if ( !a || size <= 0 )
    return 0;
  off = (int)(address - a->address), rowbytes = a->row ? a->bytes / a->count : 0, same = type_named(type, a->type);
  at = rowbytes ? off % rowbytes : off;
  if ( at % size )
    return 0;
  ++device_names_used;
  /* An existing exact-width PLATFORM lvalue avoids a cast of the array view.
     0043e553/0048b806: queue_cast/queue_named in cast_member_views.c.
     O(log names), no invented register view or loss of signedness. */
  if ( !same && (named = device_lvalue(address)) && type_named(type, named->type)
       && !inv_rules_off("print_device_exact_view") )
  {
    c_put(t, named->name);
    return 1;
  }
  if ( !same )
    c_put(t, "(("), c_pointer_to_text(t, type), c_put(t, ") ");
  c_put(t, a->name);
  if ( rowbytes )
    lib_sprintf(x, "[%d]", off / rowbytes), c_put(t, x);
  lib_sprintf(x, "%s[%d]", same ? "" : ")", at / size);
  c_put(t, x);
  return 1;
}

/* an indirection's C: a variable's or a symbol's read (its members, elements, casts), a member through a pointer, a
   sum's, a constant address's, else *(...).  O(the tree) */
static void c_indirection(CText *t, InvNode *n, int priority)
{
  InvNode *a = NODE(n->left_1c);
  int member_printed;
  if ( a->opcode_0a == OP_VARIABLE || (a->opcode_0a == OP_SYMBOL && !a->right_20) )
  {
    const InvType *declared = (const InvType *)((int)a->left_1c + 24);
    InvType element, scalar;
    char path[256];
    int index;
    /* 0043e553's member/subscript and 0048b806's read: an array member's
       element at zero. scalar_at also checks inherited const/volatile through
       nested aggregates; both the selected array and read must have its type.
       BINARY/INFERRED; pointer-trace-v1.txt (byte_cast/byte_index), same trace C.
       O(type fields + path length) time, O(path length) stack memory. */
    if ( !(a->flags_08 & 4) || a->unknown_2c == 0x0b )
      if ( !inv_rules_off("print_array_member_first") && array_member_at(declared, 0, path, &index, &element, 0) && !index
           && same_c_type(&element, &n->type)
           && inv_parse_operator_c_scalar_at(declared, 0, inv_backend_type_size_bytes_quiet(&n->type), &scalar)
           && same_c_type(&scalar, &n->type) )
      {
        c_put(t, inv_ccm_symbol_text_name((int)a->left_1c)), c_put(t, path), c_put(t, "[0]");
        return;
      }
  }
  if ( a->opcode_0a == OP_VARIABLE )
  {
    int entry = (int)a->left_1c;
    InvNode *v = is_temporary(entry) ? temporary_value(entry) : 0;
    const InvType *declared = (const InvType *)(entry + 24);
    char path[256];
    int array = declared->derivation_count && derivation_kind_at(declared, 0) == 3;
    int subscripted = (a->flags_08 & 0x104) == 4 && a->unknown_2c == 0x0b;   /* [0]: its convert_for_address */
    if ( v )
      c_expr(t, v, 15);
    else if ( a->flags_08 & 0x100 )
    {
      /* read through its cast address (+ 0 when convert_for_address marked it) */
      c_put(t, "*((");
      c_type(t, &a->type, "");
      c_put(t, ") ");
      if ( (a->flags_08 & 4) && a->unknown_2c == 0x0b )
        c_put(t, "(((char *) &"), c_put(t, inv_ccm_symbol_text_name(entry)), c_put(t, ") + 0)");
      else
        c_put(t, "&"), c_put(t, inv_ccm_symbol_text_name(entry));
      c_put(t, ")");
    }
    else if ( array )
    {
      /* its first element: arr[0] (the sum p + 0 folded) or *arr */
      c_put(t, subscripted ? "" : "*");
      c_put(t, inv_ccm_symbol_text_name(entry));
      if ( subscripted )
        c_put(t, "[0]");
    }
    else if ( same_type(declared, &n->type) || declared->derivation_count || (declared->kind_qualifiers & 0x0f) < 9
              || (declared->kind_qualifiers & 0x0f) == 11 )
    {
      /* a scalar: its builders retype its reads (conversions, a member access's base) */
      int post = c_postfix_take(entry);
      if ( subscripted && same_type(declared, &n->type) )
        c_put(t, "(&"), c_put(t, inv_ccm_symbol_text_name(entry)), c_put(t, ")[0]");
      else
        c_put(t, inv_ccm_symbol_text_name(entry));
      if ( post )
        c_put(t, post > 0 ? "++" : "--");
    }
    else
    {
      int at;
      InvType element;
      if ( subscripted && array_member_at(declared, 0, path, &at, &element, 0) && member_types_match(&element, &n->type) )
        c_put(t, inv_ccm_symbol_text_name(entry)), c_put(t, path), c_put(t, "[0]");    /* v.m[0] */
      else if ( member_path_any(declared, 0, &n->type, path, 0, 0) )
        c_put(t, inv_ccm_symbol_text_name(entry)), c_put(t, path);
      else
      {
        /* read through a cast of its address (an array member's: the element's at 0) */
        c_put(t, "*((");
        c_pointer_to_text(t, &n->type);
        c_put(t, ") ");
        if ( array_member_at(declared, 0, path, &at, &element, 0) )
          c_put(t, inv_ccm_symbol_text_name(entry)), c_put(t, path);
        else
          c_put(t, "&"), c_put(t, inv_ccm_symbol_text_name(entry));
        c_put(t, ")");
      }
    }
    return;
  }
  if ( a->opcode_0a == OP_SYMBOL )
  {
    int entry = (int)a->left_1c;
    const InvType *declared = (const InvType *)(entry + 24);
    const InvType *want = &n->type;
    InvType scalar, member;
    char path[256];
    if ( (n->flags_08 & 4) && n->unknown_2c == 0x0b
         && inv_parse_operator_c_scalar_at(declared, (int)a->right_20, inv_backend_type_size_bytes_quiet(&n->type), &scalar) && is_pointer_type(&scalar) )
      want = &scalar;   /* a pointer member converted for a sum's address (convert_for_address: flag 4, its class) */
    if ( !a->right_20 && (a->flags_08 & 0x104) == 0x104 && a->unknown_2c >= 2 && a->unknown_2c <= 9 && a->type.derivation_count
         && !inv_rules_off("print_symbol_integer_access") )
    {
      /* (a read or a store through a symbol's address opt_freq cached in a data register: the address an integer cast
         to the pointer, gen_temporary_data_address's flag 4 with the integer's class (alloc_expression 00403754 at 41-48
         gives the cached node a register of that class), `*((T *) (int) &x)`; the name alone caches it in an address
         register.  Traced: the original compiler trace (the recorded example: `MOVE.L
         #_confirm_seq,D6` / `MOVE.L D6,A0` / `MOVE.B (A0),D7`, D5 and D6 saved where the name gives A3 and A4); the
         pointer the read's own type (a byte read from the structure's first member) */
      InvType integer;
      memset(&integer, 0, sizeof(integer));
      integer.kind_qualifiers = (unsigned char)(a->unknown_2c == inv_inst_kind_class(5) ? 5 : 4);
      c_put(t, "*(("), c_pointer_to_text(t, &n->type), c_put(t, ") ("), c_type(t, &integer, ""), c_put(t, ") &");
      c_put(t, inv_ccm_symbol_text_name(entry)), c_put(t, ")");
    }
    else if ( !a->right_20 && same_type(declared, want) )
      c_put(t, inv_ccm_symbol_text_name(entry));
    else if ( !a->right_20 && !declared->derivation_count && !want->derivation_count && !inv_rules_off("print_cast_read")
              && ((declared->kind_qualifiers & 0x0f) >= 6 && (declared->kind_qualifiers & 0x0f) <= 8) != ((want->kind_qualifiers & 0x0f) >= 6 && (want->kind_qualifiers & 0x0f) <= 8) )
    {
      /* (a floating global read as an integer, or the other way: backend_convert_expression_type 00489c3c retypes an
         integer read in place but converts between floating and integer values (a call to the helper), so the bits
         were read through the source's cast address, `*((signed int *) &Bubble) = 1073741824` for a float's MOVE.L
         #0x40000000 (make_indirection 0048b806: the read its address's pointee); the name alone converts the value) */
      c_put(t, "*((");
      c_pointer_to_text(t, &n->type);
      c_put(t, ") ");
      c_symbol_address(t, a, 15);
      c_put(t, ")");
    }
    else if ( member_path_any(declared, (int)a->right_20, want, path, 0, (a->flags_08 | n->flags_08) & 0x100) )
      c_put(t, inv_ccm_symbol_text_name(entry)), c_put(t, path);
    else if ( symbol_element(t, entry, declared, (int)a->right_20, want) )
      ;
    else if ( !a->right_20 && n != c_lvalue && is_pointer_type(declared) && is_pointer_type(want) && !inv_rules_off("print_pointer_cast_value") )
    {
      /* (a pointer object read as another pointer, its value: parse_postfix_expression 0043e553 (693-698) makes the cast
         convert_for_address 00489c15 of the read, backend_convert_expression_type 00489c3c retyping a same-size read in
         place, so `(struct R *) FM` is the tree `*((struct R **) &FM)` gives (traced: the original compiler trace
         analysis/phase12/traces/pointer-pun-v1.txt); an assignment's left side stays the read through the cast address,
         a cast being no lvalue) */
      c_put(t, cast_bare(priority) ? "(" : "((");
      c_type(t, want, "");
      c_put(t, ") ");
      c_put(t, inv_ccm_symbol_text_name(entry));
      c_put(t, cast_bare(priority) ? "" : ")");
    }
    else if ( !a->right_20 && declared->derivation_count )
    {
      /* (an array or a pointer object read as another scalar, its element's signedness the code's: through its cast
         address, `*((signed char *) kbd_buff)`; the name alone would be the array itself) */
      c_put(t, "*((");
      c_pointer_to_text(t, &n->type);
      c_put(t, ") ");
      c_symbol_address(t, a, 15);
      c_put(t, ")");
    }
    else if ( !a->right_20 && inv_backend_type_size_bytes_quiet(&n->type) > 0
              && inv_backend_type_size_bytes_quiet(&n->type) < inv_backend_type_size_bytes_quiet(declared) && !inv_rules_off("print_high_part_read") )
    {
      /* (a scalar's high part, read narrower at its own address: backend_convert_expression_type 00489c3c narrows a read
         to its low part only, the address plus the size difference (393-407), and make_cast retypes a same-size read, so
         a narrower read at offset 0 is the C's own, through its cast address: `*((signed char *) &PWR_Interupt) & 4`,
         BTST #2,(A6) on the cached &PWR_Interupt (traced: the original compiler trace the recorded example); an address
         already cast, flag 0x100, prints its own cast) */
      if ( a->flags_08 & 0x100 )
        c_put(t, "*"), c_symbol_address(t, a, 15);
      else
      {
        c_put(t, "*((");
        c_pointer_to_text(t, &n->type);
        c_put(t, ") ");
        c_symbol_address(t, a, 15);
        c_put(t, ")");
      }
    }
    else if ( !a->right_20 )
      c_put(t, inv_ccm_symbol_text_name(entry));
    else if ( !(a->flags_08 & 0x100) && n != c_lvalue && is_pointer_type(want)
              && inv_parse_operator_c_scalar_at(declared, (int)a->right_20, inv_backend_type_size_bytes_quiet(want), &member) && is_pointer_type(&member)
              && member_path_any(declared, (int)a->right_20, &member, path, 0, 0) && !inv_rules_off("print_pointer_cast_member") )
    {
      /* (a pointer member read as another pointer, its value: the cast of `v.m` as print_pointer_cast_value's of a pointer
         object, `((struct Survey_Header *) HSurvey.Next_Survey)` for the read through its cast address at the member's
         offset (traced: the original compiler trace c1/c2)) */
      c_put(t, cast_bare(priority) ? "(" : "((");
      c_type(t, want, "");
      c_put(t, ") ");
      c_put(t, inv_ccm_symbol_text_name(entry)), c_put(t, path);
      c_put(t, cast_bare(priority) ? "" : ")");
    }
    else if ( !(a->flags_08 & 0x100) && inv_backend_type_size_bytes_quiet(&n->type) != 1 && !inv_rules_off("print_offset_read_cast") )
    {
      /* (no member or element of the read's type at the offset, e.g. a pointer member read as another pointer, the
         destination's: the read through its cast address, `*((T *) (((char *) &v) + N))`; parse_cast retypes the
         address and construct_72 0040d422 folds the byte offset into the symbol, make_indirection 0048b806 reads its
         pointee T; the char address alone reads one byte) */
      InvType target;
      if ( is_pointer_type(&a->type) && (pointee(&a->type, &target), same_type(&target, &n->type))
           && member_at_offset(declared, (int)a->right_20, path, 0, 0) && !inv_rules_off("print_symbol_member_address_cast") )
        c_put(t, "*"), c_symbol_address(t, a, 15);   /* (the address its member's, cast to the read's pointer itself) */
      else
      {
        c_put(t, "*((");
        c_pointer_to_text(t, &n->type);
        c_put(t, ") ");
        c_symbol_address(t, a, 15);
        c_put(t, ")");
      }
    }
    else
    {
      c_put(t, "*");
      c_symbol_address(t, a, 15);
    }
    return;
  }
  {
    /* a narrowed read of a scalar variable: its low part (low_part_offset) */
    InvNode *off, *base = pointer_operand(a, &off);
    const InvType *declared = base && base->opcode_0a == OP_VARIABLE ? (const InvType *)((int)base->left_1c + 24) : 0;
    int whole = declared ? inv_backend_type_size_bytes_quiet(declared) : 0, part = inv_backend_type_size_bytes_quiet(&n->type);
    if ( declared && off->opcode_0a == OP_CONST
         && ((!declared->derivation_count && (declared->kind_qualifiers & 0x0f) >= 2 && (declared->kind_qualifiers & 0x0f) <= 5)
             || ((n->flags_08 & 0x104) == 0x104 && n->unknown_2c == 0x0b && is_pointer_type(declared)))
         && (n->type.kind_qualifiers & 0x0f) >= 2 && (n->type.kind_qualifiers & 0x0f) <= 5
         && !n->type.derivation_count && (int)off->left_1c == whole - part && !(a->flags_08 & 0x100) )
    {
      /* (its cast printed by c_expr when the node is marked) */
      if ( is_pointer_type(declared) )
      {
        /* a pointer cast to an integer, narrowed: (T) ((unsigned int) p), the outer cast
           c_expr's (the node is marked) */
        c_put(t, "((unsigned int) ");
        c_put(t, inv_ccm_symbol_text_name((int)base->left_1c));
        c_put(t, ")");
      }
      else if ( n->flags_08 & 0x100 )
        c_put(t, inv_ccm_symbol_text_name((int)base->left_1c));
      else
      {
        c_put(t, "((");
        c_type(t, &n->type, "");
        c_put(t, ") ");
        c_put(t, inv_ccm_symbol_text_name((int)base->left_1c));
        c_put(t, ")");
      }
      return;
    }
  }
  {
    /* (an array element read in the other arithmetic family, a floating array's element as an integer or the other
       way: as print_cast_read's global, backend_convert_expression_type 00489c3c converts between floating and integer
       values (a helper's call) and make_indirection 0048b806 reads its address's pointee, so the element's bits went
       through the source's cast of its address, `*((signed int *) &GCorr1[cnt])` for a float copy inst prints with
       its integer rule (MOVE.L, the recorded example); the subscript alone reads the float and converts it.  Traced:
       the original compiler trace analysis/phase12/traces/element-bits-v1.txt (switch print_cast_element_read)) */
    InvNode *index, *p = pointer_operand(a, &index);
    const InvType *declared = p && (p->opcode_0a == OP_VARIABLE || p->opcode_0a == OP_SYMBOL) && !(p->flags_08 & 0x100)
                              ? (const InvType *)((int)p->left_1c + 24) : 0;
    InvType element;
    if ( declared && declared->derivation_count == 1 && derivation_kind_at(declared, 0) == 3 && !n->type.derivation_count
         && (pointee(declared, &element), !element.derivation_count) && !inv_rules_off("print_cast_element_read")
         && ((element.kind_qualifiers & 0x0f) >= 6 && (element.kind_qualifiers & 0x0f) <= 8)
              != ((n->type.kind_qualifiers & 0x0f) >= 6 && (n->type.kind_qualifiers & 0x0f) <= 8) )
    {
      c_put(t, "*((");
      c_pointer_to_text(t, &n->type);
      c_put(t, ") &");
      if ( !c_pointer_sum(t, a, 1) )
        c_fail(t, "an element's cast read");
      c_put(t, ")");
      return;
    }
  }
  if ( (c_member_bare = n == c_truth_read, member_printed = c_member(t, a, 0, &n->type, 0), c_member_bare = 0, member_printed) || c_pointer_sum(t, a, 1) )
    return;     /* (a cast-marked sum: only a narrowed member read, else the cast sum) */
  if ( c_folded_member(t, a, 1) )
    return;
  {
    /* a member at offset 0 through a pointer to a structure or union: parse_postfix_expression 0043e553 folds `p->m`'s
       + 0, so the read is INDIRECT(p) of the member's type, not the structure's (traced: truth_dump on
       `r1 = *(signed char *)(base + p->Reg)`, analysis/phase12/traces/member-zero-v1.txt): p->m */
    InvType structure;
    const char *arrow;
    char path[256];
    if ( a->opcode_0a != OP_VARIABLE && a->opcode_0a != OP_SYMBOL && a->opcode_0a != OP_ADDRESS && member_base(a, &structure, &arrow) && *arrow == '-'
         && ((structure.kind_qualifiers & 0x0f) == 10 || (structure.kind_qualifiers & 0x0f) == 12) && !same_type(&structure, &n->type)
         && member_path_any(&structure, 0, &n->type, path, 0, 0) )
    {
      c_expr(t, a, 15), c_put(t, arrow), c_put(t, path + 1);
      return;
    }
    InvType aimed;
    if ( a->opcode_0a != OP_VARIABLE && a->opcode_0a != OP_SYMBOL && a->opcode_0a != OP_ADDRESS && is_pointer_type(&a->type)
         && (pointee(&a->type, &aimed), !aimed.derivation_count && ((aimed.kind_qualifiers & 0x0f) == 10 || (aimed.kind_qualifiers & 0x0f) == 12))
         && !same_type(&aimed, &n->type) && !inv_rules_off("print_struct_pointer_cast_read") )
    {
      /* (a structure pointer read through as another type at offset 0, no member of it there: the read through the
         pointer cast to the read's type, `*((char *) pt)` (parse_cast retypes the pointer, make_indirection 0048b806
         reads its pointee); the pointer alone would read the structure, the recorded example's `ch = *pt`) */
      c_put(t, "*((");
      c_pointer_to_text(t, &n->type);
      c_put(t, ") ");
      c_expr(t, a, 15);
      c_put(t, ")");
      return;
    }
  }
  if ( a->opcode_0a == OP_CONST && a->type.derivation_count && !(a->flags_08 & 0x100) )
  {
    /* a constant address without its cast flag: a subscript (or a member access) cleared
       it (0043e553): p[0]; a register's in its declared type `(&SCSR)[0]` */
    const InvDeviceName *r = device_lvalue((unsigned int)a->left_1c);
    if ( c_device_element(t, (unsigned int)a->left_1c, &n->type) )
      return;
    if ( r && type_named(&n->type, r->type) )
    {
      ++device_names_used;
      c_put(t, "(&"), c_put(t, r->name), c_put(t, ")[0]");
      return;
    }
    c_put(t, "((");
    c_type(t, &a->type, "");
    c_put(t, ") ");
    c_address(t, (unsigned int)a->left_1c, 1);
    c_put(t, ")[0]");
    return;
  }
  if ( getenv("INV_C_DEBUG") && a->opcode_0a == OP_ADD )
  {
    char text[400];
    InvNode *l = NODE(a->left_1c), *r = NODE(a->right_20);
    int m = lib_sprintf(text, "ADD %x/%d/%d/%x fl %x: L op %d %x/%d/%d/%x fl %x v %x; R op %d %x/%d/%d/%x fl %x v %x\n", a->type.kind_qualifiers,
                        a->type.derivation_count, a->type.derivation_index, (unsigned)a->type.derivation_table, a->flags_08, l->opcode_0a,
                        l->type.kind_qualifiers, l->type.derivation_count, l->type.derivation_index, (unsigned)l->type.derivation_table, l->flags_08,
                        l->left_1c, r->opcode_0a, r->type.kind_qualifiers, r->type.derivation_count, r->type.derivation_index,
                        (unsigned)r->type.derivation_table, r->flags_08, r->left_1c);
    write(2, text, m);
    if ( r->opcode_0a == OP_VARIABLE )
      write(2, "  (", 3), write(2, inv_ccm_symbol_text_name((int)r->left_1c), strlen_c(inv_ccm_symbol_text_name((int)r->left_1c))), write(2, ")\n", 2);
  }
  if ( !a->type.derivation_count )
  {
    /* make_indirection's operand is a pointer ("need pointer operand for *, ->, or []" otherwise): an integer here is
       no parser's tree */
    c_fail(t, "an indirection of an integer");
    return;
  }
  {
    InvType object;
    if ( is_pointer_type(&a->type) && (pointee(&a->type, &object), !inv_backend_type_size_bytes_units(&object)) && !n->type.derivation_count
         && inv_backend_type_size_bytes_quiet(&n->type) > 0 && !inv_rules_off("print_sizeless_pointer_read") )
    {
      /* (a read through a pointer to no object of a size, a function's (Ghidra's `code *`) or an incomplete type's:
         make_indirection 0048b806 reads the pointer's pointee, so the source cast the pointer to the read's type,
         `*((short *) pcVar2)`; `*pcVar2` is no object's read.  Traced: the original compiler trace
         the recorded example on A1's own SDS debug records) */
      c_put(t, "*((");
      c_pointer_to_text(t, &n->type);
      c_put(t, ") ");
      c_expr(t, a, 15);
      c_put(t, ")");
      return;
    }
  }
  {
    const InvDeviceName *r;
    if ( a->opcode_0a == OP_CONST && (a->flags_08 & 0x100) && a->type.derivation_count && (r = device_lvalue((unsigned int)a->left_1c))
         && type_named(&n->type, r->type) )
    {
      /* (a register read or stored in its declared type through the cast: its lvalue's name, `SCSR` (the macro's
         `(*(short *)0xfffffc0cu)`, one tree)) */
      ++device_names_used;
      c_put(t, r->name);
      return;
    }
  }
  c_put(t, "*");
  c_expr(t, a, 15);
}

/* the arguments of a call: ARGUMENT_SEQUENCE's chain of pushes, the last argument first */
/* An argument's conversion the call made is its type's promotion (bcall 0040ff38 through convert_call_argument 0040c4c5:
   argument_promotion_code 00487e73, an integer narrower than int to int, float to double) or, under a prototype, the
   formal's promotion; a conversion to another type past the formals (variadic, or no prototype) is the source's own cast
   (parse_operator's): printed explicit, the same tree under a prototype (the formal's conversion of a value already of
   its type adds none).  Traced: the original compiler trace analysis/phase12/traces/stosl-push-v1.txt
   (`sprintf(..., (long) f[i])`: __stosl, no double promotion).  O(1) */
extern int __cdecl argument_promotion_code_print(const InvType *type) __asm__("FUN_00487e73");
static int explicit_argument_conversion(const InvNode *x)
{
  const InvNode *o;
  if ( x->opcode_0a != OP_CONVERT || (x->flags_08 & 0x100) || !(o = NODE(x->left_1c)) )
    return 0;
  return argument_promotion_code_print(&o->type) != inv_inst_type_kind(&x->type);
}
/* a call's arguments in the source's order (the list's last first).  O(the arguments' nodes) */
static int reads_entry(InvNode *n, int entry);
static int post_effect(InvNode *x, int *entry, int *delta);
/* a call's arguments in the source's order (the list's last first), an increment the list's COMMA tail printed v++ at
   its first read.  O(the arguments' nodes) */
static void c_arguments(CText *t, InvNode *a, InvNode *callee)
{
  InvNode *list[64];
  const InvType *formals[64];
  int formal_count = inv_rules_off("print_formal_double_conversion") ? 0 : inv_bcall_formal_types(callee, formals, 64);
  int n = 0, k, entry, delta;
  while ( a && a->opcode_0a == OP_COMMA && post_effect(NODE(a->right_20), &entry, &delta) && reads_entry(NODE(a->left_1c), entry)
          && c_post_count < 8 && !inv_rules_off("print_postfix_comma") )
  {
    /* (an argument's postfix increment: remove_sides 00457e30 left make_increment's effect the list's COMMA tail,
       split_argument_sequence 0045a685 a statement after the pushes: printed v++ / v-- at the arguments' first read of
       v, c_postfix_take; the front end's tree at split_calls' entry, test_real_read_kinds.c's probe) */
    c_post_entry[c_post_count] = entry, c_post_delta[c_post_count] = delta, c_post_used[c_post_count++] = 0;
    a = NODE(a->left_1c);
  }
  while ( a && n < 64 )
  {
    if ( a->opcode_0a == OP_COMMA_VALUE )
    {
      list[n++] = NODE(a->left_1c);
      a = NODE(a->right_20);
    }
    else
    {
      list[n++] = a;
      a = 0;
    }
  }
  for ( k = n - 1; k >= 0; --k )
  {
    InvNode *x = list[k];
    if ( x->opcode_0a == OP_PUSH )
      x = NODE(x->left_1c);
    /* 0040c4c5 -> 0040bcb5 supplies an exact double formal conversion.
       Preserve a float rounding below it and all variadic/old-style casts.
       cast_formal_double.c; formal-trace-v1.txt. AB nominal prototype only. */
    if ( n - 1 - k < formal_count && x->opcode_0a == OP_CONVERT && !x->type.derivation_count
         && (x->type.kind_qualifiers & 0x0f) == 7 && same_c_type(&x->type, formals[n - 1 - k])
         && NODE(x->left_1c) && !NODE(x->left_1c)->type.derivation_count
         && !inv_rules_off("print_formal_double_conversion") )
      x = NODE(x->left_1c);
    if ( explicit_argument_conversion(x) )
    {
      x->flags_08 |= 0x100;
      c_expr(t, x, 2);
      x->flags_08 &= ~0x100;
    }
    else
    {
      InvNode *v = implicit_stripped(x), *s = v;
      if ( v->opcode_0a == OP_CONVERT && (v->flags_08 & 0x100) && NODE(v->left_1c) )
        s = implicit_stripped(NODE(v->left_1c));   /* (a cast of its own under the formal's conversion) */
      c_lost_type = s, c_lost_cast = s != v ? v : 0;   /* (c_argument_member: the argument printed now) */
      if ( s == v || !c_argument_member(t, s, 2) )
        c_expr(t, v, 2);
      c_lost_type = c_lost_cast = 0;
    }
    if ( k )
      c_put(t, ", ");
  }
}

static void c_callee(CText *t, InvNode *f)
{
  if ( f->opcode_0a == OP_INDIRECT && NODE(f->left_1c)->opcode_0a == OP_SYMBOL && !NODE(f->left_1c)->right_20 )
    c_put(t, inv_ccm_symbol_text_name((int)NODE(f->left_1c)->left_1c));
  else
  {
    c_put(t, "(");
    c_expr(t, f, 15);
    c_put(t, ")");
  }
}

static void c_expr_node(CText *t, InvNode *n, int priority);

/* a compared operand: a pointer construct_86_91 converted (flag 4, the pointer's class
   at +0x2c) prints as the pointer (a constant one cast to any pointer type).  construct_86_91
   converts a compared pointer to the unsigned integer like it (integer_type_like(.., 0) at
   245-281: an unsigned compare); a signed one is the C's own cast, `(long) p >= (long) q`, a
   signed compare (traced: the original compiler trace the recorded example's
   BGE).  O(the operand) */
static void c_compared(CText *t, InvNode *o, int priority)
{
  char x[48];
  if ( (o->flags_08 & 4) && o->unknown_2c == 0x0b && !o->type.derivation_count )
  {
    if ( o->opcode_0a == OP_CONST )
    {
      c_put(t, "((char *) ");
      c_address(t, (unsigned int)o->left_1c, 1);
      c_put(t, ")");
    }
    else if ( !(o->type.kind_qualifiers & 0x20) && !inv_rules_off("print_compared_signed_pointer") )
    {
      c_put(t, cast_bare(priority) ? "(" : "((");
      c_type(t, &o->type, "");
      c_put(t, ") ");
      c_expr_node(t, o, 15);
      c_put(t, cast_bare(priority) ? "" : ")");
    }
    else
      c_expr_node(t, o, priority);
    return;
  }
  c_expr(t, o, priority);
}

/* the cast c_expr prints around n: 1 a pointer cast to an integer, 2 an integer cast to a pointer, 3 a marked cast
   (0x100), 0 none */
static int cast_form(InvNode *n)
{
  int op = (signed char)n->opcode_0a;
  InvNode *other;
  if ( (n->flags_08 & 0x104) == 0x104 && n->unknown_2c == 0x0b && !n->type.derivation_count && op != OP_CONST && op != OP_SYMBOL
       && op != OP_VARIABLE && op != OP_CONVERT && !(op == OP_INDIRECT && NODE(n->left_1c)->opcode_0a == OP_ADD) )
    return 1;
  if ( n->type.derivation_count && !(n->flags_08 & 0x100) && op != OP_CONST && op != OP_SYMBOL && op != OP_VARIABLE && op != OP_CONVERT
       && (((n->flags_08 & 4) && n->unknown_2c >= 2 && n->unknown_2c <= 9)
           || ((op >= OP_SUB && op <= OP_OR && op != OP_ADD) || (op == OP_ADD && !pointer_operand(n, &other) && !(n->flags_08 & 4)))) )
    return 2;
  if ( (n->flags_08 & 0x100) && op != OP_CONST && op != OP_SYMBOL && op != OP_VARIABLE && op != OP_CONVERT
       && !(op == OP_ADD && pointer_operand(n, &other)) )
    return 3;
  return 0;
}

/* 0040f033/00489c3c: a byte/word store supplies final integer narrowing.
   Recover a scalar's value from a widening conversion or its actual low-part
   read. A whole integer read may narrow at the store when its own promotion
   does not widen it. Calls keep their evaluation.
   Right shifts, division and argument lists stop the context in c_expr.
   implicit_short_assignment.c; assignment-trace-v2.txt.
   O(type members) time, O(type nesting) memory. */
static InvNode *store_integer_source(InvNode *n)
{
  InvNode *read = n, *address, *off, *base;
  const InvType *declared;
  InvType scalar;
  int offset = 0, size, bytes;
  if ( !c_store_narrowing || !(n->flags_08 & 0x100) || n->type.derivation_count
       || (n->type.kind_qualifiers & 0x0f) != (c_store_narrowing->kind_qualifiers & 0x0f)
       || inv_rules_off("print_store_integer_promotion") )
    return 0;
  if ( n->opcode_0a == OP_CONVERT )
  {
    read = implicit_stripped(NODE(n->left_1c));
    if ( read && (read->opcode_0a == OP_CALL || read->opcode_0a == OP_ARGUMENT_SEQUENCE) && !read->type.derivation_count
         && (read->type.kind_qualifiers & 0x0f) >= 2 && (read->type.kind_qualifiers & 0x0f) <= 5 )
      return read;
  }
  if ( !read || read->opcode_0a != OP_INDIRECT || !(address = NODE(read->left_1c))
       || read->type.derivation_count )
    return 0;
  base = address;
  if ( address->opcode_0a == OP_ADD )
  {
    base = pointer_operand(address, &off);
    if ( !base || off->opcode_0a != OP_CONST || (off->flags_08 & 8) )
      return 0;
    offset = (int)off->left_1c;
  }
  if ( base->opcode_0a != OP_VARIABLE && base->opcode_0a != OP_SYMBOL )
    return 0;
  offset += base->opcode_0a == OP_SYMBOL ? (int)base->right_20 : 0;
  declared = (const InvType *)(base->left_1c + 24);
  /* 0040f033/00489c3c fold this explicit projection into the same store as
     the source integer. Resolve the AB member so inherited qualifiers remain
     binding. cast_store_fields_literals.c, trace-v1.txt field_cast/plain. */
  if ( n->opcode_0a == OP_CONVERT && !(read->type.kind_qualifiers & 0xc0)
       && (read->type.kind_qualifiers & 0x0f) >= 2 && (read->type.kind_qualifiers & 0x0f) <= 5
       && inv_backend_type_size_bytes_quiet(&read->type) >= inv_backend_type_size_bytes_quiet(
            inv_inst_kind_type(inv_backend_convert_expression_type_promoted_kind(read->type.kind_qualifiers)))
       && inv_parse_operator_c_scalar_at(declared, offset, inv_backend_type_size_bytes_quiet(&read->type), &scalar)
       && same_c_type(&scalar, &read->type) )
    return read;
  if ( n->opcode_0a == OP_CONVERT
       && inv_backend_type_size_bytes_quiet(&read->type) > inv_backend_type_size_bytes_quiet(&n->type) )
    return 0;
  if ( declared->derivation_count || (declared->kind_qualifiers & 0xc0)
       || (declared->kind_qualifiers & 0x0f) < 2 || (declared->kind_qualifiers & 0x0f) > 5 )
    return 0;
  size = inv_backend_type_size_bytes_quiet(declared), bytes = inv_backend_type_size_bytes_quiet(&read->type);
  return size >= bytes && offset == size - bytes ? base : 0;
}

/* 00489c3c's low-part member read under 0040f033's narrow store. Recover the
   nominal field only if its integer promotion does not widen it; wider reads
   and volatile fields keep their access width. Known C: field_cast/plain in
   cast_store_fields_literals.c, trace-v1.txt. BINARY/INFERRED.
   O(type members) time, O(type nesting + path length) memory. */
static int store_integer_member(CText *t, InvNode *n)
{
  InvNode *a;
  const InvType *declared;
  InvType source;
  char path[256];
  if ( !c_store_narrowing || n->opcode_0a != OP_INDIRECT || !(n->flags_08 & 0x100)
       || n->type.derivation_count || (n->type.kind_qualifiers & 0x0f) != (c_store_narrowing->kind_qualifiers & 0x0f)
       || inv_rules_off("print_store_integer_promotion") )
    return 0;
  a = NODE(n->left_1c);
  if ( !a || a->opcode_0a != OP_SYMBOL || (a->flags_08 & 0x100) )
    return 0;
  declared = (const InvType *)(a->left_1c + 24);
  if ( !narrowed_member(declared, (int)a->right_20, &n->type, path, 0, &source)
       || (source.kind_qualifiers & 0xc0)
       || inv_backend_type_size_bytes_quiet(&source) < inv_backend_type_size_bytes_quiet(
            inv_inst_kind_type(inv_backend_convert_expression_type_promoted_kind(source.kind_qualifiers))) )
    return 0;
  c_put(t, inv_ccm_symbol_text_name((int)a->left_1c)), c_put(t, path);
  return 1;
}

/* a cast to the node's own type makes no conversion: the node is marked 0x100 (the
   nodes printing their casts themselves aside: constants, symbols, variables'
   addresses, conversions, pointer sums).  O(the node's subtree) */
static void c_expr_cast(CText *t, InvNode *n, int priority);
/* a node as C text at the parent's priority, a narrowing cast's context kept only through the nodes it narrows by their
   operands (backend_convert_expression_type 00489c3c's LABEL_95: inv_backend_convert_expression_type_narrowed_by_operands).
   O(the node's subtree) */
static void c_expr(CText *t, InvNode *n, int priority)
{
  const InvType *narrowing = c_narrowing, *store = c_store_narrowing;
  if ( n && c_narrowing && !inv_backend_convert_expression_type_narrowed_by_operands((signed char)n->opcode_0a) )
    c_narrowing = 0;
  if ( n && c_store_narrowing && (n->opcode_0a == OP_MUL || n->opcode_0a == OP_MUL_BYTES || n->opcode_0a == OP_MUL_WORDS
       || (n->opcode_0a != OP_SUB && !inv_backend_convert_expression_type_narrowed_by_operands((signed char)n->opcode_0a))) )
    c_store_narrowing = 0;
  c_expr_cast(t, n, priority);
  c_narrowing = narrowing, c_store_narrowing = store;
}
/* (c_expr's body: a pointer's integer, an integer's pointer and the other cast forms, else the node.  O(the node's
   subtree)) */
static void c_expr_cast(CText *t, InvNode *n, int priority)
{
  int op, form;
  InvNode *byte;
  if ( t->error )
    return;
  if ( !n )
  {
    c_fail(t, "null");
    return;
  }
  op = (signed char)n->opcode_0a;
  if ( store_integer_member(t, n) )
    return;
  if ( (byte = store_integer_source(n)) )
  {
    if ( byte->opcode_0a == OP_VARIABLE || byte->opcode_0a == OP_SYMBOL )
      c_put(t, inv_ccm_symbol_text_name((int)byte->left_1c));
    else
      c_expr(t, byte, priority);
    return;
  }
  form = cast_form(n);
  if ( form == 1 )
  {
    /* a pointer cast to an integer (convert_for_address kept the pointer's class): `(int) p`, the source's `(int) (char *) p`
       the same tree at codexp (traced: the original compiler trace analysis/phase12/traces/pointer-integer-v1.txt;
       switch print_pointer_integer_bare) */
    int bare = !inv_rules_off("print_pointer_integer_bare"), own = cast_bare(priority);
    c_put(t, own ? "(" : "((");
    c_type(t, &n->type, "");
    c_put(t, bare ? ") " : ") ((char *) ");
    c_expr_node(t, n, 15);
    c_put(t, own ? (bare ? "" : ")") : (bare ? ")" : "))"));
    return;
  }
  if ( form == 2 )
  {
    /* an integer cast to a pointer (convert_for_address kept the integer's class) */
    c_put(t, cast_bare(priority) ? "(" : "((");
    c_type(t, &n->type, "");
    c_put(t, ") ");
    c_expr_node(t, n, 15);
    c_put(t, cast_bare(priority) ? "" : ")");
    return;
  }
  if ( form == 3 )
  {
    /* (a narrowing cast 00489c3c took into the node (a sum, a bitwise operation: retyped, marked): its operands'
       narrowings to its type its own, print_narrowed_operands) */
    const InvType *narrowing = c_narrowing;
    int base = n->type.kind_qualifiers & 0x0f, narrowed = !n->type.derivation_count && (base == 2 || base == 3)
                                                         && inv_backend_convert_expression_type_narrowed_by_operands(op)
                                                         && !inv_rules_off("print_narrowed_operands");
    if ( narrowed && c_narrowing && same_c_type(&n->type, c_narrowing) )
    {
      c_expr_node(t, n, priority);   /* (inside a narrowing to its type already) */
      return;
    }
    c_narrowing = narrowed ? &n->type : 0;
    c_put(t, cast_bare(priority) ? "(" : "((");
    c_type(t, &n->type, "");
    c_put(t, ") ");
    c_expr_node(t, n, 15);
    c_put(t, cast_bare(priority) ? "" : ")");
    c_narrowing = narrowing;
    return;
  }
  c_expr_node(t, n, priority);
}

/* whether node n reads the variable entry (INDIRECT(VARIABLE entry)) below it, or (entry 0) holds an argument sequence
   (48): 1.  The children by the opcode's class (backend_opcode_class_flags DAT_004bd5a0: 0x10 a leaf, 0x20 no right
   operand).  O(nodes) */
extern unsigned char opcode_class_flags_po[98] __asm__("DAT_004bd5a0");
static int reads_entry(InvNode *n, int entry)
{
  int op;
  if ( !n )
    return 0;
  op = (signed char)n->opcode_0a;
  if ( entry ? op == OP_INDIRECT && NODE(n->left_1c) && NODE(n->left_1c)->opcode_0a == OP_VARIABLE && (int)NODE(n->left_1c)->left_1c == entry
             : op == OP_ARGUMENT_SEQUENCE )
    return 1;
  if ( op < 0 || op >= 98 || (opcode_class_flags_po[op] & 0x10) )
    return 0;
  return reads_entry(NODE(n->left_1c), entry) || (!(opcode_class_flags_po[op] & 0x20) && reads_entry(NODE(n->right_20), entry));
}
static int post_effect(InvNode *x, int *entry, int *delta);

/* (an expression read twice alike: variables, symbols, constants, reads, sums and conversions of them, no effect.
   O(nodes)) */
static int pure_operand(InvNode *x)
{
  int op = (signed char)x->opcode_0a;
  if ( op == OP_VARIABLE || op == OP_SYMBOL || op == OP_SYMBOL_PCREL || op == OP_CONST || op == OP_REG )
    return 1;
  if ( op == OP_INDIRECT || op == OP_CONVERT )
    return pure_operand(NODE(x->left_1c));
  if ( op == OP_ADD )
    return pure_operand(NODE(x->left_1c)) && pure_operand(NODE(x->right_20));
  return 0;
}

/* an op-assignment's step as make_increment 0048b8e7 makes it: an integer lvalue's (or a pointer's, by its target's size)
   += or -= of a constant 1 (or -1), the lvalue a read or a register (its line 59: another's operand C++'s member
   address): +1 an increment, -1 a decrement, 0 another.  O(1) */
static int statement_increment(InvNode *n, InvNode *l, InvNode *r)
{
  int op = (signed char)n->opcode_0a, size = 1, value;
  InvType target;
  if ( (op != OP_ADD_ASSIGN && op != OP_SUB_ASSIGN) || r->opcode_0a != OP_CONST || r->type.derivation_count
       || (l->opcode_0a != OP_INDIRECT && l->opcode_0a != OP_REG) )
    return 0;
  if ( is_pointer_type(&n->type) )
    pointee(&n->type, &target), size = inv_backend_type_size_bytes_quiet(&target);
  else if ( n->type.derivation_count || !((inv_ccm_header_is_integer() >> (n->type.kind_qualifiers & 0x0f)) & 1) )
    return 0;
  value = (int)r->left_1c;
  if ( size < 1 || (value != size && value != -size) )
    return 0;
  return (value > 0) == (op == OP_ADD_ASSIGN) ? 1 : -1;
}

/* (a signed integer constant's value: a char's or a short's sign extended from its width (the constant kept in the
   low bits, `-2` a short's 65534: print_negative_sum_narrow).  O(1)) */
static int constant_value(const InvNode *c)
{
  int base = c->type.kind_qualifiers & 0x0f;
  if ( base == 2 && !inv_rules_off("print_negative_sum_narrow") )
    return (signed char)c->left_1c;
  if ( base == 3 && !inv_rules_off("print_negative_sum_narrow") )
    return (short)c->left_1c;
  return (int)c->left_1c;
}
/* (an integer constant below zero, a signed one's, not the smallest: its negation prints.  O(1)) */
static int negative_constant(const InvNode *c)
{
  return c->opcode_0a == OP_CONST && !c->type.derivation_count && !(c->flags_08 & 0x100) && !(c->type.kind_qualifiers & 0x20)
         && (c->type.kind_qualifiers & 0x0f) >= 2 && (c->type.kind_qualifiers & 0x0f) <= 5 && constant_value(c) < 0
         && constant_value(c) != (int)0x80000000u;
}

/* a node as C text at the parent's priority (parenthesized below it).  O(nodes) */
static void c_expr_node(CText *t, InvNode *n, int priority)
{
  int p, op;
  const char *text;
  op = (signed char)n->opcode_0a;
  if ( op == OP_ADD && ((!(n->flags_08 & 0x100) && c_member(t, n, 1, 0, priority)) || c_argument_member(t, n, priority) || c_pointer_sum(t, n, 0)) )
    return;
  if ( (text = binary_text(op, &p)) != 0 )
  {
    InvNode *l = implicit_stripped(NODE(n->left_1c)), *r = implicit_stripped(NODE(n->right_20));
    int step;
    if ( p == 2 )
      c_lvalue = l;
    if ( op == OP_AND && n == c_truth_node && (l->opcode_0a == OP_CONST) != (r->opcode_0a == OP_CONST) && !inv_rules_off("print_truth_narrow_and") )
    {
      /* (a truth's AND of a mask inside a read's low part: crunch 00421eaf (284-320) narrows the read to that part
         under the condition itself, so the member's own read gives the code (traced: the original compiler trace
         condition_narrow.c, analysis/phase12/traces/condition-narrow-v1.txt: d1's `(signed char) x->Flags & 2` and
         a2's `x->Flags & 2`, BTST #1,1(A0) each); the narrowed read printed bare) */
      InvNode *k = l->opcode_0a == OP_CONST ? l : r, *v = k == l ? r : l;
      int part = inv_backend_type_size_bytes_quiet(&v->type);
      if ( v->opcode_0a == OP_INDIRECT && (part == 1 || part == 2) && !k->type.derivation_count && (unsigned int)k->left_1c < (1u << (8 * part)) )
        c_truth_read = v;
    }
    if ( unsigned_int(l) && unsigned_int(r) && (l->opcode_0a == OP_CONST) != (r->opcode_0a == OP_CONST) && !inv_rules_off("print_unsigned_bare") )
      c_bare_unsigned = l->opcode_0a == OP_CONST ? l : r;   /* (the constant beside an unsigned int: make_binary_converted
                         0040c8a4's usual conversions (or the assignment's) make an int literal of it unsigned, one tree
                         (traced: the original compiler trace analysis/phase12/traces/unsigned-constant-v1.txt:
                         `strlen (S) == 8` and `== 8u` (CONST:24 8) each)) */
    if ( n == c_statement_root && (step = statement_increment(n, l, r)) != 0 && !inv_rules_off("print_statement_increment") )
    {
      /* (a statement's v += 1 / v -= 1, its value unread: make_increment 0048b8e7 gives `++v` the prefix's
         make_assignment(52, v, +-1) and `v++` v with that assignment pending, which the statement emits alone (its lines
         86-116), the code make_assignment's own `v += 1`'s: printed v++ / v--.  Traced: the original compiler trace
         analysis/phase12/traces/increment-v1.txt: g++, ++g and g += 1 ADDQ.L #1,_g; g-- (SUBQ.L #--1,_g) and g -= 1
         (SUBQ.L #1,_g) the same bytes; p++ and p += 1 ADDQ.L #4,_p) */
      c_expr(t, l, 14), c_put(t, step > 0 ? "++" : "--");
      return;
    }
    if ( op == OP_ADD && l->opcode_0a == OP_CONST && !l->type.derivation_count && is_pointer_type(&n->type) )
    {
      /* pointer + scaled constant: the builder put the constant first */
      InvNode *x = l;
      l = r, r = x;
    }
    if ( op == OP_ADD && r->opcode_0a == OP_CONST && !r->type.derivation_count && is_pointer_type(&n->type) && is_pointer_type(&l->type) )
    {
      /* (a pointer plus bytes: construct_72 0040d422 scales the integer by the target's size, so the bytes are
         n * size (printed l + n) or the source's bytes of the address, ((T *) ((char *) l + bytes)); traced:
         the original compiler trace analysis/phase12/traces/byte-offset-v1.txt) */
      InvType target;
      int size;
      char x[48];
      pointee(&l->type, &target);
      size = inv_backend_type_size_bytes_quiet(&target);
      if ( size > 1 )
      {
        if ( p <= priority )
          c_put(t, "(");
        if ( (int)r->left_1c % size )
        {
          c_put(t, "(("), c_type(t, &n->type, ""), c_put(t, ") ((char *) ");
          c_expr(t, l, 15);
          lib_sprintf(x, " + %d))", (int)r->left_1c);
        }
        else
        {
          c_expr(t, l, p);
          lib_sprintf(x, " + %d", (int)r->left_1c / size);
        }
        c_put(t, x);
        if ( p <= priority )
          c_put(t, ")");
        return;
      }
    }
    if ( (op == OP_ADD_ASSIGN || op == OP_SUB_ASSIGN) && is_pointer_type(&n->type) )
    {
      /* p += n: make_assignment scaled n by the target's size (the node typed p's type,
         p converted for address) */
      InvType target;
      int size;
      pointee(&n->type, &target);
      size = inv_backend_type_size_bytes_quiet(&target);
      if ( size > 1 && r->opcode_0a == OP_CONST && !((int)r->left_1c % size) )
      {
        char x[32];
        if ( p <= priority )
          c_put(t, "(");
        c_expr(t, l, 14);
        lib_sprintf(x, " %s %d", text, (int)r->left_1c / size);
        c_put(t, x);
        if ( p <= priority )
          c_put(t, ")");
        return;
      }
      if ( size > 1 && !inv_rules_off("print_pointer_assign_scaled") )
      {
        /* (an integer n: make_assignment 0040f033 lines 250-258 made it construct_74(n, the target's size), converted to
           the pointer's integer type; its shift or product by that size is n's scaling, as in c_pointer_sum.  Traced:
           the original compiler trace analysis/phase12/traces/pointer-assign-v1.txt) */
        InvNode *s = implicit_stripped(r), *index = 0;
        if ( s->opcode_0a == OP_LSHIFT && NODE(s->right_20)->opcode_0a == OP_CONST && (1 << NODE(s->right_20)->left_1c) == size )
          index = NODE(s->left_1c);
        else if ( s->opcode_0a == OP_MUL && NODE(s->left_1c)->opcode_0a == OP_CONST && (int)NODE(s->left_1c)->left_1c == size )
          index = NODE(s->right_20);
        else if ( s->opcode_0a == OP_MUL && NODE(s->right_20)->opcode_0a == OP_CONST && (int)NODE(s->right_20)->left_1c == size )
          index = NODE(s->left_1c);
        if ( index )
        {
          if ( p <= priority )
            c_put(t, "(");
          c_expr(t, l, 14), c_put(t, " "), c_put(t, text), c_put(t, " "), c_soft(t), c_expr(t, index, 1);
          if ( p <= priority )
            c_put(t, ")");
          return;
        }
      }
      if ( size > 1 && (r->opcode_0a != OP_CONST || (int)r->left_1c % size) && pure_operand(l) && !inv_rules_off("print_pointer_assign_bytes") )
      {
        /* (an integer the code did not scale: the pointer moved by bytes, `p = (T *) ((char *) p + n)`, which opt_fold
           folds to the char pointer's ADD_ASSIGN (p += n would be scaled, construct_74 above).  Traced:
           the original compiler trace analysis/phase12/traces/pointer-bytes-v1.txt; the recorded example's
           Next_Recall_Grav_Rec advanced by its record's Rec_Length, MOVEQ.L #0,D0 / MOVE.W 2(A0),D0 / ADD.L D0,(A4)) */
        int sum;
        binary_text(OP_ADD, &sum);
        if ( p <= priority )
          c_put(t, "(");
        c_expr(t, l, 14), c_put(t, cast_bare(1) ? " = (" : " = (("), c_type(t, &n->type, ""), c_put(t, ") ((char *) ");
        c_expr(t, l, 15), c_put(t, op == OP_ADD_ASSIGN ? " + " : " - "), c_expr(t, r, sum), c_put(t, cast_bare(1) ? ")" : "))");
        if ( p <= priority )
          c_put(t, ")");
        return;
      }
    }
    if ( op == OP_ADD && r->opcode_0a == OP_NEG && !n->type.derivation_count && (n->type.kind_qualifiers & 0x0f) >= 6
         && (n->type.kind_qualifiers & 0x0f) <= 8 && !inv_rules_off("print_floating_difference") )
    {
      /* (ccm1q_construct_73 0040ed6a builds a floating a - b as construct_72(a, make_negate(b)) after the usual arithmetic
         conversions, so the sum of a negation prints as the difference, the negation's operand the source's before its
         conversion: `-b` would negate b before converting it, `(temp + (-I))` an integer negation (the recorded example's
         `(temp - Int[3]) * 60.0`, __sltod of Int[3] then the difference).  Traced: the original compiler trace
         analysis/phase12/traces/floating-sum-v1.txt) */
      if ( p <= priority )
        c_put(t, "(");
      c_expr(t, l, p - 1), c_put(t, " - "), c_expr(t, implicit_stripped(NODE(r->left_1c)), p);
      if ( p <= priority )
        c_put(t, ")");
      return;
    }
    if ( p == 2 && cast_form(l) )
    {
      /* make_assignment 0040f033 takes an lvalue ("invalid left side for assignment" otherwise): a cast is none */
      c_fail(t, "a cast as an assignment's left side");
      return;
    }
    if ( p <= priority )
      c_put(t, "(");
    InvType object;
    if ( p == 2 && (op == OP_ADD_ASSIGN || op == OP_SUB_ASSIGN) && is_pointer_type(&n->type)
         && (pointee(&n->type, &object), !inv_backend_type_size_bytes_units(&object)) && !inv_rules_off("print_sizeless_pointer_step") )
    {
      /* (a pointer to no object of a size stepped by bytes: make_assignment 0040f033 at 160-210 normalized the source's
         `x = (T) ((char *) x + n)` into the operator assignment (ADDQ.L #2,A5); `x += n` has no element size to scale by.
         Traced: the original compiler trace the recorded example's `pcVar2 = (code *) (((unsigned
         char *) pcVar2) + 2)`) */
      c_expr(t, l, 14), c_put(t, " = (("), c_type(t, &n->type, ""), c_put(t, ") (((char *) ");
      c_expr(t, l, 15), c_put(t, op == OP_ADD_ASSIGN ? ") + " : ") - "), c_expr(t, r, 13), c_put(t, "))");
    }
    else if ( p == 2 && op != OP_ASSIGN && op != OP_ADD_ASSIGN && op != OP_SUB_ASSIGN && is_pointer_type(&n->type)
         && !inv_rules_off("print_pointer_operator_assign") )
    {
      /* (an assignment operator C has no pointer operand for (only += and -=), over a pointer variable: make_assignment
         0040f033 at 160-210 normalized the source's `x = (T) ((U) x op y)` into it, x retyped U (the front end's tree at
         split_calls: 69 of x read as unsigned long), the node T; printed so.  Traced: the original compiler trace
         register_store.c, analysis/phase12/traces/register-store-v1.txt) */
      char op_text[4];
      lib_sprintf(op_text, "%.*s", (int)strlen(text) - 1, text);
      c_expr(t, l, 14), c_put(t, cast_bare(1) ? " = (" : " = (("), c_type(t, &n->type, ""), c_put(t, ") ((unsigned long) ");
      c_expr(t, l, 15), c_put(t, " "), c_put(t, op_text), c_put(t, " "), c_soft(t), c_expr(t, r, 13), c_put(t, cast_bare(1) ? ")" : "))");
    }
    else if ( p == 2 && op == OP_ASSIGN && r->opcode_0a == OP_CONVERT && (r->flags_08 & 0x100) && !r->type.derivation_count
              && !l->type.derivation_count && (r->type.kind_qualifiers & 0x0f) >= 2 && (r->type.kind_qualifiers & 0x0f) <= 5
              && (l->type.kind_qualifiers & 0x0f) >= 2 && (l->type.kind_qualifiers & 0x0f) <= 5
              && inv_backend_type_size_bytes_quiet(&r->type) == inv_backend_type_size_bytes_quiet(&l->type)
              && NODE(r->left_1c)->opcode_0a == OP_INDIRECT && !NODE(r->left_1c)->type.derivation_count
              && (NODE(r->left_1c)->type.kind_qualifiers & 0x0f) >= 2 && (NODE(r->left_1c)->type.kind_qualifiers & 0x0f) <= 5
              && !inv_rules_off("print_assign_narrow_bare") )
      /* (an integer read cast to the destination's own size as an assignment's value: the assignment's conversion
         (convert_for_assignment 0040bcb5, backend_convert_expression_type 00489c3c narrowing a read to its low part) gives
         the same bits, one tree (traced: the original compiler trace analysis/phase12/traces/narrow-store-v1.txt:
         `rtc.bcd_sec = td_p[1]` and `= (signed char) td_p[1]` (19:22 ... +3) each, MOVE.B 3(A0),_rtc)) */
      c_expr(t, l, 14), c_put(t, " = "), c_expr(t, NODE(r->left_1c), 1);
    else if ( p == 2 )
    {
      const InvType *store = c_store_narrowing;
      InvType store_type;
      int result_kind = -1;
      if ( op == OP_ASSIGN && r->opcode_0a == OP_CONST && !r->type.derivation_count && !l->type.derivation_count && (l->type.kind_qualifiers & 0x20)
           && ((l->type.kind_qualifiers & 0x0f) == 2 || (l->type.kind_qualifiers & 0x0f) == 3)
           && (r->type.kind_qualifiers & 0x0f) == (l->type.kind_qualifiers & 0x0f) && !inv_rules_off("print_unsigned_store") )
        c_unsigned_store = r;   /* (a constant stored to an unsigned char or short: its value in the destination's type,
                                   the conversion's (convert_for_assignment 0040bcb5 makes the literal the destination's
                                   type), `kbd_buff[0] = 128` (traced: the original compiler trace
                                   analysis/phase12/traces/unsigned-store-v1.txt: 128, -128 and 0x80 MOVE.B #0x80 each,
                                   65535 and -1 MOVE.W #0xFFFF each)) */
      c_expr(t, l, 14), c_put(t, " "), c_put(t, text), c_put(t, " "), c_soft(t);
      natural_type(l, &store_type);
      /* A zero-offset array element still has its aggregate's natural type.
         Its nominal scalar, checked through the declared aggregate, supplies
         the same store context. 0043e553/0040f033; char_cast/plain trace. */
      if ( op == OP_ASSIGN && l->opcode_0a == OP_INDIRECT
           && (store_type.derivation_count || (store_type.kind_qualifiers & 0x0f) >= 9) )
      {
        InvType scalar;
        if ( inv_parse_operator_c_scalar_at(&store_type, 0, inv_backend_type_size_bytes_quiet(&l->type), &scalar)
             && same_c_type(&scalar, &l->type) )
          store_type = scalar;
      }
      if ( op == OP_ASSIGN && !store_type.derivation_count
           && ((store_type.kind_qualifiers & 0x0f) == 2 || (store_type.kind_qualifiers & 0x0f) == 3) )
        c_store_narrowing = &store_type;
      /* 00489c3c may retype an integer call's result in place. The declared
         bcall result, not that retyped node, identifies the store conversion. */
      if ( op == OP_ASSIGN && c_store_narrowing && (r->flags_08 & 0x100) && !r->type.derivation_count
           && (r->type.kind_qualifiers & 0x0f) == (store_type.kind_qualifiers & 0x0f)
           && (r->opcode_0a == OP_CALL || r->opcode_0a == OP_ARGUMENT_SEQUENCE)
           && (result_kind = inv_bcall_result_kind(NODE(r->opcode_0a == OP_CALL ? r->left_1c : r->right_20))) >= 0
           && !(result_kind & ~0xff) && (result_kind & 0x0f) >= 2 && (result_kind & 0x0f) <= 5
           && !inv_rules_off("print_store_integer_promotion") )
      {
        c_store_narrowing = 0;
        c_expr_node(t, r, 1);
      }
      else
        c_expr(t, r, 1);
      c_store_narrowing = store;
      c_unsigned_store = 0;
    }
    else if ( op >= OP_EQ && op <= OP_GE )
      c_compared(t, l, p - 1), c_put(t, " "), c_put(t, text), c_put(t, " "), c_soft(t), c_compared(t, r, p);
    else if ( op == OP_ADD && !n->type.derivation_count && (n->type.kind_qualifiers & 0x0f) >= 2 && (n->type.kind_qualifiers & 0x0f) <= 5
              && (negative_constant(r) || negative_constant(l)) && !inv_rules_off("print_negative_sum") )
    {
      /* (an integer sum with a negative constant: the source's difference, construct_73 0040ed6a making `a - c` the sum
         of -c and a, one code (traced: the original compiler trace analysis/phase12/traces/negative-sum-v1.txt:
         an int's, an unsigned's and a pointer's alike, `x + -5` and `x - 5`; a float's constant pooled elsewhere, so not
         printed so)) */
      char x[32];
      int sub;
      InvNode *c = negative_constant(r) ? r : l, *v = c == r ? l : r;
      binary_text(OP_SUB, &sub);
      lib_sprintf(x, " - %d", -constant_value(c));
      c_expr(t, v, sub - 1), c_put(t, x);
    }
    else if ( op == OP_ADD && !n->type.derivation_count && (n->type.kind_qualifiers & 0x0f) < 6 && r->opcode_0a == OP_NEG
              && !inv_rules_off("print_negate_difference") )
    {
      /* (an integer sum with a negated right operand (a floating one print_floating_difference's above): construct_73
         0040ed6a (its lines 89-97) builds every arithmetic `a - b` as
         construct_72(a, make_negate(b)), the sum of a and -b: the source's difference (traced:
         the original compiler trace analysis/phase12/traces/neg-operand-v1.txt: `32 - N` and `32 + -N` one tree,
         (72 (CONST 32) (16 N)), one code)) */
      int sub;
      binary_text(OP_SUB, &sub);
      c_expr(t, l, sub - 1), c_put(t, " - "), c_expr(t, implicit_stripped(NODE(r->left_1c)), sub);
    }
    else if ( (op == OP_AND || op == OP_OR || op == OP_XOR || (op == OP_ADD && !n->type.derivation_count && !r->type.derivation_count))
              && l->opcode_0a == OP_CONST && !l->type.derivation_count && r->opcode_0a != OP_CONST && !inv_rules_off("print_constant_right") )
      /* (a bitwise operation's or an integer sum's constant the tree's first operand printed after the other, `bcd_hex
         (x) & 0x1F`: make_binary_folded 0040c91a orders the constant itself (a first constant swapped second at its line
         83, then an integer constant put first for & | ^ unless a single bit's, for + above add_constant_first_threshold,
         lines 177-193), so the source's order is lost and either spelling gives the tree (traced:
         the original compiler trace analysis/phase12/traces/constant-order-v1.txt: AND.L #0x1F,D1 for each
         order, MOVE.W #0x4400,D0 / AND.W _P,D0 each)) */
      c_expr(t, r, p - 1), c_put(t, " "), c_put(t, text), c_put(t, " "), c_soft(t), c_expr(t, l, p);
    else
      c_expr(t, l, p - 1), c_put(t, " "), c_put(t, text), c_put(t, " "), c_soft(t), c_expr(t, r, p);
    if ( p <= priority )
      c_put(t, ")");
    return;
  }
  switch ( op )
  {
    case OP_VARIABLE:
      if ( c_identity_address(t, n, (int)n->left_1c, priority) )
        return;
      if ( n->flags_08 & 0x100 )
      {
        /* its address cast (an array's name decays: no address taken) */
        const InvType *declared = (const InvType *)((int)n->left_1c + 24);
        c_put(t, "((");
        c_type(t, &n->type, "");
        c_put(t, ") ");
        if ( (n->flags_08 & 4) && n->unknown_2c == 0x0b && declared->derivation_count && derivation_kind_at(declared, 0) == 3 )
        {
          /* &arr[0] (the subscript's convert_for_address) */
          c_put(t, "&");
          c_put(t, inv_ccm_symbol_text_name((int)n->left_1c));
          c_put(t, "[0]");
        }
        else if ( !c_aggregate_address(t, (int)n->left_1c, 0, &n->type) )
        {
          if ( !(declared->derivation_count && derivation_kind_at(declared, 0) == 3) )
            c_put(t, "&");
          c_put(t, inv_ccm_symbol_text_name((int)n->left_1c));
        }
        c_put(t, ")");
        return;
      }
      {
        /* an array's address: its name decays (decay_operand) */
        const InvType *declared = (const InvType *)((int)n->left_1c + 24);
        if ( !(declared->derivation_count && derivation_kind_at(declared, 0) == 3) )
          c_put(t, "&");
      }
      c_put(t, inv_ccm_symbol_text_name((int)n->left_1c));
      return;
    case OP_INDIRECT:
      c_indirection(t, n, priority);
      return;
    case OP_SYMBOL:
      c_symbol_address(t, n, priority);
      return;
    case OP_CONST:
      c_constant(t, n, priority);
      return;
    case OP_CONVERT:
      if ( n->flags_08 & 0x100 )
      {
        /* (a cast's operand is parse_unary_value 004405fd's, no implicit conversion added (parse_postfix_expression
           0043e553 at 693-698: convert_for_address of it, flag 0x100): a conversion there is a cast of its own) */
        InvNode *o = NODE(n->left_1c);
        int inner = o->opcode_0a == OP_CONVERT && !(o->flags_08 & 0x100), own = 0, base = n->type.kind_qualifiers & 0x0f;
        const InvType *narrowing = c_narrowing;
        if ( !inner && cast_form(o) == 1 && same_c_type(&o->type, &n->type) && !inv_rules_off("print_cast_pointer_integer") )
        {
          c_expr(t, o, priority);   /* (a pointer's conversion to the cast's own integer printing its cast itself: one) */
          return;
        }
        if ( c_narrowing && !n->type.derivation_count
             && (same_c_type(&n->type, c_narrowing)
                 || (inv_backend_type_size_bytes_quiet(&n->type) == inv_backend_type_size_bytes_quiet(c_narrowing)
                     && (n->type.kind_qualifiers & 0x0f) >= 2 && (n->type.kind_qualifiers & 0x0f) <= 3
                     && !inv_rules_off("print_narrowed_operands_size"))) )
        {
          /* (an operand's narrowing to the enclosing narrowing cast's type: that cast's own -- backend_convert_expression_type
             00489c3c (LABEL_95) narrows a sum, a difference, a bitwise operation, a read through its operands, so
             `(short) (15 + plot_cursor)` and `(short) (15 + (short) plot_cursor)` are one tree (72:13 (CONST:3 15)
             (19:3 plot_cursor+2)) at codexp (traced: the original compiler trace
             analysis/phase12/traces/short-argument-v1.txt; switch print_narrowed_operands); a narrowing of the other
             signedness the same low bits, `(unsigned short) (Opt[1] - 2)` and `(unsigned short) ((short) Opt[1] - 2)`
             one code (the original compiler trace b; switch print_narrowed_operands_size)) */
          c_expr(t, o, priority);
          return;
        }
        if ( !n->type.derivation_count && (base == 2 || base == 3) && inv_backend_convert_expression_type_narrowed_by_operands((signed char)implicit_stripped(o)->opcode_0a)
             && !inv_rules_off("print_narrowed_operands") )
          c_narrowing = &n->type;   /* (its operand's own narrowings to this type implied) */
        if ( (inner || (o->opcode_0a == OP_SYMBOL && (o->flags_08 & 0x100))) && same_c_type(&o->type, &n->type)
             && !inv_rules_off("print_cast_same_type") )
          own = o->opcode_0a == OP_SYMBOL, inner = 0;   /* (the operand's conversion to the cast's own type, `signed`
                          apart, or a symbol retyped so in place: the cast's (traced: the original compiler trace
                          analysis/phase12/traces/cast-same-type-v1.txt: `(int) F` and `(int) (signed int) F` one tree at
                          split_calls 00459663, SYM:14 F3, the symbol retyped in place)) */
        c_put(t, cast_bare(priority) ? "(" : "((");
        c_type(t, &n->type, "");
        c_put(t, ") ");
        if ( inner )
          o->flags_08 |= 0x100;
        if ( own )
          o->flags_08 &= ~0x100;
        c_expr(t, o, 15);
        c_narrowing = narrowing;
        if ( inner )
          o->flags_08 &= ~0x100;
        if ( own )
          o->flags_08 |= 0x100;
        c_put(t, cast_bare(priority) ? "" : ")");
      }
      else
        c_expr(t, NODE(n->left_1c), priority);
      return;
    case OP_NEG:
    case OP_COMPL:
      {
        /* (a prefix operator binds as a cast does (cast_bare): below a unary operand's priority no parentheses of its
           own, `x = -y`; switch print_unary_bare) */
        int bare = priority <= 14 && !inv_rules_off("print_unary_bare");
        c_put(t, op == OP_NEG ? (bare ? "-" : "(-") : (bare ? "~" : "(~"));
        c_expr(t, implicit_stripped(NODE(n->left_1c)), 15);
        c_put(t, bare ? "" : ")");
      }
      return;
    case OP_NEG_IN_PLACE:
    case OP_COMPL_IN_PLACE:
      /* make_assignment 0040f033 at 171-176: x = -x and x = ~x (the operand the same expression as the left,
         ccm_same_expression) become the unary in place (backend_normalized_opcodes[16 / 17]) over the left; traced:
         the original compiler trace analysis/phase12/traces/compl-in-place-v1.txt */
      if ( priority >= 2 )
        c_put(t, "(");
      c_expr(t, NODE(n->left_1c), 14);
      c_put(t, op == OP_NEG_IN_PLACE ? " = -" : " = ~");
      c_expr(t, NODE(n->left_1c), 15);
      if ( priority >= 2 )
        c_put(t, ")");
      return;
    case OP_TEST:
      if ( inv_rules_off("print_condition_test") )
        break;
      c_expr(t, NODE(n->left_1c), priority);   /* (a value's test against zero, a condition's: C's truth of the value) */
      return;
    case OP_LNOT:
      if ( !n->third_24 )
        c_expr(t, NODE(n->left_1c), priority);     /* a transparent LNOT */
      else if ( implicit_stripped(NODE(n->left_1c))->opcode_0a >= OP_EQ && implicit_stripped(NODE(n->left_1c))->opcode_0a <= OP_GE
                && !inv_rules_off("print_not_relation") )
      {
        /* (a negated comparison: the inverted relation, one code -- a comparison's value is its branch on the condition
           code (a float's or a double's on the integer __cmps / __cmpd returns), `!(a <= b)` the branch `a > b` takes
           (traced: the original compiler trace analysis/phase12/traces/not-relation-v1.txt: a float's in a
           conditional expression, a double's and an int's in an if)) */
        InvNode *o = implicit_stripped(NODE(n->left_1c));
        int op2 = o->opcode_0a == OP_EQ ? OP_NE : o->opcode_0a == OP_NE ? OP_EQ : o->opcode_0a == OP_LT ? OP_GE : o->opcode_0a == OP_GE ? OP_LT
                  : o->opcode_0a == OP_GT ? OP_LE : OP_GT, p2;
        const char *text2 = binary_text(op2, &p2);
        if ( p2 <= priority )
          c_put(t, "(");
        c_compared(t, implicit_stripped(NODE(o->left_1c)), p2 - 1), c_put(t, " "), c_put(t, text2), c_put(t, " ");
        c_compared(t, implicit_stripped(NODE(o->right_20)), p2);
        if ( p2 <= priority )
          c_put(t, ")");
      }
      else if ( !inv_rules_off("print_not_bare") )
        c_put(t, "!"), c_truth_node = implicit_stripped(NODE(n->left_1c)), c_expr(t, NODE(n->left_1c), 15);   /* (a prefix operator binds above every binary one: no parentheses
                                                           of its own, `if (!x)`, `!(a <= b) ? c : d`; its operand's as
                                                           a unary's) */
      else
        c_put(t, "(!"), c_expr(t, NODE(n->left_1c), 15), c_put(t, ")");
      return;
    case OP_ADDRESS:
      c_put(t, "(&");
      c_expr(t, NODE(n->left_1c), 15);
      c_put(t, ")");
      return;
    case OP_CALL:
      c_callee(t, NODE(n->left_1c));
      c_put(t, "()");
      return;
    case OP_ARGUMENT_SEQUENCE:
      c_callee(t, NODE(n->right_20));
      c_put(t, "(");
      c_arguments(t, NODE(n->left_1c), NODE(n->right_20));
      c_put(t, ")");
      return;
    case OP_COMMA_VALUE:
      c_put(t, "(");
      c_expr(t, NODE(n->left_1c), 1);
      c_put(t, ", ");
      c_expr(t, NODE(n->right_20), 1);
      c_put(t, ")");
      return;
    case OP_CONDITIONAL:
    case OP_CONDITIONAL_VALUE:
    {
      /* (parse_operator's `a || b`, make_conditional(a, 1, !!b), and `a && b`, make_conditional(a, !!b, 0): priorities 5
         and 6, the left operand's own, the right one's in parentheses where it binds no tighter: the tree as given) */
      InvNode *x = NODE(n->right_20), *y = NODE(n->third_24);
      int or = x->opcode_0a == OP_CONST && !x->type.derivation_count && x->left_1c == 1, and = y->opcode_0a == OP_CONST
               && !y->type.derivation_count && y->left_1c == 0 && !or;
      if ( or || and )
      {
        if ( (or ? 5 : 6) <= priority )
          c_put(t, "(");
        c_truth_node = implicit_stripped(NODE(n->left_1c)), c_expr(t, NODE(n->left_1c), (or ? 5 : 6) - 1), c_put(t, or ? " || " : " && ");
        c_truth_node = implicit_stripped(or ? y : x), c_expr(t, or ? y : x, or ? 5 : 6);
        if ( (or ? 5 : 6) <= priority )
          c_put(t, ")");
        return;
      }
    }
      c_put(t, "(");
      c_truth_node = implicit_stripped(NODE(n->left_1c)), c_expr(t, NODE(n->left_1c), 4);
      c_put(t, " ? ");
      c_expr(t, NODE(n->right_20), 1);
      c_put(t, " : ");
      c_expr(t, NODE(n->third_24), 4);
      c_put(t, ")");
      return;
    default:
    {
      char x[32];
      lib_sprintf(x, "op %d", op);
      c_fail(t, x);
    }
  }
}

/* an expression tree (the compiler's nodes) as C text: 1 when it prints.  O(nodes) */
/* (a read or a store through a constant address: the address, 0 none.  O(1)) */
static unsigned int device_address(const InvNode *x)
{
  return x && x->opcode_0a == OP_INDIRECT && x->left_1c && implicit_stripped(NODE(x->left_1c))->opcode_0a == OP_CONST
         ? (unsigned int)implicit_stripped(NODE(x->left_1c))->left_1c : 0;
}
/* (a read or a store through a constant address, a device's register (its value a number).  O(1)) */
static int device_access(const InvNode *x)
{
  return x && x->opcode_0a == OP_INDIRECT && x->left_1c && implicit_stripped(NODE(x->left_1c))->opcode_0a == OP_CONST;
}
/* (a char not unsigned below its promotions' conversions, no derivation: a plain char's or one a compare narrowed, the
   signedness keyword's flag (0x10) the narrowing's to lose (crunch retypes a compared char read signed: the forward's
   `CL[1] == '4'` at codexp (86:14 (19:2 ...) (CONST:2 52))).  O(the conversions)) */
static int plain_char(const InvNode *x)
{
  while ( x && x->opcode_0a == OP_CONVERT )
    x = NODE(x->left_1c);
  return x && !x->type.derivation_count && (x->type.kind_qualifiers & 0x0f) == 2 && !(x->type.kind_qualifiers & 0x20) && !device_access(x);
}
/* A qualified register below one bitwise mask: equality's constant context,
 * never a direct whole-memory read or an ordered threshold. Known-C trace
 * register-compare-trace-v1.txt. O(conversions + log devices), O(1) memory. */
static unsigned int masked_device(InvNode *n, int *bytes)
{
  InvNode *a;
  int side;
  n = n ? implicit_stripped(n) : 0;
  if ( n && (n->opcode_0a == OP_AND || n->opcode_0a == OP_OR || n->opcode_0a == OP_XOR) )
    for ( side = 0; side < 2; ++side )
      if ( (a = implicit_stripped(NODE(side ? n->right_20 : n->left_1c))) && device_address(a) && device_lvalue(device_address(a)) )
        return *bytes = inv_backend_type_size_bytes_quiet(&a->type), device_address(a);
  return 0;
}

/* Register mask/assignment context retained with its actual access width. A
 * folded constant's own type can be a promoted int (word/byte are different).
 * O(1) time and memory; bounded by the existing printer's 64 mask slots. */
static void mask_note(InvNode *c, int kind, unsigned int address, int bytes)
{
  if ( c && c->opcode_0a == OP_CONST && !c->type.derivation_count && !(c->flags_08 & 0x100) && c_mask_constants < 64 )
  {
    if ( kind == 4 && !(c->type.kind_qualifiers & 0x20) )
    {
      int base = c->type.kind_qualifiers & 0x0f;
      int value = base == 2 ? (int)(signed char)c->left_1c : base == 3 ? (int)(short)c->left_1c : (int)c->left_1c;
      if ( value < 0 )
        return;   /* Equality's negative value is not a bitwise mask at its width. */
    }
    c_mask_and[c_mask_constants] = (char)(kind == 4 ? 0 : kind), c_mask_register[c_mask_constants] = address;
    c_mask_bytes[c_mask_constants] = (unsigned char)bytes, c_mask_constant[c_mask_constants++] = c;
  }
}

/* make_binary_folded 0040c91a + make_assignment 0040f033, known-C trace
 * register-trace-v3.txt: 1..193. PLATFORM context flows only into a register's
 * bitwise RHS, or across ==/!= of a register mask. O(nodes) time, O(depth) memory. */
static void mask_constants_in(InvNode *n, unsigned int inherited, int inherited_bytes)
{
  int op, bitwise, side, bytes = 0;
  unsigned int address = 0;
  InvNode *a, *b;
  if ( !n || (op = (signed char)n->opcode_0a) < 0 || op >= 98 || (opcode_class_flags_po[op] & 0x10) )
    return;
  a = NODE(n->left_1c), b = (opcode_class_flags_po[op] & 0x20) ? 0 : NODE(n->right_20);
  bitwise = op == OP_AND || op == OP_OR || op == OP_XOR || op == OP_AND_ASSIGN || op == OP_OR_ASSIGN || op == OP_XOR_ASSIGN;
  if ( (op == OP_ASSIGN || (op >= OP_EQ && op <= OP_GE)) && a && b )
  {
    InvNode *left = implicit_stripped(a), *right = implicit_stripped(b);
    if ( plain_char(left) )
      mask_note(right, 2, 0, 0);
    else if ( op == OP_ASSIGN && device_access(left) && !inv_rules_off("print_device_hex") )
      address = device_address(left), bytes = inv_backend_type_size_bytes_quiet(&left->type), mask_note(right, 3, address, bytes);
    else if ( op != OP_ASSIGN && plain_char(right) )
      mask_note(left, 2, 0, 0);
    else if ( op == OP_EQ || op == OP_NE )
    {
      if ( (address = masked_device(left, &bytes)) )
        mask_note(right, 4, address, bytes);
      else if ( (address = masked_device(right, &bytes)) )
        mask_note(left, 4, address, bytes);
      address = 0;
    }
  }
  if ( bitwise )
  {
    address = inherited, bytes = inherited_bytes;
    for ( side = 0; side < 2; ++side )
    {
      InvNode *other = side ? a : b, *c = side ? b : a;
      unsigned int direct = other ? device_address(implicit_stripped(other)) : 0;
      int width = direct ? inv_backend_type_size_bytes_quiet(&implicit_stripped(other)->type) : bytes;
      mask_note(c ? implicit_stripped(c) : 0, op == OP_AND || op == OP_AND_ASSIGN, direct ? direct : address, width);
    }
  }
  mask_constants_in(a, bitwise ? address : 0, bitwise ? bytes : 0);
  if ( b )
    mask_constants_in(b, bitwise || op == OP_ASSIGN ? address : 0, bytes);
  if ( op == OP_CONDITIONAL || op == OP_CONDITIONAL_VALUE )
    mask_constants_in(NODE(n->third_24), 0, 0);
}

/* Context collection for the existing expression printer. O(nodes), O(depth). */
static void mask_constants(InvNode *n)
{
  mask_constants_in(n, 0, 0);
}

/* an argument's tree as C text, as a call prints it (c_argument_member: its pointer type the call's to drop; a cast of its
   own over it looked through); 1 if it prints.  O(the tree) */
int inv_parse_operator_c_argument(void *node, char *out, int size)
{
  InvNode *v = node ? implicit_stripped((InvNode *)node) : 0;
  int r;
  c_lost_type = v && v->opcode_0a == OP_CONVERT && (v->flags_08 & 0x100) && NODE(v->left_1c) ? implicit_stripped(NODE(v->left_1c)) : v;
  c_lost_cast = c_lost_type != v ? v : 0;
  r = inv_parse_operator_c_expression(c_lost_cast ? c_lost_type : node, out, size);
  c_lost_type = c_lost_cast = 0;
  return r;
}

/* a condition's tree as C text, its root a truth (a branch's condition, a statement's test: print_truth_narrow_and's
   context); 1 if it prints.  O(the tree) */
int inv_parse_operator_c_condition(void *node, char *out, int size)
{
  c_truth_node = node ? implicit_stripped((InvNode *)node) : 0;
  return inv_parse_operator_c_expression(node, out, size);
}
/* an expression tree as C text (its bitwise operations' masks noted first, mask_constants); 1 if it prints.  O(the tree) */
int inv_parse_operator_c_expression(void *node, char *out, int size)
{
  CText t;
  t.out = out, t.size = size, t.n = 0, t.error = 0;
  out[0] = 0;
  c_layout_active = out, c_layout_breaks = 0;
  c_mask_constants = 0, mask_constants((InvNode *)node);
  c_post_count = 0;   /* (no statement's postfix map: an expression's own COMMA heads only) */
  {
    /* (a value with its post effect as a COMMA's tail, inv_remove_sides_merge's postfix: the value printed with v++ /
       v-- at its first read of v, as the arguments' COMMA tails are) */
    InvNode *n = (InvNode *)node;
    int entry, delta;
    if ( n && n->opcode_0a == OP_COMMA && post_effect(NODE(n->right_20), &entry, &delta) && reads_entry(NODE(n->left_1c), entry)
         && !inv_rules_off("remove_sides_postfix") )
      c_post_entry[0] = entry, c_post_delta[0] = delta, c_post_used[0] = 0, c_post_count = 1, node = NODE(n->left_1c);
  }
  c_expr(&t, (InvNode *)node, 0);
  c_layout_active = 0;
  if ( t.n + 1 > c_layout_capacity )
    c_layout_capacity = t.n + 1, c_layout_flat = realloc(c_layout_flat, (unsigned int)c_layout_capacity);
  memcpy(c_layout_flat, out, (unsigned int)(t.n + 1));
  return !t.error && (!c_post_count || c_post_used[0]);
}

/* an expression statement's tree as C text (its value unread: a v += 1 / v -= 1 printed v++ / v--, c_expr_node's
   statement_increment); 1 if it prints.  O(the tree) */
int inv_parse_operator_c_statement(void *node, char *out, int size)
{
  int printed;
  c_statement_root = (InvNode *)node;
  printed = inv_parse_operator_c_expression(node, out, size);
  c_statement_root = 0;
  return printed;
}

/* 0040bcb5/00489c3c's constant conversion at an assignment, including a
   004436fc dead assignment whose store node was lost. Its nominal destination
   supplies the unsigned byte/word range; other types retain their explicit
   conversion. Known C: cast_store_fields_literals.c, trace-v1.txt:1058-1222.
   O(type derivations + output length) time, O(type text length) memory. */
int inv_parse_operator_c_assignment_literal(const InvType *type, unsigned int value, char *out, int size)
{
  InvNode n, *saved = c_unsigned_store;
  char text[192];
  int base = type->kind_qualifiers & 0x0f, printed;
  if ( !type->derivation_count && (type->kind_qualifiers & 0x20) && (base == 2 || base == 3)
       && !inv_rules_off("print_unsigned_store") && !inv_rules_off("print_typed_store_literal") )
  {
    memset(&n, 0, sizeof(n));
    n.opcode_0a = OP_CONST, n.type = *type, n.flags_08 = 0x100, n.left_1c = value;
    c_unsigned_store = &n;
    printed = inv_parse_operator_c_expression(&n, out, size);
    c_unsigned_store = saved;
    return printed;
  }
  if ( !inv_parse_operator_c_type(type, "", text, sizeof(text)) )
    return 0;
  printed = snprintf(out, (unsigned int)size, "(%s) 0x%Xu", text, value);
  return printed >= 0 && printed < size;
}

/* a return statement's value as C text (statement 00411a57 at 1118-1120: a value returned in memory, return_in_memory, is
   bb_eret's make_address_node of the expression, so the expression is its pointee: printed as the read of it, as
   INV_ST_RETURN's; switch parse_operator_return_memory), else the value's own; 1 if it prints.  O(the tree) */
int inv_parse_operator_c_return_value(void *node, char *out, int size)
{
  CText t;
  InvNode *value = (InvNode *)node, read;
  if ( !value || !return_in_memory || inv_rules_off("parse_operator_return_memory") )
    return inv_parse_operator_c_expression(node, out, size);
  t.out = out, t.size = size, t.n = 0, t.error = 0;
  out[0] = 0, c_post_count = 0;
  value = implicit_stripped(value);
  if ( value->opcode_0a == OP_ADDRESS && value->left_1c )
    c_expr(&t, NODE(value->left_1c), 0);   /* (make_address_node's ADDRESS of the expression: the expression) */
  else
  {
    read = *value;   /* (an address folded into a constant or a symbol: its read) */
    read.opcode_0a = OP_INDIRECT, read.left_1c = (unsigned int)value, read.flags_08 = 0;
    pointee(&value->type, &read.type);
    c_indirection(&t, &read, 15);
  }
  return !t.error;
}

/* a type as C text with a declarator ("" for an abstract one), c_type's text for other files: a kind's type named in
   another compilation (a typedef of it); 1 if it prints */
int inv_parse_operator_c_type(const InvType *type, const char *declarator, char *out, int size)
{
  CText t;
  t.out = out, t.size = size, t.n = 0, t.error = 0;
  out[0] = 0;
  c_type(&t, type, declarator);
  return !t.error;
}

/* ---------- statements ---------- */

typedef struct
{
  CText *t;
  const InvStmts *s;
  const InvFlow *flow;
  const char *declarations;
  int depth, line;    /* the output's current line (0: none yet) */
} CStmt;

static void c_indent(CStmt *c)
{
  int k;
  for ( k = 0; k < c->depth; ++k )
    c_put(c->t, "  ");
}

/* the source line of a statement label (+18: new_label_symbol's token position) */
static int label_line(int ident)
{
  return ident > 0x10000 ? *(unsigned short *)(ident + 18) : 0;
}

/* to the line: the statements keep their source lines (the allocator measures lifetimes
   by them, the .S records list them): newlines up to it, or on the same line */
static void c_at(CStmt *c, int line)
{
  if ( line > c->line && c->line )
  {
    while ( c->line < line )
      c_put(c->t, "\n"), ++c->line;
    c_indent(c);
  }
  else if ( !c->line )
    c->line = line > 0 ? line : 1;
  else
    c_put(c->t, " ");
}

/* a statement's items: the hoisted assignments of call results to temporaries, then its
   expression; the temporaries print as their calls.  with_last 0: every item a comma
   prefix (a condition's hoisted items) */
extern int __cdecl ccm_same_expression_real(int a, int b) __asm__("FUN_004848f7");

/* a post effect: v += c (or v -= c) of a variable by a constant, the constant read in the variable's width (make_increment
   adds -1 converted to the type: 255 to an unsigned char is its decrement).  O(1) */
static int post_effect(InvNode *x, int *entry, int *delta)
{
  InvNode *l, *r;
  int value, size;
  if ( !x || (x->opcode_0a != OP_ADD_ASSIGN && (x->opcode_0a != OP_SUB_ASSIGN || inv_rules_off("remove_sides_postfix"))) )
    return 0;
  l = NODE(x->left_1c), r = implicit_stripped(NODE(x->right_20));
  if ( l->opcode_0a != OP_INDIRECT || NODE(l->left_1c)->opcode_0a != OP_VARIABLE || r->opcode_0a != OP_CONST )
    return 0;
  value = (int)r->left_1c, size = inv_backend_type_size_bytes_quiet((const InvType *)&l->type);
  if ( !inv_rules_off("remove_sides_postfix") )
    value = size == 1 ? (signed char)value : size == 2 ? (short)value : value;
  *entry = (int)NODE(l->left_1c)->left_1c, *delta = (x->opcode_0a == OP_SUB_ASSIGN ? -value : value) > 0 ? 1 : -1;
  return 1;
}

/* the items after a statement's main one: its post effects, then (a volatile result)
   a read of what it assigned: the postfix map set, how many items they are (else -1) */
static int postfix_items(CStmt *c, int main, int end)
{
  InvNode *m = NODE(c->flow->item[main].ident);
  int k, entry, delta;
  c_post_count = 0;
  for ( k = main + 1; k < end; ++k )
  {
    InvNode *x = NODE(c->flow->item[k].ident);
    if ( post_effect(x, &entry, &delta) && c_post_count < 8 )
    {
      c_post_entry[c_post_count] = entry, c_post_delta[c_post_count] = delta, c_post_used[c_post_count++] = 0;
      continue;
    }
    if ( k == end - 1 && c_post_count && x && x->opcode_0a == OP_INDIRECT && m->opcode_0a >= OP_ASSIGN && m->opcode_0a <= OP_MOD_ASSIGN
         && ccm_same_expression_real((int)x, (int)m->left_1c) )
      continue;      /* the expression's volatile result read again */
    c_post_count = 0;
    return -1;
  }
  return end - main - 1;
}

static void c_items(CStmt *c, int first, int count, int with_last)
{
  int k;
  c_temp_count = 0;
  c_post_count = 0;
  if ( with_last )
  {
    /* the main item (the first after the temporaries) and its post effects */
    int main = first;
    while ( main < first + count )
    {
      InvNode *x = NODE(c->flow->item[main].ident);
      if ( !(x && x->opcode_0a == OP_ASSIGN && NODE(x->left_1c)->opcode_0a == OP_INDIRECT
             && NODE(NODE(x->left_1c)->left_1c)->opcode_0a == OP_VARIABLE && is_temporary((int)NODE(NODE(x->left_1c)->left_1c)->left_1c)) )
        break;
      ++main;
    }
    if ( main < first + count - 1 && postfix_items(c, main, first + count) > 0 )
    {
      for ( k = first; k < main && c_temp_count < 32; ++k )
      {
        InvNode *x = NODE(c->flow->item[k].ident);
        c_temp_entry[c_temp_count] = (int)NODE(NODE(x->left_1c)->left_1c)->left_1c;
        c_temp_value[c_temp_count++] = NODE(x->right_20);
      }
      c_expr(c->t, NODE(c->flow->item[main].ident), 0);
      for ( k = 0; k < c_post_count; ++k )
        if ( !c_post_used[k] )
          c_put(c->t, ", "), c_put(c->t, inv_ccm_symbol_text_name(c_post_entry[k])), c_put(c->t, c_post_delta[k] > 0 ? "++" : "--");
      c_post_count = 0;
      return;
    }
  }
  for ( k = first; k < first + count; ++k )
  {
    InvNode *x = NODE(c->flow->item[k].ident);
    if ( (k < first + count - 1 || !with_last) && x && x->opcode_0a == OP_ASSIGN && NODE(x->left_1c)->opcode_0a == OP_INDIRECT
         && NODE(NODE(x->left_1c)->left_1c)->opcode_0a == OP_VARIABLE && is_temporary((int)NODE(NODE(x->left_1c)->left_1c)->left_1c)
         && c_temp_count < 32 )
    {
      c_temp_entry[c_temp_count] = (int)NODE(NODE(x->left_1c)->left_1c)->left_1c;
      c_temp_value[c_temp_count++] = NODE(x->right_20);
      continue;
    }
    if ( k < first + count - 1 || !with_last )
    {
      c_expr(c->t, x, 1);
      c_put(c->t, ", ");
    }
    else
      c_expr(c->t, x, 0);
  }
}

/* a condition the AST holds as bb_ebcc's (branch when true): its boolean text; negate:
   the source's (the statement passed make_logical_not of it) */
static void c_condition(CStmt *c, int i, int negate);

static void c_leaf(CStmt *c, const InvStmt *st, int negate)
{
  InvNode *x = NODE(st->ident[0]);
  int lnot = st->ident[1] - 2, items = st->items;
  if ( st->value == 1 || st->value == 2 )
  {
    c_put(c->t, (st->value == 1) != (negate != 0) ? "1" : "0");
    return;
  }
  if ( items )
  {
    c_put(c->t, "(");
    c_items(c, st->item_first, items, 0);
    {
      int k;
      for ( k = st->item_first; k < st->item_first + items; ++k )
        ;
    }
  }
  if ( x && x->opcode_0a == OP_LNOT && lnot >= 0 )
  {
    /* an LNOT root: its flag the front end's (lnot), 1 a negation */
    int value_negated = lnot != 0;
    InvNode *child = NODE(x->left_1c);
    if ( (child->flags_08 & 0x104) == 4 && child->unknown_2c == 0x0b )
    {
      /* a pointer compared with 0 (construct_86_91 converted it, convert_for_address) */
      c_put(c->t, "(");
      c_expr(c->t, child, 10);
      c_put(c->t, value_negated != (negate != 0) ? " == 0)" : " != 0)");
    }
    else if ( value_negated != (negate != 0) )
      c_put(c->t, "!("), c_expr(c->t, child, 0), c_put(c->t, ")");
    else
      c_expr(c->t, child, 3);
  }
  else if ( negate )
    c_put(c->t, "!("), c_expr(c->t, x, 0), c_put(c->t, ")");
  else
    c_expr(c->t, x, 3);
  if ( items )
    c_put(c->t, ")");
}

static void c_condition(CStmt *c, int i, int negate)
{
  const InvStmt *st = &c->s->stmt[i];
  if ( st->kind == INV_ST_CHOICE )
  {
    /* l ? r : t, branch when true: !(l ? r : t) = l ? !r : !t */
    const InvStmt *r = &c->s->stmt[st->ident[1]], *x = &c->s->stmt[st->ident[2]];
    c_put(c->t, "(");
    if ( r->kind == INV_ST_CONDITION && (r->value == 1 || r->value == 2) )
    {
      int r_true = (r->value == 1) != (negate != 0);
      if ( r_true )
        c_condition(c, st->ident[0], 0), c_put(c->t, " || "), c_condition(c, st->ident[2], negate);
      else
        c_condition(c, st->ident[0], 1), c_put(c->t, " && "), c_condition(c, st->ident[2], negate);
    }
    else if ( x->kind == INV_ST_CONDITION && (x->value == 1 || x->value == 2) )
    {
      int t_true = (x->value == 1) != (negate != 0);
      if ( t_true )
        c_condition(c, st->ident[0], 1), c_put(c->t, " || "), c_condition(c, st->ident[1], negate);
      else
        c_condition(c, st->ident[0], 0), c_put(c->t, " && "), c_condition(c, st->ident[1], negate);
    }
    else
    {
      c_condition(c, st->ident[0], 0);
      c_put(c->t, " ? ");
      c_condition(c, st->ident[1], negate);
      c_put(c->t, " : ");
      c_condition(c, st->ident[2], negate);
    }
    c_put(c->t, ")");
    return;
  }
  c_leaf(c, st, negate);
}

static void c_statement(CStmt *c, int i);

/* a compound's declarations (external_declarations: per variable a local_decl action
   with its symbol, an initializer's label 32 and assignment): each its type and name, the
   initializer its assignment's value; on the lines after the brace (an initialized one at
   its label's line) */
static void c_declarations(CStmt *c, const InvStmt *st)
{
  int k;
  for ( k = st->item_first; k < st->item_first + st->items && !c->t->error; ++k )
  {
    const InvFlowItem *it = &c->flow->item[k];
    int symbol, init_line = 0;
    InvNode *init = 0;
    if ( it->kind != INV_IT_ACTION || it->value != 18 || !(symbol = it->ident) )
      continue;
    c_post_count = 0;
    if ( k + 2 < st->item_first + st->items && c->flow->item[k + 1].kind == INV_IT_LABEL && c->flow->item[k + 1].value == 32
         && c->flow->item[k + 2].kind == INV_IT_EXPR )
    {
      InvNode *x = NODE(c->flow->item[k + 2].ident);
      if ( x && x->opcode_0a == OP_ASSIGN && NODE(x->left_1c)->opcode_0a == OP_INDIRECT
           && NODE(NODE(x->left_1c)->left_1c)->opcode_0a == OP_VARIABLE && (int)NODE(NODE(x->left_1c)->left_1c)->left_1c == symbol )
      {
        int end = k + 3;
        init = implicit_stripped(NODE(x->right_20)), init_line = label_line(c->flow->item[k + 1].ident);
        while ( end < st->item_first + st->items && c->flow->item[end].kind == INV_IT_EXPR )
          ++end;
        if ( end > k + 3 && postfix_items(c, k + 2, end) < 0 )
          c_fail(c->t, "initializer effects");
        k = end - 1;
      }
    }
    c_at(c, init_line > c->line ? init_line : c->line + 1);
    c_type(c->t, (const InvType *)(symbol + 24), inv_ccm_symbol_text_name(symbol));
    if ( init )
    {
      c_put(c->t, " = ");
      c_temp_count = 0;
      c_expr(c->t, init, 1);
    }
    c_post_count = 0;
    c_put(c->t, ";");
  }
}

static void c_list(CStmt *c, int i)
{
  for ( ; i >= 0 && !c->t->error; i = c->s->stmt[i].next )
    c_statement(c, i);
}

static const char *label_name(int ident)
{
  return ident ? inv_ccm_symbol_text_name(ident) : "?";
}

static void c_body(CStmt *c, int i)
{
  /* a statement as a body: a compound as is, another indented */
  if ( i >= 0 && c->s->stmt[i].kind == INV_ST_COMPOUND )
    c_statement(c, i);
  else
  {
    ++c->depth;
    if ( i < 0 )
      c_put(c->t, " ;");
    else
      c_statement(c, i);
    --c->depth;
  }
}

/* an expression statement's items, its ';' on its last action's line */
static void c_expression_statement(CStmt *c, const InvStmt *st)
{
  int last = st->items && !(st->value & INV_STMT_SHARED_ITEMS) ? c->flow->item[st->item_first + st->items - 1].line : 0;
  c_items(c, st->item_first, st->items, 1);
  if ( last > c->line )
    c_at(c, last);
  c_put(c->t, ";");
}

/* statement i's text and its nested statements'.  O(the statements' items and their trees) */
static void c_statement(CStmt *c, int i)
{
  const InvStmt *st = &c->s->stmt[i];
  CText *t = c->t;
  char x[64];
  if ( t->error )
    return;
  switch ( st->kind )
  {
    case INV_ST_FUNCTION:
      c_statement(c, st->child);
      return;
    case INV_ST_COMPOUND:
      c_at(c, label_line(st->ident[0])), c_put(t, "{");
      ++c->depth;
      if ( c->declarations )
      {
        const char *d = c->declarations;
        c_put(t, "\n");
        ++c->line;
        c_put(t, d);
        for ( ; *d; ++d )
          if ( *d == '\n' )
            ++c->line;
        c->declarations = 0;
      }
      else if ( st->items )
        c_declarations(c, st);
      c_list(c, st->child);
      --c->depth;
      c_at(c, label_line(st->ident[1])), c_put(t, "}");
      return;
    case INV_ST_EMPTY:
      c_at(c, label_line(st->ident[0])), c_put(t, ";");
      return;
    case INV_ST_EXPR:
      c_at(c, label_line(st->ident[0]));
      c_expression_statement(c, st);
      return;
    case INV_ST_DECL:
      c_fail(t, "declaration statement");
      return;
    case INV_ST_RETURN:
      c_at(c, label_line(st->ident[0])), c_put(t, "return");
      if ( st->ident[1] )
      {
        InvNode *value = implicit_stripped(NODE(st->ident[1]));
        c_put(t, " ");
        if ( st->items )
          c_put(t, "("), c_items(c, st->item_first, st->items, 0);
        if ( return_in_memory )
        {
          /* statement: a value returned in memory is its address (make_address_node) */
          InvNode read;
          read = *value;
          read.opcode_0a = OP_INDIRECT, read.left_1c = (unsigned int)value, read.flags_08 = 0;
          pointee(&value->type, &read.type);
          c_indirection(t, &read, 15);
        }
        else
          c_expr(t, value, 0);
        if ( st->items )
          c_put(t, ")");
      }
      c_put(t, ";");
      return;
    case INV_ST_BREAK:
      c_at(c, label_line(st->ident[0])), c_put(t, "break;");
      return;
    case INV_ST_CONTINUE:
      c_at(c, label_line(st->ident[0])), c_put(t, "continue;");
      return;
    case INV_ST_GOTO:
      c_at(c, label_line(st->ident[0])), c_put(t, "goto "), c_put(t, label_name(st->ident[2])), c_put(t, ";");
      return;
    case INV_ST_LABEL:
    {
      int depth = c->depth;
      c->depth = 0;
      c_at(c, label_line(st->ident[0])), c_put(t, label_name(st->ident[0])), c_put(t, ":");
      c->depth = depth;
      c_list(c, st->child);
      return;
    }
    case INV_ST_IF:
      c_at(c, label_line(st->ident[0])), c_put(t, "if (");
      c_condition(c, st->ident[1], 1);
      c_put(t, ")");
      c_body(c, st->child);
      if ( st->child2 >= 0 )
      {
        c_at(c, label_line(st->ident[2])), c_put(t, "else");
        c_body(c, st->child2);
      }
      return;
    case INV_ST_WHILE:
      c_at(c, label_line(st->ident[0])), c_put(t, "while (");
      if ( st->value & 1 )
        c_put(t, st->value & 2 ? "1" : "0");
      else
        c_condition(c, st->ident[4], 0);
      c_put(t, ")");
      c_body(c, st->child);
      return;
    case INV_ST_DO:
      c_at(c, label_line(st->ident[0])), c_put(t, "do");
      c_body(c, st->child);
      c_at(c, label_line(st->ident[2])), c_put(t, "while (");
      c_condition(c, st->ident[4], 0);
      c_put(t, ");");
      return;
    case INV_ST_FOR:
      c_at(c, label_line(st->ident[0])), c_put(t, "for (");
      if ( st->items )
        c_items(c, st->item_first, st->items, 1);
      c_put(t, "; ");
      c_condition(c, st->ident[8], 0);
      c_put(t, "; ");
      if ( st->items2 )
        c_items(c, st->item2_first, st->items2, 1);
      c_put(t, ")");
      c_body(c, st->child);
      return;
    case INV_ST_SWITCH:
      c_at(c, label_line(st->ident[0])), c_put(t, "switch (");
      if ( st->items )
        c_items(c, st->item_first, st->items, 0);
      c_expr(t, implicit_stripped(NODE(st->ident[1])), 0);
      c_put(t, ")");
      c_body(c, st->child);
      return;
    case INV_ST_CASE:
    {
      int k;
      for ( k = 0; k < st->items; ++k )
      {
        lib_sprintf(x, "case %d:", c->flow->case_value[st->item_first + k]);
        c_at(c, label_line(st->ident[k < INV_STMT_IDENTS ? k : 0])), c_put(t, x);
      }
      c_list(c, st->child);
      return;
    }
    case INV_ST_DEFAULT:
      c_at(c, label_line(st->ident[0])), c_put(t, "default:");
      c_list(c, st->child);
      return;
    case INV_ST_ASM:
    {
      /* parse_asm_statement's pieces (+6: 1 text, its length at +4 and its characters at
         +8; 2 a C symbol named in braces, at +8); the strings joined by newlines */
      int piece = st->items ? c->flow->item[st->item_first].ident : 0;
      c_at(c, label_line(st->ident[0])), c_put(t, "asm(\"");
      for ( ; piece; piece = *(int *)piece )
        if ( *(unsigned char *)(piece + 6) == 2 )
          c_put(t, "{"), c_put(t, inv_ccm_symbol_text_name(*(int *)(piece + 8))), c_put(t, "}");
        else
        {
          int k, n = *(unsigned char *)(piece + 4);
          for ( k = 0; k < n; ++k )
          {
            char ch = *(char *)(piece + 8 + k), e[8];
            if ( ch == 10 )
              c_put(t, "\", \"");
            else if ( ch == '"' || ch == '\\' )
              e[0] = '\\', e[1] = ch, e[2] = 0, c_put(t, e);
            else
              e[0] = ch, e[1] = 0, c_put(t, e);
          }
        }
      c_put(t, "\");");
      return;
    }
    default:
      lib_sprintf(x, "statement %d", st->kind);
      c_fail(t, x);
  }
}

int inv_parse_operator_c_function(const InvStmts *s, int root, const InvFlow *flow, const char *declarations, char *out, int size)
{
  CText t;
  CStmt c;
  t.out = out, t.size = size, t.n = 0, t.error = 0;
  out[0] = 0;
  c.t = &t, c.s = s, c.flow = flow, c.declarations = declarations, c.depth = 0, c.line = 0;
  c_statement(&c, root);
  c_put(&t, "\n");
  return !t.error;
}

/* Trace inverse of parse_operator (00440cf0), from its code: the left operand from
   parse_unary (the parse flags, the caller's shape flag); then per binary operator token
   (filter_operator_token from the minimum priority; its priority and node opcode from the
   table DAT_004a6750): an assignment (priority 2, right to left: not above priority 2)
   its right side parse_nested from 2, the left's pending indirection applied
   (apply_pending_indirection), make_assignment of the opcode; another operator above the
   minimum its right side parse_nested from its priority (&& and || one nesting deeper),
   the left's indirection applied, && as make_conditional(left, !!right, 0), || as
   make_conditional(left, 1, !!right) (make_logical_not twice, make_int_constant), the
   comma under parse flag 2 as opcode 50, the others node_construct of the opcode; with no
   operator token a "?" (next_token 42, not above priority 4) its arms parse_nested from 0
   and, after ":" (expect_token 43), from 4, the left's indirection applied,
   make_conditional; the token not taken given back (unget_token), the left the value.
   The C++ dialect's operator functions (0046468b, 004643d3, 0045d3cd) are refused (-1).
   So the trace and the value are a member when the code run on them gives them
   (inv_parse_operator_member: 1, or 0; -1 the dialect's paths). */
extern const signed char operator_table_po[] __asm__("DAT_004a6750");
extern signed char dialect_po __asm__("DAT_004be690");

typedef struct { const InvDriverCall *calls; int count, k; } PoState;

static const InvDriverCall *po_take(PoState *s, int kind)
{
  return s->k < s->count && s->calls[s->k].kind == kind ? &s->calls[s->k++] : 0;
}

#define PO_TAKE(c, kind) do { if ( !((c) = po_take(s, (kind))) ) return 0; } while ( 0 )
#define PO_NEED(x) do { if ( !(x) ) return 0; } while ( 0 )

/* the left's pending indirection applied: the new left */
static int po_applied(PoState *s, unsigned int *left, unsigned int shape_flag)
{
  const InvDriverCall *c;
  PO_TAKE(c, INV_DRIVER_APPLY_PENDING);
  PO_NEED(c->a == *left && c->b == shape_flag);
  *left = c->value;
  return 1;
}

/* make_logical_not twice of the right side: the second's node */
static int po_double_not(PoState *s, unsigned int right, unsigned int *node)
{
  const InvDriverCall *c;
  PO_TAKE(c, INV_DRIVER_LOGICAL_NOT);
  PO_NEED(c->a == right);
  right = c->value;
  PO_TAKE(c, INV_DRIVER_LOGICAL_NOT);
  PO_NEED(c->a == right);
  *node = c->value;
  return 1;
}

static int po_nested(PoState *s, int priority, int child_flags, unsigned int *node)
{
  const InvDriverCall *c;
  PO_TAKE(c, INV_DRIVER_PARSE_NESTED);
  PO_NEED(c->a == (unsigned int)priority && c->b == (unsigned int)child_flags);
  *node = c->value;
  return 1;
}

static int po_operators(PoState *s, int minimum_priority, int parse_flags, unsigned int shape_flag, unsigned int *value)
{
  const InvDriverCall *c;
  unsigned int left, right, middle, converted, token;
  int child_flags = parse_flags & 4, status;
  PO_TAKE(c, INV_DRIVER_PARSE_UNARY);
  PO_NEED(c->a == (unsigned int)parse_flags && c->b == shape_flag);
  left = c->value;
  for ( ;; )
  {
    PO_TAKE(c, INV_DRIVER_FILTER_OPERATOR);
    PO_NEED(c->a == (unsigned int)minimum_priority);
    if ( (token = c->value) )
    {
      int priority = operator_table_po[2 * token], opcode = operator_table_po[2 * token + 1];
      if ( priority == 2 )
      {
        if ( minimum_priority > 2 )
          break;
        if ( (status = po_nested(s, priority, child_flags, &right)) != 1 )
          return status;
        if ( dialect_po )
          return -1;   /* (the dialect's operator function) */
        if ( (status = po_applied(s, &left, shape_flag)) != 1 )
          return status;
        PO_TAKE(c, INV_DRIVER_MAKE_ASSIGNMENT);
        PO_NEED(c->a == (unsigned int)opcode && c->b == left && c->c == right);
        left = c->value;
      }
      else
      {
        if ( priority <= minimum_priority )
          break;
        if ( (status = po_nested(s, priority, child_flags, &right)) != 1 )
          return status;
        if ( dialect_po && !(token == 44 && (parse_flags & 2)) && token != 51 )
          return -1;   /* (the dialect's operator function) */
        if ( (status = po_applied(s, &left, shape_flag)) != 1 )
          return status;
        if ( token == 38 || token == 37 )
        {
          if ( token == 38 )
          {
            if ( (status = po_double_not(s, right, &converted)) != 1 )
              return status;
            PO_TAKE(c, INV_DRIVER_INT_CONSTANT);
            PO_NEED(c->a == 1);
            middle = c->value;
            PO_TAKE(c, INV_DRIVER_CONDITIONAL_NODE);
            PO_NEED(c->a == left && c->b == middle && c->c == converted);
          }
          else
          {
            PO_TAKE(c, INV_DRIVER_INT_CONSTANT);
            PO_NEED(c->a == 0);
            middle = c->value;
            if ( (status = po_double_not(s, right, &converted)) != 1 )
              return status;
            PO_TAKE(c, INV_DRIVER_CONDITIONAL_NODE);
            PO_NEED(c->a == left && c->b == converted && c->c == middle);
          }
          left = c->value;
        }
        else if ( token == 51 || token == 52 )
          return -1;   /* (the dialect's member pointer operators: 0045d3cd) */
        else
        {
          PO_TAKE(c, INV_DRIVER_NODE_CONSTRUCT);
          PO_NEED(c->a == (unsigned int)(token == 44 && (parse_flags & 2) ? 50 : opcode) && c->b == left && c->c == right);
          left = c->value;
        }
      }
      continue;
    }
    PO_TAKE(c, INV_DRIVER_NEXT_TOKEN);
    if ( c->value != 42 || minimum_priority > 4 )
      break;
    if ( (status = po_nested(s, 0, child_flags, &right)) != 1 )
      return status;
    PO_TAKE(c, INV_DRIVER_EXPECT_TOKEN);
    PO_NEED(c->a == 43);
    if ( (status = po_nested(s, 4, child_flags, &middle)) != 1 )
      return status;
    if ( (status = po_applied(s, &left, shape_flag)) != 1 )
      return status;
    if ( dialect_po )
      return -1;   /* (the dialect's conditional check: 004643d3) */
    PO_TAKE(c, INV_DRIVER_CONDITIONAL_NODE);
    PO_NEED(c->a == left && c->b == right && c->c == middle);
    left = c->value;
  }
  PO_TAKE(c, INV_DRIVER_UNGET_TOKEN);
  *value = left;
  return 1;
}

int inv_parse_operator_member(int minimum_priority, int parse_flags, unsigned int shape_flag, unsigned int value, int depth_before, int depth_after,
                              const InvDriverCall *calls, int count)
{
  PoState s;
  unsigned int got;
  int status;
  s.calls = calls, s.count = count, s.k = 0;
  status = po_operators(&s, minimum_priority, parse_flags, shape_flag, &got);
  return status != 1 ? status : s.k == count && got == value && depth_after == depth_before;
}

/* A switch the generating chain read off the code (inv_emit_switch_generate) as one statement, in c_statement's words
   for INV_ST_SWITCH, INV_ST_CASE and INV_ST_DEFAULT ("switch (", "case %d:", "default:"): the selector's C, each case
   its jump (`goto label;`, or `break;` for a case going where the switch falls), the default only when it jumps.  A
   case value the compares hold at a narrower width (emit_switch 004784a2: the switch's own type, the selector's when
   every case fits it; sw->width) is that width's, printed as the selector's type has it (the selector's kind: an
   unsigned short's CMP.W #0xFFFF case 65535, not -1; switch switch_case_selector_type).  The text's length, -1 when it
   does not fit.  O(cases) time, O(1) memory */
/* a case's value as the selector's type has it (the compares' width: unsigned zero-extended, signed sign-extended).
   O(1) */
static int switch_case_value(int selector_kind, const InvSwitchGen *sw, int k)
{
  int bytes = 0, is_unsigned = 0;
  unsigned int mask;
  const InvType *type = selector_kind >= 0 ? inv_inst_kind_type(selector_kind) : 0;
  if ( type && (sw->width == 1 || sw->width == 2) && !inv_rules_off("switch_case_selector_type") )
    bytes = inv_backend_type_size_bytes_quiet(type), is_unsigned = (type->kind_qualifiers & 0x20) != 0;
  mask = bytes == sw->width && bytes ? (1u << (8 * bytes)) - 1u : 0xffffffffu;
  return mask == 0xffffffffu ? sw->case_[k].value
         : is_unsigned ? (int)((unsigned int)sw->case_[k].value & mask)
                       : (int)((((unsigned int)sw->case_[k].value & mask) ^ (mask >> 1) + 1u) - ((mask >> 1) + 1u));
}

/* the structured form's case label of the k-th case ("case %d:", its value as switch_case_value has it).  The text's
   length.  O(1) */
int inv_parse_operator_c_switch_case(int selector_kind, const InvSwitchGen *sw, int k, char *out, int size)
{
  return snprintf(out, (unsigned int)size, "case %d:", switch_case_value(selector_kind, sw, k));
}

/* (the switch as one statement, the cases' jumps: the head comment above.  O(cases) time, O(1) memory) */
int inv_parse_operator_c_switch(const char *selector, int selector_kind, const InvSwitchGen *sw, char *out, int size)
{
  int at = snprintf(out, (unsigned int)size, "switch (%s) {", selector), k;
  for ( k = 0; k < sw->cases && at < size; ++k )
  {
    int value = switch_case_value(selector_kind, sw, k);
    at += sw->case_[k].label[0] ? snprintf(out + at, (unsigned int)(size - at), " case %d: goto %s;", value, sw->case_[k].label)
                                : snprintf(out + at, (unsigned int)(size - at), " case %d: break;", value);
  }
  if ( sw->default_label[0] && at < size )
    at += snprintf(out + at, (unsigned int)(size - at), " default: goto %s;", sw->default_label);
  if ( at < size )
    at += snprintf(out + at, (unsigned int)(size - at), " }");
  return at < size ? at : -1;
}

/* the pragma forcing a switch's strategy (sw->forced: the strategy table 004ae1e8's index + 1), as parse_pragma_switch
   0041a2d9 reads it and apply_switch_pragma 004782ae applies it to the next switch: `#pragma switch(NEXT, force_<the
   table's name>)`.  The text's length, -1 none.  O(1) */
extern char *switch_strategy_table_po __asm__("PTR_s_linearu_004ae1e8");
int inv_parse_operator_c_switch_pragma(const InvSwitchGen *sw, char *out, int size)
{
  int n;
  if ( sw->forced < 1 || sw->forced > 5 )
    return -1;
  n = snprintf(out, (unsigned int)size, "#pragma switch(NEXT, force_%s)", (&switch_strategy_table_po)[12 * (sw->forced - 1)]);
  return n < size ? n : -1;
}

/* The generating direction (Phase 12 task 12): an object's initializer as C from the bytes parse_declaration_initializer
   004370d9's constant holds: initialize_array 0044a659 fills an array's elements in order, initialize_scalar 00449ec9
   an integer in its size (big-endian).  Braces of the elements, an integer in decimal (signed unless its type has the
   unsigned kind bit 0x20, parse_type_specifiers' plain char signed), a pointer its address cast to its type (the image's
   value, as the code's own address constants print: 0 alone; an image's string literal its characters).  A structure, a union or a floating object refuses
   (members' padding, a float's text).  The text's length, -1 refused.  O(the object's bytes) */
static int c_initializer(const InvType *type, const unsigned char *bytes, int size, char *out, int out_size)
{
  int base = type->kind_qualifiers & 0x0f, at = 0, k, n;
  if ( out_size < 4 )
    return -1;
  if ( type->derivation_count && derivation_kind_at(type, 0) == 3 )
  {
    InvType element;
    int es;
    pointee(type, &element);
    es = inv_backend_type_size_bytes_quiet(&element);
    if ( es <= 0 || size % es )
      return -1;
    out[at++] = '{';
    for ( k = 0; k < size / es; ++k )
    {
      if ( k && at + 2 < out_size )
        out[at++] = ',', out[at++] = ' ';
      if ( (n = c_initializer(&element, bytes + k * es, es, out + at, out_size - at - 1)) < 0 )
        return -1;
      at += n;
    }
    out[at++] = '}', out[at] = 0;
    return at;
  }
  if ( is_pointer_type(type) && size == 4 )
  {
    /* a pointer: its address, cast to its type */
    char cast[256];
    unsigned long address = (unsigned long)bytes[0] << 24 | (unsigned long)bytes[1] << 16 | (unsigned long)bytes[2] << 8 | bytes[3];
    const InvGenString *literal = inv_rules_off("gen_string_literal") ? 0 : inv_gen_string_in_image((unsigned int)address);
    if ( literal )
      return inv_parse_postfix_expression_string_literal(literal, out, out_size) ? (int)strlen(out) : -1;
        /* (an image's string literal: the declaration's literal, parse_postfix_expression 0043e553's string, its
           label's address the initializer's word) */
    if ( !address )
      n = snprintf(out, (unsigned int)out_size, "0");
    else if ( inv_parse_operator_c_type(type, "", cast, sizeof(cast)) <= 0 )
      return -1;
    else
      n = snprintf(out, (unsigned int)out_size, "((%s) 0x%lxu)", cast, address);
    return n < out_size ? n : -1;
  }
  if ( type->derivation_count || base < 2 || base > 5 || size < 1 || size > 4 || inv_backend_type_size_bytes_quiet(type) != size )
    return -1;
  {
    unsigned long value = 0;
    for ( k = 0; k < size; ++k )
      value = value << 8 | bytes[k];
    if ( type->kind_qualifiers & 0x20 )
      n = snprintf(out, (unsigned int)out_size, "%lu", value);
    else
      n = snprintf(out, (unsigned int)out_size, "%ld", size < 4 && value >> (8 * size - 1) ? (long)value - (1L << 8 * size) : (long)(int)value);
  }
  return n < out_size ? n : -1;
}

int inv_parse_operator_c_initializer(const InvType *type, const unsigned char *bytes, int size, char *out, int out_size)
{
  return c_initializer(type, bytes, size, out, out_size);
}
