/* Inverse of parse_member_declarations (00474afb), from its code (the C dialect): until
   "}" (peek_token 40), each declaration's specifiers (parse_type_specifiers, the member
   access cleared); none ends the list; a storage class a message; then its declarators:
   a declared type (parse_declared_type, flag 1) unless an unnamed bit field ":" (the type
   copied: copy_words8); a function a message; an incomplete struct (type_base_code 10
   through its arrays: ccm_header_base_step, complete_struct_descriptor with size 0) made a
   pointer (make_pointer_type, copy_words8); the pending bit fields flushed before a
   non-bit-field or in a union (flush_bit_fields); a bit field (":", next_token) its width
   (backend_save_operand_text, parse_nested 1, decay_operand: a non-negative integral
   constant; the text restored), an integral type (ccm_header_is_integer), an enum as int,
   declared (declare_bit_field); another member placed (allocate_member_offset of the
   size, the mode) and added (add_member_symbol: its offset written); "," between, then
   ";" (a pending identifier taken, else the token given back; expect_token 32); at the
   end the bit fields flushed (flush_bit_fields: the size after); an empty aggregate a
   message; the value 0.  The member symbols' offsets are read after.  So the trace and
   the value are a member when the code run on them gives them
   (inv_parse_member_declarations_member: 1, or 0; -1 the messages and the dialect). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern signed char dialect_pmd __asm__("DAT_004be690");
extern short int_type_width_pmd __asm__("DAT_004bdb88");
extern int allocation_size_pmd __asm__("DAT_004bdc20");
extern char identifier_text_pmd __asm__("DAT_004be4e0");

typedef struct { const InvDriverCall *calls; int count, k; } PmdState;

static const InvDriverCall *pmd_take(PmdState *s, int kind)
{
  return s->k < s->count && s->calls[s->k].kind == kind ? &s->calls[s->k++] : 0;
}

#define PMD_TAKE(c, kind) do { if ( !((c) = pmd_take(s, (kind))) ) return 0; } while ( 0 )
#define PMD_NEED(x) do { if ( !(x) ) return 0; } while ( 0 )
#define PMD_RUN(x) do { if ( (status = (x)) != 1 ) return status; } while ( 0 )

/* the bit fields flushed (the size after: its e) */
static int pmd_flush(PmdState *s, int mode, unsigned int *state_at, unsigned int *open_at, unsigned int *size_after)
{
  const InvDriverCall *c;
  PMD_TAKE(c, INV_DRIVER_FLUSH_BITS);
  PMD_NEED((!*state_at || c->a == *state_at) && c->b == (unsigned int)&allocation_size_pmd && (!*open_at || c->c == *open_at) && c->d == (unsigned int)mode);
  *state_at = c->a, *open_at = c->c, *size_after = c->e;
  return 1;
}

/* one member declarator after its type; the specifiers' header and the declared type's */
static int pmd_member(PmdState *s, unsigned int record, int mode, unsigned int member_type, unsigned int *state_at, unsigned int *open_at)
{
  const InvDriverCall *c;
  unsigned int after, base;
  int status;
  PMD_TAKE(c, INV_DRIVER_IS_FUNCTION);
  PMD_NEED(c->a == member_type);
  if ( c->value )
    return -1;   /* (members cannot be functions: the message) */
  PMD_TAKE(c, INV_DRIVER_BASE_CODE);
  PMD_NEED(c->a == member_type);
  base = c->value;
  if ( base == 10 || base == 768 )
  {
    unsigned int source;
    PMD_TAKE(c, INV_DRIVER_COPY8);
    PMD_NEED(c->b == member_type);
    source = c->a;
    while ( base == 768 )
    {
      PMD_TAKE(c, INV_DRIVER_BASE_STEP);
      PMD_NEED(c->a == source && c->b == source);
      PMD_TAKE(c, INV_DRIVER_BASE_CODE);
      PMD_NEED(c->a == source);
      base = c->value;
    }
    if ( base == 10 )
    {
      unsigned int descriptor;
      PMD_TAKE(c, INV_DRIVER_COMPLETE_DESCRIPTOR);
      PMD_NEED(c->a == source);
      descriptor = c->value;
      if ( !inv_decay_operand_readable((const void *)descriptor, 8) )
        return -1;
      if ( !((const unsigned int *)descriptor)[1] )   /* (an incomplete struct: a pointer to it) */
      {
        PMD_TAKE(c, INV_DRIVER_MAKE_POINTER);
        PMD_NEED(c->a == member_type && c->b == source);
        PMD_TAKE(c, INV_DRIVER_COPY8);
        PMD_NEED(c->a == member_type && c->b == source);
      }
    }
  }
  PMD_TAKE(c, INV_DRIVER_PEEK_TOKEN);
  after = c->value;
  if ( after != 43 || mode == 6 )
  {
    unsigned int size;
    PMD_RUN(pmd_flush(s, mode, state_at, open_at, &size));
  }
  if ( after == 43 )
  {
    unsigned int saved, node;
    int width = 1;
    PMD_TAKE(c, INV_DRIVER_NEXT_TOKEN);
    PMD_TAKE(c, INV_DRIVER_SAVE_TEXT);
    PMD_NEED(c->a == (unsigned int)&identifier_text_pmd);
    saved = c->value;
    PMD_TAKE(c, INV_DRIVER_PARSE_NESTED);
    PMD_NEED(c->a == 1 && !c->b);
    node = c->value;
    PMD_TAKE(c, INV_DRIVER_DECAY);
    PMD_NEED(c->a == node);
    if ( ((c->c >> 16) & 0xff) != 8 )
      return -1;   /* (field width must be an integral constant: the message) */
    {
      unsigned int word = c->d, decayed = c->value;
      PMD_TAKE(c, INV_DRIVER_IS_INTEGER);
      PMD_NEED(c->a == decayed);
      if ( !c->value || (int)word < 0 )
        return -1;   /* (field width: the messages) */
      width = (int)word;
    }
    PMD_TAKE(c, INV_DRIVER_RESTORE_TEXT);
    PMD_NEED(c->a == (unsigned int)&identifier_text_pmd && c->b == saved);
    if ( 8 * int_type_width_pmd < width )
      return -1;   /* (field width must be less than: the message) */
    PMD_TAKE(c, INV_DRIVER_IS_INTEGER);
    PMD_NEED(c->a == member_type);
    if ( !c->value )
      return -1;   /* (only integer and unsigned fields: the message) */
    PMD_TAKE(c, INV_DRIVER_DECLARE_BIT);
    PMD_NEED(c->a == member_type && c->b == (unsigned int)width && c->c == (unsigned int)mode && c->d == record && !c->e);
  }
  else
  {
    unsigned int offset;
    PMD_TAKE(c, INV_DRIVER_ALLOCATE_OFFSET);
    PMD_NEED(c->a == (unsigned int)&allocation_size_pmd && c->b == member_type && c->c == (unsigned int)mode && !c->d);
    offset = c->value;
    PMD_TAKE(c, INV_DRIVER_ADD_MEMBER);
    PMD_NEED(c->a == record && c->b == member_type && !c->c);
    if ( !inv_decay_operand_readable((const void *)c->value, 8) || ((const unsigned int *)c->value)[1] != offset )
      return 0;
  }
  return 1;
}

static int pmd_members(PmdState *s, int mode, unsigned int record)
{
  const InvDriverCall *c;
  unsigned int state_at = 0, open_at = 0;
  int status;
  for ( ;; )
  {
    unsigned int specifier_at, out, storage, pending;
    PMD_TAKE(c, INV_DRIVER_PEEK_TOKEN);
    if ( c->value == 40 )
      break;
    PMD_TAKE(c, INV_DRIVER_PARSE_TYPE_SPECIFIERS);
    PMD_NEED(!c->d);
    specifier_at = c->a, out = c->out, storage = out & 0xff, pending = c->e;
    if ( !((out >> 16) & 0xff) && (!storage || storage == 126 || storage == 115) )
      break;
    if ( storage || ((out >> 16) & 0xff) == 0 )
      return -1;   /* (members do not take storage class: the message) */
    for ( ;; )
    {
      unsigned int member_type;
      PMD_TAKE(c, INV_DRIVER_PEEK_TOKEN);
      if ( c->value != 43 )
      {
        PMD_TAKE(c, INV_DRIVER_PARSE_DECLARED_TYPE);
        PMD_NEED(c->a == specifier_at && c->c == 1);
        member_type = c->b, pending = 0;
        if ( c->e & 0xff )   /* (the identifier after the declarator) */
          PMD_RUN(pmd_member(s, record, mode, member_type, &state_at, &open_at));
      }
      else
      {
        PMD_TAKE(c, INV_DRIVER_COPY8);
        PMD_NEED(c->b == specifier_at);
        member_type = c->a;
        PMD_RUN(pmd_member(s, record, mode, member_type, &state_at, &open_at));
      }
      PMD_TAKE(c, INV_DRIVER_NEXT_TOKEN);
      if ( c->value != 44 )
      {
        if ( pending )
          pending = 0;
        else
          PMD_TAKE(c, INV_DRIVER_UNGET_TOKEN);
        PMD_TAKE(c, INV_DRIVER_EXPECT_TOKEN);
        PMD_NEED(c->a == 32);
        break;
      }
    }
  }
  {
    unsigned int size;
    PMD_RUN(pmd_flush(s, mode, &state_at, &open_at, &size));
    if ( !size )
      return -1;   /* (invalid empty aggregate: the message) */
  }
  return 1;
}

int inv_parse_member_declarations_member(int mode, unsigned int record, int value, const InvDriverCall *calls, int count)
{
  PmdState s;
  int status;
  if ( dialect_pmd )
    return -1;   /* (the dialect's classes) */
  s.calls = calls, s.count = count, s.k = 0;
  status = pmd_members(&s, mode, record);
  return status != 1 ? status : s.k == count && !value;
}
