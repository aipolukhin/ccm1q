/* Inverse of sym_to_objn (00449935), from its code: a VARIABLE node of the symbol
   (make_variable_node: opcode 9, the symbol, its type a pointer to the symbol's), its
   identity (ccm_expression_identity of a leaf 9: 0x90101 + the symbol), the first owner of
   that bucket (+8 chain) with flags (+0x14) 6, the identity (+0x10) and an expression
   (+0x0c) the same (ccm_same_expression); else the first owner of the scope list
   (DAT_004bd650) whose payload (+0x24) is the symbol; else 0 (the template error for a
   class-102 symbol).  So an owner gives its symbols: (1) its identity less 0x90101 when
   its expression is that symbol's VARIABLE (opcode 9, the symbol, no right, its type a
   pointer type of the symbol's compatible: types_compatible) and no owner before it in the
   chain is one; (2) its payload when that symbol has no bucket owner and no scope owner
   before it.  The symbols (*symbols, at most 2), their number;
   inv_sym_to_objn_holds reads one symbol (0 too: no owner). */
#include "ccm1q_raw.h"
#include "inverse.h"

extern unsigned char *scope_owner_list_objn __asm__("DAT_004bd650");
extern unsigned char *identity_buckets_objn[251] __asm__("DAT_004b81d0");

extern int __cdecl derivation_entry_count_objn(const InvType *header) __asm__("FUN_00487afe");
extern int __cdecl types_compatible_objn(const void *first, const void *second) __asm__("FUN_00489a91");

/* the symbol's VARIABLE type, as make_pointer_type makes it (its fresh table here a local
   one: nothing allocated) */
static int variable_type(const unsigned char *symbol, InvType *type)
{
  static int table[2 * 256];
  const InvType *source = (const InvType *)(symbol + 24);
  int n = derivation_entry_count_objn(source);
  type->kind_qualifiers = source->kind_qualifiers, type->derivation_count = (unsigned char)(source->derivation_count + 1);
  if ( !((source->derivation_count || n) && source->derivation_index) )
    return type->derivation_table = source->derivation_table, type->derivation_index = -4, 1;
  if ( n + 2 > 256 )
    return 0;
  type->derivation_table = table, type->derivation_index = 0, table[0] = 4, table[1] = 0;
  if ( source->derivation_count && source->derivation_index < 0 )
  {
    table[2] = -source->derivation_index, table[3] = 0;
    if ( n )
      memcpy(table + 4, source->derivation_table, 8u * (unsigned int)n);
  }
  else if ( n )
    memcpy(table + 2, (const int *)source->derivation_table + 2 * source->derivation_index, 8u * (unsigned int)n);
  return 1;
}

/* an expression the same as the symbol's VARIABLE (expressions_equal, mode 0, of a leaf 9:
   the opcode, compatible types, the symbol, no right) */
static int variable_of(const InvNode *expression, const unsigned char *symbol)
{
  InvType type;
  return expression && expression->opcode_0a == 9 && expression->left_1c == (unsigned int)symbol && !expression->right_20
         && variable_type(symbol, &type) && types_compatible_objn(&expression->type, &type);
}

/* the bucket owner of a symbol (its first: the chain read as the code does) */
static const unsigned char *bucket_owner(const unsigned char *symbol)
{
  unsigned int identity = 0x90101u + (unsigned int)symbol;
  const unsigned char *owner;
  for ( owner = identity_buckets_objn[identity % 251]; owner; owner = *(const unsigned char *const *)(owner + 8) )
    if ( (owner[20] & 6) == 6 && *(const unsigned int *)(owner + 16) == identity && variable_of(*(const InvNode *const *)(owner + 12), symbol) )
      return owner;
  return 0;
}

int inv_sym_to_objn_holds(const unsigned char *symbol, const unsigned char *value)
{
  const unsigned char *owner = bucket_owner(symbol);
  if ( owner )
    return owner == value;
  for ( owner = scope_owner_list_objn; owner; owner = *(const unsigned char *const *)owner )
    if ( *(const unsigned char *const *)(owner + 0x24) == symbol )
      return owner == value;
  return !value && (signed char)symbol[20] != 102;
}

int inv_sym_to_objn(const unsigned char *value, const unsigned char **symbols)
{
  const unsigned char *candidate = (const unsigned char *)(*(const unsigned int *)(value + 16) - 0x90101u);
  int n = 0;
  if ( variable_of(*(const InvNode *const *)(value + 12), candidate) && inv_sym_to_objn_holds(candidate, value) )
    symbols[n++] = candidate;
  candidate = *(const unsigned char *const *)(value + 0x24);
  if ( candidate && (!n || candidate != symbols[0]) && inv_sym_to_objn_holds(candidate, value) )
    symbols[n++] = candidate;
  return n;
}
