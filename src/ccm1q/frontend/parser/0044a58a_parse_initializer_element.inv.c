/* Inverse of parse_initializer_element (0044a58a), from its code: the value parsed from
   priority 3 (the dialect's 2 after a full expression begun: refused); a token
   (next_token): "{" then "}" next (peek_token 40) a constant 0 (make_int_constant), else
   the value (parse_nested of the priority, flags 0) and an optional "," (next_token, else
   unget_token), then "}" (expect_token 40); another token given back (unget_token), "}"
   a constant 0, else the value.  So the trace and the value are a member when the code
   run on them gives them (inv_parse_initializer_element_member: 1, or 0; -1 the
   dialect). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern signed char dialect_pie __asm__("DAT_004be690");

typedef struct { const InvDriverCall *calls; int count, k; } PieState;

static const InvDriverCall *pie_take(PieState *s, int kind)
{
  return s->k < s->count && s->calls[s->k].kind == kind ? &s->calls[s->k++] : 0;
}

#define PIE_TAKE(c, kind) do { if ( !((c) = pie_take(s, (kind))) ) return 0; } while ( 0 )
#define PIE_NEED(x) do { if ( !(x) ) return 0; } while ( 0 )

/* a constant 0, or the value parsed from priority 3 */
static int pie_value(PieState *s, int zero, unsigned int *value)
{
  const InvDriverCall *c;
  if ( zero )
  {
    PIE_TAKE(c, INV_DRIVER_INT_CONSTANT);
    PIE_NEED(!c->a);
  }
  else
  {
    PIE_TAKE(c, INV_DRIVER_PARSE_NESTED);
    PIE_NEED(c->a == 3 && !c->b);
  }
  *value = c->value;
  return 1;
}

static int pie_element(PieState *s, unsigned int *value)
{
  const InvDriverCall *c;
  int status;
  if ( dialect_pie )
    return -1;   /* (the dialect's priority 2 and full expression) */
  PIE_TAKE(c, INV_DRIVER_NEXT_TOKEN);
  if ( c->value == 39 )
  {
    PIE_TAKE(c, INV_DRIVER_PEEK_TOKEN);
    if ( c->value == 40 )
    {
      if ( (status = pie_value(s, 1, value)) != 1 )
        return status;
    }
    else
    {
      if ( (status = pie_value(s, 0, value)) != 1 )
        return status;
      PIE_TAKE(c, INV_DRIVER_NEXT_TOKEN);
      if ( c->value != 44 )
        PIE_TAKE(c, INV_DRIVER_UNGET_TOKEN);
    }
    PIE_TAKE(c, INV_DRIVER_EXPECT_TOKEN);
    PIE_NEED(c->a == 40);
    return 1;
  }
  {
    unsigned int token = c->value;
    PIE_TAKE(c, INV_DRIVER_UNGET_TOKEN);
    return pie_value(s, token == 40, value);
  }
}

int inv_parse_initializer_element_member(unsigned int value, const InvDriverCall *calls, int count)
{
  PieState s;
  unsigned int got;
  int status;
  s.calls = calls, s.count = count, s.k = 0;
  status = pie_element(&s, &got);
  return status != 1 ? status : s.k == count && got == value;
}
