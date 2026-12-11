/* Inverse of initialize_struct (0044a9cb), from its code: a struct type (else 'initstr': an
   internal error); "{" accepted or not (accept_left_brace); its descriptor
   (complete_struct_descriptor) and members in order (next_member_record, class 98; the
   member records read from the descriptor's chain, which initialization does not change):
   the gap before each member filled (a pending bit-field word as add_data_int of its
   bytes, else add_data_pad up to the member's offset); its type copied (copy_words8); a
   bit field (header_is_bit_field) its kind (bit_field_kind_code) and width (the type
   widths), the word begun anew unless pending, its value (node_allocate,
   parse_initializer_element: a constant, else a message) converted to the field's kind
   (backend_convert_expression_type; the nodes' words from the records: the pool reuses
   them), cut to the field's bits (ccm_header_mode_word,
   fold_to_width unsigned) and shifted into the word, the pool freed (vfree); a named
   member laid out (layout_initializer_type) and its size added (backend_type_size_bytes);
   a union stops after its first, else the next member peeked (next_member_record) and
   "," expected between (peek_token 40, expect_token 44); the tail filled to the size.
   The dialect's paths, the messages and the internal errors ('initstr_bckwrd',
   'initstr_field') are refused.  So the trace and the data section are a member when the
   code run on them gives them (inv_initialize_struct_member: 1, or 0; -1 those). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern signed char dialect_st __asm__("DAT_004be690");
extern unsigned int node_pool_st __asm__("DAT_004a2b28");
extern short type_widths_st[16] __asm__("DAT_004bdb80");

typedef struct { const InvDriverCall *calls; int count, k; unsigned int space; int offset; unsigned int word, word_bytes; } StState;

static const InvDriverCall *st_take(StState *s, int kind)
{
  return s->k < s->count && s->calls[s->k].kind == kind ? &s->calls[s->k++] : 0;
}

#define ST_TAKE(c, kind) do { if ( !((c) = st_take(s, (kind))) ) return 0; } while ( 0 )
#define ST_NEED(x) do { if ( !(x) ) return 0; } while ( 0 )
#define ST_RUN(x) do { if ( (status = (x)) != 1 ) return status; } while ( 0 )

static int st_readable(unsigned int pointer, unsigned int size)
{
  return pointer && inv_decay_operand_readable((const void *)pointer, size);
}

/* the data up to an offset: a pending bit-field word, else padding */
static int st_fill(StState *s, int target)
{
  const InvDriverCall *c;
  while ( target > s->offset )
    if ( s->word_bytes )
    {
      ST_TAKE(c, INV_DRIVER_ADD_DATA_INT);
      ST_NEED(c->a == s->space && c->b == s->word && c->c == s->word_bytes);
      s->offset += (int)s->word_bytes, s->word_bytes = 0;
    }
    else
    {
      ST_TAKE(c, INV_DRIVER_ADD_DATA_PAD);
      ST_NEED(c->a == s->space && c->b == (unsigned int)(target - s->offset));
      s->offset = target;
    }
  return target == s->offset ? 1 : -1;   /* (initstr_bckwrd: an internal error) */
}

/* a bit field's value shifted into the pending word */
static int st_bit_field(StState *s, unsigned int member_type)
{
  const InvDriverCall *c;
  unsigned int kind, mark, node, converted, mode;
  int shift;
  ST_TAKE(c, INV_DRIVER_BIT_FIELD_KIND);
  ST_NEED(c->a == member_type);
  kind = c->value & 0xff;
  if ( !s->word_bytes )
    s->word = 0;
  s->word_bytes = (unsigned int)type_widths_st[kind & 0xf];
  ST_TAKE(c, INV_DRIVER_NODE_ALLOCATE);
  mark = c->out;
  ST_TAKE(c, INV_DRIVER_PARSE_INITIALIZER_ELEMENT);
  node = c->value;
  if ( ((c->e >> 16) & 0xff) != 8 || (c->e & 8) )   /* (the node's opcode and flags at its parse: the pool reuses it) */
    return -1;   /* (field initializer must be constant: the message) */
  ST_TAKE(c, INV_DRIVER_CONVERT);
  ST_NEED(c->a == node && (c->d & 0xffff) == kind);   /* (the field's type at the call: its kind, no derivations) */
  converted = c->out;   /* (the converted node's word at the call) */
  ST_TAKE(c, INV_DRIVER_MODE_WORD);
  ST_NEED(c->a == member_type);
  mode = c->value;
  ST_TAKE(c, INV_DRIVER_FOLD_WIDTH);
  ST_NEED(c->a == converted && c->b == ((mode >> 8) & 0xff) && !c->c);
  shift = (int)(8 * s->word_bytes) - (int)((mode >> 16) & 0xff) - (int)((mode >> 8) & 0xff);
  s->word |= c->value << shift;
  ST_TAKE(c, INV_DRIVER_VFREE);
  ST_NEED(c->a == node_pool_st && c->b == mark);
  return 1;
}

/* the next member: next_member_record's cursor after (a member record of the chain) */
static int st_next(StState *s, unsigned int *member, unsigned int *cursor_at)
{
  const InvDriverCall *c;
  ST_TAKE(c, INV_DRIVER_NEXT_MEMBER);
  ST_NEED(c->value == c->a && (!*cursor_at || c->a == *cursor_at));
  *cursor_at = c->a;
  if ( !st_readable(c->b, 0x34) )
    return -1;
  *member = c->b;
  return 1;
}

static int st_struct(StState *s, unsigned int struct_type)
{
  const InvDriverCall *c;
  unsigned int braced, member, cursor_at = 0, size;
  int status;
  ST_TAKE(c, INV_DRIVER_BASE_CODE);
  ST_NEED(c->a == struct_type);
  if ( c->value != 10 )
    return -1;   /* (initstr: an internal error) */
  ST_TAKE(c, INV_DRIVER_ACCEPT_BRACE);
  braced = c->value;
  if ( dialect_st || !st_readable(struct_type, 8) )
    return -1;   /* (the dialect's assignable aggregates and constructed members) */
  ST_TAKE(c, INV_DRIVER_COMPLETE_DESCRIPTOR);
  ST_NEED(c->a == struct_type);
  for ( ;; )
  {
    unsigned int member_type, peeked, peek_at = 0;
    int taken = 0;
    ST_RUN(st_next(s, &member, &cursor_at));
    if ( *(const unsigned char *)(member + 0x14) != 98 )
      break;
    ST_RUN(st_fill(s, *(const int *)(member + 4)));
    ST_TAKE(c, INV_DRIVER_COPY8);
    ST_NEED(c->b == member + 0x18);
    member_type = c->a;
    ST_TAKE(c, INV_DRIVER_IS_BIT_FIELD);
    ST_NEED(c->a == member_type);
    if ( c->value )
    {
      taken = 1;
      ST_RUN(st_bit_field(s, member_type));
    }
    else if ( *(const unsigned char *)(member + 0x30) )
    {
      taken = 1;
      ST_TAKE(c, INV_DRIVER_LAYOUT_INITIALIZER);
      ST_NEED(c->a == member_type);
      if ( c->value )
        return -1;   /* (unknown dimension of array: the message) */
      ST_TAKE(c, INV_DRIVER_TYPE_SIZE);
      ST_NEED(c->a == member_type);
      s->offset += (int)c->value;
    }
    if ( (*(const unsigned char *)struct_type & 0xf) == 0xc )
      break;   /* (a union: its first member) */
    ST_RUN(st_next(s, &peeked, &peek_at));
    if ( *(const unsigned char *)(peeked + 0x14) != 98 )
      break;
    if ( taken )
    {
      ST_TAKE(c, INV_DRIVER_PEEK_TOKEN);
      if ( c->value != 40 )
      {
        ST_TAKE(c, INV_DRIVER_EXPECT_TOKEN);
        ST_NEED(c->a == 44);
      }
    }
  }
  ST_TAKE(c, INV_DRIVER_COMPLETE_DESCRIPTOR);
  ST_NEED(c->a == struct_type);
  if ( !st_readable(c->value, 8) )
    return -1;
  size = *(const unsigned int *)(c->value + 4);
  ST_RUN(st_fill(s, (int)size));
  if ( s->word_bytes )
    return -1;   /* (initstr_field: an internal error) */
  ST_TAKE(c, INV_DRIVER_CLOSE_BRACES);
  ST_NEED(c->a == braced);
  return 1;
}

int inv_initialize_struct_member(unsigned int struct_type, unsigned int space, const InvDriverCall *calls, int count)
{
  StState s;
  int status;
  memset(&s, 0, sizeof(s));
  s.calls = calls, s.count = count, s.space = space;
  status = st_struct(&s, struct_type);
  return status != 1 ? status : s.k == count;
}
