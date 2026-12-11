/* Inverse of compound_statement (00411770), from its code: a function body (flag 0x10)
   from nesting depth 0; the scope's initializer count cleared and its frame bytes 0
   (outside the dialect); "{" (expect_token 39); unless flag 0x200 the scope begun
   (add_scope_begin) at a new label (place_new_label 18), its first block then the current
   one (a function body's flagged 8 and a block begun: bb_beg); the declarations
   (declaration_statement 4, or 2 under flag 0x40: a declaration clears 0x40); statements
   (statement of the flags; their loop bit 2 gathered, their 0x40 the next flags') until
   "}" or the end (peek_token 40, 63: the end's message refused); "}" (expect_token 40);
   unless 0x200 the scope's frame bytes released (release_scope_bytes, when not 0x40 and
   not 0: the dialect's, refused), the scope ended (add_scope_end), and outside a function body a first block that
   only jumps or returns falling into an empty current block without a label given a new
   end label (is_empty_jump_block, is_empty_void_return_block, falls_into, block_is_empty,
   block_has_label_action, new_label_symbol 19, add_label_action), else (a body's block
   begun) a new label (place_new_label 19); the frame bytes restored; the loop bits and 0x40
   the value.  The callees' records are steps (their address, arguments, value).  So the
   trace, the states before and after and the value are a member when the code run on them
   gives them (inv_compound_statement_member: 1, or 0; -1 the dialect and the message). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern signed char dialect_cs __asm__("DAT_004be690");
extern short scope_frame_bytes_cs[64] __asm__("DAT_004be7f0");

typedef struct { const InvDriverCall *calls; int count, k; } CsState;

static const InvDriverCall *cs_take(CsState *s, int kind)
{
  return s->k < s->count && s->calls[s->k].kind == kind ? &s->calls[s->k++] : 0;
}

/* a callee's step record: its address, then its arguments */
static const InvDriverCall *cs_step(CsState *s, unsigned int address)
{
  return s->k < s->count && s->calls[s->k].kind == INV_DRIVER_FOLD_STEP && s->calls[s->k].a == address ? &s->calls[s->k++] : 0;
}

#define CS_TAKE(c, kind) do { if ( !((c) = cs_take(s, (kind))) ) return 0; } while ( 0 )
#define CS_STEP(c, address) do { if ( !((c) = cs_step(s, (address))) ) return 0; } while ( 0 )
#define CS_NEED(x) do { if ( !(x) ) return 0; } while ( 0 )

static int cs_compound(CsState *s, int parse_flags, unsigned int current_at_entry, int depth_before, unsigned int *value)
{
  const InvDriverCall *c;
  unsigned int flags = (unsigned int)parse_flags & ~0x10u, loop_flags = 0, first_block = current_at_entry, token;
  int function_body = parse_flags & 0x10, depth = function_body ? 0 : depth_before;
  if ( dialect_cs || depth < 0 || depth >= 64 )
    return -1;   /* (the dialect's frames and constructors) */
  CS_TAKE(c, INV_DRIVER_EXPECT_TOKEN);
  CS_NEED(c->a == 39);
  if ( !(flags & 0x200) )
  {
    CS_STEP(c, 0x409bb3);   /* (add_scope_begin) */
    CS_STEP(c, 0x454de0);   /* (place_new_label 18) */
    CS_NEED(c->b == 18);
    first_block = c->out;
  }
  if ( function_body && !(flags & 0x200) )
  {
    CS_NEED(inv_decay_operand_readable((const void *)first_block, 8) && (((const unsigned int *)first_block)[1] & 8));
    CS_TAKE(c, INV_DRIVER_BB_BEG);
  }
  CS_TAKE(c, INV_DRIVER_DECLARATION_STATEMENT);
  CS_NEED(c->a == (flags & 0x40 ? 2u : 4u) && !c->b);
  if ( c->value )
    flags &= ~0x40u;
  for ( ;; )
  {
    CS_TAKE(c, INV_DRIVER_PEEK_TOKEN);
    if ( (token = c->value) == 40 || token == 63 )
      break;
    CS_STEP(c, 0x411a57);   /* (statement) */
    CS_NEED(c->b == flags);
    loop_flags |= c->value & 2;
    flags = (c->value & 0x40) | (flags & ~0x40u);
  }
  if ( token == 63 )
    return -1;   /* (no closing brace before end of source: the message) */
  CS_TAKE(c, INV_DRIVER_EXPECT_TOKEN);
  CS_NEED(c->a == 40);
  if ( !(flags & 0x200) )
  {
    if ( !(flags & 0x40) && scope_frame_bytes_cs[depth] )
      return -1;   /* (the dialect's scope frame bytes: release_scope_bytes, not in this build) */
    CS_STEP(c, 0x409bf6);   /* (add_scope_end) */
    {
      int folded = 0;
      if ( !function_body )
      {
        unsigned int empty;
        CS_STEP(c, 0x40a386);   /* (is_empty_jump_block) */
        CS_NEED(c->b == first_block);
        if ( !(empty = c->value) )
        {
          CS_STEP(c, 0x40a3c3);   /* (is_empty_void_return_block) */
          CS_NEED(c->b == first_block);
          empty = c->value;
        }
        if ( empty )
        {
          unsigned int current;
          CS_STEP(c, 0x40a454);   /* (falls_into) */
          CS_NEED(c->b == first_block);
          current = c->c;
          if ( c->value )
          {
            CS_STEP(c, 0x40a35d);   /* (block_is_empty) */
            CS_NEED(c->b == current);
            if ( c->value )
            {
              CS_STEP(c, 0x40a487);   /* (block_has_label_action) */
              CS_NEED(c->b == current);
              folded = !c->value;
            }
          }
        }
      }
      if ( folded )
      {
        unsigned int label;
        CS_STEP(c, 0x454d7b);   /* (new_label_symbol 19) */
        CS_NEED(c->b == 19);
        label = c->value;
        CS_STEP(c, 0x408411);   /* (add_label_action) */
        CS_NEED(c->b == first_block && c->c == label);
      }
      else
      {
        if ( function_body )
          CS_TAKE(c, INV_DRIVER_BB_BEG);
        CS_STEP(c, 0x454de0);   /* (place_new_label 19) */
        CS_NEED(c->b == 19);
      }
    }
  }
  *value = loop_flags | (flags & 0x40);
  return 1;
}

int inv_compound_statement_member(int parse_flags, unsigned int current_at_entry, int depth_before, int frame_before, int frame_after, unsigned int value,
                                  const InvDriverCall *calls, int count)
{
  CsState s;
  unsigned int got;
  int status;
  s.calls = calls, s.count = count, s.k = 0;
  status = cs_compound(&s, parse_flags, current_at_entry, depth_before, &got);
  return status != 1 ? status : s.k == count && got == value && frame_after == frame_before;
}
