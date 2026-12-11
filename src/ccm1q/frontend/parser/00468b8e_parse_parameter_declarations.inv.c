/* Inverse of parse_parameter_declarations (00468b8e), from its code: old-style parameter
   declarations before a function body, until a declaration with no type, class or inline
   (parse_type_specifiers): a class only for inline is 89, no type is int (kind 4); unless
   ";" next (peek_token 32) its declarators (parse_declared_type of the specifiers, mode 1;
   adjust_parameter_type), a class other than register (84) a message, a register class
   dropped when no register class is free (class_register_free -1); the parameter's symbol
   (ccm_find_internal_symbol 4) given the type (copy_words8 to its +24), register flag
   0x800 for class 84 and the storage class 96; "," between (next_token 44, else
   unget_token); then ";" (expect_token 32); the value 0.  The symbols' words are read
   after (the call's own writes).  The dialect's type definitions, the listing note, the
   messages (an invalid class, a redefinition, an omitted parameter: trap stubs) are
   refused.  So the trace and the value are a member when the code run on them gives them
   (inv_parse_parameter_declarations_member: 1, or 0; -1 those). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern signed char dialect_ppd __asm__("DAT_004be690");
extern char listing_open_ppd __asm__("DAT_004a26b0");

typedef struct { const InvDriverCall *calls; int count, k; } PpdState;

static const InvDriverCall *ppd_take(PpdState *s, int kind)
{
  return s->k < s->count && s->calls[s->k].kind == kind ? &s->calls[s->k++] : 0;
}

#define PPD_TAKE(c, kind) do { if ( !((c) = ppd_take(s, (kind))) ) return 0; } while ( 0 )
#define PPD_NEED(x) do { if ( !(x) ) return 0; } while ( 0 )

/* one declarator: its type, class and symbol */
static int ppd_declarator(PpdState *s, unsigned int specifier_at, unsigned int *storage_class)
{
  const InvDriverCall *c;
  unsigned int parameter_type, symbol;
  PPD_TAKE(c, INV_DRIVER_PARSE_DECLARED_TYPE);
  PPD_NEED(c->a == specifier_at && c->c == 1);
  parameter_type = c->b;
  PPD_TAKE(c, INV_DRIVER_ADJUST_PARAMETER);
  PPD_NEED(c->a == parameter_type);
  if ( *storage_class && *storage_class != 84 )
    return -1;   /* (invalid class for parameter: the message) */
  if ( *storage_class )
  {
    PPD_TAKE(c, INV_DRIVER_CLASS_REGISTER_FREE);
    PPD_NEED(c->a == parameter_type);
    if ( (int)c->value == -1 )
      *storage_class = 0;
  }
  PPD_TAKE(c, INV_DRIVER_FIND_SYMBOL);
  PPD_NEED(c->a == 4);
  if ( !(symbol = c->value) || listing_open_ppd || !inv_decay_operand_readable((const void *)symbol, 32) )
    return -1;   /* (parameter omitted: the message; the listing note) */
  PPD_TAKE(c, INV_DRIVER_COPY8);
  PPD_NEED(c->a == symbol + 24 && c->b == parameter_type && ((const unsigned int *)symbol)[6] == c->c && ((const unsigned int *)symbol)[7] == c->d);
  PPD_NEED(*(const unsigned char *)(symbol + 20) == 96 && (*storage_class != 84 || (((const unsigned int *)symbol)[2] & 0x800)));
  return 1;
}

static int ppd_declarations(PpdState *s)
{
  const InvDriverCall *c;
  int status;
  for ( ;; )
  {
    unsigned int specifier_at, out, storage_class, inline_flag;
    PPD_TAKE(c, INV_DRIVER_PARSE_TYPE_SPECIFIERS);
    PPD_NEED(!c->d);
    specifier_at = c->a, out = c->out;
    storage_class = out & 0xff, inline_flag = (out >> 8) & 0xff;
    if ( !((out >> 16) & 0xff) && !storage_class && !inline_flag )
      return 1;
    if ( dialect_ppd && c->value )
      return -1;   /* (type definition not allowed: the message) */
    if ( inline_flag && !storage_class )
      storage_class = 89;
    PPD_TAKE(c, INV_DRIVER_PEEK_TOKEN);
    if ( c->value != 32 )
    {
      do
      {
        if ( (status = ppd_declarator(s, specifier_at, &storage_class)) != 1 )
          return status;
        PPD_TAKE(c, INV_DRIVER_NEXT_TOKEN);
      }
      while ( c->value == 44 );
      PPD_TAKE(c, INV_DRIVER_UNGET_TOKEN);
    }
    PPD_TAKE(c, INV_DRIVER_EXPECT_TOKEN);
    PPD_NEED(c->a == 32);
  }
}

int inv_parse_parameter_declarations_member(int value, const InvDriverCall *calls, int count)
{
  PpdState s;
  int status;
  s.calls = calls, s.count = count, s.k = 0;
  status = ppd_declarations(&s);
  return status != 1 ? status : s.k == count && !value;
}
