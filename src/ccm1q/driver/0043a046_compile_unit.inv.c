/* Inverse of compile_unit (0043a046), from its code: the function, class and block scope
   cleared and the frame pointer mode 0; the unit's external declarations
   (declaration_statement 1, 0); the unit's pending blocks generated (genblk) and the
   generation begun again (init_generation of the same block); a pending duplicate
   expression an internal error (unless opt_57); the code section closed (select_section 0
   when the section is 8 after); unless opt_1d the option lines (untraced text), the symbols
   tossed (tosssym) and each internal symbol not flagged 8 written (toobj of the list's
   symbols in order); the final output closed (stream_close_checked unless it is the debug
   file) and cleared with the assembly output.  The toobj calls are checked against the
   internal symbol list read after (each symbol not called flagged 8 by then).  So the
   trace, the outputs before and after and the value are a member when the code run on
   them gives them (inv_compile_unit_member: 1, or 0; -1 the dialect and the internal
   error). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern signed char dialect_cu __asm__("DAT_004be690");
extern int duplicate_expressions_cu __asm__("DAT_004bccf0");
extern char opt_57_cu __asm__("DAT_004be697");
extern char opt_1d_cu __asm__("DAT_004be65d");
extern unsigned int internal_symbol_head_cu __asm__("DAT_004bcc28");
extern char debug_output_file_cu __asm__("DAT_004b60a0");

typedef struct { const InvDriverCall *calls; int count, k; } CuState;

static const InvDriverCall *cu_take(CuState *s, int kind)
{
  return s->k < s->count && s->calls[s->k].kind == kind ? &s->calls[s->k++] : 0;
}

#define CU_TAKE(c, kind) do { if ( !((c) = cu_take(s, (kind))) ) return 0; } while ( 0 )
#define CU_NEED(x) do { if ( !(x) ) return 0; } while ( 0 )

static int cu_unit(CuState *s, unsigned int final_output, unsigned int *value)
{
  const InvDriverCall *c;
  unsigned int block, symbol;
  int guard;
  if ( dialect_cu )
    return -1;   /* (the dialect's class scopes) */
  CU_TAKE(c, INV_DRIVER_DECLARATION_STATEMENT);
  CU_NEED(c->a == 1 && !c->b);
  CU_TAKE(c, INV_DRIVER_GENBLK);
  block = c->a;
  CU_TAKE(c, INV_DRIVER_INIT_GENERATION);
  CU_NEED(c->a == block);
  if ( duplicate_expressions_cu && !opt_57_cu )
    return -1;   /* (Duplicate Expressions: an internal error) */
  if ( c->e == 8 )   /* (the section after init_generation) */
  {
    CU_TAKE(c, INV_DRIVER_SELECT_SECTION);
    CU_NEED(!c->a);
  }
  if ( !opt_1d_cu )
  {
    CU_TAKE(c, INV_DRIVER_FOLD_STEP);
    CU_NEED(c->a == 0x47b9d1);   /* (tosssym) */
    for ( symbol = internal_symbol_head_cu, guard = 0; symbol && guard < 1000000; ++guard )
    {
      if ( !inv_decay_operand_readable((const void *)symbol, 12) )
        return -1;
      if ( s->k < s->count && s->calls[s->k].kind == INV_DRIVER_TOOBJ && s->calls[s->k].a == symbol )
      {
        CU_TAKE(c, INV_DRIVER_TOOBJ);
        CU_NEED(!c->b);
      }
      else
        CU_NEED(((const unsigned char *)symbol)[8] & 8);
      symbol = *(const unsigned int *)symbol;
    }
  }
  if ( final_output != (unsigned int)&debug_output_file_cu )
  {
    CU_TAKE(c, INV_DRIVER_FOLD_STEP);
    CU_NEED(c->a == 0x4913d0 && c->b == final_output);   /* (stream_close_checked) */
    *value = c->value;
  }
  else
    *value = (unsigned int)&debug_output_file_cu;
  return 1;
}

int inv_compile_unit_member(unsigned int final_output_before, unsigned int final_output_after, unsigned int asm_output_after, unsigned int value,
                            const InvDriverCall *calls, int count)
{
  CuState s;
  unsigned int got;
  int status;
  s.calls = calls, s.count = count, s.k = 0;
  status = cu_unit(&s, final_output_before, &got);
  return status != 1 ? status : s.k == count && got == value && !final_output_after && !asm_output_after;
}
