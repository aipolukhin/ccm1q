/* Inverse of parse_parameter_list (004683b0), from its code: the parameter-list flag set
   (restored after); the descriptor (ccm_create_internal_symbol, class 114) its stack mode
   (stack_top_mode: 2, else 0); a member function's "this" (the dialect's, refused); the
   first specifiers (parse_type_specifiers; inline alone class 89): a prototype (flag 1)
   its first parameter's type (parse_parameter_type of the specifiers or int; mode 0)
   and, unless void (header_is_void), per parameter: adjust_parameter_type, a class other
   than register a message, a register class dropped when none is free
   (class_register_free -1), a named one not already declared (ccm_find_internal_symbol 4),
   its symbol (ccm_create_internal_symbol, class 96, hashed: flag 0x200, 0x800 for
   register) given the type (copy_words8 to +24); "," then "..." (variadic) or the next
   specifiers (a missing type a message) and type, another token given back; an
   identifier list (no specifiers) of names (a pending identifier first, else
   next_token 57 and copy_token_name) each declared (class 96, hashed, flag 0x200), ","
   between, a trailing comma a message; the end record (class 115; variadic its flag 1
   and the descriptor's count 0: ccm_set_descriptor_count), a prototype in the "called"
   mode (flags 3) its count the parameters' bytes (parameter_bytes, set_descriptor_count); the descriptor the
   value.  The symbols' words are read after.  Messages, the listing note and the dialect
   are refused.  So the trace, the flag before and after and the value are a member when
   the code run on them gives them (inv_parse_parameter_list_member: 1, or 0; -1 those). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern signed char dialect_ppl __asm__("DAT_004be690");
extern char listing_open_ppl __asm__("DAT_004a26b0");
extern char identifier_text_ppl __asm__("DAT_004be4e0");

typedef struct { const InvDriverCall *calls; int count, k; } PplState;

static const InvDriverCall *ppl_take(PplState *s, int kind)
{
  return s->k < s->count && s->calls[s->k].kind == kind ? &s->calls[s->k++] : 0;
}

#define PPL_TAKE(c, kind) do { if ( !((c) = ppl_take(s, (kind))) ) return 0; } while ( 0 )
#define PPL_NEED(x) do { if ( !(x) ) return 0; } while ( 0 )
#define PPL_RUN(x) do { if ( (status = (x)) != 1 ) return status; } while ( 0 )

/* a symbol of the identifier made: class 96, hashed, flag 0x200 (and 0x800) */
static int ppl_symbol(PplState *s, unsigned int extra_flag, unsigned int *symbol)
{
  const InvDriverCall *c;
  PPL_TAKE(c, INV_DRIVER_CREATE_SYMBOL);
  PPL_NEED(c->b == (unsigned int)&identifier_text_ppl && c->c == 96 && c->d == 1);
  *symbol = c->value;
  if ( !inv_decay_operand_readable((const void *)*symbol, 32) )
    return -1;
  PPL_NEED((((const unsigned int *)*symbol)[2] & (0x200 | extra_flag)) == (0x200 | extra_flag));
  return 1;
}

/* the name not declared before (and no listing note) */
static int ppl_fresh(PplState *s)
{
  const InvDriverCall *c;
  PPL_TAKE(c, INV_DRIVER_FIND_SYMBOL);
  PPL_NEED(c->a == 4);
  return c->value || listing_open_ppl ? -1 : 1;   /* (identifier redefined: the message; the listing note) */
}

/* specifiers: their output; inline alone class 89 */
static int ppl_specifiers(PplState *s, unsigned int *specifier_at, unsigned int *kind, unsigned int *storage_class, unsigned int *identifier_pending)
{
  const InvDriverCall *c;
  PPL_TAKE(c, INV_DRIVER_PARSE_TYPE_SPECIFIERS);
  PPL_NEED(!c->d && (!*specifier_at || c->a == *specifier_at));
  if ( c->value && dialect_ppl )
    return -1;   /* (type definition not allowed: the message) */
  *specifier_at = c->a, *kind = (c->out >> 16) & 0xff, *storage_class = c->out & 0xff, *identifier_pending = c->e;
  if ( ((c->out >> 8) & 0xff) && !*storage_class )
    *storage_class = 89;
  return 1;
}

static int ppl_list(PplState *s, unsigned int diagnostic_context, unsigned int *value)
{
  const InvDriverCall *c;
  unsigned int descriptor, flags, specifier_at = 0, kind, storage_class, identifier_pending, parameter_type = 0;
  int variadic = 0, status;
  PPL_TAKE(c, INV_DRIVER_CREATE_SYMBOL);
  PPL_NEED(!c->b && c->c == 114 && !c->d);
  descriptor = c->value;
  PPL_TAKE(c, INV_DRIVER_STACK_TOP_MODE);
  flags = c->value ? 2 : 0;
  if ( dialect_ppl )
    return -1;   /* (the dialect: this, default arguments, ...) */
  PPL_RUN(ppl_specifiers(s, &specifier_at, &kind, &storage_class, &identifier_pending));
  if ( kind || storage_class )
  {
    flags |= 1;
    PPL_TAKE(c, INV_DRIVER_PARSE_PARAMETER_TYPE);
    PPL_NEED(c->a == specifier_at && !c->c);
    parameter_type = c->b;
    PPL_TAKE(c, INV_DRIVER_IS_VOID);
    PPL_NEED(c->a == parameter_type);
    if ( !c->value )
      for ( ;; )
      {
        unsigned int symbol;
        PPL_TAKE(c, INV_DRIVER_ADJUST_PARAMETER);
        PPL_NEED(c->a == parameter_type);
        {
          unsigned int named = c->e & 0xff;   /* (the identifier's first byte at that point) */
          if ( storage_class && storage_class != 84 )
            return -1;   /* (invalid class for parameter: the message) */
          if ( storage_class == 84 )
          {
            PPL_TAKE(c, INV_DRIVER_CLASS_REGISTER_FREE);
            PPL_NEED(c->a == parameter_type);
            if ( (int)c->value == -1 )
              storage_class = 0;
          }
          if ( named )
            PPL_RUN(ppl_fresh(s));
        }
        PPL_RUN(ppl_symbol(s, storage_class == 84 ? 0x800 : 0, &symbol));
        PPL_TAKE(c, INV_DRIVER_COPY8);
        PPL_NEED(c->a == symbol + 24 && c->b == parameter_type);
        PPL_TAKE(c, INV_DRIVER_NEXT_TOKEN);
        if ( c->value != 44 )
        {
          PPL_TAKE(c, INV_DRIVER_UNGET_TOKEN);
          break;
        }
        PPL_TAKE(c, INV_DRIVER_NEXT_TOKEN);
        if ( c->value == 30 )
        {
          variadic = 1;
          break;
        }
        PPL_TAKE(c, INV_DRIVER_UNGET_TOKEN);
        PPL_RUN(ppl_specifiers(s, &specifier_at, &kind, &storage_class, &identifier_pending));
        if ( !kind && !storage_class )
          return -1;   /* (missing type on prototype parameter: the message) */
        PPL_TAKE(c, INV_DRIVER_PARSE_PARAMETER_TYPE);
        PPL_NEED(c->a == specifier_at && c->b == parameter_type && !c->c);
      }
  }
  else
  {
    int separator = 1, named = identifier_pending != 0;
    unsigned int symbol;
    for ( ;; )
    {
      if ( !named )
      {
        PPL_TAKE(c, INV_DRIVER_NEXT_TOKEN);
        if ( c->value != 57 )
          break;
        PPL_TAKE(c, INV_DRIVER_COPY_TOKEN_NAME);
      }
      named = 0;
      PPL_RUN(ppl_fresh(s));
      PPL_RUN(ppl_symbol(s, 0, &symbol));
      PPL_TAKE(c, INV_DRIVER_NEXT_TOKEN);
      if ( c->value != 44 )
      {
        separator = 1;
        break;
      }
      separator = 0;
    }
    PPL_TAKE(c, INV_DRIVER_UNGET_TOKEN);
    if ( !separator )
      return -1;   /* (missing parameter after comma: the message) */
  }
  PPL_TAKE(c, INV_DRIVER_CREATE_SYMBOL);
  PPL_NEED(!c->b && c->c == 115 && !c->d);
  if ( variadic )
  {
    if ( !inv_decay_operand_readable((const void *)c->value, 8) || !(((const unsigned int *)c->value)[1] & 1) )
      return 0;
    PPL_TAKE(c, INV_DRIVER_SET_COUNT);
    PPL_NEED(c->a == descriptor && !c->b);
    flags = c->value;   /* (the descriptor's word after it) */
  }
  if ( (flags & 3) == 3 )   /* (the "called" mode: the count the parameters' bytes) */
  {
    unsigned int bytes;
    PPL_TAKE(c, INV_DRIVER_PARAMETER_BYTES);
    PPL_NEED(c->a == descriptor);
    bytes = c->value;
    PPL_TAKE(c, INV_DRIVER_SET_COUNT);
    PPL_NEED(c->a == descriptor && c->b == bytes);
  }
  (void)diagnostic_context;
  *value = descriptor;
  return 1;
}

int inv_parse_parameter_list_member(unsigned int diagnostic_context, int flag_before, int flag_after, unsigned int value, const InvDriverCall *calls, int count)
{
  PplState s;
  unsigned int got;
  int status;
  s.calls = calls, s.count = count, s.k = 0;
  status = ppl_list(&s, diagnostic_context, &got);
  return status != 1 ? status : s.k == count && got == value && (char)flag_after == (char)flag_before;
}
