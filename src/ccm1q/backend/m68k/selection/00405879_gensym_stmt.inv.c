/* Inverse of gensym_stmt (00405879), from its code: gensym's digits with an '8' before
   them.  So the number of the text after its '8' (inv_gensym), or -1. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_gensym_stmt(const char *text, unsigned int *number)
{
  return text[0] == '8' ? inv_gensym(text + 1, number) : -1;
}
