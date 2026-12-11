/* Inverse of ccm_get_expression_owner (00462843), from its code: the expression's identity
   (ccm_expression_identity), its bucket's owners (DAT_004b81d0 at the identity modulo
   251, by +8) searched for the first whose flags (+0x14 byte) agree (none, or the given
   ones within them: sign extended), whose identity (+0x10) is it and whose expression
   (+0xc) is the same (ccm_same_expression): the value; none: a new owner
   (ccm_allocate_owner) with its ordinal (ccm_assign_owner_ordinal; -1: released, the
   value 0), with flag 4 its membership (ccm_assign_owner_membership, else -1), its
   expression, flags, identity, source record (+0x24), +0x18 and +0x2c -1, +0x58, +0x5c,
   +0x40, +0x60, +0x50 0; with flag 4 (the expression a VAR, else the template error)
   flag 2, a source record (else the error) whose byte +9 flag 2 gives flag 1 and its +4
   word in +0x44, and by ccm_source_lookup (no register asked, forced) either the class
   +0x28 0 and the grouping key +0x48 of its type (+0x18) or the key 0 and the class of
   its type stripped of class 31 levels; without flag 4 the key of the expression's type,
   the class 0 and the expression a copy (ccm_copy_expression); then pushed on its
   bucket (ccm_insert_identity_owner).  (The template error does not return.)  So the
   value gives, by ways: (1) found: an owner of the bucket the first to agree; (2) made:
   the bucket's head, none after it agreeing, its fields so (its ordinal and membership by
   their inverses' appended ways); (4) the value 0: none of the bucket agreeing (the new
   owner released at the ordinal limit).  The ways, 0 when none. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern unsigned int *identity_buckets_owner[251] __asm__("DAT_004b81d0");
extern char backend_opcode_class_flags_owner[98] __asm__("DAT_004bd5a0");
extern unsigned int grouping_keys_owner[32] __asm__("DAT_004b7f40");
extern char grouping_built_owner __asm__("DAT_004a5d9c");
extern unsigned int ordinal_list_get_owner[2] __asm__("DAT_004b8618");
extern unsigned int ordinal_count_get_owner __asm__("DAT_004bd660");
extern unsigned int ordinal_limit_get_owner __asm__("DAT_004b8600");
extern unsigned int *scope_owners_get_owner __asm__("DAT_004bd650");
extern unsigned int membership_list_get_owner[2] __asm__("DAT_004b8610");
extern unsigned int membership_count_get_owner __asm__("DAT_004bd64c");
extern int __cdecl ccm_expression_identity_owner(const InvNode *node) __asm__("FUN_0043cf60");
extern int __cdecl backend_type_class_owner(const void *type_header) __asm__("FUN_00486135");
extern void __cdecl ccm_header_base_step_owner(void *source, void *destination) __asm__("FUN_00486a80");

#define FLAGS(owner) (((const unsigned char *)(owner))[20])

static int agrees(const unsigned int *owner, signed char flags, unsigned int identity, const InvNode *expression)
{
  signed char owner_flags = (signed char)FLAGS(owner);
  if ( !(!owner_flags || !flags || (flags & owner_flags) == flags) || owner[4] != identity )
    return 0;
  return inv_ccm_same_expression_holds(expression, 1, (const InvNode *)owner[3]);
}

/* the owners from one on: none agrees */
static int none_agrees(const unsigned int *owner, signed char flags, unsigned int identity, const InvNode *expression)
{
  int depth = 0;
  for ( ; owner; owner = (const unsigned int *)owner[2] )
    if ( ++depth > 1 << 20 || agrees(owner, flags, identity, expression) )
      return 0;
  return 1;
}

/* a copy (copy_expression_tree: each node's 48 bytes, +0x18 0, flag 0x80 cleared) */
static int copy_of(const InvNode *copy, const InvNode *source, int depth)
{
  InvNode a, b;
  int f;
  if ( !copy || !source )
    return copy == source;
  if ( depth > 512 || copy == source || copy->unknown_18 || (copy->flags_08 & 0x80) )
    return 0;
  a = *copy, b = *source;
  a.unknown_10 = b.unknown_10 = 0, a.unknown_18 = b.unknown_18 = 0, b.flags_08 &= (unsigned short)~0x80;
  f = backend_opcode_class_flags_owner[(signed char)copy->opcode_0a];
  if ( !(f & 0x10) )
  {
    a.left_1c = b.left_1c = 0;
    if ( !(f & 0x20) )
      a.right_20 = b.right_20 = 0;
    if ( !(f & 0x20) && !(f & 0x40) )
      a.third_24 = b.third_24 = 0;
  }
  if ( memcmp(&a, &b, sizeof(a)) || !copy_of((const InvNode *)copy->unknown_10, (const InvNode *)source->unknown_10, depth + 1) )
    return 0;
  if ( f & 0x10 )
    return 1;
  if ( !copy_of((const InvNode *)copy->left_1c, (const InvNode *)source->left_1c, depth + 1) )
    return 0;
  if ( f & 0x20 )
    return 1;
  if ( !copy_of((const InvNode *)copy->right_20, (const InvNode *)source->right_20, depth + 1) )
    return 0;
  return f & 0x40 ? 1 : copy_of((const InvNode *)copy->third_24, (const InvNode *)source->third_24, depth + 1);
}

static int key_of(const void *header, unsigned int *key)
{
  int c;
  if ( !grouping_built_owner || (c = backend_type_class_owner(header)) < 0 || c > 31 )
    return 0;
  *key = grouping_keys_owner[c];
  return 1;
}

/* the fields of a new owner */
static int made(const unsigned int *owner, const InvNode *expression, signed char flags, const unsigned char *source_record, unsigned int identity)
{
  const unsigned char *predecessor;
  unsigned int key, expected_flags = (unsigned char)flags;
  if ( identity_buckets_owner[identity % 251] != owner || !none_agrees((const unsigned int *)owner[2], flags, identity, expression) )
    return 0;
  if ( owner[4] != identity || owner[9] != (unsigned int)source_record || owner[6] != 0xffffffffu || owner[11] != 0xffffffffu || owner[22] || owner[23]
       || owner[16] || owner[24] || owner[20] || owner[21] || owner[19] != 0xffffffffu )
    return 0;
  /* the ordinal and membership appended (their inverses' appended ways, the words -1
     before: ccm_allocate_owner's) */
  if ( ordinal_count_get_owner != owner[7] + 1 || scope_owners_get_owner != owner || !inv_append_index_entry(ordinal_list_get_owner, (unsigned int)owner, &predecessor) )
    return 0;
  if ( flags & 4 )
  {
    unsigned char type[8];
    if ( membership_count_get_owner != owner[8] + 1 || !inv_append_index_entry(membership_list_get_owner, (unsigned int)owner, &predecessor) )
      return 0;
    if ( (const InvNode *)owner[3] != expression || expression->opcode_0a != 9 || !source_record )
      return 0;
    expected_flags |= 2;
    if ( source_record[9] & 2 )
    {
      expected_flags |= 1;
      if ( owner[17] != *(const unsigned int *)(source_record + 4) )
        return 0;
    }
    if ( FLAGS(owner) != expected_flags )
      return 0;
    if ( !owner[10] && key_of(source_record + 24, &key) && owner[18] == key && inv_ccm_source_lookup_holds((unsigned char *)source_record, 0, 1, 1) == 1 )
      return 1;
    memcpy(type, source_record + 24, 8);
    while ( backend_type_class_owner(type) == 31 )
      ccm_header_base_step_owner(type, type);
    return !owner[18] && owner[10] == (unsigned int)backend_type_class_owner(type) && inv_ccm_source_lookup_holds((unsigned char *)source_record, 0, 1, 0) == 1;
  }
  if ( owner[8] != 0xffffffffu || FLAGS(owner) != expected_flags || owner[10] || !key_of(&expression->type, &key) || owner[18] != key )
    return 0;
  return copy_of((const InvNode *)owner[3], expression, 0);
}

int inv_ccm_get_expression_owner(const InvNode *expression, int flags, const void *source_record, const unsigned int *value)
{
  signed char f = (signed char)flags;
  const unsigned int *owner;
  unsigned int identity;
  int ways = 0, depth = 0;
  if ( !value )
  {
    identity = (unsigned int)ccm_expression_identity_owner(expression);
    return ordinal_count_get_owner + 1 >= ordinal_limit_get_owner && none_agrees(identity_buckets_owner[identity % 251], f, identity, expression) ? 4 : 0;
  }
  identity = value[4];
  if ( !inv_ccm_expression_identity_holds(expression, (int)identity) )
    return 0;
  /* found: the first of the bucket to agree */
  for ( owner = identity_buckets_owner[identity % 251]; owner && ++depth < 1 << 20; owner = (const unsigned int *)owner[2] )
    if ( agrees(owner, f, identity, expression) )
    {
      if ( owner == value )
        ways |= 1;
      break;
    }
  if ( made(value, expression, f, (const unsigned char *)source_record, identity) )
    ways |= 2;
  return ways;
}
