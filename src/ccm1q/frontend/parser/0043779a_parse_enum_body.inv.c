/* Inverse of parse_enum_body (0043779a), from its code: the enum's size begun as opt_42's
   (allocation_size); "}" first a message outside the dialect; the enum's type made from
   the tag (make_tagged_type); per enumerator name (token 57; copy_token_name): "=" a value
   (the diagnostic text saved, parse_nested from 2, decay_operand: an integral constant,
   opcode 8 and ccm_header_is_integer, its word the value; the text restored), else the
   next value (fits_signed 32 and no wrap, the token given back); the value checked
   against the int width and the size raised to 2 or 4 bytes beyond 8 and 16 bits
   (fits_signed); no symbol of the name before (ccm_find_internal_symbol 4); its symbol,
   class 98 (an unflagged nominal record: ccm_create_internal_symbol, the current member
   access; else new_scoped_symbol), its value, flag 0x400 and the enum's type
   (copy_words8 to +24); "," between (next_token 44); the token after given back; opt_18
   the value.  The symbols' words are read after (the call's own writes).  The messages
   (an invalid list or value, an overflow, a redefinition, a trailing comma), the listing
   note and the dialect's class scope are refused.  So the trace, the enum's size after
   and the value are a member when the code run on them gives them
   (inv_parse_enum_body_member: 1, or 0; -1 those). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern signed char dialect_eb __asm__("DAT_004be690");
extern unsigned char opt_42_eb __asm__("DAT_004be682");
extern signed char opt_18_eb __asm__("DAT_004be658");
extern short int_type_width_eb __asm__("DAT_004bdb88");
extern unsigned int cxx_current_class_eb __asm__("DAT_004bcc74");
extern unsigned int member_access_current_eb __asm__("DAT_004bcc7c");
extern char listing_open_eb __asm__("DAT_004a26b0");
extern char identifier_text_eb __asm__("DAT_004be4e0");

typedef struct { const InvDriverCall *calls; int count, k; } EbState;

static const InvDriverCall *eb_take(EbState *s, int kind)
{
  return s->k < s->count && s->calls[s->k].kind == kind ? &s->calls[s->k++] : 0;
}

#define EB_TAKE(c, kind) do { if ( !((c) = eb_take(s, (kind))) ) return 0; } while ( 0 )
#define EB_NEED(x) do { if ( !(x) ) return 0; } while ( 0 )

static int eb_fits(EbState *s, int value, int bits, int *fits)
{
  const InvDriverCall *c;
  EB_TAKE(c, INV_DRIVER_FITS_SIGNED);
  EB_NEED(c->a == (unsigned int)value && c->b == (unsigned int)bits);
  *fits = c->value != 0;
  return 1;
}

#define EB_RUN(x) do { if ( (status = (x)) != 1 ) return status; } while ( 0 )

static int eb_body(EbState *s, unsigned int tag_record, int *size)
{
  const InvDriverCall *c;
  unsigned int enum_type, text = (unsigned int)&identifier_text_eb;
  int next_value = 0, after_member = 1, fits, status;
  *size = opt_42_eb;
  EB_TAKE(c, INV_DRIVER_PEEK_TOKEN);
  if ( c->value == 40 && !dialect_eb )
    return -1;   /* (invalid enum list: the message) */
  EB_TAKE(c, INV_DRIVER_MAKE_TAGGED);
  EB_NEED(c->b == tag_record);
  enum_type = c->a;
  for ( ;; )
  {
    int member_value, created;
    unsigned int symbol;
    EB_TAKE(c, INV_DRIVER_NEXT_TOKEN);
    if ( c->value != 57 )
      break;
    EB_TAKE(c, INV_DRIVER_COPY_TOKEN_NAME);
    EB_TAKE(c, INV_DRIVER_NEXT_TOKEN);
    if ( c->value == 11 )
    {
      unsigned int saved, node;
      EB_TAKE(c, INV_DRIVER_SAVE_TEXT);
      EB_NEED(c->a == text);
      saved = c->value;
      EB_TAKE(c, INV_DRIVER_PARSE_NESTED);
      EB_NEED(c->a == 2 && !c->b);
      node = c->value;
      EB_TAKE(c, INV_DRIVER_DECAY);
      EB_NEED(c->a == node);
      if ( ((c->c >> 16) & 0xff) != 8 )
        return -1;   /* (invalid enum value: the message) */
      {
        unsigned int word = c->d, decayed = c->value;
        EB_TAKE(c, INV_DRIVER_IS_INTEGER);
        EB_NEED(c->a == decayed);
        if ( !c->value )
          return -1;   /* (invalid enum value: the message) */
        next_value = (int)word;
      }
      EB_TAKE(c, INV_DRIVER_RESTORE_TEXT);
      EB_NEED(c->a == text && c->b == saved);
    }
    else
    {
      EB_RUN(eb_fits(s, next_value, 32, &fits));
      if ( !fits || (int)((unsigned int)next_value - 1u) >= next_value )
        return -1;   /* (enum values overflowed: the message) */
      EB_TAKE(c, INV_DRIVER_UNGET_TOKEN);
    }
    member_value = next_value++;
    EB_RUN(eb_fits(s, member_value, 8 * int_type_width_eb, &fits));
    if ( !fits )
      return -1;   /* (invalid enum value: the message) */
    EB_RUN(eb_fits(s, member_value, 8, &fits));
    if ( !fits )
    {
      EB_RUN(eb_fits(s, member_value, 16, &fits));
      if ( fits )
      {
        if ( *size < 2 )
          *size = 2;
      }
      else if ( *size < 4 )
        *size = 4;
    }
    if ( cxx_current_class_eb )
      return -1;   /* (the dialect's class scope) */
    EB_TAKE(c, INV_DRIVER_FIND_SYMBOL);
    EB_NEED(c->a == 4);
    if ( c->value || listing_open_eb )
      return -1;   /* (identifier redefined: the message; the listing note) */
    EB_TAKE(c, INV_DRIVER_NOMINAL_UNFLAGGED);
    if ( (created = c->value != 0) )
    {
      EB_TAKE(c, INV_DRIVER_CREATE_SYMBOL);
      EB_NEED(c->b == text && c->c == 98 && !c->d);
    }
    else
    {
      EB_TAKE(c, INV_DRIVER_NEW_SCOPED);
      EB_NEED(c->b == text && c->c == 98);
    }
    symbol = c->value;
    if ( !symbol || !inv_decay_operand_readable((const void *)symbol, 32) )
      return -1;
    EB_TAKE(c, INV_DRIVER_COPY8);
    EB_NEED(c->a == symbol + 24 && c->b == enum_type);
    EB_NEED(((const int *)symbol)[1] == member_value && (((const unsigned int *)symbol)[2] & 0x400)
            && (!created || (((const unsigned int *)symbol)[2] & member_access_current_eb) == member_access_current_eb));
    EB_TAKE(c, INV_DRIVER_NEXT_TOKEN);
    if ( c->value != 44 )
    {
      after_member = 1;
      break;
    }
    after_member = 0;
  }
  EB_TAKE(c, INV_DRIVER_UNGET_TOKEN);
  if ( opt_18_eb && !after_member )
    return -1;   /* (missing enum member after comma: the message) */
  return 1;
}

int inv_parse_enum_body_member(unsigned int tag_record, int size_after, int value, const InvDriverCall *calls, int count)
{
  EbState s;
  int status, size;
  s.calls = calls, s.count = count, s.k = 0;
  status = eb_body(&s, tag_record, &size);
  return status != 1 ? status : s.k == count && size_after == size && value == (int)opt_18_eb;
}
