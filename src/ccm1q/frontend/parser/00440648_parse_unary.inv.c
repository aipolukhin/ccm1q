/* Inverse of parse_unary (00440648), from its code: the pending indirection cleared; the
   token (next_token, or 57 under parse flag 1); a prefix operator's operand
   parse_unary_value (the flags' bit 4) and its builder: + make_unary_plus, - make_negate,
   * make_indirection, ! make_logical_not, ++ and -- make_increment (up 1 or 0, prefix), ~
   make_complement; & its operand parse_unary itself (a direct call: its records inline)
   and make_address_of with the operand's pending indirection, else
   make_address_of_function; sizeof of "(" a type (parse_type_specifiers; a qualified kind
   parse_declared_type 2) or an expression (parse_expression, flag 1 when an identifier is
   pending) and ")" (expect_token 14), else of a unary operand (unget_token,
   parse_unary_value), the type copied (copy_words8), its size (sizeof_units; divided by
   the char width above 1) a constant of sizeof's result type (make_typed_constant,
   normalize_constant); "::" then the postfix expression in the global scope; another token
   given back (unget_token unless flag 1) and the postfix expression
   (parse_postfix_expression: its pending indirection the caller's).  The C++ dialect's
   operators, new and delete, and the messages (a cast's address, a type definition, a
   storage class, sizeof 0: trap stubs here) are refused (-1).  So the trace, the value
   and the pending indirection after are a member when the code run on them gives them
   (inv_parse_unary_member: 1, or 0; -1 those paths). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern signed char dialect_pu __asm__("DAT_004be690");
extern short char_type_width_pu __asm__("DAT_004bdb84");
extern unsigned int sizeof_result_type_pu __asm__("DAT_004bd6f4");

typedef struct { const InvDriverCall *calls; int count, k; } PuState;

static const InvDriverCall *pu_take(PuState *s, int kind)
{
  return s->k < s->count && s->calls[s->k].kind == kind ? &s->calls[s->k++] : 0;
}

#define PU_TAKE(c, kind) do { if ( !((c) = pu_take(s, (kind))) ) return 0; } while ( 0 )
#define PU_NEED(x) do { if ( !(x) ) return 0; } while ( 0 )
#define PU_RUN(x) do { if ( (status = (x)) != 1 ) return status; } while ( 0 )

/* a prefix operator's operand: parse_unary_value of the operand flags */
static int pu_operand(PuState *s, int operand_flags, unsigned int *operand)
{
  const InvDriverCall *c;
  PU_TAKE(c, INV_DRIVER_PARSE_UNARY_VALUE);
  PU_NEED(c->a == (unsigned int)operand_flags);
  *operand = c->value;
  return 1;
}

/* the postfix expression (another token given back unless parse flag 1) */
static int pu_postfix(PuState *s, int parse_flags, unsigned int pending_at, int global_scope, unsigned int *value, unsigned int *pending)
{
  const InvDriverCall *c;
  if ( !(parse_flags & 1) )
    PU_TAKE(c, INV_DRIVER_UNGET_TOKEN);
  PU_TAKE(c, INV_DRIVER_PARSE_POSTFIX);
  PU_NEED(c->a == (unsigned int)parse_flags && (!pending_at || c->b == pending_at) && c->c == (unsigned int)global_scope);
  *value = c->value, *pending = c->out & 0xff;
  return 1;
}

static int pu_sizeof(PuState *s, int operand_flags, unsigned int *value)
{
  const InvDriverCall *c;
  unsigned int operand, sizeof_at, size;
  PU_TAKE(c, INV_DRIVER_NEXT_TOKEN);
  if ( c->value == 13 )
  {
    unsigned int specifier_at, out;
    PU_TAKE(c, INV_DRIVER_PARSE_TYPE_SPECIFIERS);
    PU_NEED(!c->d);
    specifier_at = c->a, out = c->out;
    if ( (c->value && dialect_pu) || (out & 0xffff) )
      return -1;   /* (a type definition, a storage class or inline: the messages) */
    if ( (out >> 16) & 0xff )   /* (the specifier's kind and qualifiers) */
    {
      PU_TAKE(c, INV_DRIVER_PARSE_DECLARED_TYPE);
      PU_NEED(c->a == specifier_at && c->c == 2);
      sizeof_at = c->b;
    }
    else
    {
      unsigned int identifier_pending = c->e;
      PU_TAKE(c, INV_DRIVER_PARSE_EXPRESSION);
      PU_NEED(c->a == (unsigned int)(identifier_pending ? operand_flags | 1 : operand_flags));
      operand = c->value;
      PU_TAKE(c, INV_DRIVER_COPY8);
      PU_NEED(c->b == operand);
      sizeof_at = c->a;
    }
    PU_TAKE(c, INV_DRIVER_EXPECT_TOKEN);
    PU_NEED(c->a == 14);
  }
  else
  {
    int status;
    PU_TAKE(c, INV_DRIVER_UNGET_TOKEN);
    PU_RUN(pu_operand(s, operand_flags, &operand));
    PU_TAKE(c, INV_DRIVER_COPY8);
    PU_NEED(c->b == operand);
    sizeof_at = c->a;
  }
  PU_TAKE(c, INV_DRIVER_SIZEOF);
  PU_NEED(c->a == sizeof_at);
  if ( !(size = c->value) )
    return -1;   /* (sizeof has value zero: the message) */
  if ( char_type_width_pu > 1 )
    size /= (unsigned int)char_type_width_pu;
  PU_TAKE(c, INV_DRIVER_TYPED_CONSTANT);
  PU_NEED(c->a == size && c->b == sizeof_result_type_pu);
  *value = c->value;
  PU_TAKE(c, INV_DRIVER_NORMALIZE);
  PU_NEED(c->a == *value);
  return 1;
}

/* parse_unary over its records; pending_at the pending flag's address (0: a direct
   recursion's own flag, any) */
static int pu_unary(PuState *s, int parse_flags, unsigned int pending_at, unsigned int *value, unsigned int *pending)
{
  const InvDriverCall *c;
  unsigned int token, operand;
  int operand_flags = parse_flags & 4, status, kind = 0;
  *pending = 0;
  if ( parse_flags & 1 )
    token = 57;
  else
  {
    PU_TAKE(c, INV_DRIVER_NEXT_TOKEN);
    token = c->value;
  }
  switch ( token )
  {
  case 3: kind = INV_DRIVER_UNARY_PLUS; break;
  case 4: kind = INV_DRIVER_MAKE_NEGATE; break;
  case 7: kind = INV_DRIVER_MAKE_INDIRECTION; break;
  case 12: kind = INV_DRIVER_LOGICAL_NOT; break;
  case 35: case 36: kind = INV_DRIVER_INCREMENT; break;
  case 41: kind = INV_DRIVER_COMPLEMENT; break;
  case 5:
    {
      unsigned int inner_pending;
      PU_RUN(pu_unary(s, operand_flags, 0, &operand, &inner_pending));
      if ( dialect_pu )
        return -1;   /* (the dialect's operator function) */
      PU_TAKE(c, inner_pending ? INV_DRIVER_ADDRESS_OF : INV_DRIVER_ADDRESS_OF_FUNCTION);
      PU_NEED(c->a == operand);
      *value = c->value;
      return 1;
    }
  case 53:
    PU_TAKE(c, INV_DRIVER_NEXT_TOKEN);
    if ( c->value == 117 || c->value == 114 )
      return -1;   /* (the dialect's ::new and ::delete) */
    return pu_postfix(s, parse_flags, pending_at, 1, value, pending);
  case 88:
    return pu_sizeof(s, operand_flags, value);
  case 114: case 117:
    return -1;   /* (the dialect's new and delete) */
  default:
    return pu_postfix(s, parse_flags, pending_at, 0, value, pending);
  }
  PU_RUN(pu_operand(s, operand_flags, &operand));
  if ( dialect_pu )
    return -1;   /* (the dialect's operator function) */
  PU_TAKE(c, kind);
  PU_NEED(c->a == operand && (kind != INV_DRIVER_INCREMENT || (c->b == (token == 35) && !c->c)));
  *value = c->value;
  return 1;
}

int inv_parse_unary_member(int parse_flags, unsigned int pending_at, unsigned int value, unsigned int pending_after, const InvDriverCall *calls, int count)
{
  PuState s;
  unsigned int got, pending;
  int status;
  s.calls = calls, s.count = count, s.k = 0;
  status = pu_unary(&s, parse_flags, pending_at, &got, &pending);
  return status != 1 ? status : s.k == count && got == value && (pending_after & 0xff) == pending;
}
