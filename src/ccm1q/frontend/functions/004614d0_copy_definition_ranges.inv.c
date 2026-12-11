/* Inverse of copy_definition_ranges (004614d0), from its code: along the blocks (by +0),
   their items (+0x18, by +4) and their plain uses (+0x1c by +0, +0x0c 0) each use's +0x14
   and +0x18 set to its owner's (+0x10) +0x58 and +0x5c; the value 0.  So those words before
   are lost (any); now each such use has its owner's (inv_copy_definition_ranges_holds: 1
   when so, 0 not). */
#include "ccm1q_raw.h"
#include "inverse.h"
int inv_copy_definition_ranges_holds(const unsigned int *first, int value)
{
  const unsigned int *block, *item, *use;
  if ( value )
    return 0;
  for ( block = first; block; block = (const unsigned int *)block[0] )
    for ( item = (const unsigned int *)block[6]; item; item = (const unsigned int *)item[1] )
      for ( use = (const unsigned int *)item[7]; use; use = (const unsigned int *)use[0] )
        if ( !use[3] && (use[5] != ((const unsigned int *)use[4])[22] || use[6] != ((const unsigned int *)use[4])[23]) )
          return 0;
  return 1;
}
