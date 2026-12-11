/* Inverse of alias_class_owners (00457d5a), from its code: the class's cached bitmap
   (DAT_004b86c8); none: a new one (bv_new of DAT_004bd640) with the memberships of the
   scope owners (DAT_004bd650) of a class (+0x28) aliasing the given (chkalias), cached; the
   value it.  So the value is the cache's entry (by ways: (1) cached before, any; (2) made
   now: its bits those owners').  The ways. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern unsigned int *alias_owner_cache[32] __asm__("DAT_004b86c8");
extern unsigned char *scope_owner_list_alias __asm__("DAT_004bd650");
extern int __cdecl chkalias_owners(int first, int second) __asm__("FUN_00483ea9");

int inv_alias_class_owners(unsigned int alias_class, const unsigned int *value)
{
  const unsigned char *owner;
  const unsigned int *chunk;
  unsigned int k, bit = 0;
  int ways = 1;
  if ( alias_class >= 32 || alias_owner_cache[alias_class] != value || !value )
    return 0;
  /* (made: every bit an owner's membership by the rule, every such owner's bit) */
  for ( owner = scope_owner_list_alias; owner; owner = *(const unsigned char *const *)owner )
  {
    unsigned int membership = *(const unsigned int *)(owner + 0x20), oclass = *(const unsigned int *)(owner + 0x28);
    int in = membership != 0xffffffffu && oclass && chkalias_owners((int)alias_class, (int)oclass);
    if ( membership != 0xffffffffu && (inv_bv_test_holds(value, membership, 1) == 1) != in && in )
      return ways;
  }
  for ( chunk = value; chunk; chunk = (const unsigned int *)chunk[0] )
    for ( k = 0; k < chunk[1]; ++k, bit += 32 )
    {
      unsigned int bits = chunk[2 + k];
      while ( bits )
      {
        unsigned int b = bit + (unsigned int)__builtin_ctz(bits);
        int found = 0;
        for ( owner = scope_owner_list_alias; owner && !found; owner = *(const unsigned char *const *)owner )
          found = *(const unsigned int *)(owner + 0x20) == b && *(const unsigned int *)(owner + 0x28) && chkalias_owners((int)alias_class, (int)*(const unsigned int *)(owner + 0x28));
        if ( !found )
          return ways;
        bits &= bits - 1;
      }
    }
  return ways | 2;
}
