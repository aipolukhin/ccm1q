/* Inverse of initialize_array (0044a659), from its code: an array type (else 'initary': an
   internal error); its element type (ccm_header_base_step) and size (backend_type_size_bytes);
   its bound (ccm_header_mode_word): none an open bound, the derivations copied
   (copy_type_derivations, copy_words8); "{" accepted or not (accept_left_brace); a string
   (token 58) for char elements (type_base_code 2) emitted as data (emit_string_data: an
   open bound the string's length set as the bound by set_derivation, else limited to the
   bound and padded, or longer: 'array initializer truncated' (report_message_0x12)); else
   the token given back and the elements laid out (layout_initializer_type each): an open
   bound in braces up to "}" (peek_token 40, "," between: expect_token 44) its total the
   bound, a fixed bound its elements until the bound or "}" (the rest padded:
   add_data_pad); the braces closed (close_initializer_braces); the open bound the value.
   Messages (an open bound without braces, an element with an open bound, a string too
   long in the dialect) are trap stubs here; the dialect's constructed elements refused.
   So the trace, the data section and the value are a member when the code run on them
   gives them (inv_initialize_array_member: 1, or 0; -1 those paths). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern signed char dialect_ia __asm__("DAT_004be690");
extern char str_array_initializer_truncated_ia[] __asm__("s_array_initializer_truncated_004a73c8");

typedef struct { const InvDriverCall *calls; int count, k; } IaState;

static const InvDriverCall *ia_take(IaState *s, int kind)
{
  return s->k < s->count && s->calls[s->k].kind == kind ? &s->calls[s->k++] : 0;
}

#define IA_TAKE(c, kind) do { if ( !((c) = ia_take(s, (kind))) ) return 0; } while ( 0 )
#define IA_NEED(x) do { if ( !(x) ) return 0; } while ( 0 )

/* an element laid out (its open bound a message) */
static int ia_element(IaState *s, unsigned int element_type)
{
  const InvDriverCall *c;
  IA_TAKE(c, INV_DRIVER_LAYOUT_INITIALIZER);
  IA_NEED(c->a == element_type);
  return c->value ? -1 : 1;   /* (unknown lower dimension of array: the message) */
}

static int ia_array(IaState *s, unsigned int array_type, unsigned int space, int *open_bound)
{
  const InvDriverCall *c;
  unsigned int element_type, element_bytes, remaining, braced, token;
  int status;
  *open_bound = 0;
  IA_TAKE(c, INV_DRIVER_IS_768);
  IA_NEED(c->a == array_type);
  if ( !c->value )
    return -1;   /* (initary: an internal error) */
  IA_TAKE(c, INV_DRIVER_BASE_STEP);
  IA_NEED(c->a == array_type);
  element_type = c->b;
  IA_TAKE(c, INV_DRIVER_TYPE_SIZE);
  IA_NEED(c->a == element_type);
  element_bytes = c->value;
  IA_TAKE(c, INV_DRIVER_MODE_WORD);
  IA_NEED(c->a == array_type);
  if ( !(remaining = c->value) )
  {
    unsigned int derivations;
    *open_bound = 1;
    IA_TAKE(c, INV_DRIVER_COPY_DERIVATIONS);
    IA_NEED(c->a == array_type && !c->c);
    derivations = c->b;
    IA_TAKE(c, INV_DRIVER_COPY8);
    IA_NEED(c->a == array_type && c->b == derivations);
  }
  IA_TAKE(c, INV_DRIVER_ACCEPT_BRACE);
  braced = c->value;
  IA_TAKE(c, INV_DRIVER_NEXT_TOKEN);
  token = c->value;
  if ( token == 58 )
  {
    IA_TAKE(c, INV_DRIVER_BASE_CODE);
    IA_NEED(c->a == element_type);
  }
  if ( token == 58 && c->value == 2 )
  {
    if ( *open_bound )
    {
      IA_TAKE(c, INV_DRIVER_STRING_DATA);
      IA_NEED(c->a == space && !c->b && !c->c && !c->d);
      token = c->value;
      IA_TAKE(c, INV_DRIVER_SET_DERIVATION);
      IA_NEED(c->a == array_type && !c->b && c->c == 3 && c->d == token);
    }
    else
    {
      unsigned int bound, string_bytes;
      IA_TAKE(c, INV_DRIVER_MODE_WORD);
      IA_NEED(c->a == array_type);
      bound = c->value;
      IA_TAKE(c, INV_DRIVER_STRING_DATA);
      IA_NEED(c->a == space && !c->b && !c->c && c->d == bound);
      if ( (string_bytes = c->value) <= remaining )
      {
        IA_TAKE(c, INV_DRIVER_ADD_DATA_PAD);
        IA_NEED(c->a == space && c->b == remaining - string_bytes);
      }
      else if ( dialect_ia )
        return -1;   /* (string too large for array: the message) */
      else
      {
        IA_TAKE(c, INV_DRIVER_MESSAGE12);
        IA_NEED(c->a == (unsigned int)str_array_initializer_truncated_ia);
      }
    }
  }
  else
  {
    IA_TAKE(c, INV_DRIVER_UNGET_TOKEN);
    if ( *open_bound )
    {
      unsigned int total = 0;
      if ( !braced )
        return -1;   /* (missing {} around array initializer: the message) */
      for ( ;; )
      {
        IA_TAKE(c, INV_DRIVER_PEEK_TOKEN);
        if ( c->value == 40 )
          break;
        if ( (status = ia_element(s, element_type)) != 1 )
          return status;
        total += element_bytes;
        IA_TAKE(c, INV_DRIVER_PEEK_TOKEN);
        if ( c->value == 40 )
          break;
        IA_TAKE(c, INV_DRIVER_EXPECT_TOKEN);
        IA_NEED(c->a == 44);
      }
      IA_TAKE(c, INV_DRIVER_SET_DERIVATION);
      IA_NEED(c->a == array_type && !c->b && c->c == 3 && c->d == total);
    }
    else
      while ( remaining )
      {
        if ( (status = ia_element(s, element_type)) != 1 )
          return status;
        remaining -= element_bytes;
        if ( !remaining )
          break;
        IA_TAKE(c, INV_DRIVER_PEEK_TOKEN);
        if ( c->value == 40 )
        {
          if ( dialect_ia )
            return -1;   /* (the dialect's constructed elements) */
          IA_TAKE(c, INV_DRIVER_ADD_DATA_PAD);
          IA_NEED(c->a == space && c->b == remaining);
          remaining = 0;
        }
        else
        {
          IA_TAKE(c, INV_DRIVER_EXPECT_TOKEN);
          IA_NEED(c->a == 44);
        }
      }
  }
  IA_TAKE(c, INV_DRIVER_CLOSE_BRACES);
  IA_NEED(c->a == braced);
  return 1;
}

int inv_initialize_array_member(unsigned int array_type, unsigned int space, int value, const InvDriverCall *calls, int count)
{
  IaState s;
  int status, open_bound;
  s.calls = calls, s.count = count, s.k = 0;
  status = ia_array(&s, array_type, space, &open_bound);
  return status != 1 ? status : s.k == count && value == open_bound;
}
