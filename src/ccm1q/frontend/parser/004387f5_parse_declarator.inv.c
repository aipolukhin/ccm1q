/* Inverse of parse_declarator (004387f5), from its code (the C dialect): a pending
   identifier taken (under flag 8 none at all; its text present the name, else the next
   token "(" or, with a lookup pending, a name: copy_token_name, the lookup pending);
   prefix "*"s (next_token 7) each a row of kind 4 with const (70: 1) and volatile (96: 2)
   kept above the rows (prefix rows: appended last, innermost first); then (unless flag 8;
   the identifier cleared) a name (copy_token_name; flag 2 forbids it), "(" either a
   parameter list (peek_token past it: ")" , a type keyword or another starter; under flag 2
   any "(") or a parenthesized declarator (the function's own recursion, a direct call:
   its records inline, its capacity less the prefix rows, flag 4 off; then ")"), any other
   token given back; then suffixes: "[" a dimension (next_token 16 none, else the
   expression under a saved name and a node mark: save_function_name, node_allocate,
   parse_expression 0, decay_operand; a non-negative integral constant (ccm_header_is_integer)
   its value, a variable dimension under flag 0x10 for the first row; the mark freed unless
   kept for it: vfree; restore_function_name; "]") a row of kind 3; "(" (not under flag
   0x20) ")" an empty parameter scope (begin_parameter_scope), else the parameter list
   (push_numbered_scope, save_function_name, parse_parameter_list, restore_function_name,
   advance_counter, ")") a row of kind 2 and its descriptor; the token after given back
   (unget_token).  The rows are the caller's frame's, read after.  So the trace, the states
   before and the rows after are a member when the code run on them gives them
   (inv_parse_declarator_member: 1, or 0; -1 the messages and the dialect). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern signed char dialect_pd __asm__("DAT_004be690");
extern unsigned int node_pool_pd __asm__("DAT_004a2b28");
extern int cxx_constructor_initializer_pd __asm__("DAT_004bdc10");

#define PD_ROWS 64
typedef struct
{
  const InvDriverCall *calls;
  int count, k, row_count;
  unsigned int rows[PD_ROWS][2];
  int variable_dimension;   /* (0 or a node: the global as the code keeps it) */
  int identifier_text;   /* (the identifier's first byte: none, or a name copied) */
} PdState;

static const InvDriverCall *pd_take(PdState *s, int kind)
{
  return s->k < s->count && s->calls[s->k].kind == kind ? &s->calls[s->k++] : 0;
}

#define PD_TAKE(c, kind) do { if ( !((c) = pd_take(s, (kind))) ) return 0; } while ( 0 )
#define PD_NEED(x) do { if ( !(x) ) return 0; } while ( 0 )
#define PD_RUN(x) do { if ( (status = (x)) != 1 ) return status; } while ( 0 )

static int pd_next(PdState *s, unsigned int *token)
{
  const InvDriverCall *c;
  PD_TAKE(c, INV_DRIVER_NEXT_TOKEN);
  *token = c->value;
  return 1;
}

/* a row appended (the capacity less the prefix rows) */
static int pd_row(PdState *s, int prefix_rows, int capacity, unsigned int kind, unsigned int word)
{
  if ( prefix_rows + s->row_count >= capacity || s->row_count >= PD_ROWS )
    return -1;   /* (type declaration nested too deep: the message) */
  s->rows[s->row_count][0] = kind, s->rows[s->row_count][1] = word, ++s->row_count;
  return 1;
}

/* "[" ... "]": the dimension */
static int pd_dimension(PdState *s, int flags, unsigned int *dimension)
{
  const InvDriverCall *c;
  unsigned int token, saved, mark, node;
  int status;
  *dimension = 0;
  if ( !s->row_count )
    s->variable_dimension = 0;
  PD_RUN(pd_next(s, &token));
  if ( token == 16 )
    return 1;
  PD_TAKE(c, INV_DRIVER_UNGET_TOKEN);
  PD_TAKE(c, INV_DRIVER_SAVE_NAME);
  saved = c->a;
  PD_TAKE(c, INV_DRIVER_NODE_ALLOCATE);
  mark = c->out;
  PD_TAKE(c, INV_DRIVER_PARSE_EXPRESSION);
  PD_NEED(!c->a);
  node = c->value;
  PD_TAKE(c, INV_DRIVER_DECAY);
  PD_NEED(c->a == node);
  {
    unsigned int opcode = (c->c >> 16) & 0xff, word = c->d, decayed = c->value;
    int integral = 0;
    if ( opcode == 8 )
    {
      PD_TAKE(c, INV_DRIVER_IS_INTEGER);
      PD_NEED(c->a == decayed);
      integral = c->value != 0;
    }
    if ( integral )
    {
      if ( (int)word < 0 || (word & 0xfffffff) != word )
        return -1;   /* (dimension must be positive / too large: the messages) */
      *dimension = word;
    }
    else
    {
      if ( !(flags & 0x10) || s->row_count )
        return -1;   /* (dimension must be an integral constant: the message) */
      PD_TAKE(c, INV_DRIVER_IS_INTEGER);
      PD_NEED(c->a == decayed);
      if ( !c->value )
        return -1;   /* (dimension must be integral: the message) */
      s->variable_dimension = (int)decayed;
    }
  }
  if ( s->row_count || !s->variable_dimension )
  {
    PD_TAKE(c, INV_DRIVER_VFREE);
    PD_NEED(c->a == node_pool_pd && c->b == mark);
  }
  PD_TAKE(c, INV_DRIVER_RESTORE_NAME);
  PD_NEED(c->a == saved);
  PD_TAKE(c, INV_DRIVER_EXPECT_TOKEN);
  PD_NEED(c->a == 16);
  return 1;
}

/* "(" ... ")": the function's parameters, its descriptor */
static int pd_parameters(PdState *s, unsigned int *descriptor)
{
  const InvDriverCall *c;
  unsigned int token, saved;
  int status;
  PD_RUN(pd_next(s, &token));
  if ( token == 14 )
  {
    PD_TAKE(c, INV_DRIVER_BEGIN_PARAMETER_SCOPE);
    PD_NEED(!c->a);
    *descriptor = c->value;
    return 1;
  }
  PD_TAKE(c, INV_DRIVER_UNGET_TOKEN);
  PD_TAKE(c, INV_DRIVER_PUSH_NUMBERED);
  PD_TAKE(c, INV_DRIVER_SAVE_NAME);
  saved = c->a;
  PD_TAKE(c, INV_DRIVER_PARSE_PARAMETER_LIST);
  PD_NEED(!c->b);
  *descriptor = c->value;
  PD_TAKE(c, INV_DRIVER_RESTORE_NAME);
  PD_NEED(c->a == saved);
  PD_TAKE(c, INV_DRIVER_ADVANCE_COUNTER);
  PD_TAKE(c, INV_DRIVER_EXPECT_TOKEN);
  PD_NEED(c->a == 14);
  return 1;
}

static int pd_declarator(PdState *s, int capacity, int flags, int identifier_pending, int lookup_pending)
{
  const InvDriverCall *c;
  unsigned int token, prefix[PD_ROWS], peeked;
  int prefix_rows = 0, status, suffixes = 0;
  if ( identifier_pending )   /* (only the outermost call: the code clears it) */
  {
    if ( flags & 8 )
      return 1;
    if ( s->identifier_text )
    {
      if ( flags & 2 )
        return -1;   /* (abstract declarator contains an identifier: the message) */
      suffixes = 1;
    }
    else
    {
      PD_RUN(pd_next(s, &token));
      if ( token == 118 )
        return -1;   /* (the dialect's operator names) */
      if ( !(token == 41 || (lookup_pending && token == 57)) )
        return -1;   /* (not followed by identifier: the message) */
      if ( token != 57 )
      {
        PD_RUN(pd_next(s, &token));
        if ( token != 57 )
          return -1;   /* (the message) */
      }
      PD_TAKE(c, INV_DRIVER_COPY_TOKEN_NAME);
      s->identifier_text = 1;
      if ( flags & 2 )
        return -1;   /* (abstract declarator contains an identifier: the message) */
      suffixes = 1;
    }
  }
  else
    PD_RUN(pd_next(s, &token));
  if ( !suffixes )
  {
    while ( token == 7 )   /* (prefix "*" rows) */
    {
      unsigned int kind = 4;
      for ( ;; )
      {
        PD_RUN(pd_next(s, &token));
        if ( token != 70 && token != 96 )
          break;
        kind |= token == 70 ? 1 : 2;
      }
      if ( prefix_rows + s->row_count >= capacity || prefix_rows >= PD_ROWS )
        return -1;   /* (type declaration nested too deep: the message) */
      prefix[prefix_rows++] = kind;
    }
    if ( flags & 8 )
      goto prefixes;
    s->identifier_text = 0;
    if ( token != 13 )
    {
      if ( token == 57 )
      {
        PD_TAKE(c, INV_DRIVER_COPY_TOKEN_NAME);
        s->identifier_text = 1;
        if ( flags & 2 )
          return -1;   /* (abstract declarator contains an identifier: the message) */
      }
      else if ( token == 118 )
        return -1;   /* (the dialect's operator names) */
      else
        PD_TAKE(c, INV_DRIVER_UNGET_TOKEN);
    }
    else
    {
      unsigned int offset;
      PD_TAKE(c, INV_DRIVER_PEEK_TOKEN);
      peeked = c->value, offset = peeked - 14;
      if ( offset == 0 || offset == 39 || offset == 55 || offset == 56 || offset == 60 || offset == 62 || offset == 64 || offset == 68 || offset == 69
           || offset == 70 || offset == 72 || offset == 76 || offset == 79 || offset == 80 || offset == 81 || offset == 82 || (offset == 43 && (flags & 2)) )
        goto suffix;   /* (a parameter list at once) */
      PD_RUN(pd_declarator(s, capacity - prefix_rows, flags & ~4, 0, lookup_pending));
      PD_TAKE(c, INV_DRIVER_EXPECT_TOKEN);
      PD_NEED(c->a == 14);
    }
  }
  for ( ;; )
  {
    PD_RUN(pd_next(s, &token));
    if ( token != 13 && token != 15 )
      break;
suffix:
    if ( token == 15 )
    {
      unsigned int dimension;
      PD_RUN(pd_dimension(s, flags, &dimension));
      PD_RUN(pd_row(s, prefix_rows, capacity, 3, dimension));
    }
    else
    {
      unsigned int descriptor;
      if ( flags & 0x20 )
        break;
      PD_RUN(pd_parameters(s, &descriptor));
      PD_RUN(pd_row(s, prefix_rows, capacity, 2, descriptor));
    }
  }
prefixes:
  while ( prefix_rows )
  {
    if ( s->row_count >= PD_ROWS )
      return -1;
    s->rows[s->row_count][0] = prefix[--prefix_rows], s->rows[s->row_count][1] = 0, ++s->row_count;
  }
  if ( (flags & 1) && !s->identifier_text )
    return -1;   /* (missing identifier in declarator: the message) */
  if ( !cxx_constructor_initializer_pd )
    PD_TAKE(c, INV_DRIVER_UNGET_TOKEN);
  return 1;
}

int inv_parse_declarator_member(int capacity, int flags, int identifier_pending, int identifier_text, int lookup_pending, int rows_before,
                                const unsigned int *rows_after, int row_count_after, const InvDriverCall *calls, int count)
{
  PdState state, *s = &state;
  int status, k;
  if ( dialect_pd )
    return -1;   /* (the dialect: references, member pointers, operator names, scopes) */
  s->calls = calls, s->count = count, s->k = 0, s->row_count = rows_before, s->variable_dimension = 0, s->identifier_text = identifier_text != 0;
  if ( rows_before < 0 || rows_before > PD_ROWS || row_count_after < 0 || row_count_after > PD_ROWS )
    return -1;
  for ( k = 0; k < rows_before; ++k )
    s->rows[k][0] = rows_after[2 * k], s->rows[k][1] = rows_after[2 * k + 1];
  status = pd_declarator(s, capacity, flags, identifier_pending, lookup_pending);
  if ( status != 1 )
    return status;
  if ( s->k != count || s->row_count != row_count_after )
    return 0;
  for ( k = rows_before; k < row_count_after; ++k )
    if ( s->rows[k][0] != rows_after[2 * k] || s->rows[k][1] != rows_after[2 * k + 1] )
      return 0;
  return 1;
}
