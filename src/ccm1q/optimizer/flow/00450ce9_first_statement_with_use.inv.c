/* Inverse of first_statement_with_use (00450ce9), from its code: from the first statement (+0x18, by +4) of the block, the
   first whose rewrite uses (+0x1c) hold one of the owner identity (find_rewrite_use
   without making one: no +0x0c, the identity +0x10).  So the value is read by the same
   walk (inv_first_statement_with_use_holds). */
#include "ccm1q_raw.h"
#include "inverse.h"

static int has_use(const unsigned char *statement, const void *identity)
{
  const unsigned int *use;
  for ( use = *(const unsigned int *const *)(statement + 0x1c); use; use = (const unsigned int *)use[0] )
    if ( !use[3] && (const void *)use[4] == identity )
      return 1;
  return 0;
}

int inv_first_statement_with_use_holds(const unsigned char *block, const void *identity, const unsigned char *value)
{
  const unsigned char *statement;
  for ( statement = *(const unsigned char *const *)(block + 0x18); statement && !has_use(statement, identity); statement = ((const unsigned char *const *)statement)[1] )
    ;
  return statement == value;
}
