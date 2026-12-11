/* Inverse of set_statement_position (00447959), from its code: a symbol of class
   (+0x14, signed) 32..79 sets the diagnostic position to its line (+0x12 halfword), with
   opt_32 and not opt_34 first noted in DAT_004bd608; another sets it 0
   (set_diagnostic_position).  So the value gives the argument the position had
   (inv_set_diagnostic_position: it, or 0 for the saved one) and a symbol: noted, exactly
   the noted one (*symbol); else any of class 32..79 with that line, or of another class
   with the argument 0.  inv_set_statement_position_holds reads one symbol: 1, or 0. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern unsigned char *noted_statement_symbol __asm__("DAT_004bd608");
extern char opt_32_statement __asm__("DAT_004be672");
extern char opt_34_statement __asm__("DAT_004be674");

int inv_set_statement_position_holds(const unsigned char *symbol, int value)
{
  int zero_too, argument, in_range = (signed char)symbol[20] >= 32 && (signed char)symbol[20] <= 79;
  if ( !inv_set_diagnostic_position(value, &zero_too) )
    return 0;
  argument = in_range ? *(const unsigned short *)(symbol + 18) : 0;
  if ( in_range && opt_32_statement && !opt_34_statement && noted_statement_symbol != symbol )
    return 0;
  return argument == value || (!argument && zero_too);
}

/* the symbol when it was noted: 1 with *symbol, else 0 (the class and line family) */
int inv_set_statement_position(const unsigned char **symbol)
{
  *symbol = noted_statement_symbol;
  return opt_32_statement && !opt_34_statement;
}
