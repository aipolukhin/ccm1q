/* Inverse of set_expression_use (00461c06), from its code: an expression (none: nothing)
   gets the use at +0x14.  So the expression after gives the use (its +0x14); the word
   before any.  1, or 0 for no expression (the use any). */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_set_expression_use(const unsigned int *expression, unsigned int *use)
{
  *use = expression ? expression[5] : 0;
  return expression != 0;
}
